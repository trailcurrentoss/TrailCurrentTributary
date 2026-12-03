// TrailCurrent Tributary firmware.
//
// Logs every CAN frame it receives and drives an addressable RGB strip on
// GPIO_A from TributaryLedCommand (0x6F0 + TRIBUTARY_ADDRESS): solid colour
// or a rotating rainbow, at a commanded brightness.
//
// A Waveshare 1.47" LCD on the SPI header shows an energy dashboard (battery,
// solar, power, current) from Solstice's frames on the bus. The screen is
// GUI/Tributary.eez-project; see lcd.c and main/ui/.
//
// Status LED D6 (IO17 through R12, lit when high) shows CAN traffic: it
// flickers once per received frame and stays dark when the bus is silent.

#include <stdint.h>

#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "can_handler.h"
#include "lcd.h"
#include "rgb_strip.h"

#define LED_STATUS_GPIO GPIO_NUM_17

// One flicker per frame: on for ACTIVITY_ON_MS, then held off for at least
// ACTIVITY_OFF_MS so each flash stays visible. A busy bus therefore reads as
// a steady ~20 Hz flicker, a sparse one as single blips.
#define ACTIVITY_ON_MS   25
#define ACTIVITY_OFF_MS  25
#define ACTIVITY_POLL_MS 5

static const char *TAG = "tributary";

void app_main(void)
{
    const gpio_config_t led_cfg = {
        .pin_bit_mask = 1ULL << LED_STATUS_GPIO,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    ESP_ERROR_CHECK(gpio_config(&led_cfg));
    gpio_set_level(LED_STATUS_GPIO, 0);

    ESP_ERROR_CHECK(rgb_strip_init());

    // A missing or miswired display is logged, not fatal: CAN and the strip
    // keep running without it.
    const esp_err_t lcd_err = lcd_init();
    if (lcd_err != ESP_OK) {
        ESP_LOGE(TAG, "LCD: %s", esp_err_to_name(lcd_err));
    }

    ESP_ERROR_CHECK(can_handler_init());
    xTaskCreatePinnedToCore(can_handler_task, "can", 4096, NULL, 5, NULL, 1);

    ESP_LOGI(TAG, "Running");

    uint32_t seen = can_handler_rx_count();
    while (true) {
        const uint32_t now = can_handler_rx_count();
        if (now != seen) {
            seen = now;
            gpio_set_level(LED_STATUS_GPIO, 1);
            vTaskDelay(pdMS_TO_TICKS(ACTIVITY_ON_MS));
            gpio_set_level(LED_STATUS_GPIO, 0);
            vTaskDelay(pdMS_TO_TICKS(ACTIVITY_OFF_MS));
        } else {
            vTaskDelay(pdMS_TO_TICKS(ACTIVITY_POLL_MS));
        }
    }
}
