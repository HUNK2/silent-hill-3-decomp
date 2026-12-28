#ifndef SH3_GAME_MATH_QUATERNION_H
#define SH3_GAME_MATH_QUATERNION_H

#include "vector.h"

/* Functions of game/math/quaternion.c. */
void math_quaternion_to_rotation_columns(Vector *out, const Vector *quaternion);
void math_quaternion_from_matrix(float q[4], float m[4][4]);
void math_quaternion_blend(Vector *out, const Vector *left, const Vector *right, float t);

#endif
