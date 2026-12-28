#ifndef SH3_GAME_EFFECT_ENEMY_20C_JET_H
#define SH3_GAME_EFFECT_ENEMY_20C_JET_H

/* Functions of game/effect/enemy_20c_jet.c. */
void enemy_20c_jet_set_active(int i, int x);
int enemy_20c_jet_is_active(int i);
int enemy_20c_jet_begin(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   enemy_20c_jet_start,
   enemy_20c_jet_step,
   enemy_20c_jet_init,
   enemy_20c_jet_init_particle,
   enemy_20c_jet_update,
   enemy_20c_jet_draw_sprite. */

#endif
