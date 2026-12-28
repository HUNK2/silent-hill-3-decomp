/* effect/eff_blood_spread: 0x00250680 to 0x002521a0. The grouping is well supported. */

#include "effect_request.h"
#include "hit.h"
#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-packet-v1.h"
#include "ps2-helpers/vu-offset-v1.h"
#include "ps2-helpers/vu-scale-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/effect/eff_blood_spread.h"
#include "game/effect/effect_packet_queue.h"
#include "game/effect/effect_projection.h"
#include "game/main/frame_time.h"
#include "game/map/room_lookup.h"
#include "game/save/game_data.h"
#include "game/stage/scene_environment.h"

typedef struct Obj Obj;

typedef union Position Position;
typedef struct Parameters Parameters;

struct Obj {
    char pad00[12];
    unsigned short kind;
    char reserved0e[0x162];
    unsigned short hit_attack;
    char reserved172[0x4e];
    unsigned int status_flags;
};
/* Inferred collision flags, effect variant, and spawn packet. */

union Position {
    __int128 aligned;
    float axis[4];
    int v[4];
};
typedef struct {
    unsigned char fields[0x20];
    Position position;
} Anchor;
typedef union { Anchor *anchor; float scalar; } AnchorRef;
typedef struct {
    unsigned char reserved[0x10];
    Position position;
    Position direction;
    AnchorRef reference;
    unsigned char reserved34[4];
    signed char mode;
    unsigned char reserved39[3];
    signed char variant;
} Spawn;
typedef struct {
    int active;
    unsigned char reserved04[0x10];
    int frame;
    unsigned char reserved18[4];
    volatile unsigned int count;
    signed char mode;
    unsigned char reserved21[0xf];
    Position position;
    Position direction;
    Position endpoint;
    signed char variant;
} Effect_250ad0;
struct Parameters {
    signed char primary;
    signed char second;
    float fadePerParticle;
    float alternateEnd;
    float sizeStart;
    float end;
    float sizeTime;
    float opacityStart;
    float opacityEnd;
    float opacityTime;
    float frames;
    char reserved28[0x4];
    float distance;
    float primarySpacing;
    float alternateSpacing;
};

typedef struct { float start, end, time, rate; } Transition;
typedef struct {
    volatile signed char kind;
    char reserved01[3];
    float elapsed, duration;
    unsigned char texture, group, frame, reserved0f;
    float height;
    char reserved14[12];
    Vector position;
    Transition size, fade;
} Particle;
typedef struct {
    char reserved00[0x1c];
    unsigned count;
    char reserved20[0x20];
    Vector direction, endpoint;
    signed char variant;
    char reserved61[15];
    Particle particles[1];
} Effect_250de0;
typedef struct {
    char enabled;
    char reserved[3];
    float time, delay;
    unsigned char u, v, frame;
    Vector extra, position;
    float size[4], opacity[4];
} Particle_251310;
typedef struct {
    int work[7];
    unsigned int count;
    char reserved[32];
    Vector direction, center;
    signed char preset;
    char padding[15];
    Particle_251310 items[1];
} Scene;
typedef struct {
    unsigned char enabled;
    char reserved0[3];
    float time, duration;
    unsigned char shape, mode, variant;
    char reserved1[1];
    int active;
    char reserved2[12];
    Vector position, scale, size;
} Effect_251600;
typedef struct {
    char reserved0[0x1c];
    unsigned int count;
    char reserved1[0x20];
    Vector direction, position;
    signed char type;
    char reserved2[15];
    Effect_251600 effects[1];
} Actor;
typedef struct { float values[14]; } Settings;
/* Inferred textured particle, with two animation curves and four UV orientations. */

