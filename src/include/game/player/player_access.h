#ifndef SH3_GAME_PLAYER_PLAYER_ACCESS_H
#define SH3_GAME_PLAYER_PLAYER_ACCESS_H

/* Functions of game/player/player_access.c. */
void player_approach_run(float *pos);
void player_reset_water_state(void);
int player_is_view_button_held(void);
void player_get_speed(float *out);
void player_get_ground_height(float *p);
void player_get_head_pitch(float *p);
void player_get_head_yaw(float *p);
void *player_get_look_point_buffer(void);
int player_is_in_event_action(void);
int player_accepts_command_button(int a0);
int player_is_death_finished(void);
int player_is_dead(void);
void player_approach_stop(void);
void player_approach_walk(float *pos);
int player_try_finish_move_to_point(void);
int player_clear_move_to_point(void);
void player_set_weapon(int selection);
float player_get_wall_distance(void);
int player_mirror_can_reflect_light_never(void);
void player_get_position_xz(float *a, float *b);
void player_begin_cutscene(void);
void player_end_cutscene(void);
int player_is_in_combat_action(void);
int player_is_fall_prevented(void);
int player_is_combat_action_active(void);
void player_set_event_action(int arg0);
int player_request_event_action(int arg);
void *player_get_ladder_info(void);
void player_clear_event_action(void);
void player_cancel_event_by_input(void);
int player_is_event_action_done(void);
void player_force_death_finished(void);
void player_revive(void);
int player_is_in_death_action(void);
unsigned char player_get_death_scene_state(void);
int player_is_death_scene_finished(void);
int player_has_damage_reaction_ended(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   player_get_position,
   player_get_rotation,
   player_get_turn_speed,
   player_get_move_direction,
   player_set_position_and_yaw,
   player_move_to_point,
   player_set_supply_slot,
   player_get_weapon,
   player_get_facing_side,
   player_set_position_and_angles. */

#endif
