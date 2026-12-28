#ifndef SH3_GAME_EFFECT_SCREEN_FILTER_H
#define SH3_GAME_EFFECT_SCREEN_FILTER_H

/* Functions of game/effect/screen_filter.c. */
void screen_filter_disable_default_afterimage(void);
void screen_filter_enable_default_afterimage(void);
void screen_filter_enable_side_bars(void);
void screen_filter_enable_side_bars_room(void);
void screen_filter_init(void);
void screen_filter_request_letterbox(int arg0);
void screen_filter_set_mode(int x);
int screen_filter_get_mode(void);
void screen_filter_set_point_sampling(char x);
unsigned char screen_filter_get_point_output(void);
void screen_filter_set_alpha_test(char x);
void screen_filter_set_alpha_test_method(char x);
void screen_filter_set_dest_alpha_test(char x);
void screen_filter_set_blur_test_mode(char x);
void screen_filter_set_blur_depth(int x);
void screen_filter_build_snapshot_packet(unsigned char **arg0);
int screen_filter_draw_bars(unsigned int arg0);
void *screen_filter_get_snapshot_texture(void);
void screen_filter_request_snapshot(void);
int screen_is_brightness_disabled_room(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   screen_filter_set_afterimage_alpha,
   screen_filter_set_alpha_test_ref,
   screen_filter_set_shift_alpha,
   screen_filter_set_shift_offset,
   screen_filter_set_shift_dest_alpha_test,
   screen_filter_set_blur_dest_test,
   screen_filter_set_blur_dest_mode,
   screen_filter_set_blur_count,
   screen_filter_set_blur_spacing,
   screen_filter_set_blur_strength,
   screen_filter_get_blur_strength,
   screen_filter_set_blur_alpha_ref,
   screen_filter_set_blur,
   screen_filter_build_letterbox_packet,
   screen_filter_build_side_bars_packet,
   screen_filter_build_afterimage_packet,
   screen_filter_build_copy_packet,
   screen_filter_build_shifted_copy_packet,
   screen_filter_draw. */

#endif
