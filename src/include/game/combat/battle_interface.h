#ifndef SH3_GAME_COMBAT_BATTLE_INTERFACE_H
#define SH3_GAME_COMBAT_BATTLE_INTERFACE_H

#include "basic.h"
#include "vector.h"

/* Functions of game/combat/battle_interface.c. */
int battle_attack_get_start_frame(unsigned short i);
void battle_get_player_position(Quad *destination);
void battle_get_player_rotation(Quad *destination);
int battle_get_player_weapon(void);
int battle_is_player_aiming_at(char *x);
int battle_is_player_attacking(void);
int battle_is_player_weapon_raised(void);
int player_is_invulnerable(void);
int player_is_held(void);
int battle_is_player_downed(void);
int battle_is_player_being_knocked_down(void);
int battle_has_player_just_attacked(void);
int battle_is_character_dead(u32 *a0);
s32 battle_is_character_lit(u8 *a0);
void battle_set_front_search_range(unsigned char *object0, float scale0, float scale1);
void battle_set_around_search_range(unsigned char *object0, float scale0, float scale1);
void battle_clear_target_list(void);
int battle_attack_get_hit_type(unsigned short i);
void battle_set_player_held(void);
void battle_release_player(void);
unsigned char battle_is_player_grabbed(void);
int battle_get_room_range_type(void);
void battle_reset_frame_lists(void);
void battle_begin_attack_frame(void);
void battle_reset_targets(void);
void battle_update_attacks(void);
void battle_set_character_active(int arg0, int arg1, int arg2);
void battle_set_character_suspended(int arg0, int arg1, int arg2);
float battle_get_player_health_percent(void);
float battle_get_character_health(int arg0, int arg1);
void battle_damage_player(short key, const Vector *position, float scale);
void battle_add_player_health(float scale, int mode);
int battle_attack_get_weapon_class(unsigned short a0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   battle_get_radio_enemy,
   battle_get_enemy_move_distance,
   battle_is_player_attacking_downed,
   battle_is_character_active,
   battle_is_character_suspended. */

#endif