typedef float MatrixView[4][4];
typedef struct {
    signed char mode;
    char pad1[3];
    float time;
    char pad8[4];
    unsigned char u, v;
    signed char frame;
    char flags;
    float angle;
    float pad14[3];
    float pos[4], size[4], opacity[4];
} Particle_251b50;
typedef struct {
    int work[7];
    unsigned count;
    float fields[20];
    Particle_251b50 items[1];
} Scene_251b50;
/* Copy one GIF packet template to the context selected by the current mode. */
typedef struct {
    __int128 quadwords[3];
} Packet;
typedef struct Obj_2521a0 {
    int f00;
    char pad0[0xc];
    unsigned char f10;
} Obj_2521a0;

extern int debug_printf(const char *, ...);
extern void memset(void *, int, unsigned int);
extern int rand(void);
extern void sceVu0MulMatrix(MatrixView,MatrixView,MatrixView);
extern void sceVu0ScaleVector(float *,float *,float);
extern void sceVu0TransMatrix(MatrixView,MatrixView,float *);
extern void sceVu0FTOI0Vector(Quad *,float *);
extern void sceVu0UnitMatrix(MatrixView);
extern void sceVu0RotMatrixY(MatrixView,MatrixView,float);
extern float acosf(float);
extern Quad *volatile *effect_packet_get_current(int);
extern Packet **effect_packet_open(int, int, int);
extern void effect_ramp_init(void *, float, float, float);
extern float effect_ramp_get_value(float *,int,float);
extern void effect_get_quad_uv_32(Quad *,int,int);
extern void effect_get_flat_quad_corners(Vector *);
extern void effect_project_point_fixed(Position *,Vector *,MatrixView,MatrixView,Vector *,int);
extern int effect_get_world_screen_matrix(void *);
extern void collision_ray_test_floor(Hit *, void *, const Position *, const Position *);
extern int effect_create(EffectRequest *);
extern void blood_spread_choose_player(int *a0, int *a1, Obj *a2);
extern void blood_spread_choose_enemy(int *a0, int *a1, Obj *a2);
extern void blood_spread_init(Effect_250ad0 *effect, const Spawn *spawn);
extern void blood_spread_init_particles(Effect_250ad0 *effect);
extern void blood_spread_init_type_0(Effect_250de0 *effect);
extern void blood_spread_init_type_1(Scene *scene);
extern void blood_spread_init_type_2(Actor *actor);
extern void blood_spread_init_type_3(Scene *scene);
extern void blood_spread_draw(Scene_251b50 *scene);
extern Quad *blood_get_color(void);
extern int blood_spread_hit_type;
extern const char blood_spread_missing_contact_text[];
extern const Vector blood_spread_forward_axis;
extern float blood_spread_type_1_particle_spacing;
extern float blood_spread_type_3_particle_spacing;
extern float blood_spread_type_3_scatter_width;
extern const Vector blood_spread_quad_gif_tag;
extern float blood_spread_low_volume_size_scale;
extern float blood_spread_medium_volume_size_scale;
extern const Packet blood_spread_gs_state_packet;
extern signed char blood_spread_choice_is_locked;
extern int blood_spread_hit_variant;
extern float blood_spread_type_1_scatter_width;
extern const Parameters blood_spread_type_0_presets[];
extern const Parameters blood_spread_type_1_presets[];
extern const Parameters blood_spread_type_3_presets[];

