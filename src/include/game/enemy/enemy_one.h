#ifndef SH3_GAME_ENEMY_ENEMY_ONE_H
#define SH3_GAME_ENEMY_ENEMY_ONE_H

#include "character.h"

/* Functions of game/enemy/enemy_one.c. */
int one_get_dead_pose_index(int arg0);
void one_restart_loop_sound_on_activate(unsigned char *object0);
void one_run_action_easy(void *object);
void one_run_action_normal(void *object);
void one_run_action_hard(void *object);
void one_run_action_variant9_easy(void *object);
void one_run_action_variant9_normal(void *object);
void one_run_action_variant9_hard(void *object);
void one_run_action_variant10(void *object);
void one_start_wander(char *arg0);
void one_action_begin(void *p);
void one_run_to_target_fast(char *entity);
void one_walk_to_target(char *entity);
void one_action_hear_noise_easy(void *p);
void one_action_hear_noise_normal(void *p);
void one_action_hear_noise_hard(void *p);
void one_action_hear_noise_variant9_easy(void *p);
void one_action_hear_noise_variant9_normal(void *p);
void one_action_hear_noise_variant9_hard(void *p);
void one_submit_hold_attack(Character *motion);
void one_submit_leap_attack(int arg0);
void one_submit_downed_attack(char *arg0);
int one_is_touching_ground(unsigned char *arg0);
void one_start_loop_sound_eat_quiet(unsigned short *p);
void one_start_loop_sound_eat(unsigned short *p);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   one_action_share_alert_and_wait,
   one_action_wander_variant10,
   one_action_run_around_hard,
   one_action_run_around_variant9_easy,
   one_action_run_around_variant9_normal,
   one_action_pursue_variant10,
   one_start_close_attack,
   one_start_attack_downed_player,
   one_run_in_random_directions,
   one_approach_bait,
   one_action_close_attack_easy,
   one_action_close_attack_normal,
   one_action_close_attack_hard,
   one_action_leap_attack,
   one_action_drop,
   one_action_drop_repeat,
   one_init,
   one_restore_dead_state,
   one_stop_loop_sound_on_deactivate,
   one_get_attack_ray,
   one_set_initial_pose,
   one_update_easy,
   one_update_normal,
   one_update_hard,
   one_update_variant9_easy,
   one_update_variant9_normal,
   one_update_variant9_hard,
   one_update_variant10,
   one_update_sense_scale,
   one_update_timers,
   one_update_alert,
   one_lower_alert,
   one_set_alert_hurt,
   one_handle_damage,
   one_is_holding_player,
   one_apply_damage,
   one_check_death,
   one_check_knockdown,
   one_check_stagger,
   one_pursue_after_hit,
   one_release_shared_flags,
   one_stop_movement,
   one_set_knockback,
   one_update_center_point,
   one_update_collision,
   one_snap_to_ground,
   one_update_collision_lunge,
   one_update_collision_airborne,
   one_snap_to_ground_below,
   one_notice_target,
   one_can_see_player,
   one_notices_flashlight,
   one_can_hear_sound,
   one_start_run_around,
   one_start_pursuit,
   one_start_share_alert,
   one_start_share_alert_and_wait,
   one_start_answer_shared_alert,
   one_start_go_to_bait,
   one_start_leap_attack,
   one_update_wander,
   one_action_wander_easy,
   one_action_wander_normal,
   one_action_wander_hard,
   one_action_wander_variant9_easy,
   one_action_wander_variant9_normal,
   one_action_wander_variant9_hard,
   one_action_run_around_easy,
   one_action_run_around_normal,
   one_action_run_around_variant9_hard,
   one_move_to_target,
   one_run_to_target,
   one_action_pursue_easy,
   one_action_pursue_normal,
   one_action_pursue_hard,
   one_action_pursue_variant9_easy,
   one_action_pursue_variant9_normal,
   one_action_pursue_variant9_hard,
   one_run_away_from_player,
   one_action_retreat_easy,
   one_action_retreat_normal,
   one_action_retreat_variant9_easy,
   one_action_retreat_variant9_normal,
   one_action_share_alert,
   one_can_see_player_near,
   one_is_near_shared_alert,
   one_action_answer_shared_alert,
   one_react_to_noise_easy,
   one_react_to_noise_normal,
   one_react_to_noise_hard,
   one_action_hear_noise_variant10,
   one_find_bait,
   one_action_go_to_bait,
   one_action_go_to_bait_variant9,
   one_action_go_to_bait_variant10,
   one_is_player_close,
   one_submit_close_attack,
   one_can_leap_at_player,
   one_action_leap_attack_variant9,
   one_can_reach_downed_player,
   one_action_attack_downed_player,
   one_action_flinch,
   one_action_flinch_repeat,
   one_action_flinch_shotgun_front,
   one_action_flinch_shotgun_back,
   one_action_flinch_side_plus,
   one_action_flinch_side_minus,
   one_action_flinch_heavy,
   one_action_fall,
   one_action_fall_repeat,
   one_action_fall_shotgun_front,
   one_action_fall_shotgun_back,
   one_action_fall_side_plus,
   one_action_fall_side_minus,
   one_action_fall_heavy,
   one_action_get_up_1,
   one_action_get_up_2,
   one_action_get_up_3,
   one_action_lie_1,
   one_action_lie_2,
   one_action_lie_3,
   one_get_lying_heading,
   one_is_blocked_ahead,
   one_action_lying_hit_1,
   one_action_lying_hit_1_repeat,
   one_action_lying_hit_2,
   one_action_lying_hit_3,
   one_action_lying_hit_3_repeat,
   one_action_die,
   one_action_dying_hit_1,
   one_action_dying_hit_1_repeat,
   one_action_dying_hit_2,
   one_action_dying_hit_2_repeat,
   one_action_dying_hit_3,
   one_action_dying_hit_3_repeat,
   one_action_dead,
   one_apply_velocity,
   one_play_animation,
   one_sync_animation_to_speed,
   one_play_sound,
   one_start_loop_sound_normal,
   one_start_loop_sound_attack,
   one_start_loop_sound_hold,
   one_start_loop_sound_down,
   one_update_loop_sound,
   one_stop_loop_sound. */

#endif
