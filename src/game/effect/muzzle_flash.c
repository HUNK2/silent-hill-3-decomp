/* effect/muzzle_flash: 0x00252220 to 0x00253940. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-packet-v1.h"
#include "ps2-helpers/vu-scale-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/effect/muzzle_flash.h"
#include "game/effect/effect_packet_queue.h"
#include "game/effect/effect_projection.h"
#include "game/graphics/gs_display.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"
#include "game/map/room_lookup.h"

typedef struct Table Table;

struct Table {
    signed char split;
    signed char f1;
    unsigned char pad2[2];
    float rate;
    float baseX;
    float baseY;
    float baseZ;
    float limitX;
    float limitY;
    float limitZ;
    float rest;
    float altBaseX;
    float altBaseY;
    float altBaseZ;
    float altLimitX;
    float altLimitY;
    float altLimitZ;
};
typedef struct {
    unsigned char pad0[0x10];
    Quad f10;
    Quad f20;
    unsigned char pad30[0x8];
    signed char f38;
} Arg;
typedef struct {
    unsigned char pad0[0x14];
    int f14;
    float f18;
    volatile unsigned int f1c;
    Quad f20;
    Quad f30;
    short f40;
    signed char f42;
    volatile signed char f43;
    volatile signed char f44;
} Obj;
/* Initialization for the particle layout shared with the packet builder. */

typedef struct {
    float elapsed;
    float rate;
    volatile signed char kind;
    signed char texture, active, variant;
    int reserved;
    Vector velocity, position, defaults, limits, base;
} Particle;
typedef struct {
    char unknown0[0x1c];
    unsigned count;
    char unknown20[0x10];
    Vector direction;
    char unknown40[0x10];
    Particle particles[1];
} Emitter;
typedef struct {
    int elapsed;
    float rate;
    volatile signed char kind;
    signed char texture, active, variant;
    int reserved;
    Vector velocity, position, defaults, limits, base;
} Particle_252910;
typedef struct {
    char unknown0[0x1c];
    unsigned count;
    char unknown20[0x10];
    Vector direction;
    char unknown40[0x10];
    Particle_252910 particles[1];
} Emitter_252910;
typedef struct {
    float time, delay;
    volatile signed char facing;
    unsigned char u, v;
    volatile signed char frame;
    Vector position, offset, color;
    float size[4], opacity[4];
} Particle_252e00;
typedef struct {
    int work[7];
    unsigned int count;
    Vector origin, axis;
    short age;
    char reserved[14];
    Particle_252e00 items[1];
} Scene;
typedef struct {
    signed char visible;
    char padding[3];
    float delay;
    char reserved[28];
    float opacityStart, opacityEnd, opacityTime;
    float sizeStart, sizeEnd, sizeTime;
} Preset_252e00;
typedef struct {
    float age;
    unsigned char reserved[0xc];
    Vector position;
    Vector velocity;
    unsigned char other[0x30];
} Particle_2530e0;
typedef struct {
    unsigned char reserved[0x1c];
    unsigned count;
    unsigned char unknown[0x30];
    Particle_2530e0 particles[1];
} ParticleSystem;
/* A textured particle packet with two corner sets and four UV orientations.
   Scene fields and animation curves are inferred from the access offsets. */

typedef union { Quad q; int v[4]; } Position;
typedef float MatrixView[4][4];

typedef struct {
    float time, speed;
    signed char facing;
    unsigned char u, v;
    signed char frame;
    Vector position;
    Vector reserved;
    Vector color;
    float size[4], opacity[4];
} Particle_253180;
typedef struct {
    int work[7];
    unsigned int count;
    Vector origin, axis;
    short age;
    char reserved[14];
    Particle_253180 items[1];
} Scene_253180;

struct Msg253 {
    int f00;
    int f04;
    int f08;
    int f0c;
    Vec4 v70;
    Vec4 v80;
    int f90;
    float f94;
    int f98;
    int f9c;
};
/* The descriptor's first three quadwords and command bits are provisional. */
typedef struct {
    __int128 first;
    __int128 second;
    __int128 third;
    unsigned long long command;
    unsigned long long tail;
} Descriptor;
typedef struct {
    Descriptor *next;
} Queue;
struct Obj253 {
    int f00;
    char pad04[0xc];
    unsigned char f10;
    char pad11[0x3];
    float f14;
    float f18;
    char pad1c[0x4];
    char f20[0x10];
};

