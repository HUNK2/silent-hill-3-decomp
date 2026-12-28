#ifndef SH3_GAME_EFFECT_SHELL_CASING_H
#define SH3_GAME_EFFECT_SHELL_CASING_H

#include "vector.h"

/* Functions of game/effect/shell_casing.c. */
void effect_request_shell_casing(int kind);
void effect_request_shell_casing_points(const Vector *first, const Vector *second);
int effect_update_shell_casing(void *object, void *update);
int effect_shell_casing_is_room_lit(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   effect_shell_casing_init,
   effect_shell_casing_move,
   effect_draw_shell_casing,
   effect_draw_shell_casing_face. */

#endif
