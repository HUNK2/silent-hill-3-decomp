#ifndef SH3_GAME_ENEMY_ENEMY_SMB_H
#define SH3_GAME_ENEMY_ENEMY_SMB_H

/* Functions of game/enemy/enemy_smb.c. */
void smb_update_animation_pause(int arg0);
const void *smb_get_level_params(void);
void smb_update(unsigned char *arg0);
void smb_clear_alert(unsigned char *object0);
void smb_clear_shared_flag_6(void *object);
void smb_collision_callback(void);
void smb_action_start(void *p);
void smb_choose_action_after_attack(unsigned char *p, unsigned char *settings);
void smb_move_forward(char *p);
void smb_play_animation(char *p, int id, int repeat);
int smb_get_action(void);
int smb_get_sound_action_shake(void);
int smb_get_area_attack_shake(void);
int smb_play_sound(int id, float volume, void *position);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   smb_update_loop_sound,
   smb_init,
   smb_get_attack_ray,
   smb_start_animation_callback,
   smb_update_alert,
   smb_set_alert,
   smb_update_damage,
   smb_update_height,
   smb_update_center_point,
   smb_update_collision,
   smb_action_prepare_appear,
   smb_action_wait_to_appear,
   smb_action_idle_center,
   smb_choose_leave_action,
   smb_choose_next_action,
   smb_action_pause_then_idle,
   smb_action_withdraw,
   smb_action_settle,
   smb_action_play_idle_once,
   smb_action_leave_after_hits,
   smb_action_appear_advance,
   smb_action_cross_straight,
   smb_action_cross_one_row_a,
   smb_action_cross_two_rows_a,
   smb_action_cross_one_row_b,
   smb_action_cross_two_rows_b,
   smb_action_idle_left,
   smb_action_return_from_left,
   smb_action_attack_close_left,
   smb_action_idle_right,
   smb_action_return_from_right,
   smb_action_attack_close_right,
   smb_action_turn_left_to_right,
   smb_action_turn_right_to_left,
   smb_action_sound_and_shake,
   smb_update_attack_points,
   smb_queue_contact_attacks,
   smb_queue_follow_up_attacks,
   smb_queue_body_attacks,
   smb_action_attack_double_first,
   smb_action_attack_double_second,
   smb_action_attack_side_right_alt,
   smb_action_attack_side_right,
   smb_action_attack_side_left_alt,
   smb_action_attack_side_left,
   smb_action_attack_front_right_alt,
   smb_action_attack_front_right,
   smb_action_attack_front_left_alt,
   smb_action_attack_front_left,
   smb_action_area_attack_start,
   smb_action_area_attack,
   smb_action_attack_close_front,
   smb_action_follow_up_start,
   smb_action_follow_up_attack,
   smb_action_flinch_light_center,
   smb_action_flinch_light_right,
   smb_action_flinch_light_left,
   smb_action_flinch_heavy_center,
   smb_action_flinch_heavy_right,
   smb_action_flinch_heavy_left,
   smb_action_flinch_rapid_center,
   smb_action_flinch_rapid_left,
   smb_action_flinch_rapid_right,
   smb_action_die,
   smb_action_fall_to_floor,
   smb_start_loop_sound,
   smb_stop_loop_sound,
   smb_resume_loop_sound,
   smb_suspend_loop_sound. */

#endif