/* SH3_RODATA 0x003c5690 */
void blood_spread_choose_player(int *a0, int *a1, Obj *a2) {
    switch (a2->hit_attack) {
    case 83: case 84: case 85: case 86: case 87: case 88: case 89:
        *a0 = 0; *a1 = 1; break;
    case 90: case 91: case 92: case 93: case 94: case 95: case 96:
    case 97: case 98: case 99: case 100: case 101: case 102: case 103:
    case 104: case 105: case 106: case 107: case 108: case 109: case 110:
        *a0 = 0; *a1 = 1; break;
    case 111: case 112: case 113: case 115:
        *a0 = 0; *a1 = 1; break;
    case 116: case 117: case 118: case 119:
        *a0 = -1; break;
    case 120: case 121:
        *a0 = -1; break;
    case 122:
        *a0 = 2; *a1 = 2; break;
    case 123:
        *a0 = -1; break;
    case 124: case 125: case 126: case 127: case 128: case 129:
        *a0 = 0; *a1 = 4; break;
    case 130: case 131: case 132: case 133: case 134: case 135:
    case 136: case 137: case 138: case 139: case 140: case 141:
        *a0 = 0; *a1 = 0; break;
    case 142: case 143:
        *a0 = 2; *a1 = 2; break;
    case 144: case 145:
        *a0 = 1; *a1 = 0; break;
    case 146: case 147: case 148: case 149: case 150: case 151: case 152: case 153:
        *a0 = 0; *a1 = 1; break;
    case 154: case 155: case 156: case 157: case 158: case 159: case 160:
    case 161: case 162: case 163: case 164: case 165: case 166: case 167:
    case 168: case 169: case 170: case 171: case 172: case 173: case 174: case 175:
        *a0 = 0; *a1 = 1; break;
    case 176: case 177: case 178: case 179: case 180: case 181:
    case 182: case 183: case 184: case 185: case 186:
        *a0 = 2; *a1 = 0; break;
    case 187: case 188: case 190:
        *a0 = 2; *a1 = 2; break;
    case 189:
        *a0 = 1; *a1 = 0; break;
    case 191:
        *a0 = 2; *a1 = 0; break;
    case 192: case 193: case 194: case 195: case 196: case 197: case 198: case 199: case 200:
        *a0 = 0; *a1 = 1; break;
    case 201:
        *a0 = -1; break;
    case 202: case 203: case 204: case 205: case 206: case 207: case 208:
    case 209: case 210: case 211: case 212: case 213: case 214: case 215: case 216:
        *a0 = 2; *a1 = 2; break;
    default:
        *a0 = -1; break;
    }
}

/* SH3_RODATA 0x003c58b0 */
void blood_spread_choose_enemy(int *a0, int *a1, Obj *a2) {
    switch (a2->hit_attack) {
    case 1:
    case 2:
        *a0 = 1;
        *a1 = 0;
        if (rand() / 0x0ccccccc == 0) {
            *a0 = 0;
        }
        break;
    case 4:
        *a0 = 0;
        *a1 = 1;
        break;
    case 6:
        *a0 = 2;
        *a1 = 1;
        break;
    case 3:
    case 5:
    case 7:
        *a0 = -1;
        break;
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
        *a0 = 0;
        *a1 = 3;
        break;
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
        *a0 = 0;
        *a1 = 1;
        break;
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
        *a0 = 0;
        *a1 = 4;
        break;
    case 37:
    case 39:
        *a0 = -1;
        break;
    case 38:
        *a0 = 1;
        *a1 = 0;
        break;
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
        *a0 = 0;
        *a1 = 1;
        break;
    case 48:
    case 50:
    case 51:
    case 52:
    case 53:
        *a0 = -1;
        break;
    case 54:
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
    case 60:
    case 61:
    case 62:
    case 63:
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
        *a0 = 0;
        *a1 = 3;
        break;
    case 73:
    case 75:
    case 76:
        *a0 = 1;
        *a1 = 0;
        break;
    case 70:
    case 71:
    case 72:
    case 74:
        *a0 = -1;
        break;
    case 77:
    case 78:
    case 79:
    case 80:
    case 81:
    case 82:
        *a0 = -1;
        break;
    default:
        *a0 = -1;
        break;
    }
}

