#ifndef SH3_GAME_EFFECT_BLOOD_DROP_H
#define SH3_GAME_EFFECT_BLOOD_DROP_H

/* Functions of game/effect/blood_drop.c. */
void blood_drop_begin_hook_empty(int unused1);
int blood_drop_begin(void);
int blood_drop_end(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   blood_drop_init,
   blood_drop_calc_position,
   blood_drop_animate,
   blood_drop_draw,
   blood_drop_step. */

#endif
