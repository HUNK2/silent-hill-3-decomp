/* effect/eff_blood_spray: 0x0024dc50 to 0x002505b0. The grouping is well supported. */

#include "effect_request.h"
#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-packet-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-scale-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/effect/eff_blood_spray.h"
#include "game/cutscene/cutscene_play.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/effect/effect_packet_queue.h"
#include "game/effect/effect_projection.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"
#include "game/stage/scene_environment.h"

typedef struct Obj Obj;

typedef union Intensity Intensity;
typedef struct Preset Preset;

typedef struct Effect2 Effect2;
typedef struct Item Item;
typedef struct Batch Batch;

struct Obj {
    unsigned char fields[12];
    unsigned short type;
    char pad1[354];
    unsigned short f170;
};

union Intensity {
    Obj *contact;
    float value;
    int word;
};
typedef struct { int type; int reserved; int type_is_fixed; } Configuration;

/* Inferred effect setup. The caller must select a group from 0 through
 * 7 and an index valid for that group's preset table. */
struct Preset {
    signed char mode;
    float fadeStart;
    float fadeEnd;
    float fadeFrames;
    float opacityStart;
    float opacityEnd;
    float opacityTime;
    float frames;
    float frames_20;
    float bounce;
};
typedef struct { int work[5]; float time,duration; int mode; short group; __int128 pos,rot; float scale; signed char index; } Effect_24e180;
typedef struct { __int128 header,pos,rot; float scale; int data; short group,other; signed char index; } Setup;

typedef struct {
    float initial;
    float target;
    float duration;
    float rate;
} Transition;
typedef struct {
    float elapsed;
    float duration;
    unsigned char texture;
    unsigned char nextTexture;
    unsigned char frame;
    unsigned char reserved[5];
    Vector position;
    Vector velocity;
    Vector acceleration;
    Transition fade;
    Transition size;
} Particle;
struct Source { char reserved[0x20]; Vector position; };
struct Effect2 {
    unsigned char reserved00[28];
    unsigned int count;
    unsigned char reserved20[16];
    Vector position;
    Vector direction;
    struct Source *source;
    signed char profile;
    unsigned char reserved55[11];
    Particle particles[1];
};
typedef struct {
    float time, delay;
    unsigned char u, v, frame;
    Vector position, displacement, rotation;
    float size[4], opacity[4];
} Particle_24ecb0;
typedef struct {
    int work[7];
    unsigned int count;
    char unk[16];
    Vector emitter, heading;
    char pad50[4];
    signed char preset;
    char pad55[11];
    Particle_24ecb0 items[1];
} Scene;
typedef struct {
    unsigned elapsed;
    float duration;
    unsigned char texture;
    unsigned char nextTexture;
    unsigned char frame;
    unsigned char reserved[5];
    Vector position;
    Vector velocity;
    Vector acceleration;
    Transition fade;
    Transition size;
} Particle_24f260;
typedef struct {
    unsigned char reserved00[0x1c];
    unsigned count;
    unsigned char reserved20[0x10];
    Vector position;
    Vector direction;
    unsigned char reserved50[4];
    signed char profile;
    unsigned char reserved55[11];
    Particle_24f260 particles[1];
} Effect_24f260;
typedef struct {
    float time, duration;
    unsigned char first, second, third;
    char reserved[5];
    Vector color, direction, velocity, size, spread;
} Effect_24f5b0;
typedef struct {
    char reserved0[0x1c];
    unsigned int count;
    char reserved1[0x10];
    Vector color, direction;
    char reserved2[4];
    signed char type;
    char reserved3[11];
    Effect_24f5b0 effects[1];
} Actor;
typedef struct { float value[10]; } Settings;
struct Item {
    float phase;
    float lifetime;
    unsigned char tileX;
    unsigned char tileY;
    signed char orientation;
    char padb[5];
    Vector position;
    Vector velocity;
    Vector acceleration;
    int sizeCurve[4];
    int opacityCurve;
    float limit;
    float limitTime;
};
struct Batch {
    char pad0[28];
    unsigned int count;
    char pad20[16];
    Vector basis[3];
    Item particles[1];
};
typedef __int128 *volatile *Packet;
/* One GIF packet template of 3 aligned quadwords. */
typedef struct {
    __int128 rows[3];
} Packet_250520;
typedef struct {
    int f0;
    char pad4[0xC];
    unsigned char f10;
    char pad11[3];
    float f14;
    float f18;
} Obj_2505b0;

