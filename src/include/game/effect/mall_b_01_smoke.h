#ifndef SH3_GAME_EFFECT_MALL_B_01_SMOKE_H
#define SH3_GAME_EFFECT_MALL_B_01_SMOKE_H

#include "vector.h"

/* Functions of game/effect/mall_b_01_smoke.c. */
void mall_b_01_gas_request(const Vector *source);
int mall_b_01_gas_begin(void);
int mall_b_01_gas_step(void *object, void *update);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   mall_b_01_gas_init,
   mall_b_01_gas_update_draw,
   mall_b_01_gas_draw_sprite. */

#endif
