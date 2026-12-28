#ifndef SH3_GAME_PLAYER_PLAYER_MAIN_H
#define SH3_GAME_PLAYER_PLAYER_MAIN_H

/* Functions of game/player/player_main.c. */
int player_has_just_started_attack(void);
int player_weapon_can_cycle_targets(void);
void player_update_previous_lower_action(void);
void player_reset_work(void);
void player_init_new_game(void);
void player_init_common(void);
void player_reset_on_room_load(void);
void player_setup_after_load(void);
void player_reset_actions(void);
void player_reset_attack_state(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   player_init_actor,
   player_update,
   player_attach_object. */

#endif