extern void debug_printf(const char *, ...);
extern int rand(void);
extern void sceVu0ApplyMatrix(Vector *, const Matrix *, const Vector *);
extern void sceVu0MulMatrix(Matrix *, const Matrix *, const Matrix *);
extern void sceVu0ScaleVector(Vector *, const Vector *, float);
extern void sceVu0TransMatrix(Matrix *, const Matrix *, const Vector *);
extern void sceVu0FTOI0Vector(Vector *, const Vector *);
extern void sceVu0UnitMatrix(Matrix *);
extern void sceVu0RotMatrix(Matrix *, const Matrix *, const Vector *);
extern void *effect_packet_get_current(int);
extern Packet_250520 **effect_packet_open(int, int, int);
extern void effect_ramp_init(void *, float, float, float);
extern float effect_ramp_get_value(const void *, int, float);
extern void effect_make_facing_matrix(Matrix *, const Vector *, const void *, const void *);
extern void effect_get_quad_uv_32(Vector *, int, int);
extern void effect_get_upright_quad_corners(Vector *);
extern void effect_project_point_fixed(Vector *, Vector *, const Matrix *, const Matrix *, const Vector *, int);
extern int effect_get_world_screen_matrix(Matrix *);
extern void camera_get_position(Vector *);
extern int effect_create(const EffectRequest *);
extern void blood_spray_choose_enemy(int *a0, int *a1, Obj *a2);
extern void blood_spray_init(Effect_24e180 *e,Setup *s);
extern void blood_spray_init_type_0(Effect2 *effect);
extern void blood_spray_init_type_1(Effect2 *effect);
extern void blood_spray_init_type_2(Effect2 *effect);
extern void blood_spray_init_type_3(Scene *scene);
extern void blood_spray_init_type_4(Effect2 *effect);
extern void blood_spray_init_type_5(Effect_24f260 *effect);
extern void blood_spray_init_type_6(Actor *actor);
extern void blood_spray_init_type_7(Effect_24f260 *effect);
extern void blood_spray_move_particles(Batch *emitter);
extern const Vector *blood_get_color(void);
extern int blood_spray_preset_index;
extern Preset blood_spray_type_7_preset_table[];
extern const char eff_blood_spray_name_text[];
extern const float blood_spray_type_0_side_offset_length;
extern const float blood_spray_type_4_angle_spread;
extern const float blood_spray_type_4_initial_direction_y;
extern const float blood_spray_type_4_speed;
extern const float blood_spray_type_5_angle_spread;
extern float blood_spray_type_6_angle_spread;
extern const float blood_spray_type_7_angle_spread;
extern const Vector blood_spray_sprite_gif_tag;
extern const Vector blood_spray_quad_gif_tag;
extern const Matrix blood_spray_quad_corners;
extern const Packet_250520 blood_spray_register_packet;
extern Configuration blood_spray_choice;
extern int blood_spray_type_7_goes_upward;

/* Case labels inferred from a comparison chain. Types and field names provisional. */

void blood_spray_choose_player(int *object0, int *object1, unsigned char * object2)
{
    unsigned short value0;

    value0 = *(unsigned short *)(object2 + 0x170);
    switch (value0) {
    case 0x53:
    case 0x54:
    case 0x55:
    case 0x58:
    case 0x59:
        *object0 = 2;
        *object1 = 0;
        break;
    case 0x56:
    case 0x57:
        *object0 = 2;
        *object1 = 5;
        break;
    case 0x7a:
        *object0 = 1;
        *object1 = 1;
        break;
    default:
        *object0 = 2;
        *object1 = 4;
        break;
    }
}

/* SH3_RODATA 0x003c54e0 */
void blood_spray_choose_enemy(int *a0, int *a1, Obj *a2) {
    switch (a2->f170) {
    case 1: case 2:
        *a0 = 0; *a1 = 3; break;
    case 4:
        *a0 = 3; *a1 = 0; break;
    case 6:
        *a0 = 0; *a1 = 3; break;
    case 3: case 5: case 7:
        *a0 = -1; break;
    case 8: case 9: case 10: case 11: case 12: case 13: case 14:
        *a0 = 2; *a1 = 1; break;
    case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22:
        *a0 = 1; *a1 = 1; break;
    case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30:
        *a0 = 1; *a1 = 2; break;
    case 31: case 32: case 33: case 34: case 35: case 36:
        *a0 = 2; *a1 = 0; break;
    case 38:
        *a0 = 2; *a1 = 1; break;
    case 37: case 39:
        *a0 = -1; break;
    case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47:
        *a0 = 1; *a1 = 2; break;
    case 48: case 50: case 51: case 52: case 53:
        *a0 = -1; break;
    case 54: case 55: case 56: case 57: case 58: case 59: case 60: case 61:
    case 62: case 63: case 64: case 65: case 66: case 67: case 68: case 69:
        *a0 = 1; *a1 = 1; break;
    case 70: case 71: case 72: case 73: case 74: case 75: case 76:
        *a0 = 0; *a1 = 3; break;
    case 77: case 78: case 79: case 80: case 81: case 82:
        *a0 = -1; break;
    default:
        *a0 = 1; *a1 = 2; break;
    }
    if (a2->type == 0x213) {
        *a0 = 1;
        *a1 = 2;
    }
}

/* Contact type 0x100 selects the first setup, any 0x2xx type the second.
   The third argument is a pointer whose raw bits are also copied to a float
   slot of the effect record. */
void blood_spray_start(const Vector *origin, const Vector *direction, Obj *argument, int unused4)
{
    extern Vector blood_spray_camera_position;
    Vector normal;
    volatile __int128 originCopy;
    EffectRequest effect;
    int *variant, *flags;

    cutscene_get_id();
    if (!argument) {
        debug_printf(eff_blood_spray_name_text);
        return;
    }
    effect.object_id = 0;
    effect.effect_class = 34;
    effect.id_output = 0;
    originCopy = origin->quad;
    sh3_vu_normalize3(&normal, direction);
    sh3_vu_scale4(&normal, &normal, -1.0f);
    if (!blood_spray_choice.type_is_fixed) {
        Obj *contact = *(Obj **)&argument;
        if (contact) {
            if (contact->type == 0x100 ? 1 : 0)
                blood_spray_choose_player((int *)&blood_spray_choice, &blood_spray_preset_index, (unsigned char *)contact);
            else if (((short)contact->type >> 8) == 2 ? 1 : 0)
                blood_spray_choose_enemy((int *)&blood_spray_choice, &blood_spray_preset_index, contact);
        }
    }
    if (blood_spray_choice.type >= 0) {
        effect.position.quad = originCopy;
        effect.direction.quad = normal.quad;
        variant = &effect.variant;
        flags = &effect.index;
        *variant = blood_spray_choice.type;
        *flags = blood_spray_preset_index;
        effect.intensity = *(float *)&argument;
        if (cutscene_get_id()) {
            camera_get_position(&blood_spray_camera_position);
        } else {
            camera_get_position(&blood_spray_camera_position);
        }
        effect_create(&effect);
        *variant = 5;
        *flags = 0;
        effect_create(&effect);
        if (blood_spray_choice.type == 0) {
            *variant = 4;
            *flags = 1;
            effect_create(&effect);
        }
    }
}

