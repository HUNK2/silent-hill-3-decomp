#ifndef SH3_GAME_EFFECT_SCREEN_FADE_DRAW_H
#define SH3_GAME_EFFECT_SCREEN_FADE_DRAW_H

/* Functions of game/effect/screen_fade_draw.c. */
int screen_fade_build_packet(unsigned int **cursor, unsigned int r, unsigned int g, unsigned int b, float alpha, int blend);
void screen_output_init(void);
unsigned screen_brightness_unscale_value(unsigned x);
void screen_get_brightness_inverse(unsigned int *output);
unsigned *screen_fade_draw_overlay(unsigned *original);
int screen_output_draw_final(int packet);
void screen_output_swap_bank(void);
void screen_fade_set_draw(int a, float f);
void screen_output_set_point_filter(void);
void screen_output_clear_point_filter(void);
short screen_output_get_point_filter(void);
void screen_fade_set_override(int a, float f);
void screen_set_brightness(int index);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   screen_get_brightness_color,
   screen_fade_subtract_shown_frame,
   screen_output_draw_picture,
   screen_fade_get_color,
   screen_get_brightness. */

#endif