extern int rand(void);
extern void sceVu0MulMatrix(MatrixView, MatrixView, MatrixView);
extern void sceVu0ScaleVector(float *, float *, float);
extern void sceVu0TransMatrix(MatrixView, MatrixView, const float *);
extern void sceVu0CopyVector(Vec4 *, Vec4 *);
extern void sceVu0FTOI0Vector(Quad *, const float *);
extern Quad *volatile *effect_packet_get_current(int);
extern Queue *effect_packet_open(int, int, int);
extern void effect_ramp_init(Vector *, float, float, float);
extern float effect_ramp_get_value(float *, int, float);
extern void effect_make_upright_facing_matrix(float (*)[4], const Vector *, const Vector *);
extern void effect_make_facing_matrix(float (*)[4], const Vector *, const Vector *, const Vector *);
extern void effect_get_quad_uv_32(Quad *, int, int);
extern void effect_get_upright_quad_corners(Vector *);
extern void effect_get_up_vector(Vector *);
extern void effect_get_zero_vector(Vector *);
extern void effect_project_point_fixed(Position *, Vector *, MatrixView, MatrixView, Vector *, int);
extern int effect_count_clipped_points(char *, char *, int);
extern int effect_get_world_screen_matrix(float (*)[4]);
extern int cutscene_get_id(int);
extern void camera_get_position(Vector *);
extern int effect_create(struct Msg253 *);
extern void muzzle_flash_setup(Obj *obj, Arg *arg);
extern void muzzle_flash_init_kind_0(Emitter *emitter);
extern void muzzle_flash_init_kind_1(Emitter_252910 *emitter);
extern void muzzle_flash_init_kind_2(Scene *scene);
extern void muzzle_flash_advance_particles(ParticleSystem *system);
extern Vector muzzle_flash_kind_0_color;
extern const Vector muzzle_flash_kind_1_color;
extern const float muzzle_flash_kind_1_velocity_jitter;
extern const Table muzzle_flash_kind_1_presets[];
extern Table muzzle_flash_kind_1_presets_alt[];
extern const Preset_252e00 muzzle_flash_kind_2_presets[];
extern Table muzzle_flash_kind_2_presets_alt[];
extern float muzzle_flash_kind_2_particle_spacing;
extern const Vector muzzle_flash_gif_tag;
extern const Vector muzzle_flash_default_up_vector;
extern const Matrix muzzle_flash_axis_quad_corners;
extern const Descriptor muzzle_flash_begin_packet;
extern unsigned int event_flags_704;
extern signed char muzzle_flash_last_setup_kind;
extern signed char muzzle_flash_preset_index;
extern signed char muzzle_flash_preset_index;
extern Table muzzle_flash_kind_0_presets[];

