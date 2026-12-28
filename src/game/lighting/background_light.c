/* lighting/background_light: 0x001aeaf0 to 0x001af8f0. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-fpr-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/vu-transform-v1.h"
#include "game/lighting/background_light.h"
#include "game/effect/screen_fade_draw.h"
#include "game/graphics/screen_tile_layer.h"
#include "game/lighting/environment_light.h"
#include "game/lighting/flashlight.h"
#include "game/lighting/light_manager.h"
#include "game/main/global_flags.h"
#include "game/map/room_lookup.h"
#include "game/math/effect_math.h"
#include "game/stage/scene_environment.h"

/* Inferred fog settings and height-dependent lighting. */
typedef union { unsigned c[4]; __int128 quad; } Color_1aed70;
typedef struct { float data[9],height; } Actor;

struct Pair1AF {
    Vector a;
    Vector b;
};
struct Out1AF {
    char pad0[0x40];
    Vector v40[3];
    Vector v70;
};
/* Two light or shadow slots follow a shared header. Names are provisional. */
typedef struct {
    float position[4];
    float nearDistance;
    float fadeStart;
    float farDistance;
    float fadeEnd;
    float target[4];
    float direction[3];
    int active;
} Param;
typedef struct {
    float position[3];
    float w;
    float depthScale;
    float depthOffset;
    float fadeScale;
    float fadeOffset;
    float target[4];
    float direction[4];
} Slot;
typedef struct {
    unsigned char reserved[0x150];
    Slot slots[2];
    float projection[4];
} Block;
typedef struct Src {
    char pad0[0x10];
    float f10;
    float f14;
    char pad1[0x8];
    char f20[0x10];
} Src __attribute__((aligned(16)));
typedef struct Dst {
    char pad0[0xc0];
    char fc0[0xc];
    int fcc;
    volatile float fd0;
    float fd4;
    char pad1[0x8];
    char fe0[0x10];
} Dst;
typedef float VectorView[4] __attribute__((aligned(16)));
typedef struct {
    unsigned char reserved[0x210];
    VectorView direction, other;
} Output;
typedef struct {
    VectorView unused, other, direction;
} Input;

extern void sceVu0ApplyMatrix(void *, void *, void *);
extern int sceVu0Normalize(int, int);
extern int sceVu0TransposeMatrix(int, int);
extern int sceVu0ScaleVector(int, int, float);
extern int sceVu0CopyVector(int, int);
extern Actor *character_get_player(void);
extern void background_light_set_directional(void *a0, void *a1, struct Out1AF *a2);
extern void background_light_set_spot(void *unused, void *matrix, Block *block, Param *param, int slot);
extern void background_light_set_points(void *unused, void *matrix, Dst *base);
extern void background_light_set_local_fog(void *unused, const VectorView *matrix, Output *out, Input *in);
extern int map_vu_set_color_limit(void *);
extern int scene_set_ambient_color(float *);
extern int scene_set_fog_color(float *);
extern int scene_set_background_color(float *);
extern void environment_build_spot_matrix(float, float, float *, float *);
extern void light_get_directional_world(struct Pair1AF *, Vector *);
extern int light_get_points_world(void *, void *);
extern int light_get_spot_world_at(Vec4 *, int);
extern void light_get_local_fog(Vec4 *, int *);
extern unsigned screen_get_brightness(void);
extern void gs_display_set_clear_color(unsigned int, unsigned int, unsigned int, unsigned int);
extern void fog_particles_set_color(unsigned char,unsigned char,unsigned char,unsigned char);
extern int flashlight_get_scaled_light(Vec4 *);
extern float environment_town_fog_near_distance;
extern float environment_town_fog_far_distance;
extern float environment_town_fog_gray_level;
extern float environment_town_light_direction[];
extern float environment_town_light_color[];
extern Color_1aed70 environment_town_fog_particle_tint;
extern float environment_town_alternate_fog_near_distance;
extern float environment_town_alternate_fog_far_distance;
extern Color_1aed70 environment_town_alternate_fog_particle_tint;
extern Vector environment_town_alternate_light_direction;
extern float environment_town_alternate_light_color[];

