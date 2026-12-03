// get_var_*() / set_var_*() for the variables declared in
// GUI/Tributary.eez-project. HAND-WRITTEN -- EEZ Studio generates vars.h with
// the declarations but never this file.
//
// ui_tick() calls every getter on each tick; each one formats from a single
// dash_data snapshot, so the screen always shows one consistent set of
// values. The UI never writes, so the setters do nothing.

// TRIBUTARY_HAVE_EEZ_UI comes from main/CMakeLists.txt once EEZ Studio has
// exported (see the note there on why not __has_include). The simulator
// always has the export.
#if defined(TRIBUTARY_HAVE_EEZ_UI) || defined(EEZ_LVGL_SIMULATOR)

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>   // snprintf -- include what you use; no ESP-IDF header supplies it in the simulator

#include "dash_data.h"
#include "vars.h"

#define LOW_SOC_CENTIPERCENT 2000   // below 20 %: battery icon turns red
#define IDLE_CENTIAMPS       10     // |current| under 0.1 A reads as idle

static const dash_snapshot_t *snap(void) { return dash_data_snapshot(); }

static int32_t iabs32(int32_t v) { return v < 0 ? -v : v; }

// --- Battery tile ----------------------------------------------------------

const char *get_var_batt_soc_text(void)
{
    static char buf[8];
    const dash_snapshot_t *s = snap();
    if (!s->shunt1_valid) return "--%";
    unsigned pct = (s->soc_centipercent + 50u) / 100u;
    if (pct > 100) pct = 100;
    snprintf(buf, sizeof(buf), "%u%%", pct);
    return buf;
}

const char *get_var_batt_volts_text(void)
{
    static char buf[12];
    const dash_snapshot_t *s = snap();
    if (!s->shunt1_valid) return "--.-- V";
    snprintf(buf, sizeof(buf), "%u.%02u V",
             (unsigned)(s->batt_centivolts / 100u), (unsigned)(s->batt_centivolts % 100u));
    return buf;
}

bool get_var_batt_stale(void) { return !snap()->shunt1_valid; }

bool get_var_batt_low(void)
{
    const dash_snapshot_t *s = snap();
    return s->shunt1_valid && s->soc_centipercent < LOW_SOC_CENTIPERCENT;
}

bool get_var_batt_discharging(void)
{
    const dash_snapshot_t *s = snap();
    return s->shunt1_valid && s->batt_centiamps <= -IDLE_CENTIAMPS;
}

// --- Current tile ----------------------------------------------------------

const char *get_var_current_text(void)
{
    static char buf[24];  // sized for any long, so no truncation is possible
    const dash_snapshot_t *s = snap();
    if (!s->shunt1_valid) return "-- A";
    const int32_t tenths = (iabs32(s->batt_centiamps) + 5) / 10;
    const bool neg = s->batt_centiamps < 0 && tenths > 0;
    snprintf(buf, sizeof(buf), "%s%ld.%ld A", neg ? "-" : "",
             (long)(tenths / 10), (long)(tenths % 10));
    return buf;
}

const char *get_var_current_flow_text(void)
{
    const dash_snapshot_t *s = snap();
    if (!s->shunt1_valid) return "";
    if (iabs32(s->batt_centiamps) < IDLE_CENTIAMPS) return "Idle";
    return s->batt_centiamps > 0 ? "Charge" : "Draw";
}

// --- Power tile ------------------------------------------------------------

const char *get_var_power_text(void)
{
    static char buf[16];  // sized for any long, so no truncation is possible
    const dash_snapshot_t *s = snap();
    if (!s->shunt2_valid) return "-- W";
    snprintf(buf, sizeof(buf), "%ld W", (long)s->batt_watts);
    return buf;
}

const char *get_var_power_ttg_text(void)
{
    static char buf[12];
    const dash_snapshot_t *s = snap();
    // Time-to-go only means something while discharging; 0xFFFF is "none".
    if (!s->shunt2_valid || s->batt_watts >= 0 ||
        s->ttg_minutes == 0 || s->ttg_minutes == 0xFFFF) {
        return "";
    }
    const unsigned m = s->ttg_minutes;
    if (m < 100u * 60u) {
        snprintf(buf, sizeof(buf), "%uh %02um", m / 60u, m % 60u);
    } else {
        snprintf(buf, sizeof(buf), "%ud", m / (24u * 60u));
    }
    return buf;
}

bool get_var_power_stale(void) { return !snap()->shunt2_valid; }

bool get_var_power_discharging(void)
{
    const dash_snapshot_t *s = snap();
    return s->shunt2_valid && s->batt_watts < 0;
}

// --- Solar tile ------------------------------------------------------------

const char *get_var_solar_text(void)
{
    static char buf[10];
    const dash_snapshot_t *s = snap();
    if (!s->mppt1_valid) return "-- W";
    snprintf(buf, sizeof(buf), "%u W", (unsigned)s->solar_watts);
    return buf;
}

const char *get_var_solar_state_text(void)
{
    const dash_snapshot_t *s = snap();
    if (!s->mppt1_valid) return "";
    // Victron VE.Direct CS field, as forwarded by Solstice in 0x2C byte 6.
    switch (s->charge_state) {
    case 0:   return "Off";
    case 2:   return "Fault";
    case 3:   return "Bulk";
    case 4:   return "Absorb";
    case 5:   return "Float";
    case 6:   return "Storage";
    case 7:   return "Equalize";
    case 245: return "Starting";
    case 247: return "Equalize";
    case 252: return "Ext ctl";
    default:  return "";
    }
}

bool get_var_solar_stale(void) { return !snap()->mppt1_valid; }

bool get_var_solar_producing(void)
{
    const dash_snapshot_t *s = snap();
    return s->mppt1_valid && s->solar_watts > 0;
}

// --- Setters: the UI never writes these -------------------------------------

void set_var_batt_soc_text(const char *value) { (void)value; }
void set_var_batt_volts_text(const char *value) { (void)value; }
void set_var_power_text(const char *value) { (void)value; }
void set_var_power_ttg_text(const char *value) { (void)value; }
void set_var_current_text(const char *value) { (void)value; }
void set_var_current_flow_text(const char *value) { (void)value; }
void set_var_solar_text(const char *value) { (void)value; }
void set_var_solar_state_text(const char *value) { (void)value; }
void set_var_batt_stale(bool value) { (void)value; }
void set_var_batt_low(bool value) { (void)value; }
void set_var_batt_discharging(bool value) { (void)value; }
void set_var_power_stale(bool value) { (void)value; }
void set_var_power_discharging(bool value) { (void)value; }
void set_var_solar_stale(bool value) { (void)value; }
void set_var_solar_producing(bool value) { (void)value; }

#else
// EEZ Studio has not exported yet (no vars.h). Keeps the translation unit
// non-empty so the firmware still builds.
typedef int vars_placeholder;
#endif
