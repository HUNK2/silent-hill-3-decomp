#ifndef SH3_GAME_ENEMY_ENEMY_SHB_H
#define SH3_GAME_ENEMY_ENEMY_SHB_H

#include "vector.h"

/* Functions of game/enemy/enemy_shb.c. */
void shb_init(void *object);
void shb_update_timers(float *p);
void shb_add_provoke_damage(unsigned char *object0);
void shb_apply_damage(unsigned char *object0);
void shb_get_upper_joint_position(Vector *result, const void *record);
void shb_collision_callback(void);
int shb_update_walls_sinking(void *unused1, float x);
int shb_update_walls_rising(void *unused1, float x);
void shb_update_lower_center_point(int arg0);
void shb_update_upper_center_point(int arg0);
void shb_run_action_easy(unsigned short *p);
void shb_run_action_normal(unsigned short *p);
void shb_run_action_hard(unsigned short *p);
int shb_is_player_in_front(unsigned char *object0);
int shb_is_player_on_positive_side(int arg0);
void shb_start_upper_attack(unsigned char *arg0);
int shb_is_player_directly_ahead(void *arg);
int shb_is_player_strictly_on_positive_side(char *arg0);
int shb_is_player_in_positive_side_reach(char *object);
int shb_is_player_in_negative_side_reach(char *object);
void shb_play_animation(char *p, int id, int loop);
void shb_set_loop_sound_lower(unsigned short *p);
void shb_set_loop_sound_upper(unsigned short *p);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   shb_update_upper_collision,
   shb_restart_loop_sound_on_activate,
   shb_stop_sounds_on_deactivate,
   shb_get_attack_ray,
   shb_start_animation_callback,
   shb_update_easy,
   shb_update_normal,
   shb_update_hard,
   shb_handle_damage,
   shb_check_death,
   shb_check_provoked,
   shb_check_stagger,
   shb_get_lower_joint_position,
   shb_build_walls,
   shb_update_lower_collision,
   shb_blend_center_point_to_lower,
   shb_blend_center_point_to_upper,
   shb_action_lower_idle,
   shb_action_lower_recover,
   shb_action_rise,
   shb_action_rise_and_attack,
   shb_action_upper_idle,
   shb_action_sink,
   shb_action_sink_and_attack,
   shb_submit_lower_strike_attacks,
   shb_action_lower_strike,
   shb_action_lower_strike_hard,
   shb_spray_at_random_point,
   shb_action_lower_spray_positive,
   shb_action_lower_spray_positive_hard,
   shb_action_lower_spray_negative,
   shb_action_lower_spray_negative_hard,
   shb_submit_positive_attacks,
   shb_action_attack_positive_side,
   shb_submit_negative_attacks,
   shb_action_attack_negative_side,
   shb_submit_ahead_attack,
   shb_action_attack_ahead,
   shb_action_upper_spray_positive,
   shb_action_upper_spray_negative,
   shb_action_flinch,
   shb_action_flinch_rapid,
   shb_action_flinch_left,
   shb_action_flinch_right,
   shb_action_flinch_then_attack,
   shb_action_flinch_heavy_a,
   shb_action_flinch_heavy_b,
   shb_play_sound,
   shb_update_loop_sound,
   shb_stop_loop_sound. */

#endif
