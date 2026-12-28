#ifndef SH3_GAME_EFFECT_ENEMY_SMOKE_EFFECT_H
#define SH3_GAME_EFFECT_ENEMY_SMOKE_EFFECT_H

#include "vector.h"

/* Functions of game/effect/enemy_smoke_effect.c. */
void bhr_red_puffs_start(const Vector *position, float angle);
int bhr_red_puffs_begin(void);
int bhr_red_puffs_step(void *object, void *update);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   bhr_red_puffs_init,
   bhr_red_puffs_update,
   bhr_red_puffs_draw_sprite. */

#endif
