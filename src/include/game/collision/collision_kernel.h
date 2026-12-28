#ifndef SH3_GAME_COLLISION_COLLISION_KERNEL_H
#define SH3_GAME_COLLISION_COLLISION_KERNEL_H

#include "vector.h"

/* Functions of game/collision/collision_kernel.c. */
float angle_difference(float a, float b);
int collision_line_intersect_plane(void *context, const Vector *plane, const Vector *origin, Vector *direction, Vector *point);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   collision_point_in_polygon,
   collision_point_edge_side. */

#endif
