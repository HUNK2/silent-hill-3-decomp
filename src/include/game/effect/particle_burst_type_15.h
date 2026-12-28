#ifndef SH3_GAME_EFFECT_PARTICLE_BURST_TYPE_15_H
#define SH3_GAME_EFFECT_PARTICLE_BURST_TYPE_15_H

/* Functions of game/effect/particle_burst_type_15.c. */
void enemy_214_puff_calc_offset(volatile float *p, void *dest);
int enemy_214_puff_begin(void);
int enemy_214_puff_end(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   enemy_214_puff_init,
   enemy_214_puff_init_particle,
   enemy_214_puff_update_particle,
   enemy_214_puff_update_dying,
   enemy_214_puff_draw,
   enemy_214_puff_draw_dying,
   enemy_214_puff_step. */

#endif