void muzzle_flash_init_kind_1(Emitter_252910 *emitter)
{
    int i;
    const Table *preset;
    int alternate = 0;
    float zero;
    preset = &muzzle_flash_kind_1_presets[muzzle_flash_preset_index];

    for (i = 0; (unsigned)i < emitter->count; ++i) {
        Particle_252910 *particle = &emitter->particles[i];
        Vector velocity;
        signed char kind;
        if (i < preset->split)
            particle->kind = 0;
        else
            particle->kind = 1;
        particle->elapsed = 0;
        zero = 0.0f;
        kind = particle->kind;
        if (kind == 0) {
            particle->rate = (1.0f / 30.0f) * preset->rate;
            effect_get_zero_vector(&particle->position);
            if (i == 0) {
                float rate;
                {
                    const void *src;
                    void *out;

                    /* This assignment order only affects address register choice. */
                    src = &emitter->direction;
                    out = &velocity;
                    sh3_scale_xyzw(src, out, -15.0f);
                }
                rate = 1.0f / 30.0f;
                particle->velocity.quad = velocity.quad;
                particle->texture = 6;
                particle->active = 1;
                particle->variant = 0;
                particle->defaults.quad = muzzle_flash_kind_1_color.quad;
                effect_ramp_init(&particle->base, preset->baseX, preset->baseY,
                    rate * preset->baseZ);
            } else {
                sh3_scale_xyzw(&emitter->direction, &velocity, zero);
                particle->velocity.quad = velocity.quad;
                particle->texture = 4;
                particle->active = 1;
                particle->variant = 0;
                particle->defaults.quad = muzzle_flash_kind_1_color.quad;
                particle->defaults.v[1] -= 10.0f;
                particle->defaults.v[2] -= 20.0f;
                effect_ramp_init(&particle->base, preset->baseX, preset->baseY,
                    (1.0f / 30.0f) * preset->baseZ);
            }
            effect_ramp_init(&particle->limits, preset->limitX, preset->limitY,
                (1.0f / 30.0f) * preset->limitZ);
        } else if (kind == 1) {
            particle->rate = (1.0f / 30.0f) * preset->rate;
            if (alternate == 0) {
                const void *src;
                void *out;

                /* This assignment order only affects address register choice. */
                src = &emitter->direction;
                out = &velocity;
                sh3_scale_xyzw(src, out, 15.0f);
            } else {
                const void *src;

                /* This local only affects address register choice. */
                src = &emitter->direction;
                sh3_scale_xyzw(src, &velocity, 25.0f);
            }
            particle->velocity.quad = velocity.quad;
            particle->velocity.v[0] += muzzle_flash_kind_1_velocity_jitter * ((float)rand() / 2147483648.0f - 0.5f);
            particle->velocity.v[1] += muzzle_flash_kind_1_velocity_jitter * ((float)rand() / 2147483648.0f - 0.5f);
            particle->velocity.v[2] += muzzle_flash_kind_1_velocity_jitter * ((float)rand() / 2147483648.0f - 0.5f);
            effect_get_zero_vector(&particle->position);
            particle->defaults.quad = muzzle_flash_kind_1_color.quad;
            if (alternate < 2) {
                particle->texture = 0;
                particle->active = 1;
                particle->variant = rand() / 536870911;
                effect_ramp_init(&particle->limits, preset->altLimitX, preset->altLimitY,
                    (1.0f / 30.0f) * preset->altLimitZ);
                effect_ramp_init(&particle->base, preset->altBaseX, preset->altBaseY,
                    (1.0f / 30.0f) * preset->altBaseZ);
            } else {
                particle->texture = 5;
                particle->active = 1;
                particle->variant = rand() / 536870911;
                {
                    const void *src;

                    /* This local only affects address register choice. */
                    src = &emitter->direction;
                    sh3_scale_xyzw(src, &velocity, 8.0f);
                }
                particle->position.v[0] = velocity.v[0];
                particle->position.v[1] -= 3.0f;
                particle->position.v[2] = velocity.v[2];
                effect_ramp_init(&particle->limits, preset->altLimitX,
                    100.0f + preset->altLimitX, 0.5f);
                effect_ramp_init(&particle->base, 16.0f, 0.0f, 0.5f);
            }
            ++alternate;
        }
    }
}

void muzzle_flash_setup(Obj *obj, Arg *arg) {
    obj->f42 = arg->f38;
    obj->f14 = 0;
    obj->f20 = arg->f10;
    obj->f30 = arg->f20;
    switch (obj->f42) {
    case 0: {
        const Table *row;
        muzzle_flash_last_setup_kind = 0;
        row = &muzzle_flash_kind_0_presets[muzzle_flash_preset_index];
        obj->f43 = row->split;
        obj->f44 = row->f1;
        obj->f1c = obj->f43 + obj->f44;
        if (obj->f1c > 5) {
            obj->f1c = 5;
        }
        obj->f18 = 1.0f;
        muzzle_flash_init_kind_0((Emitter *)obj);
        break;
    }
    case 1: {
        const Table *row;
        muzzle_flash_last_setup_kind = 1;
        row = &muzzle_flash_kind_1_presets_alt[muzzle_flash_preset_index];
        obj->f43 = row->split;
        obj->f44 = row->f1;
        obj->f1c = obj->f43 + obj->f44;
        if (obj->f1c > 5) {
            obj->f1c = 5;
        }
        obj->f18 = 1.0f;
        muzzle_flash_init_kind_1((Emitter_252910 *)obj);
        break;
    }
    case 2: {
        const Table *row;
        muzzle_flash_last_setup_kind = 2;
        row = &muzzle_flash_kind_2_presets_alt[muzzle_flash_preset_index];
        obj->f43 = row->split;
        obj->f44 = row->f1;
        obj->f1c = obj->f43 + obj->f44;
        if (obj->f1c > 5) {
            obj->f1c = 5;
        }
        obj->f18 = 0.033333335f * row->rate;
        muzzle_flash_init_kind_2((Scene *)obj);
        break;
    }
    }
    obj->f40 = 0;
}