/* The contact type is either a full code or a family in the high byte. */
static inline int is_primary(const Obj *contact)
{
    if (contact->kind == 0x100)
        return 1;
    return 0;
}
static inline int is_secondary(const Obj *contact)
{
    if ((short)contact->kind >> 8 == 2)
        return 1;
    return 0;
}
void blood_spread_start(const Vector *origin, const Vector *direction, Obj *contact, int unused4)
{
    EffectRequest effect;
    Vector reversed;
    unsigned int flags;
    void *scaled;

    if (contact == 0) {
        debug_printf(blood_spread_missing_contact_text);
        return;
    }

    effect.effect_class = 35;
    effect.object_id = 0;
    effect.id_output = 0;
    /* The untyped local only fixes when the result address is formed. */
    scaled = &reversed;
    sh3_vu_scale4(scaled, direction, -1.0f);
    flags = contact->status_flags;
    if (flags & 4)
        return;
    switch (flags & 2) {
    case 0:
        break;
    default:
        return;
    }

    if (!blood_spread_choice_is_locked && contact) {
        if (is_primary(contact))
            blood_spread_choose_player(&blood_spread_hit_type, &blood_spread_hit_variant, contact);
        else if (is_secondary(contact))
            blood_spread_choose_enemy(&blood_spread_hit_type, &blood_spread_hit_variant, contact);
    }

    if (blood_spread_hit_type < 0)
        return;
    effect.position.quad = origin->quad;
    effect.direction.quad = reversed.quad;
    /* The raw argument word is copied through an FPR, as in FUN_0024de60. */
    effect.intensity = *(float *)&contact;
    effect.variant = blood_spread_hit_type;
    effect.index = blood_spread_hit_variant;
    effect_create(&effect);
}

static inline const Parameters *preset(const Parameters *table, int index)
{
    return table + index;
}
void blood_spread_init(Effect_250ad0 *effect, const Spawn *spawn)
{
    extern const Parameters blood_spread_type_2_presets[];
    Position start, horizontal;
    Hit trace;
    Position end;
    AnchorRef anchor;
    const Parameters *parameters;
    float length;

    anchor.scalar = spawn->reference.scalar;
    memset(&trace, 0, sizeof(trace));
    effect->mode = spawn->mode;
    effect->variant = spawn->variant;
    /* Only the four configured mode values supply a preset. */
    switch (effect->mode) {
    case 0:
        parameters = preset(blood_spread_type_0_presets, effect->variant);
        length = 600.0f;
        break;
    case 1:
        parameters = preset(blood_spread_type_1_presets, effect->variant);
        length = 500.0f;
        break;
    case 2:
        parameters = preset(blood_spread_type_2_presets, effect->variant);
        length = 275.0f;
        break;
    case 3:
        parameters = preset(blood_spread_type_3_presets, effect->variant);
        length = 275.0f;
        break;
    }
    effect->frame = 0;
    effect->count = parameters->primary + parameters->second;
    if (effect->count > 5)
        effect->count = 5;
    effect->position.aligned = spawn->position.aligned;
    effect->direction.aligned = spawn->direction.aligned;
    start.aligned = anchor.anchor->position.aligned;
    horizontal.aligned = effect->direction.aligned;
    horizontal.axis[1] = 0.0f;
    sh3_vu_normalize3(&horizontal, &horizontal);
    sh3_vu_scale4(&horizontal, &horizontal, parameters->distance);
    sh3_vu_add4(&effect->endpoint, &horizontal, &start);
    horizontal.aligned = effect->direction.aligned;
    horizontal.axis[1] = 0.0f;
    sh3_vu_normalize3(&horizontal, &horizontal);
    sh3_vu_scale4(&horizontal, &horizontal, length);
    sh3_vu_add4(&end, &horizontal, &start);
    end.axis[1] += 100.0f;
    start.axis[1] -= 500.0f;
    collision_ray_test_floor(&trace, 0, &start, &end);
    if (trace.kind == 1)
        blood_spread_init_particles(effect);
    else
        effect->active = 0;
}

void blood_spread_init_particles(Effect_250ad0 *effect)
{
    switch (effect->mode) {
    case 0:
        blood_spread_init_type_0((Effect_250de0 *)effect);
        break;
    case 1:
        blood_spread_init_type_1((Scene *)effect);
        break;
    case 2:
        blood_spread_init_type_2((Actor *)effect);
        break;
    case 3:
        blood_spread_init_type_3((Scene *)effect);
        break;
    }
}