void blood_spray_start_mall_f_00(const Vector *origin, const Vector *direction, Obj *contact, int unused4)
{
    extern Vector blood_spray_camera_position;
    Vector normal;
    volatile __int128 originCopy;
    EffectRequest effect;
    float range;

    cutscene_get_id();
    effect.object_id = 0;
    effect.effect_class = 34;
    effect.id_output = 0;
    originCopy = origin->quad;
    sh3_vu_normalize3(&normal, direction);
    sh3_vu_scale4(&normal, &normal, -1.0f);
    effect.position.quad = originCopy;
    effect.direction.quad = normal.quad;
    range = cutscene_get_frame();
    if (0.0f == range)
        range = cutscene_stream_get_frame();
    if (range < 1385.0f) {
        effect.index = 0;
        effect.variant = 6;
    } else {
        effect.index = 0;
        effect.variant = 4;
    }
    /* The raw argument word is copied through an FPR, as in blood_spray_start. */
    effect.intensity = *(float *)&contact;
    camera_get_position(&blood_spray_camera_position);
    effect_create(&effect);
    effect.variant = 5;
    effect.index = 0;
    effect_create(&effect);
}

/* SH3_RODATA 0x003c5630 */
void blood_spray_init(Effect_24e180 *e,Setup *s)
{
    extern Preset blood_spray_type_0_preset_table[];
    extern Preset blood_spray_type_1_preset_table[];
    extern Preset blood_spray_type_2_preset_table[];
    extern Preset blood_spray_type_3_preset_table[];
    extern Preset blood_spray_type_4_preset_table[];
    extern Preset blood_spray_type_5_preset_table[];
    extern Preset blood_spray_type_6_preset_table[];
    Preset *p;
    e->group=s->group;
    e->index=s->index;
    switch(e->group){
    case 0: p=&blood_spray_type_0_preset_table[e->index]; break;
    case 1: p=&blood_spray_type_1_preset_table[e->index]; break;
    case 2: p=&blood_spray_type_2_preset_table[e->index]; break;
    case 3: p=&blood_spray_type_3_preset_table[e->index]; break;
    case 4: p=&blood_spray_type_4_preset_table[e->index]; break;
    case 5: p=&blood_spray_type_5_preset_table[e->index]; break;
    case 6: p=&blood_spray_type_6_preset_table[e->index]; break;
    case 7: p=&blood_spray_type_7_preset_table[e->index]; break;
    }
    e->time=0;
    e->duration=(1.0f/30.0f)*p->frames_20;
    e->mode=p->mode;
    if(cutscene_get_id()==5){
        float frame=cutscene_get_frame();
        if(frame==0)frame=cutscene_stream_get_frame();
        if(frame<1385)e->mode=1;
    }
    e->pos=s->pos;
    e->rot=s->rot;
    e->scale=s->scale;
    blood_spray_init_particles((int)e);
}

/* SH3_RODATA 0x003c5650 */
void blood_spray_init_particles(int arg0)
{
    switch(*(short *)(arg0 + 0x20)) {
    case 0:
        blood_spray_init_type_0((Effect2 *)arg0);
        break;
    case 1:
        blood_spray_init_type_1((Effect2 *)arg0);
        break;
    case 2:
        blood_spray_init_type_2((Effect2 *)arg0);
        break;
    case 3:
        blood_spray_init_type_3((Scene *)arg0);
        break;
    case 4:
        blood_spray_init_type_4((Effect2 *)arg0);
        break;
    case 5:
        blood_spray_init_type_5((Effect_24f260 *)arg0);
        break;
    case 6:
        blood_spray_init_type_6((Actor *)arg0);
        break;
    case 7:
        blood_spray_init_type_7((Effect_24f260 *)arg0);
    }
}

