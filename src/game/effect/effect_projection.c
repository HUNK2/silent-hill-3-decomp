/* effect/effect_projection: 0x00142500 to 0x00142de0. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "ps2-helpers/vu-screen-v1.h"
#include "game/effect/effect_projection.h"
#include "game/cutscene/cutscene_screen_effects.h"
#include "game/graphics/gs_display.h"
#include "game/lighting/flashlight.h"
#include "game/main/global_flags.h"
#include "game/stage/scene_environment.h"

typedef struct {
    float m[4][4];
} Mat;
typedef union {
    unsigned component[4];
    float axis[4];
    __int128 aligned;
} VectorView;
typedef struct { VectorView column[4]; } MatrixView;

typedef unsigned int Q __attribute__((mode(TI)));
typedef int q128 __attribute__((mode(TI)));
/* Inferred packed graphics register and value. */
typedef union { unsigned long long pair[2]; __int128 word; } Packet;

extern void sceVu0MulMatrix(float *,float *,float *);
extern float sceVu0InnerProduct(float *, float *);
extern void sceVu0Normalize(float *, float *);
extern void sceVu0TransposeMatrix(float*,float*);
extern void sceVu0SubVector(float *, float *, float *);
extern int sceVu0CopyMatrix(void *, void *);
extern void sceVu0UnitMatrix(void *);
extern q128 *gs_display_get_frame_reg(void);
extern int flashlight_get_scaled_light(Matrix *);
extern Q effect_default_test_register;
extern Mat effect_wide_clip_matrix;

static inline float screen_delta(float offset, float scale)
{
    return scale * offset / 2048.0f;
}
void effect_update_projection_matrices(void)
{
    extern float effect_projection_matrix[];
    extern float effect_clip_matrix[];
    if(global_flag_is_set(5) && cutscene_effect_get_scene()==65) {
        float p[16],v[16],s[16];
        float near=effect_get_near_distance(),far=effect_get_far_distance(),scale,x,y,adjust;
        effect_get_view_matrix((int)v);
        effect_get_screen_matrix((int)s);
        sceVu0UnitMatrix(p);
        {
            float ratio = scene_get_screen_distance()/1000.0f;
            float low = 1.0f, high = 3.5f;
            scale=sh3_fpu_min(sh3_fpu_max(ratio, low), high);
        }
        x=sh3_unary_abs(scene_get_screen_center_x()-2048.0f);
        p[0]=2.0f*s[0]/4080.0f + screen_delta(x, adjust=scale*scene_get_screen_scale_x());
        y=sh3_unary_abs(scene_get_screen_center_y()-2048.0f);
        p[5]=2.0f*s[5]/4080.0f + screen_delta(y, adjust=scale*scene_get_screen_scale_y());
        p[10]=(far+near)/(far-near);
        p[11]=1;
        p[14]=-2.0f*(far*near)/(far-near);
        p[15]=0;
        sceVu0CopyMatrix(effect_projection_matrix,p);
        sceVu0MulMatrix(effect_clip_matrix,p,v);
    } else {
        float p[16],v[16],s[16];
        float near=effect_get_near_distance(),far=effect_get_far_distance(), divisor, multiplier, x, y;
        effect_get_view_matrix((int)v);
        effect_get_screen_matrix((int)s);
        sceVu0UnitMatrix(p);
        divisor = 1024.0f;
        multiplier = 2.0f;
        x = multiplier * s[0];
        y = multiplier * s[5];
        p[0] = x / divisor;
        p[5] = y / divisor;
        p[10]=(far+near)/(far-near);
        p[11]=1;
        p[14]=-2.0f*(far*near)/(far-near);
        p[15]=0;
        sceVu0CopyMatrix(effect_projection_matrix,p);
        sceVu0MulMatrix(effect_clip_matrix,p,v);
    }
}

void effect_update_wide_clip_matrix(void) {
    Mat m0;
    Mat m1;
    Mat m2;
    float near_z = effect_get_near_distance();
    float far_z = effect_get_far_distance() - 200.0f;
    float x, y, multiplier, divisor;
    effect_get_view_matrix((int)&m1);
    effect_get_screen_matrix((int)&m2);
    sceVu0UnitMatrix(&m0);
    divisor = 1500.0f;
    multiplier = 2.0f;
    x = multiplier * m2.m[0][0];
    y = multiplier * m2.m[1][1];
    m0.m[0][0] = x / divisor;
    m0.m[1][1] = y / divisor;
    m0.m[2][2] = (far_z + near_z) / (far_z - near_z);
    m0.m[2][3] = 1.0f;
    m0.m[3][2] = (-2.0f * (far_z * near_z)) / (far_z - near_z);
    m0.m[3][3] = 0.0f;
    sceVu0MulMatrix((float *)&effect_wide_clip_matrix, (float *)&m0, (float *)&m1);
}