void blood_spread_init_type_0(Effect_250de0 *effect)
{
    Vector horizontal, direction, step;
    int i;
    const Parameters *preset;
    int count, random;
    Particle *particle;
    Vector *position;
    const Vector *endpoint;
    int offset;

    Vector up = blood_spread_forward_axis;
    preset = &blood_spread_type_0_presets[effect->variant];
    horizontal.quad = effect->direction.quad;
    horizontal.v[1] = 0.0f;
    sh3_vu_normalize3(&horizontal, &horizontal);
    direction.quad = horizontal.quad;
    count = preset->primary - rand() / 1073741823;
    if (count > 5)
        count = 5;
    else if (count < 0)
        count = 0;

    i = 0;
    offset = 0;
    goto check;
prepare:
    {
        unsigned int address = (unsigned int)effect;
        address += offset;
        particle = (Particle *)(address + 0x70);
        if (i < count)
            particle->kind = 0;
        else
            particle->kind = 1;
        particle->duration = (1.0f / 30.0f) * preset->frames;
        particle->height = 0.0f;
        effect_ramp_init(&particle->fade, preset->opacityStart, preset->opacityEnd, preset->opacityTime);
        if (particle->kind == 0) {
            float progression;
            particle->elapsed = (-1.0f / 30.0f) * (float)i;
            progression = 1.0f - (float)i * preset->fadePerParticle;
            effect_ramp_init(&particle->size, preset->sizeStart * progression,
                         preset->end * progression, preset->sizeTime);
            switch (rand() / 536870911) {
            case 0: particle->texture = 7; particle->group = 2; break;
            case 1: particle->texture = 8; particle->group = 2; break;
            case 2: particle->texture = 9; particle->group = 2; break;
            case 3: particle->texture = 10; particle->group = 2; break;
            default: particle->texture = 7; particle->group = 2; break;
            }
            sh3_scale_xyzw(&direction, &step, (float)(i - 1) * preset->primarySpacing);
            sh3_offset4(endpoint = &effect->endpoint, &step, position = &particle->position);
        } else {
            particle->elapsed = (-1.0f / 30.0f) * (float)(i + 2);
            effect_ramp_init(&particle->size, preset->sizeStart, preset->alternateEnd, preset->sizeTime);
            switch (rand() / 715827882) {
            case 0: particle->texture = 0; particle->group = 2; break;
            case 1: particle->texture = 1; particle->group = 2; break;
            case 2: particle->texture = 2; particle->group = 2; break;
            }
            sh3_scale_xyzw(&direction, &step, (float)(i - 1) * preset->alternateSpacing);
            endpoint = &effect->endpoint;
            position = &particle->position;
            sh3_offset4(endpoint, &step, position);
        }
        particle->frame = rand() / 536870911;
        offset += sizeof(Particle);
        ++i;
    }

check:
    if ((unsigned)i < effect->count)
        goto prepare;

    if (effect->variant != 0 && effect->variant != 4) {
        random = rand();
        if (random / 195225786 != 10)
            return;
        {
            Particle *last;
            float vertical;
            const float *heading = direction.v;
            i = effect->count - 1;
            last = &effect->particles[i];
            vertical = sh3_fpu_dot3(up.v, heading);
            if (direction.v[0] < 0.0f)
                last->height = -acosf(vertical);
            else
                last->height = acosf(vertical);
            if (random / 715827882) {
                last->texture = 14;
                last->group = 15;
            } else {
                last->texture = 15;
                last->group = 12;
            }
            last->frame = 0;
        }
    }
}

