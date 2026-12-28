#ifndef SH3_GAME_EFFECT_EFF_BLOOD_SPREAD_H
#define SH3_GAME_EFFECT_EFF_BLOOD_SPREAD_H

/* Functions of game/effect/eff_blood_spread.c. */
void blood_spread_advance_time(int arg0);
int blood_spread_begin(void);
int blood_spread_end(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   blood_spread_choose_player,
   blood_spread_choose_enemy,
   blood_spread_start,
   blood_spread_init,
   blood_spread_init_particles,
   blood_spread_init_type_0,
   blood_spread_init_type_1,
   blood_spread_init_type_2,
   blood_spread_init_type_3,
   blood_spread_draw,
   blood_spread_step. */

#endif
