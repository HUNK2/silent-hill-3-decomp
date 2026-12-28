#ifndef SH3_GAME_EFFECT_CONSTRUCT_00_PARTICLES_H
#define SH3_GAME_EFFECT_CONSTRUCT_00_PARTICLES_H

/* Functions of game/effect/construct_00_particles.c. */
void effect_construct_00_particles_add(void);
int effect_construct_00_particles_begin(void);
int effect_construct_00_particles_step(void *object, void *update);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   effect_construct_00_particles_init,
   effect_construct_00_particles_update,
   effect_construct_00_particles_draw_puff. */

#endif
