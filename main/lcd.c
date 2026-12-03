// Waveshare 1.47" LCD module (ST7789, 172x320) on the SPI header, driven by
// LVGL through esp_lvgl_port. The screen itself is GUI/Tributary.eez-project,
// exported by EEZ Studio into main/ui/.
//
// Wiring:
//   LCD    Board
//   VCC    J8.1  3V3
//   GND    J8.2  GND
//   DIN    J8.4  MOSI  IO11
//   CLK    J8.3  SCK   IO12
//   CS     J8.6  CS    IO10
//   DC     CONFIG_TRIBUTARY_LCD_DC_GPIO  (default IO40, GPIO_A J9.6)
//   RST    CONFIG_TRIBUTARY_LCD_RST_GPIO (default IO41, GPIO_A J9.5)
//   BL     3V3 (backlight always on)
// The panel never sends data back, so J8.5 (MISO) is left unconnected.
//
// The screen is used in landscape, 320 wide by 172 tall. The ST7789 is a
// 240x320 portrait controller, so the axes are swapped (MADCTL MV) and one is
// mirrored to keep the image the right way round; esp_lvgl_port applies that
// from the rotation config below. This glass shows a 172-pixel window
// starting 34 into the controller's 240 axis; after the swap that axis is y,
// hence the y gap. The window is centred (34 + 172 + 34 = 240), so the same
// gap holds when LCD_UPSIDE_DOWN flips the image 180 degrees.
// The panel also needs colour inversion turned on, or every colour comes out
// inverted.

#include "lcd.h"

#include <stdbool.h>

#include "driver/spi_master.h"
#include "esp_check.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_st7789.h"
#include "esp_log.h"
#include "esp_lvgl_port.h"
#include "sdkconfig.h"

// Set by main/CMakeLists.txt once EEZ Studio has exported into main/ui/.
#ifdef TRIBUTARY_HAVE_EEZ_UI
#include "ui.h"
#define HAVE_EEZ_UI 1
#else
#define HAVE_EEZ_UI 0
#endif

static const char *TAG = "lcd";

// Fixed by the board: FSPI IOMUX pins on J8.
#define LCD_HOST       SPI2_HOST
#define LCD_PIN_SCLK   12
#define LCD_PIN_MOSI   11
#define LCD_PIN_CS     10

#define LCD_PIN_DC     CONFIG_TRIBUTARY_LCD_DC_GPIO
#define LCD_PIN_RST    CONFIG_TRIBUTARY_LCD_RST_GPIO

#if LCD_PIN_DC == LCD_PIN_RST
#error "CONFIG_TRIBUTARY_LCD_DC_GPIO and CONFIG_TRIBUTARY_LCD_RST_GPIO must be different pins"
#endif
#if LCD_PIN_DC == CONFIG_TRIBUTARY_RGB_GPIO || LCD_PIN_RST == CONFIG_TRIBUTARY_RGB_GPIO
#error "An LCD control pin is set to the same GPIO as the RGB strip (CONFIG_TRIBUTARY_RGB_GPIO)"
#endif

#define LCD_W          320
#define LCD_H          172
#define LCD_X_GAP      0
#define LCD_Y_GAP      34

// Set to 1 if the image comes out upside down for the way the module is
// mounted: it turns the landscape image 180 degrees.
#define LCD_UPSIDE_DOWN 0

// 40 MHz is fine on short jumpers; drop to 20 MHz if long leads show noise.
#define LCD_PCLK_HZ    (40 * 1000 * 1000)

// LVGL draws in bands this many rows tall, double-buffered, in internal DMA
// RAM: 320 x 20 x 2 bytes = 12.8 KB per buffer.
#define DRAW_ROWS      20

// ui_tick() reads every expression-bound value through its get_var_*()
// accessor; nothing calls it unless we do. 100 ms is well under the 3 s
// stale timeout and fast enough that values never look laggy.
#define UI_TICK_MS     100

#if HAVE_EEZ_UI
static void ui_tick_timer_cb(lv_timer_t *t)
{
    (void)t;
    ui_tick();  // runs in the LVGL task, which already holds the LVGL lock
}
#endif

