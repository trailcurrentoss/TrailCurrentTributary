#pragma once

#include <stdint.h>

#include "esp_err.h"

// CAN bus pins: TCAN1042V (U3). STB is tied to GND, so the transceiver is
// always in normal mode.
#define CAN_TX_PIN  21
#define CAN_RX_PIN  18

/**
 * Install and start the TWAI driver (500 kbps, accept all IDs).
 * Call from app_main() before creating can_handler_task().
 */
esp_err_t can_handler_init(void);

/**
 * CAN task: arms the alerts, then logs every received frame, acts on
 * TributaryLedCommand (0x6F0 + TRIBUTARY_ADDRESS) and handles bus-off recovery. This firmware
 * only receives; it never transmits.
 */
void can_handler_task(void *arg);

/**
 * Frames received since boot (all IDs). Safe to call from any task.
 */
uint32_t can_handler_rx_count(void);