static inline float jitter(int random)
{
    return 1.0f + 0.1f * ((float)random / 2147483648.0f - 0.5f);
}
static inline void setSpan(Vector *out, float high, float low, float x, float falloff)
{
    effect_ramp_init(out, x - low, high + x, falloff);
}
static inline void scaleBy(const Vector *in, float factor, Vector *out)
{
    sh3_scale_xyzw(in, out, factor);
}
void muzzle_flash_init_kind_0(Emitter *emitter)
{
    extern Vector muzzle_flash_neutral_color;
    int i;
    const Table *preset;
    int alternate = 0;
    preset = &muzzle_flash_kind_0_presets[muzzle_flash_preset_index];
    if (cutscene_get_id(muzzle_flash_preset_index) == 5)
        preset = &muzzle_flash_kind_0_presets[1];

    for (i = 0; (unsigned)i < emitter->count; ++i) {
        Particle *particle = &emitter->particles[i];
        Vector velocity;
        signed char kind;
        const Vector *direction;
        Vector *scaled;
        if (i < preset->split)
            particle->kind = 0;
        else
            particle->kind = 1;
        particle->elapsed = 0.0f;
        kind = particle->kind;
        if (kind == 0) {
            particle->rate = (1.0f / 30.0f) * preset->rate;
            effect_get_zero_vector(&particle->position);
            if (i == 1) {
                float x, spread;
                switch (rand() / 0x3fffffff) {
                case 0:
                    particle->texture = 9;
                    particle->active = 1;
                    break;
                case 1:
                    particle->texture = 11;
                    particle->active = 1;
                    break;
                }
                particle->variant = 0;
                particle->defaults.quad = muzzle_flash_kind_0_color.quad;
                spread = -10.0f * jitter(rand());
                direction = &emitter->direction;
                sh3_scale_xyzw(direction, &velocity, spread);
                particle->velocity.quad = velocity.quad;
                x = preset->limitX * jitter(rand());
                spread = jitter(rand());
                effect_ramp_init(&particle->limits, x, preset->limitY * spread,
                    (1.0f / 30.0f) * preset->limitZ);
            } else {
                float scale, rate;
                Vector *limits;
                particle->texture = 4;
                particle->active = 1;
                particle->variant = 0;
                particle->defaults.quad = muzzle_flash_kind_0_color.quad;
                sh3_scale_xyzw(direction = &emitter->direction, scaled = &velocity, scale = -20.0f);
                rate = 1.0f / 30.0f;
                particle->velocity.quad = velocity.quad;
                effect_ramp_init(limits = &particle->limits, preset->limitX, preset->limitY,
                    rate * preset->limitZ);
            }
            effect_ramp_init(&particle->base, preset->baseX, preset->baseY,
                (1.0f / 30.0f) * preset->baseZ);
        } else if (kind == 1) {
            float rate = preset->rate;
            scaled = &velocity;
            particle->rate = (1.0f / 30.0f) * rate;
            sh3_scale_xyzw(&emitter->direction, scaled, 0.0f);
            particle->velocity.quad = velocity.quad;
            effect_get_zero_vector(&particle->position);
            particle->defaults.quad = muzzle_flash_neutral_color.quad;
            if (alternate == 0) {
                particle->texture = 0;
                particle->active = 1;
                particle->variant = rand() / 0x1fffffff;
                effect_ramp_init(&particle->limits, preset->altLimitX, preset->altLimitY,
                    (1.0f / 30.0f) * preset->altLimitZ);
                effect_ramp_init(&particle->base, preset->altBaseX, preset->altBaseY,
                    (1.0f / 30.0f) * preset->altBaseZ);
            } else {
                float scale, low, high, falloff;
                scaleBy(&emitter->direction, 2.0f, scaled = &velocity);
                particle->position.v[0] = velocity.v[0];
                particle->position.v[1] -= 2.0f;
                particle->position.v[2] = velocity.v[2];
                particle->texture = 5;
                particle->active = 1;
                particle->variant = rand() / 0x1fffffff;
                setSpan(&particle->limits, high = 20.0f, low = 30.0f, preset->altLimitX, falloff = 0.5f);
                effect_ramp_init(&particle->base, high = 16.0f, low = 0.0f, falloff = 0.5f);
            }
            ++alternate;
        }
    }
}

