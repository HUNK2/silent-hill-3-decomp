#ifndef SH3_GAME_ENEMY_ENEMY_NSE_H
#define SH3_GAME_ENEMY_ENEMY_NSE_H

#include "vector.h"

/* Functions of game/enemy/enemy_nse.c. */
void nse_resume_none(void *unused1, unsigned short unused2);
void nse_suspend(void *arg0);
int nse_is_room_lit(void);
void nse_update(void *object);
void nse_clear_alert(unsigned char *object0);
void nse_collision_callback_none(void);
int nse_is_on_screen(const Vector *center);
void nse_action_start(int arg0);
void nse_action_start_wandering(void *p);
void nse_action_none(void);
int nse_is_player_weapon_ranged(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   nse_action_melee_attack,
   nse_action_stagger_forward,
   nse_action_stagger_left,
   nse_action_wander_before_pursuit,
   nse_init,
   nse_get_attack_point,
   nse_start_initial_animation,
   nse_restore_dead,
   nse_update_alert,
   nse_set_alert,
   nse_lower_alert,
   nse_set_alert_hurt,
   nse_clear_shared_flag_6,
   nse_update_center_point,
   nse_update_collision,
   nse_update_collision_offset,
   nse_update_floor,
   nse_is_player_near,
   nse_can_hear_sound,
   nse_action_wander,
   nse_action_pursue,
   nse_action_raise_gun,
   nse_action_aim_gun,
   nse_action_lower_gun,
   nse_try_melee_attack,
   nse_try_gun_attack,
   nse_action_lunge_attack,
   nse_action_gun_melee_attack,
   nse_action_fire_gun,
   nse_action_flinch_front,
   nse_action_flinch_back,
   nse_action_flinch_front_rapid,
   nse_action_flinch_back_rapid,
   nse_action_stagger_backward,
   nse_action_stagger_right,
   nse_action_stagger_heavy,
   nse_action_collapse,
   nse_action_knockdown_backward,
   nse_action_knockdown_forward,
   nse_action_collapse_forward,
   nse_action_lie_face_up,
   nse_action_lie_face_down,
   nse_get_lying_heading,
   nse_is_blocked_ahead,
   nse_action_get_up_face_up,
   nse_action_get_up_face_down,
   nse_action_hit_face_up,
   nse_handle_damage,
   nse_action_hit_face_up_rapid,
   nse_action_hit_face_down,
   nse_action_hit_face_down_rapid,
   nse_action_dead,
   nse_action_corpse_hit_face_up,
   nse_action_corpse_hit_face_down,
   nse_action_fall,
   nse_action_scripted_scene,
   nse_apply_velocity,
   nse_play_animation,
   nse_set_walk_animation_speed,
   nse_move_local,
   nse_show_hit_blood,
   nse_check_stagger,
   nse_update_sounds. */

#endif
