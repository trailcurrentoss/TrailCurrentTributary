#pragma once

#include <stdint.h>

#include "esp_err.h"

/**
 * Set up the RMT channel on CONFIG_TRIBUTARY_RGB_GPIO, start the strip task
 * and blank the strip. The strip stays dark until the first command.
 * Call once from app_main().
 */
esp_err_t rgb_strip_init(void);

/**
 * Apply one TributaryLedCommand. `mode` is a tributary_led_mode_t: Solid
 * fills the whole strip with r/g/b, Rainbow ignores r/g/b and rotates a
 * rainbow spread across every LED. `brightness` (0-255, 0 = off) scales both
 * modes, then CONFIG_TRIBUTARY_RGB_MAX_BRIGHTNESS caps it. An unknown mode is
 * logged and ignored.
 *
 * Never blocks: the request is handed to the strip task and, if several
 * arrive before it gets to them, only the newest is applied.
 */
void rgb_strip_command(uint8_t mode, uint8_t r, uint8_t g, uint8_t b, uint8_t brightness);