void blood_spread_init_type_1(Scene *scene)
{
    Vector dir, axis, offset;
    int i;
    const Parameters *preset;
    Particle_251310 *item;
    unsigned int step;
    const Scene *base = scene;

    preset = &blood_spread_type_1_presets[scene->preset];
    dir.quad = scene->direction.quad;
    dir.v[1] = 0.0f;
    sh3_vu_normalize3(&dir, &dir);
    i = 0;
    step = 0;
    axis.quad = dir.quad;
    for (; (unsigned int)i < base->count; step += sizeof(Particle_251310), ++i) {
        Scene *shifted = (Scene *)((char *)base + step);
        float advance, stretch, roll;
        shifted->items[0].enabled = 1;
        item = shifted->items;
        shifted->items[0].delay = (1.0f / 30.0f) * preset->frames;
        shifted->items[0].extra.v[0] = 0.0f;
        effect_ramp_init(item->opacity, preset->opacityStart, preset->opacityEnd,
                      preset->opacityTime);
        advance = (float)(i + 1) * (-1.0f / 30.0f);
        item->time = advance;
        stretch = 0.6f + 0.1f * (float)i;
        effect_ramp_init(item->size, preset->sizeStart, preset->alternateEnd * stretch,
                      preset->sizeTime);
        item->u = i;
        item->v = 2;
        switch (option_get_blood_volume()) {
        case 0:
            blood_spread_type_1_particle_spacing = 50.0f;
            blood_spread_type_1_scatter_width = 100.0f;
            break;
        case 1:
            blood_spread_type_1_particle_spacing = 80.0f;
            blood_spread_type_1_scatter_width = 100.0f;
            break;
        case 2:
            blood_spread_type_1_particle_spacing = 100.0f;
            blood_spread_type_1_scatter_width = 150.0f;
            break;
        }
        sh3_scale_xyzw(&axis, &offset, (float)(i - 1) * blood_spread_type_1_particle_spacing);
        sh3_offset4(&base->center, &offset, &item->position);
        roll = (float)rand() / 2147483648.0f;
        item->position.v[0] += blood_spread_type_1_scatter_width * (roll - 0.5f);
        roll = (float)rand() / 2147483648.0f;
        item->position.v[2] += blood_spread_type_1_scatter_width * (roll - 0.5f);
        item->frame = rand() / 0x1fffffff;
    }
}

void blood_spread_init_type_2(Actor *actor)
{
    extern const Settings blood_spread_type_2_presets[];
    register unsigned int index;
    const Settings *settings = &blood_spread_type_2_presets[actor->type];
    register Effect_251600 *effect;
    Vector direction;
    Vector normalized, offset;
    unsigned int byteOffset;
    const float spacing = 25.0f;

    direction.quad = actor->direction.quad;
    direction.v[1] = 0.0f;
    sh3_vu_normalize3(&direction, &direction);
    normalized.quad = direction.quad;
    for (index = 0, byteOffset = 0; index < actor->count; byteOffset += sizeof(Effect_251600), ++index) {
        Actor *slot = (Actor *)((char *)actor + byteOffset);
        float jitter;
        effect = slot->effects;
        effect->enabled = 1;
        effect->duration = (1.0f / 30.0f) * settings->values[9];
        effect->active = 0;
        effect_ramp_init(&effect->size, settings->values[6], settings->values[7], settings->values[8]);
        effect->time = (-1.0f / 30.0f) * (float)(int)(index + 2);
        effect_ramp_init(&effect->scale, settings->values[2], settings->values[2], settings->values[5]);
        if (rand() / 0x3fffffff) {
            effect->shape = 3;
            effect->mode = 2;
        } else {
            effect->shape = 4;
            effect->mode = 2;
        }
        {
            /* Pointer local(s) for the helper; their order only affects register choice. */
            const void * p1;
            p1 = &normalized;
            sh3_vu_scale4(&offset, p1, spacing * (float)(int)index);
        }
        {
            /* Pointer local(s) for the helper; their order only affects register choice. */
            const void * p2;
            p2 = &actor->position;
            sh3_vu_add4(&effect->position, &offset, p2);
        }
        jitter = (float)rand() / 2147483648.0f - 0.5f;
        effect->position.v[0] += settings->values[13] * jitter;
        jitter = (float)rand() / 2147483648.0f - 0.5f;
        effect->position.v[2] += settings->values[13] * jitter;
        effect->variant = rand() / 0x1fffffff;
    }
}