void muzzle_flash_init_kind_2(Scene *scene)
{
    extern const __int128 muzzle_flash_neutral_color;
    extern void effect_ramp_init(float *, float, float, float);
    Vector temp;
    int i;
    const Preset_252e00 *preset;
    int primary;
    Particle_252e00 *p;
    unsigned int offset;
    signed char frame;

    offset = 0;
    primary = 0;
    i = 0;
    preset = &muzzle_flash_kind_2_presets[muzzle_flash_preset_index];

    for (; (unsigned int)i < scene->count; offset += sizeof(Particle_252e00), ++i) {
        p = (Particle_252e00 *)((char *)scene + offset + 0x50);
        if (i < preset->visible)
            p->facing = 0;
        else
            p->facing = 1;
        p->time = 0.0f;

        if (p->facing == 1) {
            float index = (float)i;
            p->delay = (1.0f / 30.0f) * preset->delay;
            sh3_scale_xyzw(&scene->axis, &temp, index * muzzle_flash_kind_2_particle_spacing);
            p->position.quad = temp.quad;
            effect_get_zero_vector(&p->offset);
            if (primary < 2) {
                p->u = 0;
                p->v = 1;
                p->frame = rand() / 0x1fffffff;
                frame = p->frame;
                p->color.quad = muzzle_flash_neutral_color;
                if (primary == 0)
                    effect_ramp_init(p->size, preset->sizeStart, preset->sizeEnd,
                                  (1.0f / 30.0f) * preset->sizeTime);
                else
                    effect_ramp_init(p->size, 0.8f * preset->sizeStart, preset->sizeEnd,
                                  (1.0f / 30.0f) * preset->sizeTime);
                effect_ramp_init(p->opacity, preset->opacityStart, preset->opacityEnd,
                              (1.0f / 30.0f) * preset->opacityTime);
                ++primary;
            } else {
                float extend, shrink, lift;
                effect_get_zero_vector(&p->position);
                p->u = 5;
                p->v = 1;
                p->frame = frame;
                p->color.quad = muzzle_flash_neutral_color;

                shrink = 20.0f;
                extend = 150.0f + preset->sizeStart;
                effect_ramp_init(p->size, preset->sizeStart - shrink, extend, 0.5f);
                effect_ramp_init(p->opacity, 16.0f, 0.0f, 0.5f);
                {
                    const void *src;
                    void *out;

                    /* This assignment order only affects address register choice. */
                    src = &scene->axis;
                    out = &temp;
                    sh3_scale_xyzw(src, out, 10.0f);
                }
                lift = 3.0f;
                p->offset.v[0] = temp.v[0];
                p->offset.v[1] -= lift;
                p->offset.v[2] = temp.v[2];
            }
        }
    }
}

void muzzle_flash_advance_particles(ParticleSystem *system)
{
    float delta = frame_get_seconds();
    float scale = 30.0f * delta;
    Vector step;
    unsigned i;
    for (i = 0; i < system->count; ++i) {
        Particle_2530e0 *particle = &system->particles[i];
        sh3_scale_xyzw(&particle->velocity, &step, scale);
        sh3_vu_add4(&particle->position, &particle->position, &step);
        particle->age += delta;
    }
}

