#ifndef SH3_GAME_ENEMY_ENEMY_MRY_H
#define SH3_GAME_ENEMY_ENEMY_MRY_H

/* Functions of game/enemy/enemy_mry.c. */
void mry_action_start(int a);
void mry_play_animation(char *p, int id, int loop);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   mry_action_hurt,
   mry_action_die,
   mry_action_dead,
   mry_init,
   mry_start_animation_callback,
   mry_update,
   mry_update_damage,
   mry_update_center_point,
   mry_show_hit_blood. */

#endif
