#ifndef SH3_GAME_ENEMY_ENEMY_FLY_H
#define SH3_GAME_ENEMY_ENEMY_FLY_H

/* Functions of game/enemy/enemy_fly.c. */
int fly_play_sound(int id, float volume, void *position);
void fly_play_hurt_sound(void *position, float volume);
void fly_play_hurt_sound_alt(char *position, float volume);
void fly_collision_callback(void);
void fly_action_start_ground(int arg0);
void fly_action_start_air(int arg0, int arg1);
void fly_action_none_9(void);
void fly_action_none_10(void);
void fly_apply_velocity(char *p);
void fly_play_animation(char *p, int id, int repeat);
void fly_update_animation_speed(int arg0, int arg1);
int fly_debug_is_pad_on(int arg0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   fly_handle_damage,
   fly_action_charge_far,
   fly_get_params,
   fly_init,
   fly_get_attack_ray,
   fly_update_initial_animation,
   fly_update,
   fly_start_loop_sound_ground,
   fly_start_loop_sound_air,
   fly_start_loop_sound_down,
   fly_resume_loop_sound,
   fly_suspend_loop_sound,
   fly_update_loop_sound,
   fly_stop_loop_sound,
   fly_clear_shared_flag_6,
   fly_update_height,
   fly_update_center_point,
   fly_update_collision,
   fly_follow_player_height,
   fly_snap_to_ground,
   fly_can_land,
   fly_has_landing_room,
   fly_get_ground_point,
   fly_action_idle_ground,
   fly_action_idle_air,
   fly_action_wander_ground,
   fly_action_wander_air,
   fly_action_wander_ground_unused,
   fly_action_pursue_ground,
   fly_action_pursue_air,
   fly_action_take_off,
   fly_action_land,
   fly_action_charge_near,
   fly_action_attack_air,
   fly_action_attack_ground_1,
   fly_action_attack_ground_2,
   fly_action_flinch_air,
   fly_action_flinch_air_alt,
   fly_action_flinch_air_rapid,
   fly_action_flinch_front,
   fly_action_flinch_front_strong,
   fly_action_flinch_back,
   fly_action_flinch_melee_1,
   fly_action_flinch_melee_2,
   fly_action_flinch_undirected,
   fly_action_flinch_rapid_front,
   fly_action_flinch_rapid_back,
   fly_action_twitch_dying,
   fly_action_knockdown,
   fly_action_knockdown_front,
   fly_action_knockdown_back,
   fly_action_knockdown_unused,
   fly_action_knockdown_air,
   fly_action_die_air,
   fly_action_down_fallen,
   fly_action_down_knocked,
   fly_get_body_heading,
   fly_action_get_up_fallen,
   fly_action_get_up_knocked,
   fly_action_down_hit_fallen,
   fly_action_down_rapid_hit_fallen,
   fly_action_down_hit_knocked,
   fly_action_down_rapid_hit_knocked,
   fly_action_die,
   fly_action_die_no_blood,
   fly_action_fall,
   fly_is_player_close,
   fly_restore_dead. */

#endif
