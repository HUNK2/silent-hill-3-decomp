/* effect/effect_draw_helpers: 0x0013abc0 to 0x0013b120. The grouping is likely. */

#include "vector.h"
#include "game/effect/effect_draw_helpers.h"

/* Three matrix rows constructed from normalized vectors. */

typedef struct Obj {
    char f00[0x10];
    char f10[0x10];
    char f20[0x10];
} Obj;

typedef unsigned int quad __attribute__((mode(TI)));

extern void sceVu0OuterProduct(void *, const void *, const void *);
extern void sceVu0Normalize(void *, const void *);
extern void sceVu0SubVector(void *, const void *, const void *);
extern void sceVu0CopyVector(void *, const void *);
extern void sceVu0UnitMatrix(void *);
extern float cosf(float);
extern float sinf(float);
extern __int128 effect_upright_quad_corners;
extern __int128 effect_upright_quad_second_corner;
extern __int128 effect_upright_quad_third_corner;
extern __int128 effect_upright_quad_fourth_corner;
extern __int128 effect_flat_quad_corners;
extern __int128 effect_flat_quad_second_corner;
extern __int128 effect_flat_quad_third_corner;
extern __int128 effect_flat_quad_fourth_corner;
extern Vector effect_upright_matrix_up_axis;
extern quad effect_zero_vector;
extern quad effect_up_vector;

/* Field types and callback signatures are inferred from register use. */

void effect_ramp_init(unsigned char * object0, float scale0, float scale1, float scale2)
{
    *(float *)(object0) = scale0;
    *(float *)(object0 + 4) = scale1;
    *(float *)(object0 + 8) = scale2;
    *(float *)(object0 + 12) = ((scale1 - scale0) / scale2);
}

float effect_ramp_get_value(Vec4 *p,int enabled,float x) { if (enabled && x>p->z) return p->y; return p->x+p->w*x; }

void effect_make_upright_facing_matrix(Vector *out, const Vector *a, const Vector *b)
{
    Vector y = effect_upright_matrix_up_axis;
    Vector x, z, dir;
    sceVu0SubVector(&dir, b, a);
    sceVu0UnitMatrix(out);
    sceVu0Normalize(&z, &dir);
    sceVu0OuterProduct(&x, &y, &z);
    sceVu0OuterProduct(&z, &x, &y);
    sceVu0Normalize(out, &x);
    sceVu0Normalize(out + 2, &z);
    sceVu0CopyVector(out + 1, &y);
}

void effect_make_facing_matrix(Obj *a0, void *a1, void *a2, void *a3) {
    float v3[4];
    float v2[4];
    float v1[4];
    float v0[4];
    sceVu0SubVector(v0, a2, a1);
    sceVu0UnitMatrix(a0);
    sceVu0Normalize(v1, v0);
    sceVu0Normalize(v2, a3);
    sceVu0OuterProduct(v3, v2, v1);
    sceVu0Normalize(a0->f00, v3);
    sceVu0Normalize(a0->f20, v1);
    sceVu0CopyVector(a0->f10, v2);
}

void effect_make_axis_rotation_matrix(float *arg0, Vec3 *arg1, float angle) {
    float c = cosf(angle);
    float s = sinf(angle);
    float t = 1.0f - c;
    arg0[0] = t * arg1->x * arg1->x + c;
    arg0[4] = t * arg1->x * arg1->y + arg1->z * s;
    arg0[8] = t * arg1->z * arg1->x - arg1->y * s;
    arg0[1] = t * arg1->x * arg1->y - arg1->z * s;
    arg0[5] = t * arg1->y * arg1->y + c;
    arg0[9] = t * arg1->y * arg1->z + arg1->x * s;
    arg0[2] = t * arg1->z * arg1->x + arg1->y * s;
    arg0[6] = t * arg1->y * arg1->z - arg1->x * s;
    arg0[10] = t * arg1->z * arg1->z + c;
    arg0[11] = 0.0f;
    arg0[7] = 0.0f;
    arg0[3] = 0.0f;
    arg0[14] = 0.0f;
    arg0[13] = 0.0f;
    arg0[12] = 0.0f;
    arg0[15] = 1.0f;
}