void muzzle_flash_draw(char *address, void *unused2)
{
    Vector header = muzzle_flash_gif_tag;
    Position xyz[4];
    Quad rgba;
    Vector tmp;
    MatrixView camera, model, mv, projection, mvp;
    Vector up;
    Vector inverse = muzzle_flash_default_up_vector;
    Vector unused;
    Vector corners[4];
    Quad uv[4];
    Matrix reverse = muzzle_flash_axis_quad_corners;
    int i;
    unsigned int offset;
    Scene_253180 *scene = (Scene_253180 *)address;
    unsigned int buffer;
    int j;
    Particle_253180 *p;

    if (map_get_area() == 12) {
        if (effect_packet_get_free_bytes(2) < scene->count * 160 + 10)
            return;
        buffer = (unsigned int)effect_packet_get_current(2);
    } else {
        if (effect_packet_get_free_bytes(1) < scene->count * 160 + 10)
            return;
        buffer = (unsigned int)effect_packet_get_current(1);
    }
    effect_get_upright_quad_corners(corners);
    effect_get_up_vector(&unused);
    muzzle_flash_advance_particles((ParticleSystem *)scene);
    effect_get_world_screen_matrix(camera);
    effect_get_clip_matrix(projection);
    camera_get_position(&up);

    i = 0;
    for (offset = 0; (unsigned int)i < scene->count; offset += sizeof(Particle_253180), ++i) {
        float scale;
        p = (Particle_253180 *)((char *)scene + offset + 0x50);

        if (p->facing == 0) {
            sh3_vu_scale4(&inverse, &scene->axis, -1.0f);
            effect_make_facing_matrix(model, &scene->origin, &up, &inverse);
        } else {
            effect_make_upright_facing_matrix(model, &scene->origin, &up);
        }

        scale = effect_ramp_get_value(p->size, 1, p->time);
        sceVu0ScaleVector(model[0], model[0], scale);
        sceVu0ScaleVector(model[1], model[1], scale);
        sceVu0ScaleVector(model[2], model[2], scale);
        sceVu0TransMatrix(model, model, scene->origin.v);
        sceVu0TransMatrix(model, model, p->position.v);
        sceVu0MulMatrix(mv, camera, model);
        sceVu0MulMatrix(mvp, projection, model);
        if (!(p->time < 0.0f))
            p->color.v[3] = effect_ramp_get_value(p->opacity, 1, p->time);
        else
            p->color.v[3] = 0.0f;
        if (p->color.v[3] <= 0.0f)
            p->color.v[3] = 0.0f;
        sceVu0FTOI0Vector(&rgba, p->color.v);

        if (p->facing == 0) {
            for (j = 0; j < 4; ++j)
                effect_project_point_fixed(&xyz[j], &tmp, mv, mvp, &reverse.row[j], 63);
        } else if (p->facing == 1) {
            for (j = 0; j < 4; ++j)
                effect_project_point_fixed(&xyz[j], &tmp, mv, mvp, &corners[j], 63);
        }

        effect_get_quad_uv_32(uv, p->u, p->v);
        (*(Quad *volatile *)buffer)[0] = header.quad;
        (*(Quad *volatile *)buffer)[1] = rgba;
        (*(Quad *volatile *)buffer)[3] = xyz[0].q;
        (*(Quad *volatile *)buffer)[5] = xyz[1].q;
        (*(Quad *volatile *)buffer)[7] = xyz[2].q;
        (*(Quad *volatile *)buffer)[9] = xyz[3].q;
        switch (p->frame) {
        case 0:
            (*(Quad *volatile *)buffer)[2] = uv[0];
            (*(Quad *volatile *)buffer)[4] = uv[1];
            (*(Quad *volatile *)buffer)[6] = uv[2];
            (*(Quad *volatile *)buffer)[8] = uv[3];
            break;
        case 1:
            (*(Quad *volatile *)buffer)[2] = uv[2];
            (*(Quad *volatile *)buffer)[4] = uv[0];
            (*(Quad *volatile *)buffer)[6] = uv[3];
            (*(Quad *volatile *)buffer)[8] = uv[1];
            break;
        case 2:
            (*(Quad *volatile *)buffer)[2] = uv[3];
            (*(Quad *volatile *)buffer)[4] = uv[2];
            (*(Quad *volatile *)buffer)[6] = uv[1];
            (*(Quad *volatile *)buffer)[8] = uv[0];
            break;
        case 3:
            (*(Quad *volatile *)buffer)[2] = uv[1];
            (*(Quad *volatile *)buffer)[4] = uv[3];
            (*(Quad *volatile *)buffer)[6] = uv[0];
            (*(Quad *volatile *)buffer)[8] = uv[2];
            break;
        }
        *(Quad *volatile *)buffer += 10;
    }
    ++scene->age;
}

