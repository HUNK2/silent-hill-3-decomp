/* effect/effect_ground_and_light: 0x002a2660 to 0x002a2870. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-fpr-v1.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-length-v1.h"
#include "game/effect/effect_ground_and_light.h"
#include "game/effect/water_surface_29ac70.h"
#include "game/lighting/flashlight.h"

typedef struct {
    int f0;
    unsigned char pad4[4];
    int f8;
} HitObj;
typedef struct {
    int hit;
    unsigned char pad4[0x10];
    float dist;
    unsigned char pad18[0x18];
    HitObj *obj;
} Res;

typedef struct Info {
    Vec4 color;
    float near_distance;
    float outer_cone_cosine;
    float far_distance;
    float inner_cone_cosine;
    Vec4 light_position;
    Vec4 light_direction;
} Info;
typedef struct Obj {
    int f00;
    int f04;
    float f08;
    float f0c;
    float f10;
    int pad[3];
    Vec4 f20;
    Vec4 f30;
    Vec4 f40;
} Obj;
typedef float VectorView[4] __attribute__((aligned(16)));
typedef struct {
    int enabled;
    int ambient;
    union { float value; unsigned int word; } range;
    float intensity;
    float reserved[4];
    VectorView position;
    VectorView direction;
} Light;

extern void sceVu0SubVector(VectorView *, const VectorView *, const VectorView *);
extern void player_get_position(Vec4 *s);
extern void collision_ray_test(Res *, int, Vec4 *, Vec4 *, int);
extern int flashlight_get_scaled_light(Info *info);
extern float *water_get_surface_height(Vec4 *);
extern Vec4 effect_ground_ray_start;
extern Vec4 effect_ground_ray_end;

float effect_get_ground_height(int *arg0, float arg1, float arg2) {
    Res res;
    Vec4 a;
    Vec4 b;
    int dummy;
    float ret;
    a = effect_ground_ray_start;
    a.x = arg1;
    a.z = arg2;
    b = effect_ground_ray_end;
    b.x = arg1;
    b.z = arg2;
    if (arg0 == 0) {
        arg0 = &dummy;
    }
    *arg0 = 0;
    collision_ray_test(&res, 0, &a, &b, 0x108);
    if (res.hit == 1) {
        ret = res.dist;
        if (res.obj->f8 == 0x40) {
            float *lim = water_get_surface_height(&b);
            if (lim != 0 && ret > *lim) {
                *arg0 = 1;
                ret = *lim;
            }
        }
    } else {
        ret = 25000.0f;
    }
    return ret;
}

void effect_get_flashlight(Obj *a0) {
    Info info;
    a0->f00 = flashlight_get_scaled_light(&info);
    a0->f04 = water_get_current_ambient();
    if (a0->f00 == 0) {
        player_get_position(&a0->f20);
        a0->f08 = 5000.0f;
        a0->f40.x = 0.0f;
        a0->f40.y = 0.0f;
        a0->f40.z = 0.0f;
        a0->f40.w = 0.0f;
        a0->f30.x = 0.0f;
        a0->f30.y = 0.0f;
        a0->f30.z = 1.0f;
        a0->f30.w = 1.0f;
    } else {
        a0->f20.x = info.light_position.x;
        a0->f20.y = info.light_position.y;
        a0->f20.z = info.light_position.z;
        a0->f20.w = 1.0f;
        a0->f08 = info.far_distance;
        a0->f40.x = info.color.x;
        a0->f40.y = info.color.y;
        a0->f40.z = info.color.z;
        a0->f40.w = info.color.w;
        a0->f30.x = info.light_direction.x;
        a0->f30.y = info.light_direction.y;
        a0->f30.z = info.light_direction.z;
        a0->f30.w = 1.0f;
    }
    a0->f0c = (a0->f40.x + a0->f40.y + a0->f40.z) / 3.0f;
    a0->f10 = flashlight_get_brightness();
}

int effect_calc_light_at_point(const VectorView *point, const VectorView *normal, const Light *light)
{
    VectorView displacement;
    float inverse, cosine, attenuation, intensity;
    register float distance, range;

    if (!light->enabled)
        return light->ambient;

    sceVu0SubVector(&displacement, point, &light->position);
    distance = sh3_length_xyz(displacement);
    inverse = 1.0f / distance;
    if (0.0f == distance)
        distance = 0.049999997f;

    cosine = inverse * sh3_fpu_dot3(displacement, light->direction);
    if (cosine <= 0.0f)
        return light->ambient;
    cosine *= cosine;

    if (!normal) {
        attenuation = 1.0f;
    } else {
        attenuation = 0.2f + inverse * -sh3_fpu_dot3(*normal, displacement);
        if (attenuation <= 0.0f)
            return light->ambient;
        if (!(attenuation <= 1.0f))
            attenuation = 1.0f;
    }

    range = sh3_fpr_bits(light->range.word);
    if (!(distance <= range))
        return light->ambient;
    attenuation *= 1.1111112f * (cosine - 0.1f);
    if (attenuation < 0.0f)
        return light->ambient;
    attenuation *= (range - distance) / range;
    if (!(attenuation <= 1.0f))
        attenuation = 1.0f;
    intensity = 0.5f * light->intensity;
    if (!(intensity <= 1.0f))
        intensity = 1.0f;
    return light->ambient + (int)((128.0f * intensity) * attenuation);
}
