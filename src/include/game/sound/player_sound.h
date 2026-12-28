#ifndef SH3_GAME_SOUND_PLAYER_SOUND_H
#define SH3_GAME_SOUND_PLAYER_SOUND_H

#include "character.h"

/* Functions of game/sound/player_sound.c. */
void player_footprint_request(int a0);
int player_sound_play(const Character *object, int id, int mode, float scale);
void player_sound_update_footsteps(void);
void player_sound_update_actions(void);
void player_sound_update_weapon(void);
void player_sound_update(void);

#endif
