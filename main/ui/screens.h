#ifndef EEZ_LVGL_UI_SCREENS_H
#define EEZ_LVGL_UI_SCREENS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Screens

enum ScreensEnum {
    _SCREEN_ID_FIRST = 1,
    SCREEN_ID_PAGE_DASHBOARD = 1,
    _SCREEN_ID_LAST = 1
};

typedef struct _objects_t {
    lv_obj_t *page_dashboard;
    lv_obj_t *tile_batt;
    lv_obj_t *batt_icon;
    lv_obj_t *batt_title;
    lv_obj_t *batt_detail;
    lv_obj_t *batt_value;
    lv_obj_t *tile_solar;
    lv_obj_t *solar_icon;
    lv_obj_t *solar_title;
    lv_obj_t *solar_detail;
    lv_obj_t *solar_value;
    lv_obj_t *tile_power;
    lv_obj_t *power_icon;
    lv_obj_t *power_title;
    lv_obj_t *power_detail;
    lv_obj_t *power_value;
    lv_obj_t *tile_current;
    lv_obj_t *current_icon;
    lv_obj_t *current_title;
    lv_obj_t *current_detail;
    lv_obj_t *current_value;
} objects_t;

extern objects_t objects;

void create_screen_page_dashboard();
void tick_screen_page_dashboard();

void tick_screen_by_id(enum ScreensEnum screenId);
void tick_screen(int screen_index);

void create_screens();

// Color themes

enum Themes {
    THEME_ID_DEFAULT,
    THEME_ID_DARK,
};
enum Colors {
    COLOR_ID_BG_BODY,
    COLOR_ID_BG_CARD,
    COLOR_ID_BORDER_COLOR,
    COLOR_ID_TEXT_PRIMARY,
    COLOR_ID_TEXT_SECONDARY,
    COLOR_ID_TEXT_MUTED,
    COLOR_ID_ACCENT_PRIMARY,
    COLOR_ID_SOLAR,
    COLOR_ID_DANGER,
};
void change_color_theme(uint32_t themeIndex);
extern uint32_t theme_colors[2][9];
extern uint32_t active_theme_index;

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_SCREENS_H*/