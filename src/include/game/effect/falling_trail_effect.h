#ifndef SH3_GAME_EFFECT_FALLING_TRAIL_EFFECT_H
#define SH3_GAME_EFFECT_FALLING_TRAIL_EFFECT_H

/* Functions of game/effect/falling_trail_effect.c. */
void falling_trail_start(void **owner, const __int128 *position, float a, float b, unsigned char alpha);
int falling_trail_step(unsigned char *ptr, char *base);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   falling_trail_init,
   falling_trail_move,
   falling_trail_draw,
   falling_trail_add_vertices. */

#endif
