#ifndef SH3_GAME_PLAYER_PLAYER_BASIC_CONTROL_H
#define SH3_GAME_PLAYER_PLAYER_BASIC_CONTROL_H

/* Functions of game/player/player_basic_control.c. */
void player_basic_show_parts(int x);
int player_basic_init(int arg0);
void player_basic_update(unsigned char *object0);
void player_basic_update_effects(unsigned char *unused1);
void player_basic_install_handlers(char *arg0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   player_basic_find_ground. */

#endif