void blood_spray_init_type_0(Effect2 *effect)
{
    extern const Preset blood_spray_type_0_preset_table[];
    unsigned index;
    const Preset *profile = &blood_spray_type_0_preset_table[effect->profile];
    Vector initial, angles;
    Matrix rotation;
    Vector offset, camera;
    float alignment;

    initial.quad = effect->direction.quad;
    initial.v[1] = 0.5f;
    sh3_vu_normalize3(&initial, &initial);
    camera_get_position(&camera);
    offset.quad = effect->direction.quad;
    offset.v[1] = 0.0f;
    sh3_vu_normalize3(&offset, &offset);
    sh3_vu_sub4(&camera, &camera, &effect->source->position);
    camera.v[1] = 0.0f;
    sh3_vu_normalize3(&camera, &camera);
    alignment = sh3_fpu_dot3(offset.v, camera.v);
    if (alignment < 0.0f)
        alignment *= -1.0f;
    sh3_vu_scale4(&offset, &offset, blood_spray_type_0_side_offset_length * (1.0f - alignment));

    index = 0;
    goto check;

prepare:
    {
        Particle *particle = &effect->particles[index];
        float scale;
        Vector *position, *displacement;

        particle->elapsed = 0.0f;
        particle->duration = (1.0f / 30.0f) * profile->frames;
        effect_ramp_init(&particle->size, profile->opacityStart, profile->opacityEnd,
                     (1.0f / 30.0f) * profile->opacityTime);
        effect_ramp_init(&particle->fade, profile->fadeStart, profile->fadeEnd,
                     (1.0f / 30.0f) * profile->fadeFrames);
        if (!index) {
            particle->texture = 8;
            particle->nextTexture = 3;
        } else {
            switch (rand() / 536870911) {
            case 0:
                particle->texture = 1;
                particle->nextTexture = 4;
                break;
            case 1:
                particle->texture = 2;
                particle->nextTexture = 4;
                break;
            case 2:
                particle->texture = 3;
                particle->nextTexture = 4;
                break;
            case 3:
                particle->texture = 4;
                particle->nextTexture = 4;
                break;
            }
        }
        particle->frame = rand() / 536870911;
        *(position = &particle->position) = effect->position;
        sh3_vec_direction(displacement = &offset, position, position);
        angles.v[0] = 0.3f * ((float)rand() / 2147483648.0f - 0.5f);
        angles.v[1] = 0.3f * ((float)rand() / 2147483648.0f - 0.5f);
        angles.v[2] = 0.3f * ((float)rand() / 2147483648.0f - 0.5f);
        angles.v[3] = 1.0f;
        sceVu0UnitMatrix(&rotation);
        sceVu0RotMatrix(&rotation, &rotation, &angles);
        sceVu0ApplyMatrix(&particle->velocity, &rotation, &initial);
        scale = 70.0f * (1.0f + 0.2f * ((float)rand() / 2147483648.0f - 0.5f));
        sh3_vu_scale4(&particle->velocity, &particle->velocity, scale);
        particle->acceleration.v[3] = 0.0f;
        particle->acceleration.v[2] = 0.0f;
        particle->acceleration.v[0] = 0.0f;
        particle->acceleration.v[1] = 5.444445f * profile->bounce;
        ++index;
    }

check:
    if (index < effect->count)
        goto prepare;
}

void blood_spray_init_type_1(Effect2 *effect)
{
    extern const Preset blood_spray_type_1_preset_table[];
    unsigned index;
    const Preset *profile = &blood_spray_type_1_preset_table[effect->profile];
    Vector initial;
    initial.quad = effect->direction.quad;
    initial.v[1] = -0.5f;
    sh3_vu_normalize3(&initial, &initial);
    index = 0;
    goto check;

prepare:
    {
        Particle *particle = &effect->particles[index];
        float scale;

        particle->elapsed -= (1.0f / 30.0f) * (float)(int)index;
        particle->duration = (1.0f / 30.0f) * profile->frames;
        effect_ramp_init(&particle->size, profile->opacityStart, profile->opacityEnd,
                     (1.0f / 30.0f) * profile->opacityTime);
        effect_ramp_init(&particle->fade, profile->fadeStart, profile->fadeEnd,
                     (1.0f / 30.0f) * profile->fadeFrames);

        particle->texture = 7;
        particle->nextTexture = 0;
        particle->frame = 0;
        particle->position = effect->position;
        scale = 20.0f * (1.0f + 0.2f * ((float)rand() / 2147483648.0f - 0.5f));
        sh3_scale_xyzw(&initial, &particle->velocity, scale);
        particle->acceleration.v[3] = 0.0f;
        particle->acceleration.v[2] = 0.0f;
        particle->acceleration.v[0] = 0.0f;
        particle->acceleration.v[1] = 5.444445f * profile->bounce;
        ++index;
    }

check:
    if (index < effect->count)
        goto prepare;
}

static inline float stagger(float count, float seconds, int slot)
{
    return seconds * (count * (float)slot);
}
void blood_spray_init_type_2(Effect2 *effect)
{
    extern const Preset blood_spray_type_2_preset_table[];
    unsigned index;
    const Preset *profile = &blood_spray_type_2_preset_table[effect->profile];
    Vector initial;
    initial.quad = effect->direction.quad;
    initial.v[1] = -1.0f;
    sh3_vu_normalize3(&initial, &initial);
    index = 0;
    goto check;

prepare:
    {
        Particle *particle = &effect->particles[index];
        float scale, count, seconds;

        particle->elapsed = 0.0f;
        particle->elapsed -= stagger(count = 2.0f, seconds = 1.0f / 30.0f, (int)index);
        particle->duration = (1.0f / 30.0f) * profile->frames;
        effect_ramp_init(&particle->size, profile->opacityStart, profile->opacityEnd,
                     (1.0f / 30.0f) * profile->opacityTime);
        effect_ramp_init(&particle->fade, profile->fadeStart, profile->fadeEnd,
                     (1.0f / 30.0f) * profile->fadeFrames);

        particle->texture = 7;
        particle->nextTexture = 0;
        particle->frame = 0;
        particle->position = effect->position;
        scale = 15.0f * (1.0f + 0.2f * ((float)rand() / 2147483648.0f - 0.5f));
        sh3_scale_xyzw(&initial, &particle->velocity, scale);
        particle->acceleration.v[3] = 0.0f;
        particle->acceleration.v[2] = 0.0f;
        particle->acceleration.v[0] = 0.0f;
        particle->acceleration.v[1] = 5.444445f * profile->bounce;
        ++index;
    }

check:
    if (index < effect->count)
        goto prepare;
}

