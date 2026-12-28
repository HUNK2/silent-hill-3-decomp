#ifndef SH3_GAME_EFFECT_WATER_SPLASH_H
#define SH3_GAME_EFFECT_WATER_SPLASH_H

#include "vector.h"

/* Functions of game/effect/water_splash.c. */
void water_splash_create_ring(float *origin, float *vel, unsigned short mask, float size, float speed, float spread, float intensity, float rotation);
void water_splash_create(signed char kind, const Vec3 *from, const Vec3 *to, const Vec3 *direction, signed char mode, float f12, float strength, float scale, float f15);
float water_splash_get_drop_weight(unsigned step);
void water_splash_draw(int group, int type);
char *water_splash_get_layers(int *count, unsigned mode);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   water_splash_step,
   water_splash_init,
   water_splash_reset_drop,
   water_splash_move_drops,
   water_splash_draw_layers. */

#endif
