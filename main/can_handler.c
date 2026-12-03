#include "can_handler.h"
#include "can_common.h"

#include <stdatomic.h>
#include <stdio.h>

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "dash_data.h"
#include "rgb_strip.h"
#include "tributary_can_ids.h"

// Solstice battery/solar frames shown on the LCD dashboard. These are
// production IDs from TrailCurrent.dbc (Solstice is the transmitter), not
// Tributary experiments. Layouts per the DBC and CAN_BUS_REFERENCE.md.
#define CAN_ID_SHUNT_BASIC_DATA1  0x23  // V whole, V/100, I neg?, I whole, I/100, SOC whole, SOC/100
#define CAN_ID_SHUNT_BASIC_DATA2  0x24  // W neg? (0xFF), W BE16, TTG min BE16
#define CAN_ID_SOLAR_MPPT_DATA1   0x2C  // panel V whole, V/100, solar W BE16, batt V whole, V/100, CS

static uint16_t be16(const uint8_t *p) { return (uint16_t)((p[0] << 8) | p[1]); }

static void handle_solstice(const twai_message_t *msg)
{
    const uint8_t *d = msg->data;
    switch (msg->identifier) {
    case CAN_ID_SHUNT_BASIC_DATA1:
        if (msg->data_length_code >= 7) {
            const uint16_t cv = (uint16_t)(d[0] * 100u + d[1]);
            int32_t ca = (int32_t)(d[3] * 100 + d[4]);
            if (d[2] != 0) ca = -ca;  // 1 = discharging
            dash_data_set_shunt1(cv, ca, (uint16_t)(d[5] * 100u + d[6]));
        }
        break;
    case CAN_ID_SHUNT_BASIC_DATA2:
        if (msg->data_length_code >= 5) {
            int32_t w = be16(&d[1]);
            if (d[0] != 0) w = -w;    // 0xFF = discharging
            dash_data_set_shunt2(w, be16(&d[3]));
        }
        break;
    case CAN_ID_SOLAR_MPPT_DATA1:
        if (msg->data_length_code >= 7) {
            dash_data_set_mppt1(be16(&d[2]), d[6]);
        }
        break;
    default:
        break;
    }
}

static const char *TAG = "can";

// Bumped for every frame received; read by the activity LED in main.c.
static atomic_uint_fast32_t s_rx_count;

uint32_t can_handler_rx_count(void)
{
    return (uint32_t)atomic_load_explicit(&s_rx_count, memory_order_relaxed);
}

static void handle_frame(const twai_message_t *msg)
{
    if (msg->extd || msg->rtr) {
        return;
    }
    handle_solstice(msg);
    if (msg->identifier == TRIBUTARY_CAN_ID_LED_COMMAND) {
        if (msg->data_length_code < TRIBUTARY_LED_COMMAND_DLC) {
            ESP_LOGW(TAG, "LED command too short (DLC %u, need %d), ignored",
                     msg->data_length_code, TRIBUTARY_LED_COMMAND_DLC);
            return;
        }
        const uint8_t *d = msg->data;
        ESP_LOGI(TAG, "LED command: mode %u R %u G %u B %u brightness %u",
                 d[0], d[1], d[2], d[3], d[4]);
        rgb_strip_command(d[0], d[1], d[2], d[3], d[4]);
    }
}

static void log_frame(const twai_message_t *msg)
{
    // "ID 0x123 [8] 01 02 03 04 05 06 07 08"
    char data[3 * TWAI_FRAME_MAX_DLC + 1];
    int pos = 0;
    uint8_t len = msg->data_length_code;
    if (len > TWAI_FRAME_MAX_DLC) len = TWAI_FRAME_MAX_DLC;
    for (int i = 0; i < len && !msg->rtr; i++) {
        pos += snprintf(&data[pos], sizeof(data) - pos, " %02X", msg->data[i]);
    }
    data[pos] = '\0';

    if (msg->extd) {
        ESP_LOGI(TAG, "ID 0x%08lX%s [%u]%s", (unsigned long)msg->identifier,
                 msg->rtr ? " RTR" : "", msg->data_length_code, data);
    } else {
        ESP_LOGI(TAG, "ID 0x%03lX%s [%u]%s", (unsigned long)msg->identifier,
                 msg->rtr ? " RTR" : "", msg->data_length_code, data);
    }
}

esp_err_t can_handler_init(void)
{
    ESP_LOGI(TAG, "Tributary address %d, LED command ID 0x%03X",
             TRIBUTARY_ADDRESS, TRIBUTARY_CAN_ID_LED_COMMAND);
    return can_common_init(CAN_TX_PIN, CAN_RX_PIN);
}

void can_handler_task(void *arg)
{
    // Arm the alerts before any bus activity so no error transition is missed.
    twai_reconfigure_alerts(CAN_COMMON_ALERTS, NULL);

    uint32_t rx_count = 0;

    while (true) {
        uint32_t triggered = 0;
        twai_read_alerts(&triggered, pdMS_TO_TICKS(1000));

        if (triggered & TWAI_ALERT_BUS_OFF) {
            ESP_LOGE(TAG, "Bus-off, starting recovery");
            twai_initiate_recovery();
        }
        if (triggered & TWAI_ALERT_BUS_RECOVERED) {
            ESP_LOGI(TAG, "Bus recovered, restarting");
            twai_start();
        }
        if (triggered & TWAI_ALERT_ERR_PASS) {
            ESP_LOGW(TAG, "Error passive (check bitrate, wiring and termination)");
        }
        if (triggered & TWAI_ALERT_ERR_ACTIVE) {
            ESP_LOGI(TAG, "Error active (bus healthy)");
        }
        if (triggered & TWAI_ALERT_BUS_ERROR) {
            twai_status_info_t st;
            if (twai_get_status_info(&st) == ESP_OK) {
                ESP_LOGW(TAG, "Bus error (total %lu, rx errors %lu)",
                         (unsigned long)st.bus_error_count,
                         (unsigned long)st.rx_error_counter);
            }
        }
        if (triggered & TWAI_ALERT_RX_QUEUE_FULL) {
            ESP_LOGW(TAG, "RX queue full, frames dropped");
        }

        if (triggered & TWAI_ALERT_RX_DATA) {
            twai_message_t msg;
            while (twai_receive(&msg, 0) == ESP_OK) {
                rx_count++;
                atomic_fetch_add_explicit(&s_rx_count, 1, memory_order_relaxed);
                log_frame(&msg);
                handle_frame(&msg);
            }
        }

        if (triggered == 0) {
            ESP_LOGI(TAG, "No frames in the last second (%lu received so far)",
                     (unsigned long)rx_count);
        }
    }
}
