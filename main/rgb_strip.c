// Addressable RGB strip (WS2812B-class) on the GPIO_A header.
//
// Driven by the RMT peripheral with ESP-IDF's bytes encoder: every WS2812 bit
// is one high/low pulse pair, which is exactly what a bytes encoder emits, so
// no extra component is needed. DMA keeps long strips glitch-free while the
// CAN task and the console are busy.
//
// Two modes, chosen by TributaryLedCommand byte 0:
//   Solid   - every pixel in one colour.
//   Rainbow - one full colour wheel spread evenly over all
//             CONFIG_TRIBUTARY_RGB_LED_COUNT pixels, rotating continuously.
//             It adapts to the strip: 5 LEDs sit 72 degrees apart, 60 LEDs
//             form a smooth gradient.
//
// The data line is driven at 3.3 V straight from the ESP32-S3 (GPIO_A has
// ESD clamps but no level shifter). Most WS2812B parts accept that; if the
// first pixel flickers or shows wrong colours, add a 74AHCT1G125 buffer at
// the strip.

#include "rgb_strip.h"

#include <stdbool.h>
#include <string.h>

#include "driver/rmt_encoder.h"
#include "driver/rmt_tx.h"
#include "esp_check.h"
#include "esp_log.h"
#include "esp_rom_sys.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "sdkconfig.h"

#include "tributary_can_ids.h"

static const char *TAG = "rgb";

#define LED_COUNT   CONFIG_TRIBUTARY_RGB_LED_COUNT

// 10 MHz: one tick is 100 ns. WS2812B: a 0 is ~0.3 us high then ~0.9 us low,
// a 1 is ~0.9 us high then ~0.3 us low.
#define RMT_HZ      10000000

// Low time that latches a frame. Older WS2812 parts need 50 us, newer
// WS2812B revisions need 280 us; use the larger.
#define RESET_US    300

// Rainbow animation: a frame every 20 ms (50 Hz), one full lap of the colour
// wheel every 3.6 s. The hue comes from the clock, not a frame counter, so
// the speed stays fixed however often a frame is late.
#define RAINBOW_FRAME_MS    20
#define RAINBOW_LAP_US      3600000LL

typedef struct {
    uint8_t mode, r, g, b, brightness;
} rgb_request_t;

static rmt_channel_handle_t s_chan;
static rmt_encoder_handle_t s_enc;
static QueueHandle_t        s_queue;
static uint8_t              s_pixels[LED_COUNT * 3];

static uint8_t scale(uint8_t v, uint8_t brightness)
{
    const uint32_t div = 255u * 100u;
    const uint32_t num = (uint32_t)v * brightness * CONFIG_TRIBUTARY_RGB_MAX_BRIGHTNESS;
    return (uint8_t)((num + div / 2) / div);
}

// Store one pixel in wire order. Colours are already scaled.
static void put(int i, uint8_t r, uint8_t g, uint8_t b)
{
#if CONFIG_TRIBUTARY_RGB_ORDER_RGB
    s_pixels[i * 3 + 0] = r;
    s_pixels[i * 3 + 1] = g;
#else
    s_pixels[i * 3 + 0] = g;
    s_pixels[i * 3 + 1] = r;
#endif
    s_pixels[i * 3 + 2] = b;
}

// Push s_pixels out to the strip and wait for it to latch.
static void send(void)
{
    const rmt_transmit_config_t tx = { .loop_count = 0 };
    esp_err_t err = rmt_transmit(s_chan, s_enc, s_pixels, sizeof(s_pixels), &tx);
    if (err == ESP_OK) {
        err = rmt_tx_wait_all_done(s_chan, pdMS_TO_TICKS(100));
    }
    if (err != ESP_OK) {
        ESP_LOGW(TAG, "Strip write failed: %s", esp_err_to_name(err));
    }

    // Hold the line low long enough to latch before the next frame can start;
    // back-to-back commands would otherwise run together into one frame.
    esp_rom_delay_us(RESET_US);
}

static void draw_solid(uint8_t r, uint8_t g, uint8_t b, uint8_t brightness)
{
    r = scale(r, brightness);
    g = scale(g, brightness);
    b = scale(b, brightness);
    for (int i = 0; i < LED_COUNT; i++) {
        put(i, r, g, b);
    }
    send();
}