esp_err_t lcd_init(void)
{
    const spi_bus_config_t bus = {
        .sclk_io_num = LCD_PIN_SCLK,
        .mosi_io_num = LCD_PIN_MOSI,
        .miso_io_num = -1,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = LCD_W * DRAW_ROWS * sizeof(uint16_t),
    };
    ESP_RETURN_ON_ERROR(spi_bus_initialize(LCD_HOST, &bus, SPI_DMA_CH_AUTO), TAG, "spi bus");

    // No on_color_trans_done here: esp_lvgl_port registers its own.
    const esp_lcd_panel_io_spi_config_t io_cfg = {
        .cs_gpio_num = LCD_PIN_CS,
        .dc_gpio_num = LCD_PIN_DC,
        .spi_mode = 0,
        .pclk_hz = LCD_PCLK_HZ,
        .trans_queue_depth = 10,
        .lcd_cmd_bits = 8,
        .lcd_param_bits = 8,
    };
    esp_lcd_panel_io_handle_t io;
    ESP_RETURN_ON_ERROR(esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)LCD_HOST, &io_cfg, &io),
                        TAG, "panel io");

    // Little-endian pixel data matches LVGL's native RGB565, so no byte swap.
    const esp_lcd_panel_dev_config_t panel_cfg = {
        .reset_gpio_num = LCD_PIN_RST,
        .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_RGB,
        .data_endian = LCD_RGB_DATA_ENDIAN_LITTLE,
        .bits_per_pixel = 16,
    };
    esp_lcd_panel_handle_t panel;
    ESP_RETURN_ON_ERROR(esp_lcd_new_panel_st7789(io, &panel_cfg, &panel), TAG, "st7789");

    ESP_RETURN_ON_ERROR(esp_lcd_panel_reset(panel), TAG, "reset");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_init(panel), TAG, "init");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_invert_color(panel, true), TAG, "invert");
    ESP_RETURN_ON_ERROR(esp_lcd_panel_set_gap(panel, LCD_X_GAP, LCD_Y_GAP), TAG, "gap");

    const lvgl_port_cfg_t port_cfg = ESP_LVGL_PORT_INIT_CONFIG();
    ESP_RETURN_ON_ERROR(lvgl_port_init(&port_cfg), TAG, "lvgl port");

    const lvgl_port_display_cfg_t disp_cfg = {
        .io_handle = io,
        .panel_handle = panel,
        .buffer_size = LCD_W * DRAW_ROWS,
        .double_buffer = true,
        .hres = LCD_W,
        .vres = LCD_H,
        .monochrome = false,
        .color_format = LV_COLOR_FORMAT_RGB565,
        .rotation = {
            .swap_xy = true,
            .mirror_x = !LCD_UPSIDE_DOWN,
            .mirror_y = LCD_UPSIDE_DOWN,
        },
        .flags = {
            .buff_dma = true,
            .swap_bytes = false,
        },
    };
    lv_display_t *disp = lvgl_port_add_disp(&disp_cfg);
    ESP_RETURN_ON_FALSE(disp, ESP_FAIL, TAG, "lvgl display");

    ESP_RETURN_ON_FALSE(lvgl_port_lock(0), ESP_ERR_TIMEOUT, TAG, "lvgl lock");
#if HAVE_EEZ_UI
    ui_init();
    change_color_theme(THEME_ID_DARK);
    lv_timer_create(ui_tick_timer_cb, UI_TICK_MS, NULL);
#else
    // EEZ Studio has not exported main/ui/ yet.
    lv_obj_t *msg = lv_label_create(lv_screen_active());
    lv_label_set_text(msg, "Run EEZ Studio Build\n(GUI/Tributary.eez-project)");
    lv_obj_center(msg);
#endif
    // Draw the first frame before switching the panel on, so its power-up
    // garbage is never shown.
    lv_refr_now(disp);
    lvgl_port_unlock();

    ESP_RETURN_ON_ERROR(esp_lcd_panel_disp_on_off(panel, true), TAG, "display on");

    ESP_LOGI(TAG, "%dx%d ST7789 up: DC GPIO%d, RST GPIO%d%s", LCD_W, LCD_H,
             LCD_PIN_DC, LCD_PIN_RST, HAVE_EEZ_UI ? "" : " (no EEZ export yet)");
    return ESP_OK;
}