/* Ghidra draft. Types, field offsets and prototypes are provisional. */

void effect_get_sprite_uv_32(float *arg0,int arg1,int arg2)
{
    *arg0 = ((float)arg1 * 32.0f) / 512.0f;
    arg0[1] = ((float)arg2 * 32.0f) / 512.0f;
    arg0[2] = 1.0f;
    arg0[3] = 0.0f;
    arg0[4] = ((float)arg1 * 32.0f + 31.0f) / 512.0f;
    arg0[5] = ((float)arg2 * 32.0f + 31.0f) / 512.0f;
    arg0[6] = 1.0f;
    arg0[7] = 0.0f;
}

void effect_get_quad_uv_32(float *arg0,int arg1,int arg2)
{
    *arg0 = ((float)arg1 * 32.0f) / 512.0f;
    arg0[1] = ((float)arg2 * 32.0f) / 512.0f;
    arg0[2] = 1.0f;
    arg0[3] = 0.0f;
    arg0[4] = ((float)arg1 * 32.0f) / 512.0f;
    arg0[5] = ((float)arg2 * 32.0f + 31.0f) / 512.0f;
    arg0[6] = 1.0f;
    arg0[7] = 0.0f;
    arg0[8] = ((float)arg1 * 32.0f + 31.0f) / 512.0f;
    arg0[9] = ((float)arg2 * 32.0f) / 512.0f;
    arg0[10] = 1.0f;
    arg0[11] = 0.0f;
    arg0[12] = ((float)arg1 * 32.0f + 31.0f) / 512.0f;
    arg0[13] = ((float)arg2 * 32.0f + 31.0f) / 512.0f;
    arg0[14] = 1.0f;
    arg0[15] = 0.0f;
}

/* Ghidra draft. Types, field offsets and prototypes are provisional. */

void effect_get_quad_uv_64(float *arg0,int arg1,int arg2)
{
    *arg0 = ((float)arg1 * 64.0f) / 512.0f;
    arg0[1] = ((float)arg2 * 64.0f) / 512.0f;
    arg0[2] = 1.0f;
    arg0[3] = 0.0f;
    arg0[4] = ((float)arg1 * 64.0f) / 512.0f;
    arg0[5] = ((float)arg2 * 64.0f + 63.0f) / 512.0f;
    arg0[6] = 1.0f;
    arg0[7] = 0.0f;
    arg0[8] = ((float)arg1 * 64.0f + 63.0f) / 512.0f;
    arg0[9] = ((float)arg2 * 64.0f) / 512.0f;
    arg0[10] = 1.0f;
    arg0[11] = 0.0f;
    arg0[12] = ((float)arg1 * 64.0f + 63.0f) / 512.0f;
    arg0[13] = ((float)arg2 * 64.0f + 63.0f) / 512.0f;
    arg0[14] = 1.0f;
    arg0[15] = 0.0f;
}

void effect_get_upright_quad_corners(unsigned char * object0)
{
    __int128 value0;
    __int128 value1;
    __int128 value2;
    __int128 value3;

    value0 = effect_upright_quad_corners;
    *(__int128 *)(object0) = value0;
    value1 = effect_upright_quad_second_corner;
    *(__int128 *)(object0 + 16) = value1;
    value2 = effect_upright_quad_third_corner;
    *(__int128 *)(object0 + 0x20) = value2;
    value3 = effect_upright_quad_fourth_corner;
    *(__int128 *)(object0 + 0x30) = value3;
}

void effect_get_flat_quad_corners(unsigned char * object0)
{
    __int128 value0;
    __int128 value1;
    __int128 value2;
    __int128 value3;

    value0 = effect_flat_quad_corners;
    *(__int128 *)(object0) = value0;
    value1 = effect_flat_quad_second_corner;
    *(__int128 *)(object0 + 16) = value1;
    value2 = effect_flat_quad_third_corner;
    *(__int128 *)(object0 + 0x20) = value2;
    value3 = effect_flat_quad_fourth_corner;
    *(__int128 *)(object0 + 0x30) = value3;
}

void effect_get_up_vector(quad *p) { *p = effect_up_vector; }

void effect_get_zero_vector(quad *p) { *p = effect_zero_vector; }