void blood_spread_init_type_3(Scene *scene)
{
    Vector dir, axis, offset;
    int i;
    const Parameters *preset;
    Particle_251310 *item;
    unsigned int step;
    const Scene *base = scene;

    preset = &blood_spread_type_3_presets[scene->preset];
    dir.quad = scene->direction.quad;
    dir.v[1] = 0.0f;
    sh3_vu_normalize3(&dir, &dir);
    i = 0;
    step = 0;
    axis.quad = dir.quad;
    for (; (unsigned int)i < base->count; step += sizeof(Particle_251310), ++i) {
        Scene *shifted = (Scene *)((char *)base + step);
        float advance, stretch, roll;
        shifted->items[0].enabled = 1;
        item = shifted->items;
        shifted->items[0].delay = (1.0f / 30.0f) * preset->frames;
        shifted->items[0].extra.v[0] = 0.0f;
        effect_ramp_init(item->opacity, preset->opacityStart, preset->opacityEnd,
                      preset->opacityTime);
        advance = (float)(i + 1) * (-1.0f / 30.0f);
        item->time = advance;
        stretch = 0.6f + 0.1f * (float)i;
        effect_ramp_init(item->size, preset->sizeStart, preset->alternateEnd * stretch,
                      preset->sizeTime);
        item->u = i;
        item->v = 2;
        sh3_scale_xyzw(&axis, &offset, (float)(i - 1) * blood_spread_type_3_particle_spacing);
        sh3_offset4(&base->center, &offset, &item->position);
        roll = (float)rand() / 2147483648.0f;
        item->position.v[0] += blood_spread_type_3_scatter_width * (roll - 0.5f);
        roll = (float)rand() / 2147483648.0f;
        item->position.v[2] += blood_spread_type_3_scatter_width * (roll - 0.5f);
        item->frame = rand() / 0x1fffffff;
    }
}

void blood_spread_advance_time(int arg0)
{
    int iVar1;
    unsigned uVar2;
    int iVar3;
    float fVar4;

    iVar3 = 0;
    for (uVar2 = 0; uVar2 < *(unsigned *)(arg0 + 0x1c); uVar2 = uVar2 + 1) {
        fVar4 = (float)frame_get_seconds();
        iVar1 = arg0 + iVar3;
        iVar3 = iVar3 + 0x50;
        *(float *)(iVar1 + 0x74) = *(float *)(iVar1 + 0x74) + fVar4;
    }
}

