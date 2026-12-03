#include <string.h>

#include "screens.h"
#include "images.h"
#include "fonts.h"
#include "actions.h"
#include "vars.h"
#include "styles.h"
#include "ui.h"

#include <string.h>

objects_t objects;

//
// Event handlers
//

lv_obj_t *tick_value_change_obj;

static void event_handler_cb_page_dashboard_batt_icon(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            bool value = lv_obj_has_state(ta, LV_STATE_CHECKED);
            set_var_batt_low(value);
        }
    }
}

static void event_handler_cb_page_dashboard_solar_icon(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            bool value = lv_obj_has_state(ta, LV_STATE_CHECKED);
            set_var_solar_producing(value);
        }
    }
}

static void event_handler_cb_page_dashboard_power_icon(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            bool value = lv_obj_has_state(ta, LV_STATE_CHECKED);
            set_var_power_discharging(value);
        }
    }
}

static void event_handler_cb_page_dashboard_current_icon(lv_event_t *e) {
    lv_event_code_t event = lv_event_get_code(e);
    if (event == LV_EVENT_VALUE_CHANGED) {
        lv_obj_t *ta = lv_event_get_target_obj(e);
        if (tick_value_change_obj != ta) {
            bool value = lv_obj_has_state(ta, LV_STATE_CHECKED);
            set_var_batt_discharging(value);
        }
    }
}

//
// Screens
//