void environment_set_default(void)
{
    extern int scene_set_fog_color(Vector *);
    extern int scene_set_background_color(Vector *);
    extern int scene_set_ambient_color(Vector *);
    Vector color;
    unsigned int sample;
    float *green;
    float *blue;
    float *alpha;

    scene_set_fog(3000.0f, 7500.0f, 0.0f, 255.0f);
    sample = (unsigned int)&color;
    green = &color.f.y;
    blue = &color.f.z;
    ((Vector *)sample)->f.x = 0.0f;
    *green = 0.0f;
    *blue = 0.0f;
    color.f.w = 1.0f;
    alpha = &color.f.w;
    scene_set_fog_color((Vector *)sample);

    ((Vector *)sample)->f.x = 0.0f;
    *green = 0.0f;
    *blue = 0.0f;
    scene_set_background_color((Vector *)sample);

    ((Vector *)sample)->f.x = 0.15f;
    *green = 0.15f;
    *blue = 0.15f;
    *alpha = 0.0f;
    scene_set_ambient_color((Vector *)sample);
    scene_get_background_color((Vector *)sample);
    sample = (unsigned int)color.f.x;
    gs_display_set_clear_color(sample, (unsigned int)*green,
                 (unsigned int)*blue, (unsigned int)*alpha);
    scene_get_fog_color(&color);
}

static inline void set_neutral(float *red, float *green, float *blue, float *alpha,
                               float shade)
{
    *red = shade;
    *green = shade;
    *blue = shade;
    *alpha = 1.0f;
    scene_set_fog_color(red);
}
void environment_set_town(void)
{
    float col[4];
    float *red, *green, *blue, *alpha;
    float shade;
    set_neutral(red = col, green = &col[1], blue = &col[2], alpha = &col[3], environment_town_fog_gray_level);
    shade = environment_town_fog_gray_level;
    *red = shade;
    *green = shade;
    *blue = shade;
    scene_set_background_color(red);
    *red = 0.65f;
    *green = 0.65f;
    *blue = 0.65f;
    *alpha = 0;
    scene_set_ambient_color(red);
    scene_get_background_color(red);
    gs_display_set_clear_color(col[0], *green, *blue, *alpha);
    scene_get_fog_color(col);
    if(map_room_is_town(0)){
        Actor *a=character_get_player();
        float nearZ,farZ;
        light_add_directional_world(environment_town_light_color,environment_town_light_direction,1);
        nearZ=math_remap_clamped(0,-1450,environment_town_fog_near_distance,3000,a->height);
        farZ=math_remap_clamped(0,-1450,environment_town_fog_far_distance,7000,a->height);
        {
            float opacity = sh3_fpr_bits(0x436b0000u);
            float transparent = sh3_fpr_bits(0u);
            scene_set_fog(nearZ, farZ, transparent, opacity);
        }
        screen_tile_set_strength(0);
        if(screen_get_brightness()<5){
            fog_particles_set_color(180,180,180,180);
        }else{
            Color_1aed70 tint=environment_town_fog_particle_tint;
            screen_get_brightness_inverse(tint.c);
            fog_particles_set_color((tint.c[0]>>1)+90,(tint.c[1]>>1)+90,(tint.c[2]>>1)+90,(tint.c[3]>>1)+90);
        }
    }else scene_set_fog(environment_town_fog_near_distance,environment_town_fog_far_distance,0,235);
}

void background_light_build_directions(int arg0,int arg1,int arg2,int arg3,
                                  int arg4)
{
    int iVar1;

    sceVu0Normalize(arg0,arg1);
    iVar1 = (int)arg0;
    sceVu0Normalize((int)(iVar1 + 0x10),arg2);
    sceVu0Normalize((int)(iVar1 + 0x20),arg3);
    sceVu0TransposeMatrix(arg0,arg0);
    sceVu0CopyVector((int)(iVar1 + 0x30),arg4);
}

