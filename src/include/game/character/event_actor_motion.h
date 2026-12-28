#ifndef SH3_GAME_CHARACTER_EVENT_ACTOR_MOTION_H
#define SH3_GAME_CHARACTER_EVENT_ACTOR_MOTION_H

/* Functions of game/character/event_actor_motion.c. */
int event_actor_disable_animation(int arg0);
void event_actor_install_callbacks(char *arg0);
void event_actor_play_animation(void *actor, unsigned short id, int repeat);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   event_actor_update. */

#endif
