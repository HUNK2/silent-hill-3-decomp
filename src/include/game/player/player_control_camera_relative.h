#ifndef SH3_GAME_PLAYER_PLAYER_CONTROL_CAMERA_RELATIVE_H
#define SH3_GAME_PLAYER_PLAYER_CONTROL_CAMERA_RELATIVE_H

#include "character.h"

/* Functions of game/player/player_control_camera_relative.c. */
int player_try_move_forward_relative(void);
int player_try_armed_backward_relative(void);
int player_try_armed_left_relative(void);
int player_try_armed_right_relative(void);
void player_lower_idle_relative(void *x);
void player_upper_idle_relative(void *x);
void player_lower_long_idle_relative(int x);
void player_upper_long_idle_relative(int x);
void player_lower_look_relative(void *x);
void player_upper_look_relative(int x);
void player_lower_look_end_relative(void *x);
void player_upper_look_end_relative(int x);
void player_lower_tired_idle_relative(void *x);
void player_upper_tired_idle_relative(int x);
void player_lower_ready_weapon_relative(void *x);
void player_upper_ready_weapon_relative(void *x);
void player_lower_aim_relative(void *x);
void player_upper_aim_relative(int x);
void player_lower_put_down_weapon_relative(void *x);
void player_upper_put_down_weapon_relative(void *x);
void player_lower_walk_forward_relative(Character *motion);
void player_upper_walk_forward_relative(void *x);
void player_lower_sidestep_right_relative(void);
void player_upper_sidestep_right_relative(void);
void player_lower_sidestep_left_relative(void);
void player_upper_sidestep_left_relative(void);
void player_update_run_speed_relative(Character *actor);
void player_lower_run_slow_relative(char *a0);
void player_upper_run_slow_relative(void *x);
void player_lower_run_relative(Character *motion);
void player_upper_run_relative(void *x);
void player_lower_run_fast_relative(Character *motion);
void player_upper_run_fast_relative(void *x);
void player_lower_armed_forward_relative(Character *actor);
void player_upper_armed_forward_relative(void *x);
void player_lower_armed_right_relative(void *a);
void player_upper_armed_right_relative(void *a);
void player_lower_armed_left_relative(void *arg0);
void player_upper_armed_left_relative(void *arg0);
void player_lower_walk_backward_relative(void);
void player_upper_walk_backward_relative(void);
void player_lower_run_backward_relative(void);
void player_upper_run_backward_relative(void);
void player_lower_armed_backward_relative(Character *actor);
void player_upper_armed_backward_relative(void *x);
void player_lower_ledge_balance_relative(void *x);
void player_upper_ledge_balance_relative(int x);
void player_lower_ledge_recover_relative(void *x);
void player_upper_ledge_recover_relative(int x);
void player_lower_ledge_drop_relative(void *x);
void player_upper_ledge_drop_relative(int x);
void player_lower_fatal_fall_relative(void *x);
void player_upper_fatal_fall_relative(int x);
void player_lower_wall_hit_front_relative(void *x);
void player_upper_wall_hit_front_relative(int x);
void player_lower_damage_relative(void *x);
void player_upper_damage_relative(void *x);
void player_lower_death_relative(void *x);
void player_upper_death_relative(void *x);
void player_lower_attack_relative(void *x);
void player_upper_attack_relative(int p);
void player_lower_guard_hit_relative(void *x);
void player_upper_guard_hit_relative(int x);
void player_lower_place_bait_relative(void *x);
void player_upper_place_bait_relative(int x);
void player_lower_event_action_relative(void *x);
void player_upper_event_action_relative(int x);
void player_lower_special_idle_relative(void *x);
void player_upper_special_idle_relative(int x);
void player_lower_guard_raise_relative(void *x);
void player_upper_guard_raise_relative(int x);
void player_lower_guard_lower_relative(void *x);
void player_upper_guard_lower_relative(int x);
void player_lower_guard_hold_relative(void *x);
void player_upper_guard_hold_relative(void *x);
void player_lower_downed_attack_relative(void *x);
void player_upper_downed_attack_relative(int x);
void player_choose_lower_action_relative(void);
void player_choose_actions_relative(int arg0);
void player_reset_relative_control(unsigned char *arg0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   player_turn_to_move_angle,
   player_update_move_angle_relative,
   player_run_actions_relative. */

#endif
