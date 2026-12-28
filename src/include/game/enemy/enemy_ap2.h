#ifndef SH3_GAME_ENEMY_ENEMY_AP2_H
#define SH3_GAME_ENEMY_ENEMY_AP2_H

/* Functions of game/enemy/enemy_ap2.c. */
void ap2_init(void *object);
int ap2_get_animation_lie_side(int arg0);
void ap2_update_sense_scale(char *p);
void ap2_update_timers(char *p);
void ap2_apply_damage(unsigned char *object0);
void ap2_run_action_low(void *object);
void ap2_run_action_mid(void *object);
void ap2_run_action_high(void *object);
void ap2_pick_walk_attack(int arg0);
void ap2_pick_run_attack(int arg0);
void ap2_queue_run_attack_1(int arg0);
int ap2_is_far_attack_in_range(unsigned char *object0);
void ap2_action_fall_shotgun_back(void *context);
int ap2_approach_speed(float *p, float goal);
void ap2_sync_walk_animation(int arg0);
void ap2_sync_run_animation(int arg0);
int ap2_play_sound(int sound, float volume, const void *position);
void ap2_start_loop_sound(unsigned short *p);
void ap2_start_down_sound(unsigned short *p);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   ap2_action_run_around_high,
   ap2_action_run_around_low,
   ap2_action_run_around_mid,
   ap2_update_run_around,
   ap2_action_pursue_walk,
   ap2_action_pursue_run,
   ap2_action_unused_rest,
   ap2_restore_dead,
   ap2_resume_loop_sound,
   ap2_suspend_loop_sound,
   ap2_get_attack_source,
   ap2_update_initial_animation,
   ap2_update_low,
   ap2_update_mid,
   ap2_update_high,
   ap2_handle_damage,
   ap2_check_death,
   ap2_check_stagger,
   ap2_pursue_after_hit,
   ap2_stop_movement,
   ap2_apply_knockback,
   ap2_can_block_hit,
   ap2_update_center_point,
   ap2_update_collision,
   ap2_snap_to_ground,
   ap2_notice_target,
   ap2_can_see_player,
   ap2_notices_flashlight,
   ap2_can_hear_sound,
   ap2_action_start,
   ap2_update_wander,
   ap2_action_wander_low,
   ap2_action_wander_mid,
   ap2_action_wander_high,
   ap2_start_pursuit,
   ap2_update_walk_to_target,
   ap2_action_block,
   ap2_try_attack,
   ap2_is_walk_attack_in_range,
   ap2_queue_walk_attack_1,
   ap2_action_walk_attack_1,
   ap2_queue_walk_attack_2,
   ap2_action_walk_attack_2,
   ap2_is_run_attack_in_range,
   ap2_action_run_attack_1,
   ap2_queue_run_attack_2,
   ap2_action_run_attack_2,
   ap2_queue_far_attack,
   ap2_action_far_attack,
   ap2_action_flinch,
   ap2_action_flinch_repeat,
   ap2_action_flinch_shotgun_front,
   ap2_action_flinch_shotgun_back,
   ap2_action_flinch_side_plus,
   ap2_action_flinch_side_minus,
   ap2_action_flinch_heavy,
   ap2_action_fall,
   ap2_action_fall_shotgun_front,
   ap2_action_fall_heavy,
   ap2_action_lie_1,
   ap2_action_lie_2,
   ap2_action_get_up_1,
   ap2_action_get_up_2,
   ap2_action_lying_hit_1,
   ap2_action_lying_hit_1_repeat,
   ap2_action_lying_hit_2,
   ap2_action_lying_hit_2_repeat,
   ap2_action_die,
   ap2_action_dying_hit_1,
   ap2_action_dying_hit_1_repeat,
   ap2_action_dying_hit_2,
   ap2_action_dying_hit_2_repeat,
   ap2_action_dead,
   ap2_brake_to_stop,
   ap2_apply_velocity,
   ap2_play_animation,
   ap2_update_walk_footsteps,
   ap2_update_run_footsteps,
   ap2_update_loop_sound,
   ap2_stop_loop_sound. */

#endif