void muzzle_flash_request(Vec4 *a0, Vec4 *a1, int a2) {
    struct Msg253 msg;
    int v1, v2;
    msg.f04 = 0x14;
    msg.f08 = 0;
    msg.f0c = 0;
    sceVu0CopyVector(&msg.v70, a0);
    sceVu0CopyVector(&msg.v80, a1);
    msg.f90 = 0;
    msg.f94 = 0.1f;
    switch (a2) {
    case 0:
        msg.f98 = 0;
        break;
    case 2:
        msg.f98 = 2;
        break;
    case 4:
        msg.f98 = 1;
        break;
    }
    effect_create(&msg);
    shadow_get_stage_and_room(&v1, &v2);
    if (v1 == 1 && v2 == 0xef) {
        sceVu0CopyVector(&msg.v70, a0);
        sceVu0CopyVector(&msg.v80, a1);
        msg.v70.x = -122000.0f - msg.v70.x;
        msg.v80.x *= -1.0f;
        effect_create(&msg);
    } else if (v1 == 0x10 && v2 == 0x32) {
        int ok = 1;
        if (!((event_flags_704 >> 11) & 1) && ((event_flags_704 >> 12) & 1)) {
            ok = 0;
        }
        if (ok) {
            sceVu0CopyVector(&msg.v70, a0);
            sceVu0CopyVector(&msg.v80, a1);
            msg.v70.z = 122800.0f - msg.v70.z;
            msg.v80.z *= -1.0f;
            effect_create(&msg);
        }
    }
}

int muzzle_flash_begin(void)
{
    int enabled, result;
    Queue *queue;
    Descriptor descriptor = muzzle_flash_begin_packet;

    /* The enabled value is a packet count, a command field and the result. */
    result = enabled = 1;
    descriptor.command = (unsigned long long)(long long)gs_display_get_zbuf_page() |
                         ((unsigned long long)enabled << 32) | 0x0a000000;
    if (map_get_area() == 12) {
        queue = effect_packet_open(2, 4, 0);
    } else {
        queue = effect_packet_open(enabled, 4, 0);
    }
    sh3_packet_copy4(queue->next, &descriptor);
    queue->next++;
    return result;
}

int muzzle_flash_end(void) { return 0x1; }

int muzzle_flash_step(unsigned int address, void *a1) {
    int ret = 1;
    register struct Obj253 *a0 = (struct Obj253 *)address;
    char buf[0x40];
    switch (a0->f10) {
    case 0:
        muzzle_flash_setup((Obj *)a0, (Arg *)a1);
        effect_get_clip_matrix(buf);
        if (effect_count_clipped_points(buf, a0->f20, 1) == 0) {
            muzzle_flash_draw((void *)a0, a1);
        }
        a0->f14 += frame_get_seconds();
        a0->f10 = 1;
        break;
    case 1:
        if (a0->f14 > a0->f18) {
            a0->f10 = 2;
        }
        effect_get_clip_matrix(buf);
        if (effect_count_clipped_points(buf, a0->f20, 1) == 0) {
            muzzle_flash_draw((void *)a0, a1);
        }
        a0->f14 += frame_get_seconds();
        break;
    case 2:
    default:
        a0->f00 = 0;
        ret = 0;
        break;
    }
    return ret;
}
