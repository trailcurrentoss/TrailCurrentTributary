#pragma once

#include "esp_err.h"

/**
 * Bring up the ST7789 panel (Waveshare 1.47" LCD module), in landscape at
 * 320x172, on the SPI header (J8) with DC and RST on
 * CONFIG_TRIBUTARY_LCD_DC_GPIO and CONFIG_TRIBUTARY_LCD_RST_GPIO, start LVGL,
 * build the EEZ Studio dashboard (main/ui/) and turn the panel on.
 * The backlight is wired straight to 3V3, so it is on whenever the board is.
 * Call once from app_main().
 */
esp_err_t lcd_init(void);