void blood_spray_init_type_3(Scene *scene)
{
    extern const Preset blood_spray_type_3_preset_table[];
    Vector axis;
    int i;
    const Preset *preset;
    Particle_24ecb0 *item;
    unsigned int step;
    float *vertical;

    preset = &blood_spray_type_3_preset_table[scene->preset];
    vertical = &axis.v[1];
    axis.quad = scene->heading.quad;
    *vertical = 0.0f;
    sh3_vu_normalize3(&axis, &axis);
    sh3_scale_xyzw(&axis, &axis, 0.5f);

    i = 0;
    step = 0;
    while ((unsigned int)i < scene->count) {
        Scene *shifted = (Scene *)((char *)scene + step);
        float sample, centered, spread, factor;
        item = shifted->items;
        shifted->items[0].time = (1.0f / 30.0f) * (-1.0f * (float)i);
        shifted->items[0].delay = (1.0f / 30.0f) * preset->frames;
        effect_ramp_init(item->opacity, preset->opacityStart, preset->opacityEnd,
                      (1.0f / 30.0f) * preset->opacityTime);
        effect_ramp_init(item->size, preset->fadeStart, preset->fadeEnd,
                      (1.0f / 30.0f) * preset->fadeFrames);
        item->u = 5;
        item->v = 2;
        item->frame = rand() / 0x1fffffff;
        item->position.quad = scene->emitter.quad;
        sample = (float)rand() / 2147483648.0f;
        centered = sample - 0.5f;
        spread = 0.3f * centered;
        factor = 1.0f + spread;
        *vertical = -1.0f * factor;
        sample = (float)rand() / 2147483648.0f;
        centered = sample - 0.5f;
        spread = 0.2f * centered;
        factor = 1.0f + spread;
        sh3_scale_xyzw(&axis, &item->displacement, 20.0f * factor);
        step += sizeof(Particle_24ecb0);
        ++i;
        item->rotation.v[3] = 0.0f;
        item->rotation.v[2] = 0.0f;
        item->rotation.v[0] = 0.0f;
        item->rotation.v[1] = 5.4444451332092285f * preset->bounce;
    }
}

void blood_spray_init_type_4(Effect2 *effect)
{
    extern const Preset blood_spray_type_4_preset_table[];
    unsigned index;
    const Preset *profile = &blood_spray_type_4_preset_table[effect->profile];
    Vector initial;
    Vector angles;
    Matrix rotation;

    float *vertical;

    initial.quad = effect->direction.quad;
    vertical = &initial.v[1];
    *vertical = 0.0f;
    sh3_vu_normalize3(&initial, &initial);
    index = 0;
    vertical = &initial.v[1];
    *vertical = blood_spray_type_4_initial_direction_y;
    goto check;

prepare:
    {
        Particle *particle = &effect->particles[index];
        float scale, count, seconds;
        particle->elapsed = stagger(count = -1.0f, seconds = 1.0f / 30.0f, (int)index);
        particle->duration = (1.0f / 30.0f) * profile->frames;
        effect_ramp_init(&particle->size, profile->opacityStart, profile->opacityEnd,
                     (1.0f / 30.0f) * profile->opacityTime);
        effect_ramp_init(&particle->fade, profile->fadeStart, profile->fadeEnd,
                     (1.0f / 30.0f) * profile->fadeFrames);

        switch (rand() / 1073741823) {
        case 0:
            particle->texture = 3;
            particle->nextTexture = 0;
            break;
        case 1:
            particle->texture = 1;
            particle->nextTexture = 0;
            break;
        }
        particle->frame = 0;
        particle->position = effect->position;
        angles.v[0] = blood_spray_type_4_angle_spread * ((float)rand() / 2147483648.0f - 0.5f);
        angles.v[1] = blood_spray_type_4_angle_spread * ((float)rand() / 2147483648.0f - 0.5f);
        angles.v[2] = blood_spray_type_4_angle_spread * ((float)rand() / 2147483648.0f - 0.5f);
        angles.v[3] = 1.0f;
        sceVu0UnitMatrix(&rotation);
        sceVu0RotMatrix(&rotation, &rotation, &angles);
        sceVu0ApplyMatrix(&particle->velocity, &rotation, &initial);
        scale = blood_spray_type_4_speed * (1.0f + 0.2f * ((float)rand() / 2147483648.0f - 0.5f));
        sh3_vu_scale4(&particle->velocity, &particle->velocity, scale);
        particle->acceleration.v[3] = 0.0f;
        particle->acceleration.v[2] = 0.0f;
        particle->acceleration.v[0] = 0.0f;
        particle->acceleration.v[1] = 5.444445f * profile->bounce;
        ++index;
    }

check:
    if (index < effect->count)
        goto prepare;
}

