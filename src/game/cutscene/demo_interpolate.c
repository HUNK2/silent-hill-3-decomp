/* cutscene/demo_interpolate: 0x0019c640 to 0x0019c940. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/cutscene/demo_interpolate.h"


typedef struct {
    float values[3];
} Vec3View;
typedef struct {
    Vec3View xyz;
    float w;
} Vec4_19c940;

extern void math_quaternion_to_rotation_columns(void *, void *);
extern void math_quaternion_from_matrix(void *, void *);
extern void math_quaternion_blend(void *, void *, void *, float);
extern void math_vector_wrap_angles(Vec4 *);
extern void math_angles_to_matrix(void *, void *);
extern void math_spline_catmull_rom(void *, const Vec3View *, float);

void cutscene_blend_angles_quaternion(void *arg0, void *arg1, void *arg2, float arg3) {
    unsigned char m0[0x40];
    unsigned char m1[0x40];
    unsigned char q0[0x10];
    unsigned char q1[0x10];
    math_angles_to_matrix(m0, arg1);
    math_angles_to_matrix(m1, arg2);
    math_quaternion_from_matrix(q0, m0);
    math_quaternion_from_matrix(q1, m1);
    math_quaternion_blend(q0, q0, q1, arg3);
    math_quaternion_to_rotation_columns(arg0, q0);
}

static inline void copy_angles(Vec4 *out, const Vec3 *angles)
{
    out->y = angles->y;
    out->z = angles->z;
}
int cutscene_blend_angles(Vec4 *out, const Vec3 *from, const Vec3 *to, float fraction)
{
    Vec4 delta, base, difference;
    Vec4 *input, *basis;

    delta.x = to->x;
    copy_angles(input = &delta, to);
    base.x = from->x;
    copy_angles(basis = &base, from);
    sh3_vu_sub4(input, input, basis);
    sh3_vec_abs4(input, &difference);
    if (!(difference.x + difference.z <= 0.7853981852531433f)) {
        math_vector_wrap_angles(input);
        sh3_vu_scale4(&delta, &delta, fraction);
        sh3_vu_add4(out, &base, &delta);
        math_vector_wrap_angles(out);
        return 0;
    } else {
        math_vector_wrap_angles(input);
        sh3_vu_scale4(&delta, &delta, fraction);
        sh3_vu_add4(out, &base, &delta);
        math_vector_wrap_angles(out);
        return 1;
    }
}

int cutscene_blend_angles_if_small(Vec4 *out, const Vec4 *start, Vec4 *end, float weight)
{
    Vec4 difference __attribute__((aligned(16)));
    Vec4 *delta;

    sh3_vu_sub4(delta = &difference, end, start);
    sh3_vec_abs4(delta, delta);
    if (!(difference.x + difference.z <= 1.57079637f))
        return 0;

    sh3_vu_sub4(end, end, start);
    math_vector_wrap_angles(end);
    sh3_vu_scale4(end, end, weight);
    sh3_vu_add4(out, start, end);
    math_vector_wrap_angles(out);
    return 1;
}

void demo_interpolate_vector(float *d,const float *a,const float *b,float t){float s=1.0f-t; d[0]=s*a[0]+t*b[0]; d[1]=s*a[1]+t*b[1]; d[2]=s*a[2]+t*b[2];}

static inline void copyVec(Vec3View *destination, const volatile Vec3View *source)
{
    volatile float *d = destination->values;
    const volatile float *s = source->values;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}
static inline Vec3View *copyFirst(Vec3View *destination, const volatile Vec3View *source)
{
    volatile float *d = destination->values;
    const volatile float *s = source->values;
    destination->values[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    return destination;
}
void cutscene_blend_position_curve(void *result, Vec3View *arg1, Vec3View *arg2, Vec3View *arg3, Vec3View *arg4, float t)
{
    Vec4_19c940 points[4];
    Vec3View *first = copyFirst(&points[0].xyz, arg1);
    copyVec(&points[1].xyz, arg2);
    copyVec(&points[2].xyz, arg3);
    copyVec(&points[3].xyz, arg4);
    math_spline_catmull_rom(result, first, t);
}