// Hue (0-359) at full saturation and value to 8-bit RGB.
static void hue_to_rgb(int hue, uint8_t *r, uint8_t *g, uint8_t *b)
{
    const int sector = hue / 60;
    const uint8_t rise = (uint8_t)((hue % 60) * 255 / 60);
    const uint8_t fall = 255 - rise;
    switch (sector) {
    case 0:  *r = 255;  *g = rise; *b = 0;    break;
    case 1:  *r = fall; *g = 255;  *b = 0;    break;
    case 2:  *r = 0;    *g = 255;  *b = rise; break;
    case 3:  *r = 0;    *g = fall; *b = 255;  break;
    case 4:  *r = rise; *g = 0;    *b = 255;  break;
    default: *r = 255;  *g = 0;    *b = fall; break;
    }
}

static void draw_rainbow(uint8_t brightness)
{
    const int base = (int)((esp_timer_get_time() % RAINBOW_LAP_US) * 360 / RAINBOW_LAP_US);
    for (int i = 0; i < LED_COUNT; i++) {
        uint8_t r, g, b;
        hue_to_rgb((base + i * 360 / LED_COUNT) % 360, &r, &g, &b);
        put(i, scale(r, brightness), scale(g, brightness), scale(b, brightness));
    }
    send();
}

static void rgb_strip_task(void *arg)
{
    rgb_request_t cur = { .mode = TRIBUTARY_LED_MODE_SOLID };   // off
    bool animating = false;

    while (true) {
        rgb_request_t req;
        const TickType_t wait = animating ? pdMS_TO_TICKS(RAINBOW_FRAME_MS) : portMAX_DELAY;

        if (xQueueReceive(s_queue, &req, wait) == pdTRUE) {
            if (req.mode != TRIBUTARY_LED_MODE_SOLID && req.mode != TRIBUTARY_LED_MODE_RAINBOW) {
                ESP_LOGW(TAG, "Unknown LED mode %u, ignored", req.mode);
                continue;
            }
            cur = req;
            animating = (cur.mode == TRIBUTARY_LED_MODE_RAINBOW && cur.brightness > 0);
            if (!animating) {
                // Solid, or anything at brightness 0: draw once and sleep.
                if (cur.mode == TRIBUTARY_LED_MODE_SOLID) {
                    draw_solid(cur.r, cur.g, cur.b, cur.brightness);
                } else {
                    draw_solid(0, 0, 0, 0);
                }
                continue;
            }
        }

        if (animating) {
            draw_rainbow(cur.brightness);
        }
    }
}

esp_err_t rgb_strip_init(void)
{
    const rmt_tx_channel_config_t ch = {
        .gpio_num = CONFIG_TRIBUTARY_RGB_GPIO,
        .clk_src = RMT_CLK_SRC_DEFAULT,
        .resolution_hz = RMT_HZ,
        .mem_block_symbols = 1024,
        .trans_queue_depth = 1,
        .flags.with_dma = true,
    };
    ESP_RETURN_ON_ERROR(rmt_new_tx_channel(&ch, &s_chan), TAG, "rmt channel");

    const rmt_bytes_encoder_config_t enc = {
        .bit0 = { .level0 = 1, .duration0 = 3, .level1 = 0, .duration1 = 9 },
        .bit1 = { .level0 = 1, .duration0 = 9, .level1 = 0, .duration1 = 3 },
        .flags.msb_first = 1,
    };
    ESP_RETURN_ON_ERROR(rmt_new_bytes_encoder(&enc, &s_enc), TAG, "encoder");
    ESP_RETURN_ON_ERROR(rmt_enable(s_chan), TAG, "rmt enable");

    // Length 1 + xQueueOverwrite: the newest command always wins.
    s_queue = xQueueCreate(1, sizeof(rgb_request_t));
    ESP_RETURN_ON_FALSE(s_queue, ESP_ERR_NO_MEM, TAG, "queue");

    // Blank the strip before anything else touches it, so power-on noise in
    // the pixels' latches does not stay lit.
    draw_solid(0, 0, 0, 0);

    BaseType_t ok = xTaskCreatePinnedToCore(rgb_strip_task, "rgb", 3072, NULL, 4, NULL, 1);
    ESP_RETURN_ON_FALSE(ok == pdPASS, ESP_ERR_NO_MEM, TAG, "task");

    ESP_LOGI(TAG, "%d LEDs on GPIO%d, ceiling %d%%", LED_COUNT,
             CONFIG_TRIBUTARY_RGB_GPIO, CONFIG_TRIBUTARY_RGB_MAX_BRIGHTNESS);
    return ESP_OK;
}

void rgb_strip_command(uint8_t mode, uint8_t r, uint8_t g, uint8_t b, uint8_t brightness)
{
    if (!s_queue) {
        return;
    }
    const rgb_request_t req = { .mode = mode, .r = r, .g = g, .b = b, .brightness = brightness };
    xQueueOverwrite(s_queue, &req);
}