void create_screen_page_dashboard() {
    lv_obj_t *obj = lv_obj_create(0);
    objects.page_dashboard = obj;
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 320, 172);
    add_style_screen_root(obj);
    {
        lv_obj_t *parent_obj = obj;
        {
            // tile_batt
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.tile_batt = obj;
            lv_obj_set_pos(obj, 6, 6);
            lv_obj_set_size(obj, 151, 77);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            add_style_tile(obj);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // batt_icon
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.batt_icon = obj;
                    lv_obj_set_pos(obj, 8, 7);
                    lv_obj_set_size(obj, 30, 26);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_add_event_cb(obj, event_handler_cb_page_dashboard_batt_icon, LV_EVENT_ALL, 0);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    add_style_icon_battery(obj);
                    lv_label_set_text_static(obj, "");
                }
                {
                    // batt_title
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.batt_title = obj;
                    lv_obj_set_pos(obj, 40, 12);
                    lv_obj_set_size(obj, 49, 15);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    add_style_tile_title(obj);
                    lv_label_set_text_static(obj, "Battery");
                }
                {
                    // batt_detail
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.batt_detail = obj;
                    lv_obj_set_pos(obj, 93, 12);
                    lv_obj_set_size(obj, 48, 15);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    add_style_tile_detail(obj);
                    lv_label_set_text(obj, "");
                }
                {
                    // batt_value
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.batt_value = obj;
                    lv_obj_set_pos(obj, 8, 40);
                    lv_obj_set_size(obj, 133, 30);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    add_style_tile_value(obj);
                    lv_label_set_text(obj, "");
                }
            }
        }
        {
            // tile_solar
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.tile_solar = obj;
            lv_obj_set_pos(obj, 163, 6);
            lv_obj_set_size(obj, 151, 77);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            add_style_tile(obj);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // solar_icon
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.solar_icon = obj;
                    lv_obj_set_pos(obj, 8, 7);
                    lv_obj_set_size(obj, 30, 26);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_add_event_cb(obj, event_handler_cb_page_dashboard_solar_icon, LV_EVENT_ALL, 0);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    add_style_icon_solar(obj);
                    lv_label_set_text_static(obj, "");
                }
                {
                    // solar_title
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.solar_title = obj;
                    lv_obj_set_pos(obj, 40, 12);
                    lv_obj_set_size(obj, 35, 15);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    add_style_tile_title(obj);
                    lv_label_set_text_static(obj, "Solar");
                }
                {
                    // solar_detail
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.solar_detail = obj;
                    lv_obj_set_pos(obj, 85, 12);
                    lv_obj_set_size(obj, 56, 15);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    add_style_tile_detail(obj);
                    lv_label_set_text(obj, "");
                }
                {
                    // solar_value
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.solar_value = obj;
                    lv_obj_set_pos(obj, 8, 40);
                    lv_obj_set_size(obj, 133, 30);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    add_style_tile_value(obj);
                    lv_label_set_text(obj, "");
                }
            }
        }
        {
            // tile_power
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.tile_power = obj;
            lv_obj_set_pos(obj, 6, 89);
            lv_obj_set_size(obj, 151, 77);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            add_style_tile(obj);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // power_icon
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.power_icon = obj;
                    lv_obj_set_pos(obj, 8, 7);
                    lv_obj_set_size(obj, 30, 26);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_add_event_cb(obj, event_handler_cb_page_dashboard_power_icon, LV_EVENT_ALL, 0);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    add_style_icon_flow(obj);
                    lv_label_set_text_static(obj, "");
                }
                {
                    // power_title
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.power_title = obj;
                    lv_obj_set_pos(obj, 40, 12);
                    lv_obj_set_size(obj, 43, 15);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    add_style_tile_title(obj);
                    lv_label_set_text_static(obj, "Power");
                }
                {
                    // power_detail
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.power_detail = obj;
                    lv_obj_set_pos(obj, 83, 12);
                    lv_obj_set_size(obj, 58, 15);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    add_style_tile_detail(obj);
                    lv_label_set_text(obj, "");
                }
                {
                    // power_value
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.power_value = obj;
                    lv_obj_set_pos(obj, 8, 40);
                    lv_obj_set_size(obj, 133, 30);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    add_style_tile_value(obj);
                    lv_label_set_text(obj, "");
                }
            }
        }
        {
            // tile_current
            lv_obj_t *obj = lv_obj_create(parent_obj);
            objects.tile_current = obj;
            lv_obj_set_pos(obj, 163, 89);
            lv_obj_set_size(obj, 151, 77);
            lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
            add_style_tile(obj);
            {
                lv_obj_t *parent_obj = obj;
                {
                    // current_icon
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.current_icon = obj;
                    lv_obj_set_pos(obj, 8, 7);
                    lv_obj_set_size(obj, 30, 26);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_add_event_cb(obj, event_handler_cb_page_dashboard_current_icon, LV_EVENT_ALL, 0);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    add_style_icon_flow(obj);
                    lv_label_set_text_static(obj, "");
                }
                {
                    // current_title
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.current_title = obj;
                    lv_obj_set_pos(obj, 40, 12);
                    lv_obj_set_size(obj, 51, 15);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    add_style_tile_title(obj);
                    lv_label_set_text_static(obj, "Current");
                }
                {
                    // current_detail
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.current_detail = obj;
                    lv_obj_set_pos(obj, 92, 12);
                    lv_obj_set_size(obj, 49, 15);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    add_style_tile_detail(obj);
                    lv_label_set_text(obj, "");
                }
                {
                    // current_value
                    lv_obj_t *obj = lv_label_create(parent_obj);
                    objects.current_value = obj;
                    lv_obj_set_pos(obj, 8, 40);
                    lv_obj_set_size(obj, 133, 30);
                    lv_label_set_long_mode(obj, LV_LABEL_LONG_CLIP);
                    lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
                    add_style_tile_value(obj);
                    lv_label_set_text(obj, "");
                }
            }
        }
    }
    
    tick_screen_page_dashboard();
}

