#ifndef SH3_GAME_MATH_EFFECT_MATH_H
#define SH3_GAME_MATH_EFFECT_MATH_H

/* Functions of game/math/effect_math.c. */
void effect_get_depth_biased_matrix(float arg0, char *arg1);
float math_remap(float a, float b, float c, float d, float x);
float math_remap_clamped(float f12, float f13, float f14, float f15, float f16);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   effect_get_billboard_for_axis,
   effect_get_axis_billboard_matrix,
   effect_build_billboard_matrix. */

#endif
