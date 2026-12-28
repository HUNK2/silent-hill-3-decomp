#ifndef SH3_GAME_EFFECT_EFFECT_DRAW_HELPERS_H
#define SH3_GAME_EFFECT_EFFECT_DRAW_HELPERS_H

#include "vector.h"

/* Functions of game/effect/effect_draw_helpers.c. */
void effect_ramp_init(unsigned char *object0, float scale0, float scale1, float scale2);
float effect_ramp_get_value(Vec4 *p, int enabled, float x);
void effect_make_upright_facing_matrix(Vector *out, const Vector *a, const Vector *b);
void effect_make_axis_rotation_matrix(float *arg0, Vec3 *arg1, float angle);
void effect_get_sprite_uv_32(float *arg0, int arg1, int arg2);
void effect_get_quad_uv_32(float *arg0, int arg1, int arg2);
void effect_get_flat_quad_corners(unsigned char *object0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   effect_make_facing_matrix,
   effect_get_quad_uv_64,
   effect_get_upright_quad_corners,
   effect_get_up_vector,
   effect_get_zero_vector. */

#endif
