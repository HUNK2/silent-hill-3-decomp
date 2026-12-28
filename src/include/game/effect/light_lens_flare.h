#ifndef SH3_GAME_EFFECT_LIGHT_LENS_FLARE_H
#define SH3_GAME_EFFECT_LIGHT_LENS_FLARE_H

#include "vector.h"

/* Functions of game/effect/light_lens_flare.c. */
void lens_flare_set_intensity_scale(float x);
void lens_flare_init_texture(void);
void lens_flare_upload_texture(void);
void lens_flare_queue_draw(int arg0);
void lens_flare_load_screen_rect(void);
void *lens_flare_draw_flashlight(void);
void lens_flare_draw(void);
void lens_flare_refresh_screen_rect(void);
int lens_flare_is_camera_continuous(void);
float lens_flare_get_brightness(const float *fields, float time);
void lens_flare_project_position(float *out, Vec4 *pos, Vec4 *end, float height);
void lens_flare_get_view_angles(unsigned char *arg0, Vec4 *arg1, Vec4 *arg2);
void lens_flare_set_flashlight_lamp(char *a0, int a1);
void lens_flare_update_view_values(void *arg0, unsigned char *arg1);
void lens_flare_reset(void);
void lens_flare_disable(int i);
void lens_flare_enable(int i);
void lens_flare_update(int index, int unused2, int unused3, float time);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   lens_flare_build_capture_packet,
   lens_flare_read_back_image,
   lens_flare_draw_quad,
   lens_flare_draw_ghost,
   lens_flare_set_draw_registers,
   lens_flare_build_packet,
   lens_flare_draw_sprite,
   lens_flare_is_visible,
   lens_flare_project_light. */

#endif
