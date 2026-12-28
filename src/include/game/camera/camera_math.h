#ifndef SH3_GAME_CAMERA_CAMERA_MATH_H
#define SH3_GAME_CAMERA_CAMERA_MATH_H

#include "vector.h"

/* Functions of game/camera/camera_math.c. */
void camera_steer_velocity(Vector *motion, const Vector *start, const Vector *end, float minimum, float acceleration, float limit, float resistance, float dead_zone);
void camera_limit_velocity_along(float *v, float limit, float angle);
void camera_damp_sideways_velocity(float *vector, float deadzone, float limit, float angle);
float camera_step_velocity(float center, float before, float after, float response, float limit, float rate);
float camera_step_angle_velocity(float arg0, float arg1, float arg2, float arg3, float arg4, float arg5);
float math_length_xyz(float a, float b, float c);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   camera_angles_to_vector,
   camera_vector_to_angles,
   math_interpolate_table,
   camera_rotate_matrix_by_angles,
   camera_matrix_to_angles. */

#endif
