#ifndef SH3_GAME_CUTSCENE_DEMO_INTERPOLATE_H
#define SH3_GAME_CUTSCENE_DEMO_INTERPOLATE_H

#include "vector.h"

/* Functions of game/cutscene/demo_interpolate.c. */
void cutscene_blend_angles_quaternion(void *arg0, void *arg1, void *arg2, float arg3);
int cutscene_blend_angles(Vec4 *out, const Vec3 *from, const Vec3 *to, float fraction);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   cutscene_blend_angles_if_small,
   demo_interpolate_vector,
   cutscene_blend_position_curve. */

#endif
