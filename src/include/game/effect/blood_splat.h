#ifndef SH3_GAME_EFFECT_BLOOD_SPLAT_H
#define SH3_GAME_EFFECT_BLOOD_SPLAT_H

/* Functions of game/effect/blood_splat.c. */
void blood_splat_begin_hook_empty(int unused1);
int blood_splat_begin(void);
int blood_splat_end(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   blood_splat_init,
   blood_splat_animate,
   blood_splat_draw,
   blood_splat_step. */

#endif
