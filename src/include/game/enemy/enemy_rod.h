#ifndef SH3_GAME_ENEMY_ENEMY_ROD_H
#define SH3_GAME_ENEMY_ENEMY_ROD_H

#include "vector.h"

/* Functions of game/enemy/enemy_rod.c. */
void rod_collision_callback(void);
void rod_get_joint_position(Vector *result, const void *record);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   rod_init,
   rod_start_animation_callback,
   rod_update,
   rod_update_collision. */

#endif