void effect_update_billboard_matrix(void){
    extern float effect_billboard_matrix[];float a[16],b[16];effect_get_view_matrix((int)a);a[12]=0;a[13]=0;a[14]=0;sceVu0TransposeMatrix(b,a);sceVu0CopyMatrix(effect_billboard_matrix,b);}

int effect_project_point(VectorView *out, float *reciprocal, const MatrixView *screen,
                const MatrixView *clip, const VectorView *point)
{
    int clipped = 0;
    unsigned flags;
    float q;

    sh3_screen_load(screen, clip);
    sh3_screen_point(point);
    sh3_screen_fixed(0);
    sh3_screen_store(out);
    q = sh3_screen_q();
    flags = sh3_screen_flags();
    if (flags & 0x3f)
        clipped = 1;
    if (clipped)
        out->component[3] |= 0x8000;
    *reciprocal = q;
    return clipped;
}

void effect_update_camera_matrices(void)
{
    effect_update_projection_matrices();
    effect_update_wide_clip_matrix();
    effect_update_billboard_matrix();
}

 int effect_get_projection_matrix(void *p) {
    extern char effect_projection_matrix; return sceVu0CopyMatrix(p, &effect_projection_matrix); }

 int effect_get_clip_matrix(void *p) {
    extern char effect_clip_matrix; return sceVu0CopyMatrix(p, &effect_clip_matrix); }

 int effect_get_billboard_matrix(void *p) {
    extern char effect_billboard_matrix; return sceVu0CopyMatrix(p, &effect_billboard_matrix); }

 int effect_get_view_matrix(int x) { return scene_get_view_matrix((void *)x); }

 int effect_get_screen_matrix(int x) { return scene_get_screen_matrix((void *)x); }

 int effect_get_world_screen_matrix(char *x) { return scene_get_world_screen_matrix((void *)x); }

float effect_get_near_distance(void) { return scene_get_near_distance(); }

float effect_get_far_distance(void) { return scene_get_far_distance(); }

 float effect_get_fog_offset(void) { return scene_get_fog_offset(); }

 float effect_get_fog_scale(void) { return scene_get_fog_scale(); }

float effect_clamp_float(float value, float lower, float upper)
{
    return sh3_fpu_clamp(value, lower, upper);
}

 int effect_get_ambient_color(char *x) { return scene_get_ambient_color((void *)x); }

void effect_get_flashlight_vectors(Vector *third, Vector *fourth, Vector *first, Vector *second)
{
    Matrix transform;
    if (flashlight_is_on()) {
        flashlight_get_scaled_light(&transform);
        transform.row[3].v[3] = 0.0f;
        sh3_copy_quad(third, &transform.row[2]);
        sh3_copy_quad(fourth, &transform.row[3]);
        sh3_copy_quad(first, &transform.row[0]);
        sh3_copy_quad(second, &transform.row[1]);
        second->v[0] = second->v[1];
    }
}

float effect_get_spotlight_strength(float *a0, float *a1, float *a2, float minDot, float maxDist) {
    float diff[4];
    float res;
    float dist;
    float dot;

    res = 0.0f;
    sceVu0SubVector(diff, a2, a0);
    dist = sceVu0InnerProduct(diff, diff);
    dist = sh3_unary_sqrt(dist);
    if (dist <= maxDist) {
        sceVu0Normalize(diff, diff);
        dot = sceVu0InnerProduct(diff, a1);
        if (dot > minDot) {
            res = (1.0f - (dist / maxDist)) * ((dot - minDot) / (1.0f - minDot));
        }
    }
    return res;
}

 Q effect_get_test_register(void) { return effect_default_test_register; }

q128 effect_make_frame_register(int a0) {
    q128 t;
    t = *gs_display_get_frame_reg();
    ((int *)&t)[1] = a0;
    return t;
}

__int128 effect_make_zbuf_register(unsigned flag)
{
    Packet p;
    p.pair[0] = ((unsigned long long)(flag & 1) << 32) | (gs_display_get_zbuf_page() | 0x0a000000ULL);
    p.pair[1] = 0x4e;
    return p.word;
}
