#ifndef SH3_GAME_EFFECT_WATER_SPLASH_EFFECT_H
#define SH3_GAME_EFFECT_WATER_SPLASH_EFFECT_H

#include "vector.h"

/* Functions of game/effect/water_splash_effect.c. */
void water_flow_splash_create(int *arg0, Vec3 *arg1, Vec3 *arg2, short arg3, float arg4, float arg5, float arg6);
int water_flow_splash_step(unsigned int object, unsigned int a1);
void water_flow_splash_move_source(float *p, const float *unused2);
void water_flow_splash_limit_slowdown(float current[4], const float reference[4]);
float water_flow_splash_get_distance(const float *a, const float *b);
void water_flow_splash_draw(int arg0, int arg1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   water_flow_splash_set_relative_flow,
   water_flow_splash_init,
   water_flow_splash_init_sheet,
   water_flow_splash_update_sheets,
   water_flow_splash_update_rows,
   water_flow_splash_pick_row,
   water_flow_splash_move_main_row,
   water_flow_splash_move_side_row,
   water_flow_splash_get_point_opacity,
   water_flow_splash_move_point,
   water_flow_splash_draw_sheet,
   water_flow_splash_draw_band. */

#endif
