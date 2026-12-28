#ifndef SH3_GAME_EFFECT_PARTICLE_BURST_TYPES_16_17_H
#define SH3_GAME_EFFECT_PARTICLE_BURST_TYPES_16_17_H

/* Functions of game/effect/particle_burst_types_16_17.c. */
void weapon_spray_puff_calc_offset(volatile float *p, void *dest);
int weapon_spray_puff_begin(void);
int weapon_spray_puff_end(void);
int weapon_spray_puff_begin_mirrored(void);
int weapon_spray_puff_end_mirrored(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   weapon_spray_puff_init,
   weapon_spray_puff_init_particle,
   weapon_spray_puff_update_particle,
   weapon_spray_puff_draw,
   weapon_spray_puff_step,
   weapon_spray_puff_step_mirrored. */

#endif
