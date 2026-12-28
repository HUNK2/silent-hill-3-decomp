#ifndef SH3_GAME_PLAYER_PLAYER_MIRROR_H
#define SH3_GAME_PLAYER_PLAYER_MIRROR_H

/* Functions of game/player/player_mirror.c. */
void player_mirror_init(int arg0);
void player_mirror_update_cutscene(void);
int player_mirror_is_stopped(void);
void player_mirror_install_handlers(void *p);
void player_mirror_setup_plane(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   player_mirror_update,
   player_mirror_is_finished. */

#endif
