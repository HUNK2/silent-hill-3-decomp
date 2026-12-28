#ifndef SH3_GAME_GRAPHICS_GRAPHICS_FRAME_H
#define SH3_GAME_GRAPHICS_GRAPHICS_FRAME_H

/* Functions of game/graphics/graphics_frame.c. */
void graphics_begin_buffer(int arg0);
void graphics_update_background_view(void);
void graphics_begin_frame(int arg0);
void graphics_finish_frame(void);
void graphics_wait_transfers(void);
void graphics_next_buffer(void);
void graphics_clear_color_reset(void);
void graphics_clear_color_start_fade(void);
void graphics_clear_color_end_fade(void);
void graphics_clear_color_update(void);
void graphics_init(void);
void graphics_reset(void);
void graphics_set_default_projection(void);
void graphics_reset_scene(void);
void graphics_init_display_pal(void);
void graphics_init_display_ntsc(void);
void graphics_apply_scene_colors(int unused1);
void graphics_load_scene_settings(int unused1, int unused2);

#endif
