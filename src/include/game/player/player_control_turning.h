#ifndef SH3_GAME_PLAYER_PLAYER_CONTROL_TURNING_H
#define SH3_GAME_PLAYER_PLAYER_CONTROL_TURNING_H

#include "character.h"

/* Functions of game/player/player_control_turning.c. */
int player_try_turn_turning(void);
int player_try_quick_turn(void);
int player_try_forward_turning(void);
int player_try_backward_turning(void);
int player_try_sidestep_left_turning(void);
int player_try_sidestep_right_turning(void);
void player_lower_idle_turning(void *actor);
void player_upper_idle_turning(void *actor);
void player_lower_long_idle_turning(int x);
void player_upper_long_idle_turning(int x);
void player_lower_look_turning(void *actor);
void player_upper_look_turning(int x);
void player_lower_look_end_turning(void *actor);
void player_upper_look_end_turning(int x);
void player_lower_tired_idle_turning(void *actor);
void player_upper_tired_idle_turning(int x);
void player_lower_turn_right_turning(void *actor);
void player_upper_turn_right_turning(int x);
void player_lower_turn_left_turning(void *actor);
void player_upper_turn_left_turning(int x);
void player_upper_ready_weapon_turning(void *actor);
void player_upper_aim_turning(int x);
void player_upper_put_down_weapon_turning(void *actor);
void player_lower_walk_forward_turning(Character *actor);
void player_upper_walk_forward_turning(void *actor);
void player_lower_sidestep_right_turning(void *actor);
void player_upper_sidestep_right_turning(void *actor);
void player_lower_sidestep_left_turning(void *actor);
void player_upper_sidestep_left_turning(void *actor);
void player_lower_run_common_turning(Character *actor);
void player_lower_run_slow_turning(float *p);
void player_upper_run_slow_turning(void *x);
void player_lower_run_turning(float *p);
void player_upper_run_turning(void *x);
void player_lower_run_fast_turning(float *p);
void player_upper_run_fast_turning(void *x);
void player_lower_run_right_turning(void *actor);
void player_upper_run_right_turning(void *actor);
void player_lower_run_left_turning(void *actor);
void player_upper_run_left_turning(void *actor);
void player_lower_armed_forward_turning(Character *actor);
void player_upper_armed_forward_turning(void *actor);
void player_lower_armed_right_turning(void *actor);
void player_upper_armed_right_turning(void *actor);
void player_lower_armed_left_turning(void *actor);
void player_upper_armed_left_turning(void *actor);
void player_lower_walk_backward_turning(Character *actor);
void player_upper_walk_backward_turning(void *a0);
void player_lower_run_backward_turning(Character *e);
void player_upper_run_backward_turning(void *a0);
void player_lower_armed_backward_turning(Character *e);
void player_upper_armed_backward_turning(void *actor);
void player_lower_quick_turn_right_turning(void *actor);
void player_upper_quick_turn_right_turning(void *actor);
void player_lower_quick_turn_left_turning(void *actor);
void player_upper_quick_turn_left_turning(void *actor);
void player_lower_ledge_balance_turning(void *actor);
void player_upper_ledge_balance_turning(int x);
void player_lower_ledge_recover_turning(void *actor);
void player_upper_ledge_recover_turning(int x);
void player_lower_ledge_drop_turning(void *actor);
void player_upper_ledge_drop_turning(int x);
void player_lower_fatal_fall_turning(void *actor);
void player_upper_fatal_fall_turning(int x);
void player_lower_wall_hit_front_turning(void *actor);
void player_upper_wall_hit_front_turning(int x);
void player_lower_wall_hit_right_turning(void *actor);
void player_upper_wall_hit_right_turning(int x);
void player_lower_wall_hit_left_turning(void *actor);
void player_upper_wall_hit_left_turning(int x);
void player_lower_damage_turning(void *actor);
void player_upper_damage_turning(void *actor);
void player_lower_death_turning(void *x);
void player_upper_death_turning(void *actor);
void player_lower_attack_turning(void *actor);
void player_upper_attack_turning(void *actor);
void player_lower_guard_hit_turning(void *actor);
void player_upper_guard_hit_turning(int x);
void player_lower_place_bait_turning(void *actor);
void player_upper_place_bait_turning(int x);
void player_lower_event_action_turning(void *actor);
void player_upper_event_action_turning(int x);
void player_lower_special_idle_turning(void *actor);
void player_upper_special_idle_turning(int x);
void player_lower_guard_raise_turning(void *actor);
void player_upper_guard_raise_turning(int x);
void player_upper_guard_lower_turning(int x);
void player_lower_guard_hold_turning(void *actor);
void player_upper_guard_hold_turning(void *actor);
void player_lower_downed_attack_turning(void *actor);
void player_upper_downed_attack_turning(int x);
void player_choose_lower_action_turning(void);
void player_choose_actions_turning(int arg0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   player_lower_ready_weapon_turning,
   player_lower_aim_turning,
   player_lower_put_down_weapon_turning,
   player_lower_guard_lower_turning,
   player_run_actions_turning. */

#endif
