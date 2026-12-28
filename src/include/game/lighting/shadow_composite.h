#ifndef SH3_GAME_LIGHTING_SHADOW_COMPOSITE_H
#define SH3_GAME_LIGHTING_SHADOW_COMPOSITE_H

/* Functions of game/lighting/shadow_composite.c. */
void shadow_composite_init_subtract_grid(void);
void shadow_composite_init_white_grid(void);
unsigned char *shadow_composite_build_copy_to_work(unsigned int arg0, int arg1, unsigned char *arg2);
unsigned char *shadow_composite_build_blur_pass(unsigned int arg0, unsigned char *p);
void shadow_composite_reset_packets(void);
int shadow_composite_queue_passes(int mode, int count);
void shadow_composite_queue_buffer_clear(void);
void shadow_composite_queue_depth_copy(void);
void shadow_composite_draw_frame(void);
void shadow_composite_draw_normal(void);
void shadow_composite_draw_separate(void);
void shadow_composite_draw_merged(void);
void shadow_composite_draw_special_area(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   shadow_composite_build_screen_quads,
   shadow_composite_build_subtract_pass. */

#endif