void blood_spray_init_type_5(Effect_24f260 *effect)
{
    extern const Preset blood_spray_type_5_preset_table[];
    unsigned index;
    const Preset *profile = &blood_spray_type_5_preset_table[effect->profile];
    Vector initial;
    Vector angles;
    Matrix rotation;

    float *vertical;

    initial.quad = effect->direction.quad;
    initial.v[1] = 0.0f;
    sh3_vu_scale4(initial.v, initial.v, 1.5f);

    index = 0;
    vertical = &initial.v[1];
    *vertical = -1.0f;
    goto check;

prepare:
    {
        Particle_24f260 *particle = &effect->particles[index];
        float scale;

        particle->elapsed = 0;
        particle->duration = (1.0f / 30.0f) * profile->frames;
        effect_ramp_init(&particle->size, profile->opacityStart, profile->opacityEnd,
                     (1.0f / 30.0f) * profile->opacityTime);
        effect_ramp_init(&particle->fade, profile->fadeStart, profile->fadeEnd,
                     (1.0f / 30.0f) * profile->fadeFrames);

        switch (rand() / 429496729) {
        case 0:
            particle->texture = 0;
            particle->nextTexture = 2;
            break;
        case 1:
            particle->texture = 1;
            particle->nextTexture = 2;
            break;
        case 2:
            particle->texture = 2;
            particle->nextTexture = 2;
            break;
        case 3:
            particle->texture = 1;
            particle->nextTexture = 2;
            break;
        case 4:
            particle->texture = 2;
            particle->nextTexture = 2;
            break;
        }
        particle->frame = 0;
        particle->position = effect->position;
        angles.v[0] = blood_spray_type_5_angle_spread * ((float)rand() / 2147483648.0f - 0.5f);
        angles.v[1] = blood_spray_type_5_angle_spread * ((float)rand() / 2147483648.0f - 0.5f);
        angles.v[2] = blood_spray_type_5_angle_spread * ((float)rand() / 2147483648.0f - 0.5f);
        angles.v[3] = 1.0f;
        sceVu0UnitMatrix(&rotation);
        sceVu0RotMatrix(&rotation, &rotation, &angles);
        sceVu0ApplyMatrix(&particle->velocity, &rotation, &initial);
        scale = 20.0f * (1.0f + 0.2f * ((float)rand() / 2147483648.0f - 0.5f));
        sh3_vu_scale4(&particle->velocity, &particle->velocity, scale);
        particle->acceleration.v[3] = 0.0f;
        particle->acceleration.v[2] = 0.0f;
        particle->acceleration.v[0] = 0.0f;
        particle->acceleration.v[1] = 5.444445f * profile->bounce;
        ++index;
    }

check:
    if (index < effect->count)
        goto prepare;
}

void blood_spray_init_type_6(Actor *actor)
{
    extern const Settings blood_spray_type_6_preset_table[];
    register unsigned int index;
    const Settings *settings = &blood_spray_type_6_preset_table[actor->type];
    register Effect_24f5b0 *effect;
    Vector direction, rotation;
    Matrix orientation;
    unsigned int offset;

    direction.quad = actor->direction.quad;
    direction.v[1] = 0.5f;
    sh3_vu_normalize3(&direction, &direction);

    for (index = 0, offset = 0; index < actor->count; offset += sizeof(Effect_24f5b0), ++index) {
        Actor *slot = (Actor *)((char *)actor + offset);
        slot->effects->time = 0.0f;
        effect = slot->effects;
        effect->duration = (1.0f / 30.0f) * settings->value[7];
        effect_ramp_init(&effect->spread, settings->value[4], settings->value[5],
                    (1.0f / 30.0f) * settings->value[6]);
        effect_ramp_init(&effect->size, settings->value[1], settings->value[2],
                    (1.0f / 30.0f) * settings->value[3]);
        effect->first = 4;
        effect->second = 3;
        effect->third = 2;
        effect->color.quad = actor->color.quad;
        rotation.v[0] = blood_spray_type_6_angle_spread * ((float)rand() / 2147483648.0f - 0.5f);
        rotation.v[1] = blood_spray_type_6_angle_spread * ((float)rand() / 2147483648.0f - 0.5f);
        rotation.v[2] = blood_spray_type_6_angle_spread * ((float)rand() / 2147483648.0f - 0.5f);
        rotation.v[3] = 1.0f;
        sceVu0UnitMatrix(&orientation);
        sceVu0RotMatrix(&orientation, &orientation, &rotation);
        sceVu0ApplyMatrix(&effect->direction, &orientation, &direction);
        sh3_vu_scale4(&effect->direction, &effect->direction, 40.0f);
        effect->velocity.v[3] = 0.0f;
        effect->velocity.v[2] = 0.0f;
        effect->velocity.v[0] = 0.0f;
        effect->velocity.v[1] = 5.4444451332092285f * settings->value[9];
    }
}

void blood_spray_init_type_7(Effect_24f260 *effect)
{
    extern const Preset blood_spray_type_5_preset_table[];
    unsigned index;
    const Preset *profile = &blood_spray_type_5_preset_table[effect->profile];
    Vector initial;
    Vector angles;
    Matrix rotation;

    float *vertical;

    initial.quad = effect->direction.quad;
    initial.v[1] = 0.0f;
    sh3_vu_scale4(initial.v, initial.v, 1.5f);

    vertical = &initial.v[1];
    if (blood_spray_type_7_goes_upward)
        *vertical = -1.0f;
    else
        *vertical = 1.0f;
    index = 0;
    goto check;

prepare:
    {
        Particle_24f260 *particle = &effect->particles[index];
        float scale;

        particle->elapsed = 0;
        particle->duration = (1.0f / 30.0f) * profile->frames;
        effect_ramp_init(&particle->size, profile->opacityStart, profile->opacityEnd,
                     (1.0f / 30.0f) * profile->opacityTime);
        effect_ramp_init(&particle->fade, profile->fadeStart, profile->fadeEnd,
                     (1.0f / 30.0f) * profile->fadeFrames);

        switch (rand() / 429496729) {
        case 0:
            particle->texture = 0;
            particle->nextTexture = 2;
            break;
        case 1:
            particle->texture = 1;
            particle->nextTexture = 2;
            break;
        case 2:
            particle->texture = 2;
            particle->nextTexture = 2;
            break;
        case 3:
            particle->texture = 1;
            particle->nextTexture = 2;
            break;
        case 4:
            particle->texture = 2;
            particle->nextTexture = 2;
            break;
        }
        particle->frame = 0;
        particle->position = effect->position;
        angles.v[0] = blood_spray_type_7_angle_spread * ((float)rand() / 2147483648.0f - 0.5f);
        angles.v[1] = blood_spray_type_7_angle_spread * ((float)rand() / 2147483648.0f - 0.5f);
        angles.v[2] = blood_spray_type_7_angle_spread * ((float)rand() / 2147483648.0f - 0.5f);
        angles.v[3] = 1.0f;
        sceVu0UnitMatrix(&rotation);
        sceVu0RotMatrix(&rotation, &rotation, &angles);
        sceVu0ApplyMatrix(&particle->velocity, &rotation, &initial);
        scale = 20.0f * (1.0f + 0.2f * ((float)rand() / 2147483648.0f - 0.5f));
        sh3_vu_scale4(&particle->velocity, &particle->velocity, scale);
        particle->acceleration.v[3] = 0.0f;
        particle->acceleration.v[2] = 0.0f;
        particle->acceleration.v[0] = 0.0f;
        particle->acceleration.v[1] = 5.444445f * profile->bounce;
        ++index;
    }

check:
    if (index < effect->count)
        goto prepare;
}

