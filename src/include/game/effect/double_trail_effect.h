#ifndef SH3_GAME_EFFECT_DOUBLE_TRAIL_EFFECT_H
#define SH3_GAME_EFFECT_DOUBLE_TRAIL_EFFECT_H

/* Functions of game/effect/double_trail_effect.c. */
int effect_double_trail_step(unsigned int state, char *args);
void effect_double_trail_init(int arg0, int arg1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   effect_double_trail_init_stream,
   effect_double_trail_update,
   effect_double_trail_is_below_ground,
   effect_double_trail_spawn_point,
   effect_double_trail_move_point,
   effect_double_trail_draw,
   effect_double_trail_draw_stream. */

#endif
