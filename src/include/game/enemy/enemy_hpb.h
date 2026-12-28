#ifndef SH3_GAME_ENEMY_ENEMY_HPB_H
#define SH3_GAME_ENEMY_ENEMY_HPB_H

/* Functions of game/enemy/enemy_hpb.c. */
const void *hpb_get_parameters(void);
void hpb_clear_alert(unsigned char *object0);
void hpb_clear_shared_flag_6(void *x);
void hpb_body_callback(void);
void hpb_action_start(void *a);
void hpb_action_none_3(void);
void hpb_action_none_1(void);
void hpb_action_none_2(void);
void hpb_apply_velocity(char *p);
void hpb_play_animation(char *p, int id, int repeat);
int hpb_debug_is_button_on(int arg0);
int hpb_play_sound(int sound, float volume, const void *position);
void hpb_stop_loop_sound(char *p);
void hpb_suspend_loop_sound(char *p);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   hpb_action_idle,
   hpb_action_stance2_idle,
   hpb_action_wander,
   hpb_action_stance2_wander,
   hpb_action_chase,
   hpb_action_stance2_chase,
   hpb_init,
   hpb_get_attack_ray,
   hpb_apply_pending_action,
   hpb_choose_action_after_attack,
   hpb_update_initial_animation,
   hpb_update,
   hpb_update_alert,
   hpb_set_alert_noticed,
   hpb_lower_alert,
   hpb_action_stance2_retreat,
   hpb_handle_damage,
   hpb_update_height,
   hpb_update_center_point,
   hpb_update_collision,
   hpb_check_drop,
   hpb_action_wait_then_wander,
   hpb_action_counter_wait,
   hpb_action_watch,
   hpb_action_enter_stance2,
   hpb_action_leave_stance2,
   hpb_action_stance2_charge,
   hpb_action_swing_right_1,
   hpb_action_swing_left_1,
   hpb_action_swing_right_2,
   hpb_action_swing_left_2,
   hpb_action_swing_right_3,
   hpb_action_swing_left_3,
   hpb_action_double_swing,
   hpb_action_stance2_swing,
   hpb_action_side_swing_right,
   hpb_action_side_swing_left,
   hpb_action_two_hand_wait,
   hpb_action_two_hand_attack,
   hpb_action_swing_right_4,
   hpb_action_flinch_front,
   hpb_action_flinch_back,
   hpb_action_flinch_shotgun_front,
   hpb_action_flinch_shotgun_back,
   hpb_action_flinch_side_plus,
   hpb_action_flinch_side_minus,
   hpb_action_flinch_heavy,
   hpb_action_flinch_rapid_front,
   hpb_action_flinch_rapid_back,
   hpb_action_stance2_fall,
   hpb_action_fall,
   hpb_action_fall_shotgun_front,
   hpb_action_fall_shotgun_back,
   hpb_action_fall_heavy,
   hpb_action_lie_1,
   hpb_action_lie_2,
   hpb_get_lying_heading,
   hpb_is_path_blocked,
   hpb_action_get_up_1,
   hpb_action_get_up_2,
   hpb_action_lying_hit_1,
   hpb_action_lying_hit_1_repeat,
   hpb_action_lying_hit_2,
   hpb_action_lying_hit_2_repeat,
   hpb_action_die,
   hpb_action_drop,
   hpb_is_player_nearby,
   hpb_start_loop_sound_stance2,
   hpb_start_loop_sound_down,
   hpb_update_wander_footsteps,
   hpb_update_chase_footsteps,
   hpb_update_loop_sound,
   hpb_resume_loop_sound. */

#endif
