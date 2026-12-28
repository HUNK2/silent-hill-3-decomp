#ifndef SH3_GAME_MATH_LERP_AND_QUATERNION_H
#define SH3_GAME_MATH_LERP_AND_QUATERNION_H

#include "vector.h"

/* Functions of game/math/lerp_and_quaternion.c. */
float math_lerp(float a, float b, float c);
void math_quaternion_from_vectors(Vector *out, const Vector *from, const Vector *to);
void math_matrix_from_quaternion(float *arg0, Vec4 *arg1);

#endif
