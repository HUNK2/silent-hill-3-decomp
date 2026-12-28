#ifndef SH3_GAME_EFFECT_PARTICLE_CLOUD_H
#define SH3_GAME_EFFECT_PARTICLE_CLOUD_H

/* Functions of game/effect/particle_cloud.c. */
void particle_cloud_calc_offset(volatile float *p, void *dest);
int particle_cloud_begin(void);
int particle_cloud_end(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   particle_cloud_init,
   particle_cloud_init_particle,
   particle_cloud_update_particle,
   particle_cloud_draw,
   particle_cloud_step. */

#endif
