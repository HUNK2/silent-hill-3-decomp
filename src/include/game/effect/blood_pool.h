#ifndef SH3_GAME_EFFECT_BLOOD_POOL_H
#define SH3_GAME_EFFECT_BLOOD_POOL_H

/* Functions of game/effect/blood_pool.c. */
void blood_pool_begin_hook_empty(int unused1);
int blood_pool_begin(void);
int blood_pool_end(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   blood_pool_init,
   blood_pool_animate,
   blood_pool_draw,
   blood_pool_step. */

#endif
