#ifndef SH3_GAME_CHARACTER_ATTACHED_AND_MIRROR_ACTORS_H
#define SH3_GAME_CHARACTER_ATTACHED_AND_MIRROR_ACTORS_H

/* Functions of game/character/attached_and_mirror_actors.c. */
void character_hold_rest_pose(int *p);
void character_install_rest_pose_callbacks(void *p);
int mirror_actor_init_flags(int arg0);
void mirror_actor_install_callbacks(void *p);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   mirror_actor_update. */

#endif
