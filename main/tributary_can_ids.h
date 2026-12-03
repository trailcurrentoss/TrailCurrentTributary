#pragma once

// CAN IDs this firmware consumes.
//
// EXPERIMENTAL: Tributary is a dev board and these IDs are NOT in
// TrailCurrent.dbc. 0x6F0-0x6F2 were chosen because nothing in the DBC uses
// them; check the DBC is still clear of them before deploying anything that
// sends these frames.

// Module address (0-2), set at build time: idf.py build -DTRIBUTARY_ADDRESS=1
// Each address listens on its own command ID, base + address.
#ifndef TRIBUTARY_ADDRESS
#define TRIBUTARY_ADDRESS 0
#endif
#if TRIBUTARY_ADDRESS < 0 || TRIBUTARY_ADDRESS > 2
#error "TRIBUTARY_ADDRESS must be 0-2"
#endif

// TributaryLedCommand0/1/2 (0x6F0-0x6F2): drive the addressable RGB strip on
// GPIO_A. DLC 5: Mode, Red, Green, Blue, Brightness (each uint8).
// Placed high in the 11-bit range on purpose: lighting is never urgent, so it
// should lose arbitration to everything else on the bus.
#define TRIBUTARY_CAN_ID_LED_COMMAND_BASE 0x6F0
#define TRIBUTARY_CAN_ID_LED_COMMAND      (TRIBUTARY_CAN_ID_LED_COMMAND_BASE + TRIBUTARY_ADDRESS)
#define TRIBUTARY_LED_COMMAND_DLC         5

// Byte 0 of TributaryLedCommand. Values 2-255 are reserved for future
// predefined patterns; firmware that does not know a value ignores the frame.
typedef enum {
    TRIBUTARY_LED_MODE_SOLID   = 0,  // whole strip in Red/Green/Blue
    TRIBUTARY_LED_MODE_RAINBOW = 1,  // rotating rainbow spread across the strip
} tributary_led_mode_t;
