#ifndef SH3_GAME_ENEMY_ENEMY_AID_H
#define SH3_GAME_ENEMY_ENEMY_AID_H

#include "basic.h"
#include "character.h"

/* Functions of game/enemy/enemy_aid.c. */
void aid_init(void *object);
int aid_get_animation_lie_side(int arg0);
void aid_resume_loop_sound(u8 *a0);
void aid_update_sense_scale(char *p);
void aid_clear_alert(unsigned char *object0);
void aid_pursue_after_hit(unsigned char *object0);
void aid_update_center_point(Character *pose, float height);
void aid_run_action_v0_low(void *object);
void aid_run_action_v0_mid(void *object);
void aid_run_action_v0_high(void *object);
void aid_run_action_v12_low(void *object);
void aid_run_action_v12_mid(void *object);
void aid_run_action_v12_high(void *object);
void aid_run_action_v4_low(void *object);
void aid_run_action_v4_mid(void *object);
void aid_run_action_v4_high(void *object);
int aid_can_see_player_near(unsigned char *object0);
int aid_can_attack_player(unsigned char *object0);
void aid_queue_short_attack(Character *arg0);
int aid_can_attack_player_far(unsigned char *object0);
void aid_queue_attack(Character *arg0);
int aid_can_attack_player_close(const Character *record);
void aid_sync_animation_to_speed(char *arg0);
int aid_play_sound(int id, float volume, float *position);
void aid_play_hurt_sound(char *arg0, void *position, float volume);
void aid_play_hurt_sound_alt(char *arg0, void *position, float volume);
void aid_play_death_sound(char *arg0, float volume, void *position);
void aid_start_loop_sound(unsigned short *p);
void aid_start_down_sound(unsigned short *p);
void aid_stop_loop_sound(char *p);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   aid_update_wander,
   aid_action_wander,
   aid_action_wander_v12,
   aid_action_pursue_v12,
   aid_update_pursue,
   aid_action_lie_1,
   aid_action_lie_2,
   aid_restore_dead,
   aid_suspend_loop_sound,
   aid_get_attack_source,
   aid_update_initial_animation,
   aid_update_corpse_animation,
   aid_update_v0_low,
   aid_update_v0_mid,
   aid_update_v0_high,
   aid_update_v1_low,
   aid_update_v1_mid,
   aid_update_v1_high,
   aid_update_corpse,
   aid_update_v4_low,
   aid_update_v4_mid,
   aid_update_v4_high,
   aid_update_v2_low,
   aid_update_v2_mid,
   aid_update_v2_high,
   aid_update_timers,
   aid_update_alert,
   aid_lower_alert,
   aid_handle_damage,
   aid_apply_damage,
   aid_check_death,
   aid_check_stagger,
   aid_release_shared_flags,
   aid_stop_movement,
   aid_apply_knockback,
   aid_set_variant_hit_flash,
   aid_add_variant_hit_flash,
   aid_update_collision,
   aid_snap_to_ground,
   aid_notice_target,
   aid_action_idle,
   aid_action_attack_short,
   aid_action_attack_long,
   aid_action_pursue,
   aid_action_attack_short_v12,
   aid_queue_long_attack,
   aid_action_attack_long_v12,
   aid_action_attack,
   aid_queue_double_attack,
   aid_action_attack_double,
   aid_action_flinch,
   aid_action_flinch_repeat,
   aid_action_flinch_shotgun_front,
   aid_action_flinch_shotgun_back,
   aid_action_flinch_side_plus,
   aid_action_flinch_side_minus,
   aid_action_flinch_heavy,
   aid_action_fall,
   aid_action_fall_shotgun_front,
   aid_action_fall_shotgun_back,
   aid_get_lying_move_angle,
   aid_is_path_ahead_blocked,
   aid_action_get_up_1,
   aid_action_get_up_2,
   aid_action_lying_hit_1,
   aid_action_lying_hit_1_repeat,
   aid_action_lying_hit_2,
   aid_action_lying_hit_2_repeat,
   aid_action_die,
   aid_action_dying_hit_1,
   aid_action_dying_hit_1_repeat,
   aid_action_dying_hit_2,
   aid_action_dying_hit_2_repeat,
   aid_action_dead,
   aid_action_start_v4,
   aid_approach_speed,
   aid_apply_velocity,
   aid_play_animation,
   aid_update_footstep_sound,
   aid_play_attack_sound,
   aid_update_loop_sound. */

#endif