void environment_set_town_alternate(void)
{
    float col[4];
    Actor *a=character_get_player();
    float nearZ,farZ;
    float height = a->height;
    float baseNear = environment_town_alternate_fog_near_distance;
    float upper = sh3_fpr_bits(0x453b8000u);
    float zero = sh3_fpr_bits(0u);
    float lower = sh3_fpr_bits(0xc4b54000u);
    nearZ = math_remap_clamped(zero, lower, baseNear, upper, height);
    farZ=math_remap_clamped(0,-1450,environment_town_alternate_fog_far_distance,7000,a->height);
    scene_set_fog(nearZ,farZ,0,255);
    col[0]=100;
    col[1]=85;
    col[2]=75;
    col[3]=1;
    scene_set_fog_color(col);
    scene_set_background_color(col);
    gs_display_set_clear_color(col[0],col[1],col[2],col[3]);
    col[0]=0.6f;
    col[1]=0.55f;
    col[2]=0.5f;
    col[3]=1;
    scene_set_ambient_color(col);
    if(screen_get_brightness()<5){
        fog_particles_set_color(170,127,121,180);
    }else{
        Color_1aed70 tint=environment_town_alternate_fog_particle_tint;
        screen_get_brightness_inverse(tint.c);
        fog_particles_set_color((tint.c[0]+170)>>1,(tint.c[1]+127)>>1,(tint.c[2]+121)>>1,(tint.c[3]+180)>>1);
    }
    {
        Vector dir=environment_town_alternate_light_direction;
        light_add_directional_world(environment_town_alternate_light_color,dir.v,1);
    }
    screen_tile_set_strength(0);
}

void background_light_set_ambient(int arg0)
{
    environment_get_colored_map_light_scale((void *)(arg0 + 0xa0));
    environment_get_map_vertex_color_scale((void *)(arg0 + 0x90));
    environment_get_map_ambient((void *)(arg0 + 0x80));
    sceVu0ScaleVector(arg0 + 0x80,arg0 + 0x80,4.0f);
    environment_get_colored_map_ambient((void *)(arg0 + 0xb0));
    *(int *)(arg0 + 0xac) = 0x42fe0000;
    *(int *)(arg0 + 0x9c) = 0;
    *(int *)(arg0 + 0x8c) = 0;
    *(int *)(arg0 + 0xbc) = 0;
}

void background_light_set_color_limit(int unused1)
{
    unsigned char auStack_10 [16];

    environment_get_map_color_limit(auStack_10);
    map_vu_set_color_limit(auStack_10);
}

void background_light_set_directional(void *a0, void *a1, struct Out1AF *a2) {
    extern void sceVu0ScaleVector(float, Vector *, Vector *);
    Vector v80[3];
    Vector s0;
    Vector vc0[4];
    Vector v100;
    Vector v110;
    struct Pair1AF v120[3];
    int i;
    int pairOffset;
    int vecOffset;
    struct Pair1AF *pair;
    int n;
    Vector *normal;

    n = light_count_directional_world();
    light_get_directional_world(v120, &v110);
    i = 0;
    if (i < n) {
        pairOffset = 0;
        vecOffset = 0;
        do {
            Vector *world;
            struct Out1AF *out;
            float scale;
            sceVu0ApplyMatrix(world = (Vector *)((unsigned char *)v80 + vecOffset), a1,
                         &(pair = (struct Pair1AF *)((unsigned char *)v120 + pairOffset))->b);
            scale = 4.0f;
            out = (struct Out1AF *)((unsigned char *)a2 + vecOffset);
            sceVu0ScaleVector(scale, out->v40, (Vector *)pair);
            ++i;
            pairOffset += sizeof(*pair);
            vecOffset += sizeof(Vector);
        } while (i < n);
    }

    vecOffset = n * sizeof(Vector);
    if (n <= 2) {
        do {
            Vector *temp;
            struct Out1AF *out = (struct Out1AF *)((unsigned char *)a2 + vecOffset);
            sceVu0ScaleVector(0.0f, out->v40, (Vector *)((unsigned char *)vc0 + vecOffset));
            temp = (Vector *)((unsigned char *)v80 + vecOffset);
            sceVu0ScaleVector(0.0f, temp, temp);
            ++n;
            vecOffset += sizeof(Vector);
        } while (n < 3);
    }

    vecOffset = (int)&s0;
    normal = (Vector *)vecOffset;
    scene_get_view_direction(normal);
    s0.f.w = 0.0f;
    sceVu0ApplyMatrix(normal, a1, normal);
    scene_get_eye_position(&v100);
    v100.f.w = 1.0f;
    sceVu0ApplyMatrix(&a2->v70, a1, &v100);
    background_light_build_directions((int)a2, (int)&v80[0], (int)&v80[1], (int)&v80[2], (int)normal);
}

