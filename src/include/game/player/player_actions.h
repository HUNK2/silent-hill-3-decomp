#ifndef SH3_GAME_PLAYER_PLAYER_ACTIONS_H
#define SH3_GAME_PLAYER_PLAYER_ACTIONS_H

#include "character.h"
#include "vector.h"

/* Functions of game/player/player_actions.c. */
void player_align_to_attacker(Vec3 *a0, int a1, float f12);
void player_slide_from_knockback(Character *obj, int threshold);
void player_turn_toward_angle(float arg0);
void player_scale_move_animation(void);
void player_slow_on_slope(float *a0, float *a1);
void player_slow_in_water(void);
int player_struggle_free(void);
void player_stop_movement(void *arg0);
void player_face_look_point(void);
void player_face_look_target(void);
void player_face_battle_target(int flag);
void player_choose_upper_action(void *obj);
void player_match_lower_to_upper_action(void *actor);
void player_cycle_target_buttons(void);
void player_cycle_target_directions(void);
void player_lower_idle(void *a0);
void player_upper_idle(void *object);
void player_lower_long_idle(int unused1);
void player_upper_long_idle(int unused1);
void player_lower_look(void *a0);
void player_upper_look(int unused1);
void player_upper_look_end(int unused1);
void player_lower_tired_idle(void *obj);
void player_upper_tired_idle(int unused1);
void player_lower_turn(Character *actor);
void player_upper_turn(int arg0);
void player_update_aim_target(void *a0);
void player_lower_ready_weapon(void *a0);
void player_upper_ready_weapon(void *a0);
void player_upper_aim(int arg0);
void player_lower_put_down_weapon(void *unused1);
void player_upper_put_down_weapon(void *unused1);
void player_lower_sidestep(Character *actor, int direction);
void player_lower_run_sideways(Character *actor, int direction);
void player_lower_armed_sidestep(Character *actor, int direction);
void player_lower_armed_sidestep_camera(Character *actor, int unused2);
void player_upper_armed_sidestep(void *a0, int unused2);
void player_lower_run_backward(void *unused1);
void player_upper_armed_backward(void *a0);
void player_upper_quick_turn(void *unused1, int unused2);
void player_upper_ledge_balance(int unused1);
void player_upper_ledge_recover(int unused1);
void player_lower_ledge_drop(Character *a);
void player_upper_ledge_drop(int unused1);
void player_fatal_fall_camera(Vector *target, int *target_id, Vector *position, int *mode, int *flags);
void player_lower_fatal_fall(Character *a);
void player_upper_fatal_fall(int unused1);
void player_lower_wall_hit_common(void *object, unsigned parameter, unsigned threshold);
void player_upper_wall_hit_front(int unused1);
void player_upper_wall_hit_right(int unused1);
void player_upper_wall_hit_left(int unused1);
void player_lower_damage(Character *a);
void player_upper_damage(void *unused1);
void player_lower_death(Character *a);
void player_upper_death(void *x);
void player_lower_attack(void *motion);
void player_upper_attack(void *actor);
void player_lower_guard_hit(char *a0);
void player_upper_guard_hit(int unused1);
void player_lower_place_bait(void *a0);
void player_upper_place_bait(int unused1);
void player_lower_event_action(Character *actor);
void player_upper_event_action(int unused1);
void player_upper_special_idle(int unused1);
void player_lower_guard_raise(void *a0);
void player_upper_guard_raise(int unused1);
void player_lower_guard_lower(void *unused1);
void player_upper_guard_lower(int unused1);
void player_lower_guard_hold(void *x);
void player_upper_guard_hold(void *unused1);
void player_lower_downed_attack(void *a0);
void player_upper_downed_attack(int unused1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   player_lower_look_end,
   player_lower_aim,
   player_upper_walk_forward,
   player_upper_sidestep,
   player_upper_run_common,
   player_upper_run_slow,
   player_upper_run,
   player_upper_run_fast,
   player_upper_run_sideways,
   player_upper_armed_forward,
   player_upper_walk_backward,
   player_upper_run_backward,
   player_lower_quick_turn,
   player_lower_ledge_balance,
   player_lower_ledge_recover,
   player_lower_wall_hit_front,
   player_lower_wall_hit_right,
   player_lower_wall_hit_left,
   player_lower_special_idle. */

#endif
