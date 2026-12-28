#ifndef SH3_GAME_COLLISION_COLLISION_BODY_H
#define SH3_GAME_COLLISION_COLLISION_BODY_H

#include "vector.h"

/* Functions of game/collision/collision_body.c. */
void collision_init(void);
void collision_begin_frame(void);
void collision_body_update_all(void);
void collision_body_start_second_half(void);
int collision_body_is_pair_excluded(int first, int second);
void collision_add_dynamic_walls(char *v);
void collision_add_dynamic_floors(char *v);
void collision_body_resolve_all(void);
void collision_body_merge_push(float *a, const float *b);
void collision_body_push_from_walls(int index);
void collision_body_gather_dynamic_contacts(void *context, volatile int *n, int slot);
void collision_body_add_contact_push(Vec4 *total, const Vec4 *addend, int *count);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   collision_add_body,
   FUN_0019fd50,
   collision_body_find_by_owner,
   collision_body_gather_mesh_contacts,
   collision_body_resolve_contacts,
   collision_body_gather_cylinder_contacts,
   collision_body_snap_to_ground,
   collision_find_floor_edge,
   collision_find_floor_edge_dynamic,
   collision_find_floor_edge_polygon. */

#endif
