#ifndef SH3_GAME_MATH_PLANE_SLICE_H
#define SH3_GAME_MATH_PLANE_SLICE_H

#include "vector.h"

/* Functions of game/math/plane_slice.c. */
int math_plane_slice_solid(char *arg0, int arg1, char *arg2, int arg3, char *arg4);
int math_plane_cut_edge(Vector *out, const Vector *plane, const Vector *first, const Vector *second);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   math_plane_slice_reset,
   math_plane_slice_walk. */

#endif
