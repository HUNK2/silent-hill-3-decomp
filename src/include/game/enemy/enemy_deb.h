#ifndef SH3_GAME_ENEMY_ENEMY_DEB_H
#define SH3_GAME_ENEMY_ENEMY_DEB_H

#include "character.h"
#include "vector.h"

/* Functions of game/enemy/enemy_deb.c. */
void deb_resume_none(void *unused1, int unused2);
int deb_is_room_lit(void);
void deb_clear_alert(unsigned char *object0);
void deb_clear_shared_flag_6(void *x);
void deb_update_center_point(Character *pose, float height);
void deb_body_collision_callback(void);
int deb_is_on_screen(const Vector *center);
void deb_action_start(void *a);
void deb_action_idle(void *p);
void deb_action_none(void);
void deb_play_animation(char *p, int id, int loop);
void deb_match_animation_to_speed(char *p, float rate);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   deb_init,
   deb_get_attack_source,
   deb_update_initial_animation,
   deb_restore_dead,
   deb_suspend_loop_sound,
   deb_update,
   deb_update_alert,
   deb_set_alert,
   deb_lower_alert,
   deb_set_alert_hurt,
   deb_update_collision,
   deb_update_collision_offset,
   deb_snap_to_ground,
   deb_is_player_near,
   deb_can_hear_noise,
   deb_action_wander,
   deb_action_pursue,
   deb_action_go_to_bait,
   deb_action_eat_bait,
   deb_action_attack_long,
   deb_action_attack_short,
   deb_action_attack_from_behind,
   deb_action_attack_turning,
   deb_action_attack_while_down,
   deb_action_flinch_front,
   deb_action_flinch_back,
   deb_action_flinch_rapid_front,
   deb_action_flinch_rapid_back,
   deb_action_flinch_shotgun_front,
   deb_action_flinch_shotgun_back,
   deb_action_flinch_side_minus,
   deb_action_flinch_side_plus,
   deb_action_flinch_heavy,
   deb_action_fall,
   deb_action_fall_shotgun_front,
   deb_action_fall_shotgun_back,
   deb_action_fall_heavy,
   deb_action_change_lying_pose_unused,
   deb_action_lie_1,
   deb_action_lie_2,
   deb_action_get_up_1,
   deb_action_get_up_2,
   deb_action_get_up_3,
   deb_action_lying_hit_1,
   deb_action_lying_hit_1_repeat,
   deb_action_lying_hit_2,
   deb_action_lying_hit_2_repeat,
   deb_action_lie_down,
   deb_action_sleep_1,
   deb_action_sleep_2,
   deb_action_sleep_3,
   deb_action_die,
   deb_action_dead_hit_1,
   deb_action_dead_hit_2,
   deb_action_drop,
   deb_action_wander_after_attack,
   deb_apply_velocity,
   deb_move_local,
   deb_spawn_blood,
   deb_check_stagger,
   deb_update_sound,
   deb_play_costume_wake_sound. */

#endif
