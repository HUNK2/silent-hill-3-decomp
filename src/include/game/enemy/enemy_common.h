#ifndef SH3_GAME_ENEMY_ENEMY_COMMON_H
#define SH3_GAME_ENEMY_ENEMY_COMMON_H

#include "vector.h"

/* Functions of game/enemy/enemy_common.c. */
float enemy_get_distance_to_player(const Vector *point);
float enemy_get_distance_to_player_xz(const Vector *point);
int enemy_test_ring_sector(const Vector *point, const Vector *origin, float heading, float halfAngle, float minDistance, float maxDistance);
int enemy_is_player_in_cone(const float *position, void *unused2, float angle, float arc, float range);
int enemy_can_see_player_in_ring(char *a0, char *a1, float f12, float f13, float f14, float f15);
int enemy_can_see_player(void *entity, void *query, float x, float y, float z);
void enemy_trace_line_no_bodies(char *arg0, char *arg1, char *arg2, char *arg3);
float enemy_trace_to_player_past_open_walls(void *object, const Vector *position);
float enemy_trace_to_player_no_bodies(void *object, const Vector *position);
int enemy_is_perfume_used(void);
int enemy_is_sense_reduced(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   enemy_clear_hit_result,
   enemy_set_flags,
   enemy_clear_flags,
   enemy_turn_toward_angle,
   enemy_save_previous_transform,
   enemy_submit_body_collision,
   enemy_get_angle_to_player,
   enemy_test_sector,
   enemy_can_see_player_past_open_walls,
   enemy_can_see_player_unobstructed,
   enemy_set_state,
   enemy_set_action,
   enemy_trace_line,
   enemy_get_trace_distance,
   enemy_trace_to_player,
   enemy_offset_target_from_walls,
   enemy_find_detour_by_angle,
   enemy_find_detour_by_angle_solid,
   enemy_find_detour_along_wall,
   enemy_find_detour_eight_way,
   enemy_find_detour_eight_way_fly,
   enemy_get_sense_scale,
   enemy_notices_flashlight. */

#endif
