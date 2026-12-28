#ifndef SH3_GAME_EFFECT_PARTICLE_BURST_TYPE_14_H
#define SH3_GAME_EFFECT_PARTICLE_BURST_TYPE_14_H

/* Functions of game/effect/particle_burst_type_14.c. */
void particle_burst_calc_offset(volatile float *p, void *dest);
int particle_burst_begin(void);
int particle_burst_end(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   particle_burst_init,
   particle_burst_init_particle,
   particle_burst_update_particle,
   particle_burst_draw,
   particle_burst_step. */

#endif
