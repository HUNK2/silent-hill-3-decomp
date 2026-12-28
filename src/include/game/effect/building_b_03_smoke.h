#ifndef SH3_GAME_EFFECT_BUILDING_B_03_SMOKE_H
#define SH3_GAME_EFFECT_BUILDING_B_03_SMOKE_H

#include "vector.h"

/* Functions of game/effect/building_b_03_smoke.c. */
void effect_building_b_03_smoke_add(const Vector *source);
int effect_building_b_03_smoke_begin(void);
int effect_building_b_03_smoke_step(void *object, void *update);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   effect_building_b_03_smoke_init,
   effect_building_b_03_smoke_update,
   effect_building_b_03_smoke_draw_puff. */

#endif