void blood_spray_move_particles(Batch *emitter)
{
    float delta = frame_get_seconds();
    float age;
    float scale = 30.0f * delta;
    Vector accelerationStep, velocityStep;
    unsigned i;
    for (i = 0; i < emitter->count; ++i) {
        Item *particle = &emitter->particles[i];
        age = particle->phase;
        if (!(age < 0.0f) && age < particle->lifetime) {
            sh3_vu_scale4(&accelerationStep, &particle->acceleration, scale);
            sh3_vu_add4(&particle->velocity, &particle->velocity, &accelerationStep);
            sh3_vu_scale4(&velocityStep, &particle->velocity, scale);
            sh3_vu_add4(&particle->position, &particle->position, &velocityStep);
        }
        particle->phase += delta;
    }
}

/* SH3_RODATA 0x003c5670 */
void blood_spray_draw(int arg0,int arg1)
{
    switch(*(short *)(arg0 + 0x20)) {
    case 0:
        blood_spray_draw_sprites((void *)arg0,(void *)arg1);
        break;
    case 1:
        blood_spray_draw_sprites((void *)arg0,(void *)arg1);
        break;
    case 2:
        blood_spray_draw_sprites((void *)arg0,(void *)arg1);
        break;
    case 3:
        blood_spray_draw_sprites((void *)arg0,(void *)arg1);
        break;
    case 4:
        blood_spray_draw_oriented_quads((void *)arg0,(void *)arg1);
        break;
    case 5:
        blood_spray_draw_oriented_quads((void *)arg0,(void *)arg1);
        break;
    case 6:
        blood_spray_draw_sprites((void *)arg0,(void *)arg1);
        break;
    case 7:
        blood_spray_draw_oriented_quads((void *)arg0,(void *)arg1);
    }
}

void blood_spray_draw_sprites(void *source, void *unused2)
{
    register Packet packet;
    register unsigned i;
    register Item *item;
    register unsigned offset;
    register Vector *right;
    register Batch *batch = source;
    Vector tag = blood_spray_sprite_gif_tag;
    Vector projected[4], encoded, color, factor;
    Matrix view, model, drawing, clipping, clipModel;
    Vector uv[4], bounds[4];
    int mode, unused;

    if (effect_packet_get_free_bytes(1) < batch->count * 96 + 10)
        return;
    packet = effect_packet_get_current(1);
    effect_get_upright_quad_corners(bounds);
    shadow_get_stage_and_room(&mode, &unused);
    blood_spray_move_particles(batch);
    effect_get_world_screen_matrix(&view);
    effect_get_clip_matrix(&clipping);

    for (i = 0, offset = 0; i < batch->count; offset += sizeof(Item), ++i) {
        float size, zero;
        item = (Item *)((char *)batch + offset + 0x60);
        effect_get_billboard_matrix(&model);
        size = effect_ramp_get_value(item->sizeCurve, 1, item->phase);
        sceVu0ScaleVector(&model.row[0], &model.row[0], size);
        sceVu0ScaleVector(&model.row[1], &model.row[1], size);
        sceVu0ScaleVector(&model.row[2], &model.row[2], size);
        sceVu0TransMatrix(&model, &model, &item->position);
        sceVu0MulMatrix(&drawing, &view, &model);
        sceVu0MulMatrix(&clipModel, &clipping, &model);
        color.quad = blood_get_color()->quad;
        {
            float result = effect_ramp_get_value(&item->opacityCurve, 1, item->phase);
            float *opacity = &color.v[3];
        *opacity = result;
        if (item->phase >= item->limitTime)
            *opacity = item->limit;
        zero = 0.0f;
        if (*opacity <= zero)
            *opacity = zero;
        }
        effect_project_point_fixed(&projected[0], &factor, &drawing, &clipModel, bounds, 63);
        effect_project_point_fixed(right = &projected[3], &factor, &drawing, &clipModel, &bounds[3], 63);
        if (mode == 12) {
            float base = scene_get_fog_offset();
            float value = base + factor.v[2] * scene_get_fog_scale();
            value = sh3_fpu_clamp(value, zero, 255.0f);
            sh3_vu_scale4(&color, &color, value / 255.0f);
        }
        sceVu0FTOI0Vector(&encoded, &color);
        effect_get_quad_uv_32(uv, item->tileX, item->tileY);
        (*packet)[0] = tag.quad;
        (*packet)[1] = encoded.quad;
        (*packet)[3] = projected[0].quad;
        (*packet)[5] = right->quad;

        switch (item->orientation) {
        case 0:
            (*packet)[2] = uv[0].quad;
            (*packet)[4] = uv[3].quad;
            break;
        case 1:
            (*packet)[2] = uv[2].quad;
            (*packet)[4] = uv[1].quad;
            break;
        case 2:
            (*packet)[2] = uv[3].quad;
            (*packet)[4] = uv[0].quad;
            break;
        case 3:
            (*packet)[2] = uv[1].quad;
            (*packet)[4] = uv[2].quad;
            break;
        }
        (*packet) += 6;
    }
}

