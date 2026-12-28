/* cutscene/demo_camera: 0x0019bdb0 to 0x0019c150. The grouping is well supported. */

#include "game/cutscene/demo_camera.h"
#include "game/cutscene/cutscene_stream.h"

/* Geometric record conversion. Input lengths are scaled by 50 and angles converted to half radians. */
typedef struct { float x,y,z,u,v,w,unused,angle; } Key;
typedef struct {
    float a[3];
    float b[3];
    float c;
    float d;
} Data;

extern int debug_printf(int, ...);
extern unsigned long long float_to_double(float);
extern unsigned long long softfloat_multiply_double(unsigned long long,unsigned long long);
extern unsigned long long softfloat_divide_double(unsigned long long,unsigned long long);
extern float double_to_float(unsigned long long);
extern int atan(int);
extern unsigned long long tan(unsigned long long);
extern void demo_interpolate_vector(float *, float *, float *, float);
extern int camera_is_shot_continuous(float *,float *,float *,float *,float,float);
extern void cutscene_stream_get_frame_pair(int, Data **, Data **);
extern int cutscene_stream_get_four_keys(int, Key **, Key **, Key **, Key **);
extern unsigned char cutscene_camera_track_index_text[];
extern int cutscene_camera_track_index;
extern int cutscene_camera_track_index;
extern int cutscene_camera_shot_is_continuous;
extern int cutscene_camera_neighbour_shots_are_continuous;

int cutscene_camera_is_cut(void) { return (cutscene_camera_shot_is_continuous != 0) ^ 1; }

int cutscene_camera_is_near_cut(void) { return (cutscene_camera_neighbour_shots_are_continuous != 0) ^ 1; }

float cutscene_camera_angle_to_focal_double(float angle)
{
    unsigned long long tangent=tan(float_to_double(angle));
    unsigned long long scale=softfloat_multiply_double(0x3ffaac0840000000ull,tangent);
    scale=softfloat_divide_double(0x3ff0000000000000ull,scale);
    return double_to_float(scale);
}

float cutscene_camera_focal_to_angle_double(float scale0)
{
    extern int float_to_double(float);
    extern float double_to_float(int);
    int result0;
    int result2;

    result0 = float_to_double((1.0f / scale0));
    result2 = atan(result0);
    return double_to_float(result2);
}

void cutscene_camera_check_cut(void)
{
    Key *keys[4];
    float p[4][4], q[4][4], angles[4];
    int i;
    if (cutscene_stream_get_four_keys(cutscene_camera_track_index, &keys[0], &keys[1], &keys[2], &keys[3])) {
        for (i = 0; i < 4; ++i) {
            Key *k = keys[i];
            p[i][0] = 50.0f * k->x;
            p[i][1] = 50.0f * k->y;
            p[i][2] = 50.0f * k->z;
            q[i][0] = 50.0f * k->u;
            q[i][1] = 50.0f * k->v;
            q[i][2] = 50.0f * k->w;
            angles[i] = cutscene_camera_focal_to_angle_double(cutscene_camera_angle_to_focal_double(3.14159265f * k->angle / 180.0f / 2.0f));
        }
        cutscene_camera_neighbour_shots_are_continuous = camera_is_shot_continuous(p[0],p[1],q[0],q[1],angles[0],angles[1]) &
                     camera_is_shot_continuous(p[2],p[3],q[2],q[3],angles[2],angles[3]);
    } else {
        for (i = 1; i < 3; ++i) {
            Key *k = keys[i];
            p[i][0] = 50.0f * k->x;
            p[i][1] = 50.0f * k->y;
            p[i][2] = 50.0f * k->z;
            q[i][0] = 50.0f * k->u;
            q[i][1] = 50.0f * k->v;
            q[i][2] = 50.0f * k->w;
            angles[i] = cutscene_camera_focal_to_angle_double(cutscene_camera_angle_to_focal_double(3.14159265f * k->angle / 180.0f / 2.0f));
        }
        cutscene_camera_neighbour_shots_are_continuous = 0;
    }
    cutscene_camera_shot_is_continuous = camera_is_shot_continuous(p[1],p[2],q[1],q[2],angles[1],angles[2]);
}

void cutscene_camera_find_track(void)
{
    int uVar1;

    uVar1 = cutscene_stream_find_track((void *)3, 0, 0);
    cutscene_camera_track_index = (int)uVar1;
    debug_printf((int)cutscene_camera_track_index_text,cutscene_camera_track_index);
}

static inline void copyVec(volatile float *destination, const volatile float *source)
{
    destination[0] = source[0];
    destination[1] = source[1];
    destination[2] = source[2];
}
void cutscene_camera_get(float *a0, float *a1, float *a2, float *a3) {
    Data *d1;
    Data *d2;
    float t;
    float inv;

    cutscene_stream_get_frame_pair(cutscene_camera_track_index, &d1, &d2);
    t = cutscene_stream_get_fraction();
    if (t < 0.01f) {
        copyVec(a0, d1->a);
        copyVec(a1, d1->b);
        *a2 = d1->c;
        *a3 = d1->d;
        return;
    }
    if (cutscene_stream_is_at_cut() != 0) {
        t = 1.0f;
    }
    inv = 1.0f - t;
    demo_interpolate_vector(a0, d1->a, d2->a, t);
    demo_interpolate_vector(a1, d1->b, d2->b, t);
    *a2 = d1->c * inv + d2->c * t;
    *a3 = d1->d * inv + d2->d * t;
}
