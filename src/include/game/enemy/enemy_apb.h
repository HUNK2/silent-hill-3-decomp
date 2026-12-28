#ifndef SH3_GAME_ENEMY_ENEMY_APB_H
#define SH3_GAME_ENEMY_ENEMY_APB_H

#include "character.h"

/* Functions of game/enemy/enemy_apb.c. */
int apb_can_attack_close(unsigned char *object0);
void apb_init(void *object);
void apb_update_easy(unsigned char *actor);
void apb_update_hard(unsigned char *actor);
void apb_init_target_position(unsigned char *object0);
void apb_update_sense_scale(unsigned char *object0);
void apb_update_timers(char *p);
void apb_run_action_easy(void *object);
void apb_run_action_normal(void *object);
void apb_run_action_hard(void *object);
int apb_is_near_lit_lamp(const float *position);
void apb_start_wander(int arg0);
int apb_is_player_melee_attack_near(Character *actor);
void apb_pick_attack(int arg0);
int apb_can_attack_mid(unsigned char *object0);
int apb_can_attack_lunge(unsigned char *object0);
int apb_can_attack_run_by(char *a0);
void apb_action_fall_forward(void *context);
void apb_set_recovery_action(unsigned char *arg0, unsigned arg1);
void apb_sync_walk_animation(int arg0);
void apb_sync_run_animation(int arg0);
void apb_start_loop_sound(unsigned short *p);
void apb_start_down_sound(unsigned short *p);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   apb_wander_walk,
   apb_action_pursue_easy,
   apb_action_charge_normal,
   apb_action_charge_hard,
   apb_resume_loop_sound,
   apb_suspend_loop_sound,
   apb_get_attack_source,
   apb_update_initial_animation,
   apb_update_normal,
   apb_handle_damage,
   apb_apply_damage,
   apb_check_death,
   apb_check_stagger,
   apb_pursue_after_hit,
   apb_add_knockdown_damage,
   apb_stop_movement,
   apb_set_knockback,
   apb_can_block_hit,
   apb_update_height,
   apb_update_center_point,
   apb_update_collision,
   apb_snap_to_floor,
   apb_notice_target,
   apb_action_stand,
   apb_action_wander_easy,
   apb_action_wander_normal,
   apb_action_wander_hard,
   apb_wander_run,
   apb_action_run_around_easy,
   apb_action_run_around_normal,
   apb_action_run_around_hard,
   apb_start_pursuit,
   apb_walk_to_target,
   apb_action_pursue_normal,
   apb_action_pursue_hard,
   apb_run_to_target,
   apb_action_charge_easy,
   apb_is_player_behind,
   apb_action_run_aside,
   apb_action_backstep,
   apb_action_block,
   apb_update_dark_timer,
   apb_action_wait_in_dark,
   apb_action_pause,
   apb_try_attack,
   apb_queue_close_attack,
   apb_action_attack_close,
   apb_queue_double_attack,
   apb_action_attack_double,
   apb_queue_mid_attack,
   apb_action_attack_mid,
   apb_queue_lunge_attack,
   apb_action_attack_lunge,
   apb_queue_run_by_attack_positive,
   apb_queue_run_by_attack_negative,
   apb_action_attack_run_by,
   apb_can_attack_from_floor,
   apb_queue_attack_face_up,
   apb_action_attack_face_up,
   apb_queue_attack_on_side,
   apb_action_attack_on_side,
   apb_action_run_off,
   apb_action_flinch,
   apb_action_flinch_again,
   apb_action_flinch_backward,
   apb_action_flinch_forward,
   apb_action_flinch_right,
   apb_action_flinch_left,
   apb_action_flinch_heavy,
   apb_action_collapse,
   apb_action_fall_backward,
   apb_action_lie_face_up,
   apb_action_lie_on_side,
   apb_action_get_up_face_up,
   apb_action_get_up_on_side,
   apb_action_down_hit_face_up,
   apb_action_down_hit_face_up_again,
   apb_action_down_hit_on_side,
   apb_action_down_hit_on_side_again,
   apb_action_lie_dying,
   apb_action_dying_hit_face_up,
   apb_action_dying_hit_on_side,
   apb_action_dead,
   apb_approach_speed,
   apb_brake_to_stop,
   apb_apply_velocity,
   apb_play_animation,
   apb_update_footsteps,
   apb_play_run_footsteps,
   apb_play_sound,
   apb_update_loop_sound,
   apb_stop_loop_sound. */

#endif