void blood_spray_draw_oriented_quads(void *source, void *unused2)
{
    extern const char blood_spray_camera_position[];
    register Packet packet;
    register unsigned i;
    register Item *item;
    register unsigned offset;
    register Vector *second, *third, *right;
    register Batch *batch = source;
    Vector tag = blood_spray_quad_gif_tag;
    Vector projected[4], encoded, color, factor;
    Matrix view, model, drawing, clipping, clipModel;
    Vector uv[4];
    Matrix bounds = blood_spray_quad_corners;
    int mode, unused;

    if (effect_packet_get_free_bytes(1) < batch->count * 160 + 10)
        return;
    packet = effect_packet_get_current(1);
    shadow_get_stage_and_room(&mode, &unused);
    blood_spray_move_particles(batch);
    effect_get_world_screen_matrix(&view);
    effect_get_clip_matrix(&clipping);

    for (i = 0, offset = 0; i < batch->count; offset += sizeof(Item), ++i) {
        float size, zero;
        item = (Item *)((char *)batch + offset + 0x60);
        if (item->phase < (zero = 0.0f))
            continue;
        effect_make_facing_matrix(&model, batch->basis, blood_spray_camera_position, (const char *)item + 0x20);
        size = effect_ramp_get_value(item->sizeCurve, 1, item->phase);
        sceVu0ScaleVector(&model.row[0], &model.row[0], size);
        sceVu0ScaleVector(&model.row[1], &model.row[1], size);
        sceVu0ScaleVector(&model.row[2], &model.row[2], size);
        sceVu0TransMatrix(&model, &model, &item->position);
        sceVu0MulMatrix(&drawing, &view, &model);
        sceVu0MulMatrix(&clipModel, &clipping, &model);
        color.quad = blood_get_color()->quad;
        {
            float result = effect_ramp_get_value(&item->opacityCurve, 1, item->phase);
            float *opacity = &color.v[3];
        *opacity = result;
        if (!(item->phase < item->limitTime))
            *opacity = item->limit;

        if (*opacity <= zero)
            *opacity = zero;
        }
        effect_project_point_fixed(&projected[0], &factor, &drawing, &clipModel, &bounds.row[0], 63);
        effect_project_point_fixed(second = &projected[1], &factor, &drawing, &clipModel, &bounds.row[1], 63);
        effect_project_point_fixed(third = &projected[2], &factor, &drawing, &clipModel, &bounds.row[2], 63);
        effect_project_point_fixed(right = &projected[3], &factor, &drawing, &clipModel, &bounds.row[3], 63);
        if (mode == 12) {
            float base = scene_get_fog_offset();
            float value = base + factor.v[2] * scene_get_fog_scale();
            value = sh3_fpu_clamp(value, zero, 255.0f);
            sh3_vu_scale4(&color, &color, value / 255.0f);
        }
        sceVu0FTOI0Vector(&encoded, &color);
        effect_get_quad_uv_32(uv, item->tileX, item->tileY);
        (*packet)[0] = tag.quad;
        (*packet)[1] = encoded.quad;
        (*packet)[3] = projected[0].quad;
        (*packet)[5] = second->quad;
        (*packet)[7] = third->quad;
        (*packet)[9] = right->quad;

        switch (item->orientation) {
        case 0:
            (*packet)[2] = uv[0].quad;
            (*packet)[4] = uv[1].quad;
            (*packet)[6] = uv[2].quad;
            (*packet)[8] = uv[3].quad;
            break;
        case 1:
            (*packet)[2] = uv[2].quad;
            (*packet)[4] = uv[0].quad;
            (*packet)[6] = uv[3].quad;
            (*packet)[8] = uv[1].quad;
            break;
        case 2:
            (*packet)[2] = uv[3].quad;
            (*packet)[4] = uv[2].quad;
            (*packet)[6] = uv[1].quad;
            (*packet)[8] = uv[0].quad;
            break;
        case 3:
            (*packet)[2] = uv[1].quad;
            (*packet)[4] = uv[3].quad;
            (*packet)[6] = uv[0].quad;
            (*packet)[8] = uv[2].quad;
            break;
        }
        (*packet) += 10;
    }
}

int blood_spray_begin(void)
{
    int result;
    int channel;
    Packet_250520 **cursor;
    Packet_250520 packet;

    /* The channel requested from the packet buffer is also the result. */
    result = channel = 1;
    cursor = effect_packet_open(channel, 4, 0);
    packet = blood_spray_register_packet;
    sh3_packet_copy3(*cursor, &packet);
    ++*cursor;
    return result;
}

int blood_spray_end(void) { return 0x1; }

int blood_spray_step(unsigned int address, void *a1) {
    int ret = 1;
    Obj_2505b0 *o = (Obj_2505b0 *)address;
    switch (o->f10) {
        case 0:
            blood_spray_init((Effect_24e180 *)o, a1);
            blood_spray_draw((int)o, (int)a1);
            o->f10 = ret;
            goto result;
        case 1:
            if (o->f14 > o->f18) {
                o->f10 = 2;
            }
            blood_spray_draw((int)o, (int)a1);
            o->f14 += frame_get_seconds();
            goto result;
        case 2:
            o->f0 = 0;
            break;
        default:
            o->f0 = 0;
            break;
    }
    ret = 0;
result:
    return ret;
}
