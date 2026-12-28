#ifndef SH3_GAME_EFFECT_BLOOD_POOL_EFFECT_H
#define SH3_GAME_EFFECT_BLOOD_POOL_EFFECT_H

#include "vector.h"

/* Functions of game/effect/blood_pool_effect.c. */
void blood_puddle_add_church_02(void);
void blood_puddle_add_fixed_pair(void);
void blood_puddle_add_at(const Vector *position, int token);
void blood_puddle_advance_time(int arg0);
int blood_puddle_begin(void);
int blood_puddle_end(void);
void blood_puddle_remove_fixed_pair(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   effect_request_blood_pool,
   blood_puddle_init,
   FUN_002f2e30,
   blood_puddle_draw,
   blood_puddle_step,
   blood_puddle_contains_point. */

#endif
