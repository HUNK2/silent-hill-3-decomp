#ifndef SH3_GAME_EFFECT_WATER_DROPS_H
#define SH3_GAME_EFFECT_WATER_DROPS_H

/* Functions of game/effect/water_drops.c. */
void water_drops_create(void);
int water_drops_begin(void);
int water_drops_end(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   water_drops_init,
   FUN_001f05e0,
   water_drops_init_trail,
   water_drops_move,
   water_drops_draw,
   water_drops_step. */

#endif
