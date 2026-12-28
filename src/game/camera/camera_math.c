/* camera/camera_math: 0x001c0f40 to 0x001c1800. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-length-v1.h"
#include "ps2-helpers/ee-transpose-v1.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "ps2-helpers/vu-xyz-v1.h"
#include "game/camera/camera_math.h"
#include "game/main/frame_time.h"

typedef struct { float element[16]; } MatrixView;
typedef float Matrix_1c1690[4][4] __attribute__((aligned(16)));

extern float math_wrap_angle(float);
extern float math_vector_heading(const void *);
extern float math_atan2_xy(float, float);
extern float math_sin(float);
extern float math_cos(float);
extern void math_heading_to_vector(float *, float);
extern void math_matrix_rotate_x(MatrixView *,const MatrixView *,float);
extern void math_matrix_rotate_y(MatrixView *,const MatrixView *,float);
extern void math_matrix_rotate_z(MatrixView *,const MatrixView *,float);
extern float sqrtf(float);

void camera_steer_velocity(Vector *motion, const Vector *start, const Vector *end,
                  float minimum, float acceleration, float limit,
                  float resistance, float dead_zone)
{
    Vector axis, displacement;
    float heading, impulse, magnitude, excess, allowed;

    heading = math_atan2_xy(end->v[2] - start->v[2],
                           end->v[0] - start->v[0]);
    math_heading_to_vector(axis.v, heading);
    math_vector_heading(motion->v);
    impulse = acceleration * frame_get_seconds();
    motion->v[0] += impulse * axis.v[0];
    motion->v[2] += impulse * axis.v[2];
    magnitude = sh3_length_xz(motion->v);
    if (!(magnitude <= limit)) {
        float axis_x, axis_z;
        float motion_heading = math_vector_heading(motion->v);
        axis_x = math_sin(motion_heading);
        excess = magnitude - limit;
        motion->v[0] -= excess * axis_x;
        axis_z = excess * math_cos(motion_heading);
        motion->v[2] -= axis_z;
    }
    sh3_xyz_sub(&displacement, end, start);
    heading = math_vector_heading(displacement.v);
    allowed = resistance * (sh3_length_xz(displacement.v) - minimum);
    allowed = sh3_fpu_max(allowed, 0.0f);
    camera_limit_velocity_along(motion->v, allowed, heading);
    camera_damp_sideways_velocity(motion->v, dead_zone * frame_get_seconds(), allowed / 2.0f,
                 heading);
}

void camera_limit_velocity_along(float *v, float limit, float angle)
{
    float axis[4];
    float excess;
    math_heading_to_vector(axis, angle);
    excess = v[0] * axis[0] + v[2] * axis[2] - limit;
    if (excess > 0.0f) {
        v[0] -= excess * axis[0];
        v[2] -= excess * axis[2];
    }
}

 /* cosine */

static inline float clamp(float value, float low, float high)
{
    return value < low ? low : value > high ? high : value;
}
/* Limits the vector's component along the given heading. */
void camera_damp_sideways_velocity(float *vector, float deadzone, float limit, float angle)
{
    float direction = 1.5707964f + angle;
    float projection = vector[0] * math_sin(direction)
                     + vector[2] * math_cos(direction);
    float result = clamp(projection, -limit, limit);

    if (result > deadzone)
        result -= deadzone;
    else if (result < -deadzone)
        result += deadzone;
    else
        result = 0.0f;

    vector[0] += (result - projection) * math_sin(direction);
    vector[2] += (result - projection) * math_cos(direction);
}

static inline float clampRange(float value, float low, float high)
{
    return value < low ? low : (value > high ? high : value);
}
float camera_step_velocity(float center, float before, float after,
                   float response, float limit, float rate)
{
    float delta = after - before;
    float value, bound;

    if (delta >= 0.0f)
        value = center + response * frame_get_seconds();
    else
        value = center - response * frame_get_seconds();
    value = clampRange(value, -limit, limit);
    bound = rate * __s_abs(delta);
    return delta >= 0.0f ? sh3_fpu_min(value, bound) : sh3_fpu_max(value, -bound);
}

float camera_step_angle_velocity(float arg0,float arg1,float arg2,float arg3,float arg4,float arg5)
{
    float fVar1;

    fVar1 = math_wrap_angle(arg2 - arg1);
    fVar1 = camera_step_velocity(arg0,0.0f,fVar1 / 3.1415927f,arg3,arg4,arg5);
    return fVar1;
}

void camera_angles_to_vector(float scale, float *output, const float *angles)
{
    float horizontal = scale * math_cos(angles[0]);
    output[1] = -scale * math_sin(angles[0]);
    output[0] = horizontal * math_sin(angles[1]);
    output[2] = horizontal * math_cos(angles[1]);
}

float camera_vector_to_angles(Vec3 *angles, Vec3 *input)
{
    float length = sh3_length_xyz(&input->x);
    float horizontal = sh3_length_xz(&input->x);
    angles->x = math_atan2_xy(horizontal, -input->y);
    angles->y = math_vector_heading(input);
    angles->z = 0.0f;
    return length;
}

#pragma divbyzerocheck on
int math_interpolate_table(int *tbl, int n, int x, int x0, int x1) {
    int step;
    int idx;
    int rem;
    if (x >= x1) {
        return tbl[n - 1];
    }
    if (x < x0) {
        return tbl[0];
    }
    step = (x1 - x0) / (n - 1);
    idx = (x - x0) / step;
    if (idx >= n - 1) {
        return tbl[n - 1];
    }
    if (idx < 0) {
        return tbl[0];
    }
    rem = (x - x0) % step;
    return (tbl[idx + 1] * rem + tbl[idx] * (step - rem)) / step;
}
#pragma divbyzerocheck reset

void camera_rotate_matrix_by_angles(const float *angles,MatrixView *m)
{
    math_matrix_rotate_z(m,m,angles[2]);
    math_matrix_rotate_x(m,m,angles[0]);
    math_matrix_rotate_y(m,m,angles[1]);
}

void camera_matrix_to_angles(float *angles, Matrix_1c1690 *matrix)
{
    float y, z, x, pitch;

    sh3_transpose4(matrix, matrix);
    y = (*matrix)[1][2];
    x = (*matrix)[0][2];
    z = (*matrix)[2][2];
    pitch = math_atan2_xy(sh3_unary_sqrt(x * x + z * z), -y);
    angles[0] = pitch;
    if (1.5707963267948966f == pitch) {
        angles[2] = 0.0f;
        angles[1] = math_atan2_xy((*matrix)[2][1], (*matrix)[0][1]);
    } else if (-1.5707963267948966f == pitch) {
        angles[2] = 0.0f;
        x = (*matrix)[2][1];
        y = (*matrix)[0][1];
        angles[1] = math_atan2_xy(-x, -y);
    } else {
        angles[2] = math_atan2_xy((*matrix)[1][1], (*matrix)[1][0]);
        angles[1] = math_atan2_xy((*matrix)[2][2], (*matrix)[0][2]);
    }
    sh3_transpose4(matrix, matrix);
}

 float math_length_xyz(float a,float b,float c) { return sqrtf(a*a+b*b+c*c); }
