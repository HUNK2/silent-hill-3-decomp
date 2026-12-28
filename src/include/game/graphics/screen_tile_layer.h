#ifndef SH3_GAME_GRAPHICS_SCREEN_TILE_LAYER_H
#define SH3_GAME_GRAPHICS_SCREEN_TILE_LAYER_H

/* Functions of game/graphics/screen_tile_layer.c. */
void screen_tile_init(void);
void screen_tile_reset_blend_color(void);
void screen_tile_reset_blend(void);
int screen_tile_draw_second_pass(int arg0);
void screen_tile_set_draw_mode(short x);
void screen_tile_enable_grain(void);
void screen_tile_disable_grain(void);
void screen_tile_disable_noise(void);
void screen_tile_set_repeat_level(char x);
void screen_tile_set_noise_layer(char x);
void screen_tile_request_alt_palette(char x);
int screen_tile_get_strength(void);
void screen_tile_apply_strength(int value);
int screen_tile_get_room_strength(void);
void screen_tile_set_strength(unsigned int selector);
int screen_tile_get_current_strength(void);
void screen_tile_set_grain_option(int x);
int screen_tile_has_grain(void);
int screen_tile_adjust_filter_level(int a0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   screen_tile_build_loading_grid,
   screen_tile_build_grid,
   screen_tile_build_grain_grid,
   screen_tile_build_repeat_grid,
   screen_tile_add_palette_upload,
   screen_tile_draw,
   screen_tile_get_blend,
   screen_tile_set_blend,
   screen_tile_get_color,
   screen_tile_set_color,
   screen_tile_set_loading_strength. */

#endif
