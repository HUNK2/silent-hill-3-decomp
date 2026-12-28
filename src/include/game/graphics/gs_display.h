#ifndef SH3_GAME_GRAPHICS_GS_DISPLAY_H
#define SH3_GAME_GRAPHICS_GS_DISPLAY_H

/* Functions of game/graphics/gs_display.c. */
void *gs_display_get_clear_grid(void);
void gs_display_init(short fmt, short outfmt, short width, short height, short test, short zfmt, int unused7);
void gs_display_use_large_shadow_buffer(void);
void gs_display_use_small_shadow_buffer(void);
void gs_display_init_shadow_env(short width, short height, short format, short depth, int unused5);
void gs_display_init_shadow_work_buffers(short width, short height, int unused3);
void gs_display_init_state_packets(void);
void gs_display_set_screen_position(int x, int y);
int gs_display_begin_frame(int arg0);
int gs_display_begin_output(void);
void gs_display_update_draw_env_copy(void);
void *gs_display_get_frame_reg_rgb(void);
int gs_display_get_shadow_page(void);
int gs_display_get_shadow_work_page(int arg0);
void *gs_display_get_shadow_clear_packet(void);
void *gs_display_get_shadow_work_mask(int type, int index);
unsigned gs_display_next_buffer(void);
int gs_display_previous_buffer(void);
int gs_display_get_shown_page(void);
int gs_display_get_buffer_address(int arg0);
unsigned int gs_display_get_palette_base(int i);
int gs_display_get_picture_base(void);
int gs_display_get_zbuf_page(void);
int gs_display_get_font_base(void);
int gs_display_get_shadow_depth_page(void);
void *gs_display_get_state_packet(void);
char *gs_display_get_state_reg(int i);
void *gs_display_get_frame_packet_rgb(void);
void *gs_display_get_frame_packet(void);
void gs_display_set_fog_color(unsigned int red, unsigned int green, unsigned int blue);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   gs_display_set_display_env,
   gs_display_set_draw_env,
   gs_display_set_shadow_draw_env,
   gs_display_get_display_env,
   gs_display_get_draw_env,
   gs_display_get_frame_reg,
   gs_display_get_scissor_reg,
   gs_display_get_xyoffset_reg,
   gs_display_get_shadow_draw_env,
   gs_display_get_shadow_work_env,
   gs_display_get_shadow_rgb_state,
   gs_display_get_test_packet,
   gs_display_get_rgb_frame_reg,
   gs_display_get_full_frame_reg,
   gs_display_get_frame_reg_alpha,
   gs_display_get_output_frame_reg,
   gs_display_set_clear_color. */

#endif
