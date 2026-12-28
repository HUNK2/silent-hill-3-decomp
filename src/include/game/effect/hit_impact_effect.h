#ifndef SH3_GAME_EFFECT_HIT_IMPACT_EFFECT_H
#define SH3_GAME_EFFECT_HIT_IMPACT_EFFECT_H

#include "vector.h"

/* Functions of game/effect/hit_impact_effect.c. */
void hit_impact_request(Vec4 *a0, Vec4 *a1, int unused3);
void effect_request_hit_impact(const Vector *pos, void *unused2, int unused3);
void hit_impact_advance_particles(char *p);
int hit_impact_begin(void);
int hit_impact_end(void);
int hit_impact_step(unsigned int address, void *a1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   hit_impact_setup,
   hit_impact_init_particles,
   hit_impact_init_layered_particles,
   hit_impact_draw_streak,
   hit_impact_draw_layers. */

#endif
