#ifndef SH3_GAME_COMBAT_PLAYER_WEAPON_H
#define SH3_GAME_COMBAT_PLAYER_WEAPON_H

#include "vector.h"

/* Functions of game/combat/player_weapon.c. */
void player_weapon_model_update(void *input);
void player_get_limb_attack_ray(Vector *origin, Vector *direction, int mode);
void player_weapon_model_install(void *p);
void player_weapon_mirror_update(void *input);
void player_weapon_mirror_install(void *p);
int player_weapon_get_item_id(int index);
int player_weapon_select_attack_kind(unsigned char selection, int unused, int mode, int flag);
unsigned char player_weapon_get_attack_id(unsigned char action, unsigned char mode, int side);
void player_weapon_get_blade_segment(Vector *out, Vector *in);
void player_weapon_start_muzzle_flash(void);
float player_weapon_get_muzzle_flash(void);
void player_weapon_fade_muzzle_flash(void);
float player_weapon_get_beam_length(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   player_weapon_attach_to_hand,
   player_weapon_get_point. */

#endif
