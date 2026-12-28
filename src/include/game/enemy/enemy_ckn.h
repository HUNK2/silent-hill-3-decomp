#ifndef SH3_GAME_ENEMY_ENEMY_CKN_H
#define SH3_GAME_ENEMY_ENEMY_CKN_H

#include "character.h"

/* Functions of game/enemy/enemy_ckn.c. */
void ckn_resume_none(unsigned char *unused1, unsigned short unused2);
int ckn_is_area_lit(void);
void ckn_clear_alert(unsigned char *object0);
void ckn_update_center_point(Character *pose, float height);
void ckn_body_callback(void);
void ckn_action_start(void *a);
void ckn_action_none(void);
int ckn_is_player_weapon_ranged(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   ckn_handle_damage,
   ckn_action_pursue,
   ckn_update_sounds,
   ckn_update_sound_position,
   ckn_init,
   ckn_get_attack_origin,
   ckn_update_initial_animation,
   ckn_restore_dead,
   ckn_suspend_loop_sound,
   ckn_update,
   ckn_update_alert,
   ckn_set_alert,
   ckn_lower_alert,
   ckn_set_alert_hurt,
   ckn_clear_shared_flag_6,
   ckn_update_collision,
   ckn_update_collision_offset,
   ckn_update_ground,
   ckn_is_player_near,
   ckn_is_on_screen,
   ckn_can_hear_sound,
   ckn_action_begin_wander,
   ckn_action_wander,
   ckn_select_attack,
   ckn_action_go_to_bait,
   ckn_action_eat_bait,
   ckn_action_leap_attack,
   ckn_check_landing,
   ckn_action_attack,
   ckn_action_flinch_front,
   ckn_action_flinch_back,
   ckn_action_flinch_rapid_front,
   ckn_action_flinch_rapid_back,
   ckn_action_flinch_shotgun_front,
   ckn_action_flinch_shotgun_back,
   ckn_action_flinch_side_minus,
   ckn_action_flinch_side_plus,
   ckn_action_flinch_heavy,
   ckn_action_fall,
   ckn_action_fall_shotgun_front,
   ckn_action_fall_shotgun_back,
   ckn_action_fall_heavy,
   ckn_action_lie_1,
   ckn_action_lie_2,
   ckn_get_body_heading,
   ckn_is_blocked_ahead,
   ckn_action_get_up_1,
   ckn_action_get_up_2,
   ckn_action_lying_hit_1,
   ckn_action_lying_hit_1_repeat,
   ckn_action_lying_hit_2,
   ckn_action_lying_hit_2_repeat,
   ckn_action_die,
   ckn_action_dying_hit_1,
   ckn_action_dying_hit_2,
   ckn_action_drop,
   ckn_action_dodge,
   ckn_can_dodge,
   ckn_action_break_away,
   ckn_apply_velocity,
   ckn_play_animation,
   ckn_sync_animation_to_speed,
   ckn_move_local,
   ckn_spawn_blood,
   ckn_check_stagger,
   ckn_play_sound,
   ckn_stop_sound. */

#endif
