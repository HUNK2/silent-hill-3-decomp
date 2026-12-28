#ifndef SH3_GAME_PLAYER_PLAYER_BODY_UPDATE_H
#define SH3_GAME_PLAYER_PLAYER_BODY_UPDATE_H

#include "character.h"
#include "vector.h"

/* Functions of game/player/player_body_update.c. */
int player_update_foot_placement(void);
int player_get_leg_joint_angles(Vector *out, int room);
void player_reset_body_turns(void);
void player_probe_side_walls(Character *o);
void player_apply_foot_motion(Character *actor);
void player_body_collision_noop(void);
int player_has_body_collision(void);
void player_update_ground_and_collision(int arg0);
void player_probe_wall_ahead(Character *actor);
void player_handle_finished_actions(void);
void player_update_target_search_ranges(void *a0);
void player_update_after_actions(void *p);
void player_update_targets(void);
void player_select_battle_target(void);
void player_select_next_target(int arg0);
int player_is_guarding_hit(int unused1);
void player_set_room_class(void);
int player_lower_is_moving(void);
int player_is_ground_update_off(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   player_get_collision_shapes,
   player_smooth_collision_shapes,
   player_probe_ground,
   player_probe_foot_ground,
   player_update_ground,
   player_add_collision_body,
   player_update_before_actions. */

#endif
