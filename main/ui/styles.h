#ifndef EEZ_LVGL_UI_STYLES_H
#define EEZ_LVGL_UI_STYLES_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Style: ScreenRoot
lv_style_t *get_style_screen_root_MAIN_DEFAULT();
void add_style_screen_root(lv_obj_t *obj);
void remove_style_screen_root(lv_obj_t *obj);

// Style: Tile
lv_style_t *get_style_tile_MAIN_DEFAULT();
void add_style_tile(lv_obj_t *obj);
void remove_style_tile(lv_obj_t *obj);

// Style: TileTitle
lv_style_t *get_style_tile_title_MAIN_DEFAULT();
void add_style_tile_title(lv_obj_t *obj);
void remove_style_tile_title(lv_obj_t *obj);

// Style: TileDetail
lv_style_t *get_style_tile_detail_MAIN_DEFAULT();
lv_style_t *get_style_tile_detail_MAIN_DISABLED();
void add_style_tile_detail(lv_obj_t *obj);
void remove_style_tile_detail(lv_obj_t *obj);

// Style: TileValue
lv_style_t *get_style_tile_value_MAIN_DEFAULT();
lv_style_t *get_style_tile_value_MAIN_DISABLED();
void add_style_tile_value(lv_obj_t *obj);
void remove_style_tile_value(lv_obj_t *obj);

// Style: IconBattery
lv_style_t *get_style_icon_battery_MAIN_DEFAULT();
lv_style_t *get_style_icon_battery_MAIN_CHECKED();
lv_style_t *get_style_icon_battery_MAIN_DISABLED();
void add_style_icon_battery(lv_obj_t *obj);
void remove_style_icon_battery(lv_obj_t *obj);

// Style: IconFlow
lv_style_t *get_style_icon_flow_MAIN_DEFAULT();
lv_style_t *get_style_icon_flow_MAIN_CHECKED();
lv_style_t *get_style_icon_flow_MAIN_DISABLED();
void add_style_icon_flow(lv_obj_t *obj);
void remove_style_icon_flow(lv_obj_t *obj);

// Style: IconSolar
lv_style_t *get_style_icon_solar_MAIN_DEFAULT();
lv_style_t *get_style_icon_solar_MAIN_CHECKED();
lv_style_t *get_style_icon_solar_MAIN_DISABLED();
void add_style_icon_solar(lv_obj_t *obj);
void remove_style_icon_solar(lv_obj_t *obj);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_STYLES_H*/