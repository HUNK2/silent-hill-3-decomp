/* math/lerp_and_quaternion: 0x002a2400 to 0x002a2520. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-spatial-v1.h"
#include "ps2-helpers/vu-cross-v1.h"
#include "game/math/lerp_and_quaternion.h"

extern void sceVu0ScaleVector(Vector *, const Vector *, float);
extern void sceVu0CopyVector(Vec4 *, Vec4 *);
extern Vec4 math_origin_position;
extern float sqrtf(float);

float math_lerp(float a,float b,float c) { return a*b+(1.0f-a)*c; }

void math_quaternion_from_vectors(Vector *out, const Vector *from, const Vector *to)
{
    Vector a, b;
    float dot, y, x, z, w, xy, zz, length;

    sh3_spatial_normalize3(from, &a);
    sh3_spatial_normalize3(to, &b);
    sh3_cross3(out, &a, &b);
    dot = sh3_fpu_dot3(a.v, b.v);
    *&out->v[3] = dot;
    dot += 1.0f;
    out->v[3] = dot;
    x = out->v[0];
    y = out->v[1];
    z = out->v[2];
    w = out->v[3];
    xy = x * x + y * y;
    zz = z * z;
    length = sqrtf((zz + xy) + w * w);
    sceVu0ScaleVector(out, out, 1.0f / length);
}

void math_matrix_from_quaternion(float *arg0, Vec4 *arg1) {
    float two = 2.0f;
    float one = 1.0f;
    arg0[0] = one - two * (arg1->y * arg1->y + arg1->z * arg1->z);
    arg0[1] = two * (arg1->x * arg1->y + arg1->z * arg1->w);
    arg0[2] = two * (arg1->x * arg1->z - arg1->y * arg1->w);
    arg0[3] = 0.0f;
    arg0[4] = two * (arg1->x * arg1->y - arg1->z * arg1->w);
    arg0[5] = one - two * (arg1->x * arg1->x + arg1->z * arg1->z);
    arg0[6] = two * (arg1->y * arg1->z + arg1->x * arg1->w);
    arg0[7] = 0.0f;
    arg0[8] = two * (arg1->x * arg1->z + arg1->y * arg1->w);
    arg0[9] = two * (arg1->y * arg1->z - arg1->x * arg1->w);
    arg0[10] = one - two * (arg1->x * arg1->x + arg1->y * arg1->y);
    arg0[11] = 0.0f;
    sceVu0CopyVector((Vec4 *)(arg0 + 12), &math_origin_position);
}
