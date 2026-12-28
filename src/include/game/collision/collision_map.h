#ifndef SH3_GAME_COLLISION_COLLISION_MAP_H
#define SH3_GAME_COLLISION_COLLISION_MAP_H

#include "vector.h"

/* Functions of game/collision/collision_map.c. */
int collision_segment_overlaps_quad_xz(const Vector *polygon, const Vector *begin, const Vector *end);
int collision_segments_cross_xz(const float *a, const float *b, const float *c, const float *d);
void collision_ray_test_floor_solid(char *arg0, int arg1, char *arg2, char *arg3);
void collision_ray_test_walls(char *arg0, char *arg1, char *arg2);
unsigned char collision_room_allows_body_offsets(void);
int collision_ray_passes_through(int a0, int a1);
int collision_body_overlaps_any(char *id, const char *input);
void collision_map_set_data(int x, int i);
int collision_map_is_loaded_at(const float position[4]);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   collision_map_get_cells_on_segment,
   collision_map_get_subcells_on_segment,
   collision_map_get_whole_cells_on_segment,
   collision_map_get_cells_near,
   collision_map_get_whole_cells_near,
   collision_ray_test,
   collision_ray_test_all,
   collision_ray_test_floor,
   collision_ray_test_sphere_bodies,
   collision_sphere_test,
   collision_ray_test_cylinders,
   collision_ray_test_bodies,
   collision_sphere_test_bodies,
   collision_sphere_test_mesh,
   collision_sphere_test_cylinders,
   collision_sphere_test_dynamic_walls,
   collision_sphere_test_dynamic_floors,
   collision_sphere_test_dynamic_extra. */

#endif