void background_light_set_spot(void *unused, void *matrix, Block *block, Param *param, int slot)
{
    extern void sceVu0ScaleVector(float *, float *, float);
    param->active = 0;
    sceVu0ApplyMatrix(block->slots[slot].direction, matrix, param->direction);
    sceVu0ScaleVector(block->slots[slot].position, param->position, 4.0f);
    block->slots[slot].w = 1.0f;
    sceVu0ApplyMatrix(block->slots[slot].target, matrix, param->target);
    block->slots[slot].depthScale =
        param->nearDistance * param->farDistance / (param->farDistance - param->nearDistance);
    block->slots[slot].depthOffset = -block->slots[slot].depthScale / param->farDistance;
    environment_build_spot_matrix(param->nearDistance, param->farDistance,
                 block->slots[slot].target, block->slots[slot].direction);
    environment_get_spot_matrix(block->projection);
    block->slots[slot].fadeScale = 1.0f / (param->fadeEnd - param->fadeStart);
    block->slots[slot].fadeOffset = -param->fadeStart * block->slots[slot].fadeScale;
}

static inline void write_transform(Src *input, Dst *output, float scale)
{
    extern void sceVu0ScaleVector(void *, void *, float);
    sceVu0ScaleVector(output->fc0, input, scale);
}
void background_light_set_points(void *unused, void *matrix, Dst *base)
{
    extern void sceVu0ScaleVector(void *, void *, float);
    Src source[3];
    int scratch[4] __attribute__((aligned(16)));
    int count;
    int i;
    int offset;
    Dst *output;
    Src *input;

    count = light_get_points_world(source, scratch);
    if (global_flag_is_set(5) != 0) {
        i = 0;
        if (i < count) {
            offset = 0;
            do {
                float low, high;
                float scale;
                output = (Dst *)((unsigned char *)base + offset);
                write_transform(input = (Src *)((unsigned char *)source + offset),
                                output, scale = 4.0f);
                output->fcc = 0;
                low = input->f10;
                high = input->f14;
                output->fd0 = (low * high) / (high - low);
                output->fd4 = -base->fd0 / high;
                sceVu0ApplyMatrix(output->fe0, matrix, input->f20);
                ++i;
                offset += sizeof(Src);
            } while (i < count);
        }
    } else {
        int position;
        Dst *dest;
        Src *record;
        int index;

        index = 0;
        if (index < count) {
            position = 0;
            do {
                float low, high;
                float coefficient;
                record = (Src *)((unsigned char *)source + position);
                dest = (Dst *)((unsigned char *)base + position);
                sceVu0ScaleVector(dest->fc0, record, 4.0f);
                dest->fcc = 0;
                low = record->f10;
                high = record->f14;
                coefficient = (low * high) / (high - low);
                dest->fd0 = coefficient;
                dest->fd4 = -coefficient / high;
                sceVu0ApplyMatrix(dest->fe0, matrix, record->f20);
                ++index;
                position += sizeof(Src);
            } while (index < count);
        }
    }
}

/* Matrix, input and output vector addresses are 16-byte aligned. */
void background_light_set_local_fog(void *unused, const VectorView *matrix, Output *out, Input *in)
{
    VectorView *direction = &out->direction;
    VectorView *source;
    in->direction[3] = 1.0f;
    sh3_transform_vector(source = &in->direction, matrix, direction);
    sh3_copy_quad(&out->other, &in->other);
}

void background_light_set_base(void *arg0, void *arg1, void *output)
{
    background_light_set_directional(arg0, arg1, (struct Out1AF *)output);
    background_light_set_ambient((int)output);
    background_light_set_color_limit((int)output);
}

void background_light_set_all(void *a0, void *a1, void *input) {
    void *output;
    int count;
    int s1;
    int i;
    Vec4 v60[4];
    Vec4 va0[4];
    Vec4 ve0[3];
    s1 = 0;
    background_light_set_base(a0, a1, output = input);
    if (light_count_points_world() != 0) {
        background_light_set_points(a0, a1, output);
    }
    {
        int count = light_count_spots_world();
        if (count != 0) {
            for (i = 0; i < count; i++) {
                if (light_get_spot_world_at(v60, i) != 0) {
                    v60[2].w = 1.0f;
                    background_light_set_spot(a0, a1, output, (Param *)v60, s1++);
                }
            }
        }
    }
    if (flashlight_is_on() != 0 && s1 < 2) {
        flashlight_get_scaled_light(va0);
        background_light_set_spot(a0, a1, output, (Param *)va0, s1);
    }
    if (light_count_local_fog() != 0) {
        light_get_local_fog(ve0, &i);
        background_light_set_local_fog(a0, a1, output, (Input *)ve0);
    }
}
