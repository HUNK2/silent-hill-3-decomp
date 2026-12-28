#ifndef SH3_GAME_EFFECT_MALL_F_00_SCENE_PARTICLES_H
#define SH3_GAME_EFFECT_MALL_F_00_SCENE_PARTICLES_H

#include "vector.h"

/* Functions of game/effect/mall_f_00_scene_particles.c. */
int mall_f_00_blood_request(const Vector *origin, const Vector *direction, int unused3, int unused4);
void mall_f_00_blood_advance(unsigned char *arg0);
int mall_f_00_blood_begin(void);
int mall_f_00_blood_end(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   mall_f_00_start_blood_spray,
   mall_f_00_blood_setup,
   mall_f_00_blood_init_particles,
   mall_f_00_blood_draw,
   mall_f_00_blood_step. */

#endif
