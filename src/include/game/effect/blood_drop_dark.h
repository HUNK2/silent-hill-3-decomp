#ifndef SH3_GAME_EFFECT_BLOOD_DROP_DARK_H
#define SH3_GAME_EFFECT_BLOOD_DROP_DARK_H

/* Functions of game/effect/blood_drop_dark.c. */
void blood_drop_dark_begin_hook_empty(int unused1);
int blood_drop_dark_begin(void);
int blood_drop_dark_end(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   blood_drop_dark_init,
   blood_drop_dark_calc_position,
   blood_drop_dark_animate,
   blood_drop_dark_draw,
   blood_drop_dark_step. */

#endif
