#ifndef EEZ_LVGL_UI_VARS_H
#define EEZ_LVGL_UI_VARS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// enum declarations

// Flow global variables

enum FlowGlobalVariables {
    FLOW_GLOBAL_VARIABLE_BATT_SOC_TEXT = 0,
    FLOW_GLOBAL_VARIABLE_BATT_VOLTS_TEXT = 1,
    FLOW_GLOBAL_VARIABLE_POWER_TEXT = 2,
    FLOW_GLOBAL_VARIABLE_POWER_TTG_TEXT = 3,
    FLOW_GLOBAL_VARIABLE_CURRENT_TEXT = 4,
    FLOW_GLOBAL_VARIABLE_CURRENT_FLOW_TEXT = 5,
    FLOW_GLOBAL_VARIABLE_SOLAR_TEXT = 6,
    FLOW_GLOBAL_VARIABLE_SOLAR_STATE_TEXT = 7,
    FLOW_GLOBAL_VARIABLE_BATT_STALE = 8,
    FLOW_GLOBAL_VARIABLE_BATT_LOW = 9,
    FLOW_GLOBAL_VARIABLE_BATT_DISCHARGING = 10,
    FLOW_GLOBAL_VARIABLE_POWER_STALE = 11,
    FLOW_GLOBAL_VARIABLE_POWER_DISCHARGING = 12,
    FLOW_GLOBAL_VARIABLE_SOLAR_STALE = 13,
    FLOW_GLOBAL_VARIABLE_SOLAR_PRODUCING = 14
};

// Native global variables

extern const char *get_var_batt_soc_text();
extern void set_var_batt_soc_text(const char *value);
extern const char *get_var_batt_volts_text();
extern void set_var_batt_volts_text(const char *value);
extern const char *get_var_power_text();
extern void set_var_power_text(const char *value);
extern const char *get_var_power_ttg_text();
extern void set_var_power_ttg_text(const char *value);
extern const char *get_var_current_text();
extern void set_var_current_text(const char *value);
extern const char *get_var_current_flow_text();
extern void set_var_current_flow_text(const char *value);
extern const char *get_var_solar_text();
extern void set_var_solar_text(const char *value);
extern const char *get_var_solar_state_text();
extern void set_var_solar_state_text(const char *value);
extern bool get_var_batt_stale();
extern void set_var_batt_stale(bool value);
extern bool get_var_batt_low();
extern void set_var_batt_low(bool value);
extern bool get_var_batt_discharging();
extern void set_var_batt_discharging(bool value);
extern bool get_var_power_stale();
extern void set_var_power_stale(bool value);
extern bool get_var_power_discharging();
extern void set_var_power_discharging(bool value);
extern bool get_var_solar_stale();
extern void set_var_solar_stale(bool value);
extern bool get_var_solar_producing();
extern void set_var_solar_producing(bool value);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_VARS_H*/