/* Base level plus a depth-dependent term, before clamping to a byte range. */
static inline float depth_brightness(const Vector *position)
{
    float base = scene_get_fog_offset();
    return base + position->v[2] * scene_get_fog_scale();
}
void blood_spread_draw(Scene_251b50 *scene)
{
    Vector header=blood_spread_quad_gif_tag;
    Position xyz[4];
    Quad rgba;
    Vector color,tmp;
    MatrixView camera,model,mv,projection,mvp;
    Quad uv[4];
    Vector corner[4];
    Quad *volatile *out;
    unsigned i;
    Particle_251b50 *p;
    unsigned offset;
    if (map_get_area() == 12) {
        if (effect_packet_get_free_bytes(2) < scene->count * 160 + 10)
            return;
        out = effect_packet_get_current(2);
    } else {
        if (effect_packet_get_free_bytes(1) < scene->count * 160 + 10)
            return;
        out = effect_packet_get_current(1);
    }
    effect_get_flat_quad_corners(corner);
    blood_spread_advance_time((int)scene);
    effect_get_world_screen_matrix(camera);
    effect_get_clip_matrix(projection);
    for (i = 0, offset = 0; i < scene->count; offset += sizeof(Particle_251b50), ++i) {
        float scale;
        float *alpha;
        Position *second, *third, *fourth;
        p = (Particle_251b50 *)((char *)scene + offset + 0x70);
        sceVu0UnitMatrix(model);
        if (0.0f != p->angle)
            sceVu0RotMatrixY(model, model, p->angle);
        if (p->mode == 0)
            scale = effect_ramp_get_value(p->size, 1, p->time);
        else
            scale = p->size[1];
        switch (option_get_blood_volume()) {
        case 0:
            scale *= blood_spread_low_volume_size_scale;
            break;
        case 1:
            scale *= blood_spread_medium_volume_size_scale;
            break;
        }
        sceVu0ScaleVector(model[0], model[0], scale);
        sceVu0ScaleVector(model[1], model[1], scale);
        sceVu0ScaleVector(model[2], model[2], scale);
        sceVu0TransMatrix(model,model,p->pos);
        sceVu0MulMatrix(mv,camera,model);
        sceVu0MulMatrix(mvp,projection,model);
        color.quad = *blood_get_color();
        if (p->time < 30.0f)
            color.v[3] = p->opacity[0];
        else
            color.v[3] = effect_ramp_get_value(p->opacity, 1, p->time - 30.0f);
        if (*(alpha = &color.v[3]) <= 0.01f) {
            *alpha = 0.0f;
            scene->work[0] = 0;
        }

        effect_project_point_fixed(&xyz[0], &tmp, mv, mvp, &corner[0], 0);
        xyz[0].v[2] += 800;
        effect_project_point_fixed(second = &xyz[1], &tmp, mv, mvp, &corner[1], 0);
        xyz[1].v[2] += 800;
        effect_project_point_fixed(third = &xyz[2], &tmp, mv, mvp, &corner[2], 0x3ffff);
        xyz[2].v[2] += 800;
        effect_project_point_fixed(fourth = &xyz[3], &tmp, mv, mvp, &corner[3], 0x3ffff);
        xyz[3].v[2] += 800;

        {
            float brightness = depth_brightness(&tmp);
            brightness = sh3_fpu_clamp(brightness, 0.0f, 255.0f);
            brightness /= 255.0f;
            if (map_get_area() == 12)
                brightness *= 0.3f;
            sh3_vu_scale4(&color, &color, brightness);
        }
        sceVu0FTOI0Vector(&rgba, color.v);
        effect_get_quad_uv_32(uv, p->u, p->v);
        (*out)[0]=header.quad;
        (*out)[1]=rgba;
        (*out)[3]=xyz[0].aligned;
        (*out)[5]=second->aligned;
        (*out)[7]=third->aligned;
        (*out)[9]=fourth->aligned;
        switch(p->frame){
        case 0:
            (*out)[2]=uv[0];
            (*out)[4]=uv[1];
            (*out)[6]=uv[2];
            (*out)[8]=uv[3];
            break;
        case 1:
            (*out)[2]=uv[2];
            (*out)[4]=uv[0];
            (*out)[6]=uv[3];
            (*out)[8]=uv[1];
            break;
        case 2:
            (*out)[2]=uv[3];
            (*out)[4]=uv[2];
            (*out)[6]=uv[1];
            (*out)[8]=uv[0];
            break;
        case 3:
            (*out)[2]=uv[1];
            (*out)[4]=uv[3];
            (*out)[6]=uv[0];
            (*out)[8]=uv[2];
            break;
        }
        *out+=10;
    }
}

int blood_spread_begin(void)
{
    Packet packet = blood_spread_gs_state_packet;
    Packet **cursor;
    int result;
    int channel;

    result = channel = 1;
    if (map_get_area() == 0xc)
        cursor = effect_packet_open(2, 4, 0);
    else
        cursor = effect_packet_open(channel, 4, 0);
    sh3_packet_copy3(*cursor, &packet);
    ++*cursor;
    return result;
}

int blood_spread_end(void) { return 0x1; }

int blood_spread_step(Obj_2521a0 *a0, const Spawn *spawn) {
    int ret = 1;
    switch (a0->f10) {
    case 0:
        blood_spread_init((Effect_250ad0 *)a0, spawn);
        a0->f10 = 1;
        break;
    case 1:
        blood_spread_draw((Scene_251b50 *)a0);
        return 1;
    case 2:
    default:
        a0->f00 = 0;
        ret = 0;
        break;
    }
    return ret;
}
