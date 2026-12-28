#ifndef SH3_GAME_ENEMY_ENEMY_BHR_H
#define SH3_GAME_ENEMY_ENEMY_BHR_H

#include "basic.h"
#include "vector.h"

/* Functions of game/enemy/enemy_bhr.c. */
void bhr_resume_none(unsigned char *unused1, unsigned short unused2);
int bhr_is_area_lit(void);
void bhr_clear_alert(unsigned char *object0);
void bhr_set_alert(u8 *a0);
void bhr_body_callback(void);
int bhr_is_on_screen(const Vec4 *center);
void bhr_action_start(void *p);
void bhr_play_animation(char *p, int id, int loop);
void bhr_set_walk_animation_speed(char *p, float rate);
int bhr_is_player_weapon_ranged(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   bhr_action_stagger_right,
   bhr_action_stagger_heavy,
   bhr_action_pursue,
   bhr_choose_attack_gun_form,
   bhr_action_draw_burst_gun,
   bhr_init,
   bhr_get_attack_ray,
   bhr_model_update,
   bhr_suspend_loop_sound,
   bhr_update,
   bhr_update_alert,
   bhr_set_alert_noticed,
   bhr_set_alert_hurt,
   bhr_clear_shared_flag_6,
   bhr_update_center_point,
   bhr_update_collision,
   bhr_update_collision_offset,
   bhr_is_player_close,
   bhr_can_hear_sound,
   bhr_action_init,
   bhr_action_wander,
   bhr_choose_attack_short_reach,
   bhr_choose_attack_long_reach,
   bhr_action_attack_long_reach,
   bhr_action_attack_short_reach,
   bhr_action_fire_shot,
   bhr_action_attack_gun_close,
   bhr_action_fire_burst,
   bhr_action_draw_gun,
   bhr_action_aim_gun,
   bhr_action_reload_gun,
   bhr_action_lower_gun,
   bhr_handle_damage,
   bhr_action_aim_burst_gun,
   bhr_action_reload_burst_gun,
   bhr_action_lower_burst_gun,
   bhr_action_flinch,
   bhr_action_flinch_step_back,
   bhr_action_stagger_backward,
   bhr_action_stagger_forward,
   bhr_action_stagger_left,
   bhr_action_fall_forward,
   bhr_action_fall_backward,
   bhr_action_fall_forward_stagger,
   bhr_action_fall_left,
   bhr_action_fall_right,
   bhr_action_fall_heavy,
   bhr_action_down_face_up,
   bhr_action_down_face_down,
   bhr_action_get_up_face_up,
   bhr_action_get_up_face_down,
   bhr_action_next_form,
   bhr_action_guard,
   bhr_action_guard_break,
   bhr_action_sink_and_rise,
   bhr_action_down_hit_face_up,
   bhr_action_down_hit_face_up_again,
   bhr_action_down_hit_face_down,
   bhr_action_down_hit_face_down_again,
   bhr_action_run_about,
   bhr_apply_velocity,
   bhr_move_local,
   bhr_request_blood_hit,
   bhr_check_stagger,
   bhr_action_die,
   bhr_trace_shot_line,
   bhr_init_health,
   bhr_check_guard,
   bhr_update_sounds. */

#endif