void tick_screen_page_dashboard() {
    {
        bool new_val = get_var_batt_low();
        bool cur_val = lv_obj_has_state(objects.batt_icon, LV_STATE_CHECKED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.batt_icon;
            if (new_val) {
                lv_obj_add_state(objects.batt_icon, LV_STATE_CHECKED);
            } else {
                lv_obj_remove_state(objects.batt_icon, LV_STATE_CHECKED);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_batt_stale();
        bool cur_val = lv_obj_has_state(objects.batt_icon, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.batt_icon;
            if (new_val) {
                lv_obj_add_state(objects.batt_icon, LV_STATE_DISABLED);
            } else {
                lv_obj_remove_state(objects.batt_icon, LV_STATE_DISABLED);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_batt_volts_text();
        const char *cur_val = lv_label_get_text(objects.batt_detail);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.batt_detail;
            lv_label_set_text(objects.batt_detail, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_batt_stale();
        bool cur_val = lv_obj_has_state(objects.batt_detail, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.batt_detail;
            if (new_val) {
                lv_obj_add_state(objects.batt_detail, LV_STATE_DISABLED);
            } else {
                lv_obj_remove_state(objects.batt_detail, LV_STATE_DISABLED);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_batt_soc_text();
        const char *cur_val = lv_label_get_text(objects.batt_value);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.batt_value;
            lv_label_set_text(objects.batt_value, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_batt_stale();
        bool cur_val = lv_obj_has_state(objects.batt_value, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.batt_value;
            if (new_val) {
                lv_obj_add_state(objects.batt_value, LV_STATE_DISABLED);
            } else {
                lv_obj_remove_state(objects.batt_value, LV_STATE_DISABLED);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_solar_producing();
        bool cur_val = lv_obj_has_state(objects.solar_icon, LV_STATE_CHECKED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.solar_icon;
            if (new_val) {
                lv_obj_add_state(objects.solar_icon, LV_STATE_CHECKED);
            } else {
                lv_obj_remove_state(objects.solar_icon, LV_STATE_CHECKED);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_solar_stale();
        bool cur_val = lv_obj_has_state(objects.solar_icon, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.solar_icon;
            if (new_val) {
                lv_obj_add_state(objects.solar_icon, LV_STATE_DISABLED);
            } else {
                lv_obj_remove_state(objects.solar_icon, LV_STATE_DISABLED);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_solar_state_text();
        const char *cur_val = lv_label_get_text(objects.solar_detail);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.solar_detail;
            lv_label_set_text(objects.solar_detail, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_solar_stale();
        bool cur_val = lv_obj_has_state(objects.solar_detail, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.solar_detail;
            if (new_val) {
                lv_obj_add_state(objects.solar_detail, LV_STATE_DISABLED);
            } else {
                lv_obj_remove_state(objects.solar_detail, LV_STATE_DISABLED);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_solar_text();
        const char *cur_val = lv_label_get_text(objects.solar_value);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.solar_value;
            lv_label_set_text(objects.solar_value, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_solar_stale();
        bool cur_val = lv_obj_has_state(objects.solar_value, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.solar_value;
            if (new_val) {
                lv_obj_add_state(objects.solar_value, LV_STATE_DISABLED);
            } else {
                lv_obj_remove_state(objects.solar_value, LV_STATE_DISABLED);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_power_discharging();
        bool cur_val = lv_obj_has_state(objects.power_icon, LV_STATE_CHECKED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.power_icon;
            if (new_val) {
                lv_obj_add_state(objects.power_icon, LV_STATE_CHECKED);
            } else {
                lv_obj_remove_state(objects.power_icon, LV_STATE_CHECKED);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_power_stale();
        bool cur_val = lv_obj_has_state(objects.power_icon, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.power_icon;
            if (new_val) {
                lv_obj_add_state(objects.power_icon, LV_STATE_DISABLED);
            } else {
                lv_obj_remove_state(objects.power_icon, LV_STATE_DISABLED);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_power_ttg_text();
        const char *cur_val = lv_label_get_text(objects.power_detail);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.power_detail;
            lv_label_set_text(objects.power_detail, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_power_stale();
        bool cur_val = lv_obj_has_state(objects.power_detail, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.power_detail;
            if (new_val) {
                lv_obj_add_state(objects.power_detail, LV_STATE_DISABLED);
            } else {
                lv_obj_remove_state(objects.power_detail, LV_STATE_DISABLED);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_power_text();
        const char *cur_val = lv_label_get_text(objects.power_value);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.power_value;
            lv_label_set_text(objects.power_value, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_power_stale();
        bool cur_val = lv_obj_has_state(objects.power_value, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.power_value;
            if (new_val) {
                lv_obj_add_state(objects.power_value, LV_STATE_DISABLED);
            } else {
                lv_obj_remove_state(objects.power_value, LV_STATE_DISABLED);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_batt_discharging();
        bool cur_val = lv_obj_has_state(objects.current_icon, LV_STATE_CHECKED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.current_icon;
            if (new_val) {
                lv_obj_add_state(objects.current_icon, LV_STATE_CHECKED);
            } else {
                lv_obj_remove_state(objects.current_icon, LV_STATE_CHECKED);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_batt_stale();
        bool cur_val = lv_obj_has_state(objects.current_icon, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.current_icon;
            if (new_val) {
                lv_obj_add_state(objects.current_icon, LV_STATE_DISABLED);
            } else {
                lv_obj_remove_state(objects.current_icon, LV_STATE_DISABLED);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_current_flow_text();
        const char *cur_val = lv_label_get_text(objects.current_detail);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.current_detail;
            lv_label_set_text(objects.current_detail, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_batt_stale();
        bool cur_val = lv_obj_has_state(objects.current_detail, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.current_detail;
            if (new_val) {
                lv_obj_add_state(objects.current_detail, LV_STATE_DISABLED);
            } else {
                lv_obj_remove_state(objects.current_detail, LV_STATE_DISABLED);
            }
            tick_value_change_obj = NULL;
        }
    }
    {
        const char *new_val = get_var_current_text();
        const char *cur_val = lv_label_get_text(objects.current_value);
        if (strcmp(new_val, cur_val) != 0) {
            tick_value_change_obj = objects.current_value;
            lv_label_set_text(objects.current_value, new_val);
            tick_value_change_obj = NULL;
        }
    }
    {
        bool new_val = get_var_batt_stale();
        bool cur_val = lv_obj_has_state(objects.current_value, LV_STATE_DISABLED);
        if (new_val != cur_val) {
            tick_value_change_obj = objects.current_value;
            if (new_val) {
                lv_obj_add_state(objects.current_value, LV_STATE_DISABLED);
            } else {
                lv_obj_remove_state(objects.current_value, LV_STATE_DISABLED);
            }
            tick_value_change_obj = NULL;
        }
    }
}

typedef void (*tick_screen_func_t)();
tick_screen_func_t tick_screen_funcs[] = {
    tick_screen_page_dashboard,
};
void tick_screen(int screen_index) {
    if (screen_index >= 0 && screen_index < 1) {
        tick_screen_funcs[screen_index]();
    }
}
void tick_screen_by_id(enum ScreensEnum screenId) {
    tick_screen(screenId - 1);
}

//
// Fonts
//

ext_font_desc_t fonts[] = {
    { "fa22", &ui_font_fa22 },
#if LV_FONT_MONTSERRAT_8
    { "MONTSERRAT_8", &lv_font_montserrat_8 },
#endif
#if LV_FONT_MONTSERRAT_10
    { "MONTSERRAT_10", &lv_font_montserrat_10 },
#endif
#if LV_FONT_MONTSERRAT_12
    { "MONTSERRAT_12", &lv_font_montserrat_12 },
#endif
#if LV_FONT_MONTSERRAT_14
    { "MONTSERRAT_14", &lv_font_montserrat_14 },
#endif
#if LV_FONT_MONTSERRAT_16
    { "MONTSERRAT_16", &lv_font_montserrat_16 },
#endif
#if LV_FONT_MONTSERRAT_18
    { "MONTSERRAT_18", &lv_font_montserrat_18 },
#endif
#if LV_FONT_MONTSERRAT_20
    { "MONTSERRAT_20", &lv_font_montserrat_20 },
#endif
#if LV_FONT_MONTSERRAT_22
    { "MONTSERRAT_22", &lv_font_montserrat_22 },
#endif
#if LV_FONT_MONTSERRAT_24
    { "MONTSERRAT_24", &lv_font_montserrat_24 },
#endif
#if LV_FONT_MONTSERRAT_26
    { "MONTSERRAT_26", &lv_font_montserrat_26 },
#endif
#if LV_FONT_MONTSERRAT_28
    { "MONTSERRAT_28", &lv_font_montserrat_28 },
#endif
#if LV_FONT_MONTSERRAT_30
    { "MONTSERRAT_30", &lv_font_montserrat_30 },
#endif
#if LV_FONT_MONTSERRAT_32
    { "MONTSERRAT_32", &lv_font_montserrat_32 },
#endif
#if LV_FONT_MONTSERRAT_34
    { "MONTSERRAT_34", &lv_font_montserrat_34 },
#endif
#if LV_FONT_MONTSERRAT_36
    { "MONTSERRAT_36", &lv_font_montserrat_36 },
#endif
#if LV_FONT_MONTSERRAT_38
    { "MONTSERRAT_38", &lv_font_montserrat_38 },
#endif
#if LV_FONT_MONTSERRAT_40
    { "MONTSERRAT_40", &lv_font_montserrat_40 },
#endif
#if LV_FONT_MONTSERRAT_42
    { "MONTSERRAT_42", &lv_font_montserrat_42 },
#endif
#if LV_FONT_MONTSERRAT_44
    { "MONTSERRAT_44", &lv_font_montserrat_44 },
#endif
#if LV_FONT_MONTSERRAT_46
    { "MONTSERRAT_46", &lv_font_montserrat_46 },
#endif
#if LV_FONT_MONTSERRAT_48
    { "MONTSERRAT_48", &lv_font_montserrat_48 },
#endif
};

//
// Color themes
//

uint32_t active_theme_index = 0;
void change_color_theme(uint32_t theme_index) {
    active_theme_index = theme_index;
    
    lv_style_set_bg_color(get_style_screen_root_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][0]));
    lv_style_set_text_color(get_style_screen_root_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][3]));
    lv_style_set_bg_color(get_style_tile_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][1]));
    lv_style_set_border_color(get_style_tile_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][2]));
    lv_style_set_text_color(get_style_tile_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][3]));
    lv_style_set_text_color(get_style_tile_title_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][5]));
    lv_style_set_text_color(get_style_tile_detail_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][4]));
    lv_style_set_text_color(get_style_tile_detail_MAIN_DISABLED(), lv_color_hex(theme_colors[theme_index][5]));
    lv_style_set_text_color(get_style_tile_value_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][3]));
    lv_style_set_text_color(get_style_tile_value_MAIN_DISABLED(), lv_color_hex(theme_colors[theme_index][5]));
    lv_style_set_text_color(get_style_icon_battery_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][6]));
    lv_style_set_text_color(get_style_icon_battery_MAIN_CHECKED(), lv_color_hex(theme_colors[theme_index][8]));
    lv_style_set_text_color(get_style_icon_battery_MAIN_DISABLED(), lv_color_hex(theme_colors[theme_index][5]));
    lv_style_set_text_color(get_style_icon_flow_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][6]));
    lv_style_set_text_color(get_style_icon_flow_MAIN_CHECKED(), lv_color_hex(theme_colors[theme_index][7]));
    lv_style_set_text_color(get_style_icon_flow_MAIN_DISABLED(), lv_color_hex(theme_colors[theme_index][5]));
    lv_style_set_text_color(get_style_icon_solar_MAIN_DEFAULT(), lv_color_hex(theme_colors[theme_index][5]));
    lv_style_set_text_color(get_style_icon_solar_MAIN_CHECKED(), lv_color_hex(theme_colors[theme_index][7]));
    lv_style_set_text_color(get_style_icon_solar_MAIN_DISABLED(), lv_color_hex(theme_colors[theme_index][5]));
    lv_obj_invalidate(objects.page_dashboard);
}
uint32_t theme_colors[2][9] = {
    { 0xffe4e4e4, 0xffffffff, 0xffc8c8c8, 0xff1a1a1a, 0xff4a4a4a, 0xff696969, 0xff52a441, 0xffffc107, 0xffff5453 },
    { 0xff000000, 0xff1a1a1a, 0xff333333, 0xffffffff, 0xffaaaaaa, 0xff6f6f6f, 0xff7bc96a, 0xffffc107, 0xffff5453 },
};

//
//
//

void create_screens() {

// Set default LVGL theme
    lv_display_t *dispp = lv_display_get_default();
    lv_theme_t *theme = lv_theme_default_init(dispp, lv_palette_main(LV_PALETTE_BLUE), lv_palette_main(LV_PALETTE_RED), true, LV_FONT_DEFAULT);
    lv_display_set_theme(dispp, theme);
    
    // Initialize screens
    // Create screens
    create_screen_page_dashboard();
}