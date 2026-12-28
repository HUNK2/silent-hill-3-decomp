/* effect/special_weapon_effects: 0x0032a210 to 0x00330d80. The grouping is likely. */

#include "effect_request.h"
#include "hit.h"
#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-length-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-rigid-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/vu-blend4-v1.h"
#include "ps2-helpers/vu-cross-v1.h"
#include "ps2-helpers/vu-direction-v1.h"
#include "ps2-helpers/vu-matrix-mix-v1.h"
#include "ps2-helpers/vu-relative-v1.h"
#include "ps2-helpers/vu-scale-v1.h"
#include "ps2-helpers/vu-transform-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "ps2-helpers/vu-xyz-v1.h"
#include "game/effect/special_weapon_effects.h"
#include "game/effect/effect_projection.h"
#include "game/main/frame_time.h"
#include "game/player/player_mirror.h"
#include "game/player/player_status.h"
#include "game/sound/sd_sound_control.h"
#include "game/stage/scene_environment.h"

typedef struct Obj Obj;
typedef struct Obj2 Obj2;
typedef union VectorView VectorView;
typedef struct Source Source;
typedef struct Actor2 Actor2;
typedef struct MatrixView MatrixView;
typedef struct Effect2 Effect2;
typedef struct Timer Timer;
typedef struct Params Params;

/* Two camera-space ribbons share the same beam samples and packet colors.
 * Collision modes, clipping, viewport bounds and packet words are inferred.
 * The original second collision query can pass the earlier reaction vector
 * without rebuilding it, and the clipping history is read before its first
 * update. Both control flows are preserved here pending caller analysis.
 */
/* Actor fields are inferred from the accessed offsets; both vectors are aligned. */
/* Ribbon positions, effect state, and packet fields inferred from their uses. */
/* Effect state, sample pointers, and timer fields inferred from accesses. */
/* Three tumbling quads around the middle of a fixed transform.
 * Names, layouts and mode meanings are inferred. */
/* The descriptor fields and their payload type are provisional. */
union VectorView {
    float component[4];
    __int128 aligned;
    struct { float x; float y; float z; float w; } point;
    int color[4];
};
struct MatrixView {
    VectorView row[4];
};
/* Inferred aligned command data. */
typedef union { __int128 packed; unsigned words[4]; } Quadword;
typedef struct {
    int w[4];
} __attribute__((aligned(16))) Qw;

typedef struct { FloatBits q[4]; } Perspective __attribute__((aligned(16)));
typedef struct {
    VectorView samples[20];
    VectorView end;
    VectorView contact[2];
    VectorView secondContact[2];
} Ribbon;
typedef struct {
    char reserved[0x20];
    float opacity, fade;
    int flags, mode;
} Control;

typedef struct { VectorView left[21], right[21]; } Projected;
typedef struct { float s, t; } Coords;
typedef union { Coords uv[4]; __int128 aligned[2]; } TexCoords;
typedef struct {
    VectorView position;
    float phase, radius;
    unsigned char opacity, active;
    char reserved[6];
} Particle;
typedef struct {
    char prefix[0x20];
    float time;
    char pad24[8];
    int mode;
} Control_32b6d0;

struct Obj {
    unsigned char pad[44];
    int flag;
};
struct Obj2 {
    char pad0[36];
    float f24;
    int f28;
    int f2C;
};

/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: special_weapon_attack_init @ 0x0032c3b0 (16 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Serpentine-27B v2.1 (Solo Best-of-6)
 * SHA256(.text): dfa644ab0a142139a3ebe9b19859e6150f2af2623b9359709095185022ec3ef8
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
typedef struct { char pad[0x20]; volatile float timer; } State;
struct Source {
    char opaque[144];
    VectorView body_center;
};
typedef struct {
    VectorView trail[21];
    char pad150[0x150];
    Source *volatile selected;
    char pad2a4[12];
    VectorView direction, offsets, anchor;
    float intensity, range;
    char pad2e8[4];
    signed char selectedFlag, status, pad2ee, directionalFlag;
} Effect;
typedef struct {
    float orientation;
    char pad4[0x24];
    int mode;
    int initialized;
} Setup;
typedef union {
    Source *actors[5];
    VectorView block;
    struct { float first[4]; float last; } words;
} ActorTable;
typedef struct { VectorView reverse; short frame, variant; } Trail;
struct Actor2 {
    VectorView position;
    VectorView origin;
    char pad20[16];
    VectorView rotation;
    char pad40[288];
    VectorView hit_direction;
    char pad170[304];
    Source *body_previous_clip;
    char reserved[12];
    VectorView position_2b0;
    char pad2c0[32];
    float nextUpdate;
    char pad2e4[8];
    signed char selected;
    VectorView start;
    Trail trail;
};
struct Timer {
    float frames;
    char pad04[12];
    VectorView angle;
    float elapsed;
    char reserved24[0x4];
    int texture;
    int state;
};
struct Effect2 {
    VectorView positions[21];
    VectorView normals[21];
    char reserved2a0[0x10];
    VectorView goal;
    VectorView offset;
    VectorView origin;
    char pad2e0[4];
    float speed;
    char pad2e8[4];
    signed char selected;
    signed char firstSegment;
    char reserved2ee[0x1];
    signed char phase;
    char reserved2f0[0x20];
    short frame;
};
/* Position, frame and texture interpretations are tentative. */

typedef struct { int r,g,b,a; } Color;
typedef struct { char opaque[0x2f0]; float position[8]; short frame, variant; } Effect_32d810;
typedef union {
    Source *samples[5];
    VectorView block;
    struct { float first[4]; float last; } words;
} SampleTable;
typedef struct {
    VectorView position;
    VectorView rotation;
    char pad20[2];
    short field22;
    char pad24[0xd0];
    int fieldf4;
} Object;
typedef struct {
    VectorView position;
    char pad10[0x18];
    int mode;
    int initialized;
} Setup_32dd50;
typedef struct { int a, b, c, reserved; } Triangle;
typedef struct {
    void *object;
    int kind, material, reserved;
    VectorView point;
    VectorView polygon[4];
} Collision;
typedef struct {
    VectorView previous, rotation;
    short unknown, frames;
    char pad24[0xcc];
    Collision hit;
} Shard;
typedef struct {
    VectorView position, direction;
    float elapsed, slowdown;
    int texture, mode;
} Motion;
/* Apparent short-lived billboard. Velocity, size, orientation and
   color names provisional. Assumes nonnegative age and bounded frame. */
typedef struct { float pos[4],dir[4],age,speed; int type,state; } Particle_32edc0;
typedef union { unsigned channel[4]; __int128 quad; } Color_32edc0;
typedef struct { VectorView corner[4]; } QuadView;
typedef struct {
    QuadView current[3];
    QuadView mirrored[3];
    VectorView angle[3];
} Payload;
struct Params {
    int f0;
    int f4;
    int f8;
    int fC;
    Qw pad10[2];
    int f30;
    int f34;
    int f38;
    int f3C;
};
typedef struct {
    int type, command, mode, state;
    VectorView position;
    VectorView direction;
    int flags[4];
} Descriptor;
typedef struct {
    int type, command, mode, state;
    VectorView position, direction;
    int flags[2], variant, reserved;
} Descriptor_32fb10;
typedef struct { VectorView sound, direction; } Emitter;

typedef struct {
    int f0;
    int f4;
    int f8;
    int fc;
    __int128 f10;
    __int128 f20;
    int f30;
    int f34;
    int f38;
    int f3c;
} Param;
typedef struct {
    char pad0[0x10];
    char f10[0x2C];
    int f3C;
} Obj_32fee0;
/* Provisional task and state types. */
typedef struct { int active; char data[12]; char payload[0x2c]; int phase; } Task;
typedef int q128 __attribute__((mode(TI)));
typedef struct Tag {
    q128 q;
} Tag;
/* Provisional state layout and raw destination address. */
typedef struct {
    int active;
    char reserved[0xc];
    char payload[0x2c];
    int state;
} Object_3304f0;
typedef float Vector_330580[4] __attribute__((aligned(16)));
typedef int IntVector[4] __attribute__((aligned(16)));
/* Quadword packet tag, copied whole and passed in one register. */
typedef union { __int128 quad; u64 half[2]; } Tag_330580;
/* Perspective-correct textured primitive, packed ST, RGBAQ and XYZ. */

typedef union { unsigned bits; float value; } Scalar;

#define DRAW(n,xy,tex,k) do { \
    float inv=*(volatile float *)&q[n].value; \
    t##n.value=tex[(k)+1]*inv; \
    s##n.value=tex[k]*inv; \
    sceVif1PkAddGsData(pkt,(u64)s##n.bits | ((u64)t##n.bits<<32)); \
    sceVif1PkAddGsData(pkt,((u64)q[n].bits<<32) | ((u64)color[3]<<24 | \
        ((u64)color[2]<<16 | ((u64)color[0] | (u64)color[1]<<8)))); \
    sceVif1PkAddGsData(pkt,((u64)(xy)[2]<<32) | ((u64)(xy)[0] | (u64)(xy)[1]<<16)); \
} while(0)
typedef struct {
    int type, command, mode, state;
    VectorView position, direction;
    int flags[2], variant, reserved;
} Descriptor_32f9f0;

extern void sceVif1PkOpenGifTag(void *, __int128);
extern void sceVif1PkCloseGifTag(void *);
extern void sceVif1PkAddGsData(void *, u64);
extern void sceVif1PkAddGsAD(int, int, int);
extern void sceVu0RotTransPers(void *, const void *, const void *, int);
extern const void *character_get_player(void);
extern void player_get_eye_matrices(MatrixView *, MatrixView *, VectorView *, VectorView *);
extern void *effect_packet_get_current(int);
extern void *effect_packet_open(int, int, int);
extern int sound_se_play_at(int, void *, int, int, float, float);
extern int sound_se_update_at(int, float, const void *, int, int, int, float);
extern float math_wrap_angle(float);
extern float math_atan2_xy(float, float);
extern float math_sin(float);
extern float math_cos(float);
extern int math_random_int(void);
extern float math_random_float(void);
extern int memory_clear(int, int);
extern void collision_ray_test(Hit *, const void *, const VectorView *, const VectorView *, unsigned);
extern int effect_create(Params *);
extern int battle_queue_attack_directed(void *, const VectorView *, const VectorView *, int);
extern void battle_collect_effect_hits(Collision *);
extern Source *battle_get_listed_target(int, int);
extern int battle_is_character_dead(Source *);
extern void special_weapon_draw_growing_sprite(const VectorView *position, float radius);
extern void special_weapon_draw_beam_near_sprite(const VectorView *first, const VectorView *second);
extern void special_weapon_beam_draw(Ribbon *beam, const Control *control);
extern void special_weapon_charge_draw(Particle *particles, Control_32b6d0 *control);
static void special_weapon_beam_init(Vec4 *v, Obj *o);
extern void special_weapon_beam_finish(int a0, Obj2 *o);
static void special_weapon_beam_hit_init(int unused, int *p);
extern void special_weapon_beam_hit_update(int a0, Obj2 *o);
static void special_weapon_attack_init(void **handle, void *data);
extern void special_weapon_attack_update(int *counter, State *state);
extern void special_weapon_bolt_init(Effect *effect, Setup *setup);
extern void special_weapon_bolt_follow_target(Actor2 *actor, const Timer *event);
extern void special_weapon_bolt_move_draw(Effect2 *effect, Timer *timer);
extern void special_weapon_bolt_draw_burst(Effect_32d810 *p, Timer *unused2);
extern void special_weapon_bolt_update(Actor2 *effect, Timer *timer);
extern void special_weapon_bolt_finish(Effect2 *trail, Timer *event);
extern void special_weapon_orb_init(Object *object, Setup_32dd50 *setup);
extern void special_weapon_orb_update(Shard *shard, Motion *motion);
static void special_weapon_spark_init(int *p);
extern void special_weapon_spark_update(Particle_32edc0 *p);
extern void special_weapon_turning_quads_update(Payload *payload, Payload *source);
extern void special_weapon_spawn_beam_hit(const VectorView *position, const VectorView *direction);
extern void special_weapon_fire_bolt(int, int, const VectorView *);
extern void special_weapon_spawn_spark(int parent, const VectorView *position, const VectorView *direction, float scale);
extern void math_angles_to_matrix(MatrixView *, const VectorView *);
extern const VectorView special_weapon_orb_vertices[12];
extern const Triangle special_weapon_orb_triangles[20];
extern const VectorView special_weapon_eye_offset;
extern Quadword special_weapon_draw_state_gif_tag;
extern Qw special_weapon_growing_sprite_uv;
extern const VectorView special_weapon_beam_near_sprite_uv;
extern const VectorView special_weapon_beam_gif_tag;
extern const TexCoords special_weapon_beam_uv_table;
extern const VectorView special_weapon_beam_end_sprite_uv;
extern const VectorView special_weapon_charge_particle_color;
extern const VectorView special_weapon_charge_gif_tag;
extern const VectorView special_weapon_burst_angles_template;
extern const VectorView special_weapon_bolt_origin_offset;
extern const VectorView special_weapon_bolt_aim_offset;
extern const VectorView special_weapon_bolt_trail_gif_tag;
extern const VectorView special_weapon_orb_mesh_gif_tag;
extern const VectorView special_weapon_orb_glow_color;
extern const VectorView special_weapon_orb_glow_gif_tag;
extern Color_32edc0 special_weapon_spark_color;
extern const VectorView special_weapon_turning_quad_color;
extern const VectorView special_weapon_turning_quad_left_uv;
extern const VectorView special_weapon_turning_quad_right_uv;
extern const QuadView special_weapon_turning_quad_corners;
extern Tag special_weapon_turning_blend_gif_tag;
extern const Tag_330580 special_weapon_sprite_gif_tag;
extern Vector special_weapon_turning_quad_gif_tag;
extern int special_weapon_growing_sprite_seconds_alt;
extern float special_weapon_growing_sprite_seconds;
extern int special_weapon_charge_state;
extern int special_weapon_charge_state;
extern int special_weapon_attack_state;
extern int special_weapon_attack_state;
extern int special_weapon_beam_state;
extern int special_weapon_beam_state;
extern int special_weapon_turning_quads_are_active;
extern int special_weapon_turning_quads_are_active;
extern int special_weapon_charge_sound_voice;
extern float special_weapon_charge_sound_volume_alt;
extern int special_weapon_beam_sound_voice;
extern int special_weapon_beam_sound_voice;
extern int special_weapon_beam_sound_volume_alt;
extern float special_weapon_beam_sound_volume;
extern ActorTable special_weapon_bolt_init_targets_template;
extern SampleTable special_weapon_bolt_targets_template;
extern Params special_weapon_charge_request_template;
extern const Descriptor special_weapon_beam_hit_request_template;
extern Params special_weapon_attack_request_template;
extern const Descriptor_32fb10 special_weapon_orb_request_template;
extern const EffectRequest special_weapon_spark_request_template;
extern Params special_weapon_beam_request_template;
extern Param special_weapon_turning_request_template;
extern int special_weapon_draw_green;
extern int special_weapon_draw_blue;
extern int special_weapon_draw_alpha;
extern int special_weapon_draw_alpha;
extern float special_weapon_aim_yaw;
extern float special_weapon_frame_seconds;
extern float special_weapon_frame_seconds;
extern float special_weapon_near_distance;
extern float special_weapon_depth_bias;
extern float special_weapon_mirror_position;
extern float special_weapon_mirror_position;
extern int special_weapon_mirror_axis;
extern int special_weapon_mirror_axis;
extern int special_weapon_beam_fire_mode;
extern int special_weapon_beam_fire_mode;
extern int special_weapon_orb_fire_mode;
extern int special_weapon_orb_fire_mode;
extern int special_weapon_bolt_fire_pattern;
extern int special_weapon_bolt_fire_pattern;
extern int special_weapon_charge_is_mode_1;
extern int special_weapon_growing_sprite_was_drawn;
extern int special_weapon_draw_is_set_up;
extern int special_weapon_charge_sound_voice;
extern int special_weapon_draw_green;
extern int special_weapon_draw_blue;
extern unsigned int special_weapon_charge_is_mode_1_alt;

static inline void addVector(const VectorView *a, const VectorView *b, VectorView *sum)
{
    sh3_xyz_add(sum, a, b);
}
static inline float clamp(float value, float low, float high)
{
    return value < low ? low : value > high ? high : value;
}
static inline int clampInt(int value, int low, int high)
{
    return value < low ? low : value > high ? high : value;
}
static inline unsigned long long xyz(const VectorView *v)
{
    return (unsigned long long)v->color[0] |
           ((unsigned long long)v->color[1] << 16) |
           ((unsigned long long)v->color[2] << 32);
}
static inline unsigned long long color(unsigned int q, int alpha)
{
    extern int special_weapon_draw_color;
    extern int special_weapon_draw_green;
    extern int special_weapon_draw_blue;
    return (unsigned long long)special_weapon_draw_color |
           ((unsigned long long)special_weapon_draw_green << 8) |
           ((unsigned long long)special_weapon_draw_blue << 16) |
           ((unsigned long long)alpha << 24) |
           ((unsigned long long)q << 32);
}
static inline unsigned int floatBits(float value)
{
    FloatBits bits;
    bits.f = value;
    return bits.bits;
}
/* Packs perspective-scaled texture coordinates into the GS ST register. */
static inline unsigned long long st(float s, float t, float q)
{
    return floatBits(s * q) | ((unsigned long long)floatBits(t * q) << 32);
}
void special_weapon_bolt_move_draw(Effect2 *effect, Timer *timer)
{
    extern const VectorView special_weapon_camera_position;
    extern const MatrixView special_weapon_world_screen_matrix;
    VectorView difference;
    MatrixView basis;
    VectorView movement;
    VectorView projected[2][21];
    VectorView normal, opposite, sight, first, second, tag;
    void *packet;
    int j, i, end;
    float yaw, pitch, rate, texTop, texBottom;

    if (effect->phase == 1) {
        sh3_vu_identity4(&basis);
        math_angles_to_matrix(&basis, &timer->angle);
        sh3_transform_vector(&effect->offset, &basis, &effect->offset);
        addVector(&effect->origin, &effect->offset, &movement);
        sh3_relative3(&effect->positions[0], &movement, &difference);
        timer->angle.component[1] = math_atan2_xy(difference.component[2], difference.component[0]);
        timer->angle.component[0] = -math_atan2_xy(sh3_length_xz(difference.component), difference.component[1]);
        timer->angle.component[2] = 0.0f;
        timer->angle.component[1] = math_wrap_angle(timer->angle.component[1]);
        timer->angle.component[0] = math_wrap_angle(timer->angle.component[0]);
        timer->angle.component[3] = 1.0f;
        ++effect->phase;
    }

    if (!effect->firstSegment) {
        for (j = 0; j < 2; ++j) {
            timer->frames += 1.0f;
            if (timer->state == 1) {
                sh3_relative3(&effect->goal, &effect->positions[0], &difference);
                yaw = math_atan2_xy(difference.component[2], difference.component[0]);
                pitch = -math_atan2_xy(sh3_length_xz(difference.component), difference.component[1]);
                yaw = math_wrap_angle(yaw);
                pitch = math_wrap_angle(pitch);
                rate = clamp(14.0f * timer->elapsed, 2.5f, 14.0f);
                special_weapon_turn_angle(&timer->angle.component[0], pitch, -3.1415927f, 3.1415927f, rate);
                special_weapon_turn_angle(&timer->angle.component[1], yaw, -3.1415927f, 3.1415927f, rate);
            }

            for (i = 20; i > 0; --i) {
                sh3_copy_quad(&effect->positions[i], &effect->positions[i - 1]);
                sh3_copy_quad(&effect->normals[i], &effect->normals[i - 1]);
            }

            if (timer->state == 1 || !effect->selected) {
                float alignment;
                sh3_vu_identity4(&basis);
                math_angles_to_matrix(&basis, &timer->angle);
                movement.component[0] = 0.0f;
                movement.component[1] = 0.0f;
                movement.component[2] = 500.0f * effect->speed * special_weapon_frame_seconds;
                movement.component[3] = 1.0f;
                sh3_transform_vector(&movement, &basis, &movement);
                sh3_xyz_add(&effect->positions[0], &effect->positions[0], &movement);
                /* The active state has already established the current direction. */
                sh3_vu_normalize3(&difference, &difference);
                sh3_vu_normalize3(&movement, &movement);
                alignment = sh3_fpu_dot3(movement.component, difference.component);
                sh3_relative3(&effect->positions[0], &effect->positions[1], &effect->normals[0]);
                sh3_vu_normalize3(&effect->normals[0], &effect->normals[0]);

                if (alignment < 0.2f)
                    effect->speed -= (2.0f * (1.25f * effect->speed)) * special_weapon_frame_seconds;
                else if (alignment < 0.6f)
                    effect->speed -= (1.25f * effect->speed) * special_weapon_frame_seconds;
                else
                    effect->speed += (0.9f * effect->speed) * special_weapon_frame_seconds;

                effect->speed = effect->speed < 1.5f ? 1.5f
                              : effect->speed > 12.0f ? 12.0f : effect->speed;
            }

            timer->elapsed += special_weapon_frame_seconds;
        }
    }

    special_weapon_draw_alpha = 128;
    for (i = effect->firstSegment; i < 21; ++i) {
        VectorView *pos = &effect->positions[i];
        sh3_relative3(pos, &special_weapon_camera_position, &sight);
        sh3_vu_normalize3(&sight, &sight);
        sh3_cross3(&normal, &sight, &effect->normals[i]);
        sh3_vu_normalize3(&normal, &normal);
        sh3_vu_scale3(&opposite, &normal, -1.0f);
        sh3_vu_scale3(&normal, &normal, 35.0f);
        sh3_vu_scale3(&opposite, &opposite, 35.0f);
        sh3_xyz_add(&first, pos, &normal);
        sh3_xyz_add(&second, pos, &opposite);
        sceVu0RotTransPers(&projected[0][i], &special_weapon_world_screen_matrix, &first, 1);
        sceVu0RotTransPers(&projected[1][i], &special_weapon_world_screen_matrix, &second, 1);
    }

    if (timer->state == 2 && !effect->selected) {
        special_weapon_draw_alpha -= (int)(128.0f * timer->elapsed);
        special_weapon_draw_alpha = clampInt(special_weapon_draw_alpha, 0, 255);
    }

    packet = effect_packet_get_current(2);
    tag = special_weapon_bolt_trail_gif_tag;
    sceVif1PkOpenGifTag(packet, tag.aligned);
    if (timer->texture >= 2) {
        texTop = 0.635f;
        texBottom = 0.74f;
    } else {
        texTop = 0.76f;
        texBottom = 0.865f;
    }

    end = (int)timer->frames < 20 ? (int)timer->frames : 20;
    for (i = effect->firstSegment; i < end - 1; ++i) {
        FloatBits q[4];
        float s, nextS;
        int alpha;

        j = i + 1;
        if (projected[0][i].color[3] <= 10 || projected[1][j].color[3] <= 10)
            continue;
        if (projected[0][i].color[2] <= 0 || projected[1][j].color[2] <= 0)
            continue;
        if (projected[0][i].color[0] <= 0x5000 || projected[0][i].color[0] >= 0xb000 ||
            projected[0][i].color[1] <= 0x5000 || projected[0][i].color[1] >= 0xb000)
            continue;
        if (projected[1][j].color[0] <= 0x5000 || projected[1][j].color[0] >= 0xb000 ||
            projected[1][j].color[1] <= 0x5000 || projected[1][j].color[1] >= 0xb000)
            continue;

        if (i == end - 1)
            special_weapon_draw_alpha = 0;
        alpha = i >= end - 2 ? 0 : special_weapon_draw_alpha;
        q[0].f = 1.0f / projected[0][i].color[3];
        q[1].f = 1.0f / projected[1][i].color[3];
        q[2].f = 1.0f / projected[1][j].color[3];
        q[3].f = 1.0f / projected[0][j].color[3];
        s = 0.025f * i;
        nextS = 0.025f * j;

        sceVif1PkAddGsData(packet, 0x5d);
        sceVif1PkAddGsData(packet, st(s, texTop, q[0].f));
        sceVif1PkAddGsData(packet, color(q[0].bits, special_weapon_draw_alpha));
        sceVif1PkAddGsData(packet, xyz(&projected[0][i]));

        sceVif1PkAddGsData(packet, st(s, texBottom, q[1].f));
        sceVif1PkAddGsData(packet, color(q[1].bits, special_weapon_draw_alpha));
        sceVif1PkAddGsData(packet, xyz(&projected[1][i]));

        sceVif1PkAddGsData(packet, st(nextS, texBottom, q[2].f));
        sceVif1PkAddGsData(packet, color(q[2].bits, alpha));
        sceVif1PkAddGsData(packet, xyz(&projected[1][j]));

        sceVif1PkAddGsData(packet, st(nextS, texTop, q[3].f));
        sceVif1PkAddGsData(packet, color(q[3].bits, alpha));
        sceVif1PkAddGsData(packet, xyz(&projected[0][j]));
    }

    sceVif1PkCloseGifTag(packet);
}

void special_weapon_turn_angle(float *cur, float target, float a1, float a2, float speed) {
    float diff;
    float step;

    diff = math_wrap_angle(*cur - target);
    step = (diff / 3.0915928f) * (speed * special_weapon_frame_seconds);
    if (diff >= 0.0f) {
        if (diff - step <= 0.0f) {
            *cur = target;
        } else {
            *cur -= step;
        }
    } else {
        if (diff - step >= 0.0f) {
            *cur = target;
        } else {
            *cur -= step;
        }
    }
    *cur = math_wrap_angle(*cur);
}

void special_weapon_setup_frame(void)
{
    extern MatrixView special_weapon_first_eye_matrix;
    extern MatrixView special_weapon_second_eye_matrix;
    extern VectorView special_weapon_eyes_center;
    extern VectorView special_weapon_aim_direction;
    extern VectorView special_weapon_aim_angles;
    extern VectorView special_weapon_camera_position;
    extern MatrixView special_weapon_world_screen_matrix;
    extern MatrixView special_weapon_view_matrix;
    extern MatrixView special_weapon_screen_matrix;
    MatrixView inverse;
    VectorView sample;
    VectorView first;
    VectorView second;
    float current;
    float prior;

    special_weapon_frame_seconds = frame_get_seconds();
    player_get_eye_matrices(&special_weapon_first_eye_matrix, &special_weapon_second_eye_matrix, &special_weapon_aim_direction, &special_weapon_aim_angles);
    {
        void *out;

        /* This local only affects address register choice. */
        out = &special_weapon_eyes_center;
        sh3_interpolate4(out, &special_weapon_second_eye_matrix.row[3], &special_weapon_first_eye_matrix.row[3], 0.5f);
    }
    sample = special_weapon_eye_offset;
    sh3_transform_vector(&sample, &special_weapon_first_eye_matrix, &first);
    sh3_copy_quad(&special_weapon_first_eye_matrix.row[3], &first);
    sh3_transform_vector(&sample, &special_weapon_second_eye_matrix, &second);
    sh3_copy_quad(&special_weapon_second_eye_matrix.row[3], &second);

    scene_get_world_screen_matrix(&special_weapon_world_screen_matrix);
    scene_get_view_matrix(&special_weapon_view_matrix);
    scene_get_screen_matrix(&special_weapon_screen_matrix);
    {
        const void *src;

        /* This local only affects address register choice. */
        src = &special_weapon_view_matrix;
        sh3_rigid_inverse(&inverse, src);
    }
    scene_get_eye_position(&special_weapon_camera_position);

    if (special_weapon_growing_sprite_was_drawn == 0)
        special_weapon_growing_sprite_seconds_alt = 0;
    special_weapon_growing_sprite_was_drawn = 0;
    special_weapon_near_distance = scene_get_near_distance();
    current = scene_get_far_distance();
    prior = special_weapon_near_distance;
    special_weapon_depth_bias = 0.01f * ((current + prior) / (current - prior));
}

void special_weapon_begin_draw(int unused1) {
    if (special_weapon_draw_is_set_up == 0) {
        volatile Quadword tmp = special_weapon_draw_state_gif_tag;
        int buf = (int)effect_packet_open(2, 5, 0);
        sceVif1PkOpenGifTag((void *)buf, tmp.packed);
        sceVif1PkAddGsAD(buf, 0x42, 0x48);
        sceVif1PkAddGsAD(buf, 0x47, 0x70003);
        sceVif1PkCloseGifTag((void *)buf);
        special_weapon_draw_is_set_up = 1;
        special_weapon_setup_frame();
    }
}

void special_weapon_draw_growing_sprite(const VectorView *position, float radius) {
    extern char special_weapon_draw_color;
    Qw v;
    float s;
    float t;

    v = special_weapon_growing_sprite_uv;
    s = 2.0f + 4.0f * special_weapon_growing_sprite_seconds;
    radius *= s;
    special_weapon_draw_alpha = (special_weapon_draw_alpha < 0x48) ? (special_weapon_draw_alpha << 1) : 0x90;
    if (special_weapon_draw_sprite(radius, (const float *)position, (const float *)&v, (const int *)&special_weapon_draw_color, -1, 0) != 0) {
        t = special_weapon_growing_sprite_seconds + special_weapon_frame_seconds;
        special_weapon_growing_sprite_seconds = 0.5f > t ? t : 0.5f;
    }
}

void special_weapon_draw_beam_near_sprite(const VectorView *first, const VectorView *second)
{
    extern char special_weapon_draw_color[];
    VectorView midpoint;
    VectorView params;
    float distance;

    params = special_weapon_beam_near_sprite_uv;
    sh3_interpolate4(&midpoint, second, first, 0.5f);
    distance = 5.0f + sh3_distance3(midpoint.component, first->component);
    if (special_weapon_draw_sprite(distance, (const float *)&midpoint, (const float *)&params, (const int *)special_weapon_draw_color, -1, 1) == 2) {
        special_weapon_draw_growing_sprite(&midpoint, distance);
        special_weapon_growing_sprite_was_drawn = 1;
    }
}

/* Pack one perspective texture coordinate pair, S in the low word and T in the high word. */
static inline u64 packCoords(const FloatBits *perspective, const Coords *uv)
{
    FloatBits high;
    FloatBits low;
    float reciprocal = perspective->f;

    high.f = uv->t * reciprocal;
    low.f = uv->s * reciprocal;
    return (u64)low.bits | ((u64)high.bits << 32);
}
/* Place the two ribbon edges on either side of a point. */
static inline void ribbonEdges(const VectorView *point, const VectorView *tangent, const VectorView *reverse,
    VectorView *left, VectorView *right, float scale)
{
    sh3_scale_xyz(tangent, left, scale);
    sh3_scale_xyz(reverse, right, scale);
    sh3_xyz_add(left, point, left);
    sh3_xyz_add(right, point, right);
}
void special_weapon_beam_draw(Ribbon *beam, const Control *control)
{
    extern const MatrixView special_weapon_view_matrix;
    extern const MatrixView special_weapon_screen_matrix;
    extern const MatrixView special_weapon_first_eye_matrix;
    extern const MatrixView special_weapon_second_eye_matrix;
    extern const VectorView special_weapon_camera_position;
    extern const VectorView special_weapon_aim_direction;
    extern int special_weapon_draw_color;
    extern int special_weapon_draw_green;
    extern int special_weapon_draw_blue;
    int steps1, steps2;
    Hit hit;
    VectorView start, end, reaction;
    MatrixView view;
    Projected vertices[2];
    VectorView point, tangent, reverse, eye, left, right;
    VectorView firstEdge, lastEdge, screenLeft, prevLeft, screenRight, prevRight;
    VectorView tag;
    TexCoords coords;
    Perspective perspective;
    VectorView marker;
    int index, count, offset;
    VectorView *screenRightPtr;
    int side, rowOffset;
    int alpha;
    float width, length, range;
    void *packet;

    sh3_transform_vector(&beam->samples[0], &special_weapon_first_eye_matrix, &start);
    sh3_transform_vector(&beam->end, &special_weapon_first_eye_matrix, &end);
    collision_ray_test(&hit, character_get_player(), &start, &end, 0x21f);
    switch (hit.kind) {
    case 0:
        beam->contact[0].component[2] = 5000.0f;
        break;
    case 1:
    case 2:
        beam->contact[0].component[2] = sh3_distance3(start.component, (*(VectorView *)&hit.point).component);
        if (!(control->flags & 1) && control->mode != 2)
            special_weapon_spawn_beam_hit(&(*(VectorView *)&hit.point), &(*(VectorView *)&hit.normal));
        break;
    case 3:
        beam->contact[0].component[2] = sh3_distance3(start.component, (*(VectorView *)&hit.normal).component);
        if (!(control->flags & 1) && control->mode != 2) {
            sh3_xyz_sub(&reaction, &start, &end);
            special_weapon_spawn_beam_hit(&(*(VectorView *)&hit.normal), &reaction);
        }
        break;
    }
    length = beam->contact[0].component[2];
    if (!(length < 5000.0f))
        steps1 = 20;
    else
        steps1 = sh3_fpu_to_int(2.0f * (length / 500.0f)) + 1;

    sh3_transform_vector(&beam->samples[0], &special_weapon_second_eye_matrix, &start);
    sh3_transform_vector(&beam->end, &special_weapon_second_eye_matrix, &end);
    collision_ray_test(&hit, character_get_player(), &start, &end, 0x21f);
    switch (hit.kind) {
    case 0:
        beam->secondContact[0].component[2] = 5000.0f;
        break;
    case 1:
    case 2:
        beam->secondContact[0].component[2] = sh3_distance3(start.component, (*(VectorView *)&hit.point).component);
        if (!(control->flags & 1) && control->mode != 2)
            special_weapon_spawn_beam_hit(&(*(VectorView *)&hit.point), &reaction);
        break;
    case 3:
        beam->secondContact[0].component[2] = sh3_distance3(start.component, (*(VectorView *)&hit.normal).component);
        if (!(control->flags & 1) && control->mode != 2) {
            sh3_relative3(&start, &end, &reaction);
            special_weapon_spawn_beam_hit(&(*(VectorView *)&hit.normal), &(*(VectorView *)&hit.normal));
        }
        break;
    }
    length = beam->secondContact[0].component[2];
    if (!(length < 5000.0f))
        steps2 = 20;
    else
        steps2 = sh3_fpu_to_int(2.0f * (length / 500.0f)) + 1;

    if (control->mode == 2) {
        beam->contact[1].component[0] -= 25.0f * special_weapon_frame_seconds;
        beam->secondContact[1].component[0] -= 25.0f * special_weapon_frame_seconds;
    } else {
        range = 500.0f * (0.05f + 0.02f * math_random_float());
        beam->contact[1].component[0] = beam->secondContact[1].component[0] = range;
    }
    width = 1.0f + 0.5f * math_random_float();
    effect_get_clip_matrix(&view);
    if (control->mode == 2)
        special_weapon_draw_alpha = 128 - sh3_fpu_to_int(128.0f * control->fade);
    else
        special_weapon_draw_alpha = sh3_fpu_to_int(128.0f * control->opacity);
    alpha = special_weapon_draw_alpha;
    special_weapon_draw_alpha = (alpha < 0) ? 0 : ((alpha > 128) ? 128 : alpha);

    side = 0;
    rowOffset = 0;
    do {
        if (side)
            count = steps2;
        else
            count = steps1;
        index = 0;
        if (index < count + 1) {
            offset = 0;
            do {
                sh3_transfer_quad((VectorView *)((char *)beam->samples + offset), &point);
                if (side) {
                    if (index == count)
                        point.component[2] = beam->secondContact[0].component[2];
                    sh3_transform_vector(&point, &special_weapon_second_eye_matrix, &point);
                } else {
                    if (index == count)
                        point.component[2] = beam->contact[0].component[2];
                    sh3_transform_vector(&point, &special_weapon_first_eye_matrix, &point);
                }
                sh3_direction3(&special_weapon_camera_position, &point, &eye);
                sh3_vu_normalize3(&eye, &eye);
                sh3_cross3(&tangent, &eye, &special_weapon_aim_direction);
                sh3_vu_normalize3(&tangent, &tangent);
                sh3_vu_scale3(&tangent, &tangent, width);
                sh3_vu_scale3(&reverse, &tangent, -1.0f);
                ribbonEdges(&point, &tangent, &reverse, &left, &right, 10.0f);
                if (!index)
                    sh3_transfer_quad(&left, &firstEdge);
                if (index == count)
                    sh3_transfer_quad(&right, &lastEdge);
                sh3_transform_vector(&left, &special_weapon_view_matrix, &screenLeft);
                sh3_transform_vector(&right, &special_weapon_view_matrix, screenRightPtr = &screenRight);

                if ((!(prevLeft.component[2] < special_weapon_near_distance) && screenLeft.component[2] < special_weapon_near_distance) ||
                    (!(prevRight.component[2] < special_weapon_near_distance) && screenRight.component[2] < special_weapon_near_distance)) {
                    /* Blend each edge with its previous sample. The untyped pointers and
                       their order only pick the address registers. */
                    {
                        void *out;
                        const void *from;
                        const void *to;

                        out = &left;
                        to = &screenLeft;
                        from = &prevLeft;
                        sh3_interpolate4(out, from, to,
                            (prevLeft.component[2] - special_weapon_near_distance) / (prevLeft.component[2] - screenLeft.component[2]));
                    }
                    {
                        void *out;
                        const void *from;
                        const void *to;

                        out = &right;
                        to = screenRightPtr;
                        from = &prevRight;
                        sh3_interpolate4(out, from, to,
                            (prevRight.component[2] - special_weapon_near_distance) / (prevRight.component[2] - screenRight.component[2]));
                    }
                    special_weapon_draw_beam_near_sprite(&left, &right);
                } else {
                    sh3_transfer_quad(&screenLeft, &left);
                    sh3_copy_quad(&right, screenRightPtr);
                }
                sceVu0RotTransPers((VectorView *)((char *)vertices + rowOffset + offset), &special_weapon_screen_matrix, &left, 1);
                sceVu0RotTransPers((VectorView *)((char *)vertices + rowOffset + offset) + 21, &special_weapon_screen_matrix, &right, 1);
                sh3_transfer_quad(&screenLeft, &prevLeft);
                sh3_copy_quad(&prevRight, screenRightPtr);
                ++index;
                offset += sizeof(VectorView);
            } while (index < count + 1);
        }
        lastEdge.component[3] = 150.0f;
        battle_queue_attack_directed(beam, &firstEdge, &lastEdge, 0x35);
        ++side;
        rowOffset += sizeof(Projected);
    } while (side < 2);

    packet = effect_packet_get_current(2);
    tag = special_weapon_beam_gif_tag;
    coords = special_weapon_beam_uv_table;
    sceVif1PkOpenGifTag(packet, tag.aligned);

    for (side = 0; side < 2; ++side) {
        if (side)
            count = steps2;
        else
            count = steps1;
        if (count == 21)
            --count;
        for (index = 0; index < count; ++index) {
            VectorView *current = &vertices[side].left[index];
            VectorView *next;
            int *y0, *z0, *y1, *x1, *z1;
            int currentDepth, nextDepth;

            if (current->color[3] <= 10)
                continue;
            next = &vertices[side].left[index + 1];
            if (next[21].color[3] <= 10)
                continue;
            z0 = &current->color[2];
            if (*z0 <= 0)
                continue;
            z1 = &next[21].color[2];
            if (*z1 <= 0)
                continue;
            if (current->color[0] <= 0x5000 || current->color[0] >= 0xb000)
                continue;
            y0 = &current->color[1];
            if (*y0 <= 0x5000 || *y0 >= 0xb000)
                continue;
            x1 = &next[21].color[0];
            if (*x1 <= 0x5000 || *x1 >= 0xb000)
                continue;
            y1 = &next[21].color[1];
            if (*y1 <= 0x5000 || *y1 >= 0xb000)
                continue;

            currentDepth = current->color[3];
            nextDepth = next[21].color[3];
            perspective.q[0].f = 1.0f / (float)currentDepth;
            perspective.q[1].f = 1.0f / (float)current[21].color[3];
            perspective.q[2].f = 1.0f / (float)nextDepth;
            perspective.q[3].f = 1.0f / (float)next->color[3];
            sceVif1PkAddGsData(packet, 0x55);
            sceVif1PkAddGsData(packet, packCoords(&perspective.q[0], &coords.uv[0]));
            sceVif1PkAddGsData(packet, (u64)(long long)special_weapon_draw_color |
                ((u64)(long long)special_weapon_draw_green << 8) | ((u64)(long long)special_weapon_draw_blue << 16) |
                ((u64)(long long)special_weapon_draw_alpha << 24) | ((u64)perspective.q[0].bits << 32));
            sceVif1PkAddGsData(packet, (u64)(long long)current->color[0] |
                ((u64)(long long)*y0 << 16) | ((u64)(long long)*z0 << 32));

            sceVif1PkAddGsData(packet, packCoords(&perspective.q[1], &coords.uv[1]));
            sceVif1PkAddGsData(packet, (u64)(long long)special_weapon_draw_color |
                ((u64)(long long)special_weapon_draw_green << 8) | ((u64)(long long)special_weapon_draw_blue << 16) |
                ((u64)(long long)special_weapon_draw_alpha << 24) | ((u64)perspective.q[1].bits << 32));
            sceVif1PkAddGsData(packet, (u64)(long long)current[21].color[0] |
                ((u64)(long long)current[21].color[1] << 16) |
                ((u64)(long long)current[21].color[2] << 32));

            sceVif1PkAddGsData(packet, packCoords(&perspective.q[2], &coords.uv[2]));
            sceVif1PkAddGsData(packet, (u64)(long long)special_weapon_draw_color |
                ((u64)(long long)special_weapon_draw_green << 8) | ((u64)(long long)special_weapon_draw_blue << 16) |
                ((u64)(long long)special_weapon_draw_alpha << 24) | ((u64)perspective.q[2].bits << 32));
            sceVif1PkAddGsData(packet, (u64)(long long)*x1 |
                ((u64)(long long)*y1 << 16) | ((u64)(long long)*z1 << 32));

            sceVif1PkAddGsData(packet, packCoords(&perspective.q[3], &coords.uv[3]));
            sceVif1PkAddGsData(packet, (u64)(long long)special_weapon_draw_color |
                ((u64)(long long)special_weapon_draw_green << 8) | ((u64)(long long)special_weapon_draw_blue << 16) |
                ((u64)(long long)special_weapon_draw_alpha << 24) | ((u64)perspective.q[3].bits << 32));
            sceVif1PkAddGsData(packet, (u64)(long long)next->color[0] |
                ((u64)(long long)next->color[1] << 16) | ((u64)(long long)next->color[2] << 32));
        }
    }
    sceVif1PkCloseGifTag(packet);

    marker = special_weapon_beam_end_sprite_uv;
    special_weapon_draw_alpha = 160;
    sh3_transform_vector(&beam->contact[0], &special_weapon_first_eye_matrix, &point);
    special_weapon_draw_sprite(beam->contact[1].component[0], (const float *)&point, (const float *)&marker, &special_weapon_draw_color, 2, 0);
    sh3_transform_vector(&beam->secondContact[0], &special_weapon_second_eye_matrix, &point);
    special_weapon_draw_sprite(beam->secondContact[1].component[0], (const float *)&point, (const float *)&marker, &special_weapon_draw_color, 2, 0);
}

/* Start an idle particle, then advance an active one. */
static inline void updateParticle(Particle *particle, Control_32b6d0 *control, VectorView *direction)
{
    switch (particle->active) {
    case 0: {
        float x, y, z;
        particle->phase = 0.0f;
        particle->radius = 35.0f;
        x = 3.1415927f * (math_random_float() - 0.5f);
        y = 3.1415927f * (math_random_float() - 0.5f);
        z = 3.1415927f * (0.5f * math_random_float());
        direction->component[0] = math_sin(x);
        direction->component[1] = math_sin(y);
        direction->component[2] = math_cos(z);
        sh3_vu_normalize3(direction, direction);
        sh3_vu_scale3(&particle->position, direction, 200.0f);
        particle->position.component[3] = 1.0f;
        ++particle->active;
        /* Update the new particle during this frame. */
    }
    case 1:
        sh3_vu_scale3(&particle->position, &particle->position,
                      math_cos(3.1415927f * particle->phase / 2.0f));
        particle->radius -= 25.0f * special_weapon_frame_seconds;
        particle->opacity = (unsigned int)(127.0f * particle->phase);
        if (!((particle->phase += special_weapon_frame_seconds) <= 1.0f)) {
            if (control->mode == 2)
                particle->active = 2;
            else
                particle->active = 0;
        }
        break;
    case 2:
        break;
    }
}
/* Expand the center into opposite corners of the sprite. */
static inline void growBounds(VectorView *lower, VectorView *upper, const Particle *particle)
{
    lower->component[0] -= particle->radius;
    lower->component[1] -= particle->radius;
    upper->component[0] += particle->radius;
    upper->component[1] += particle->radius;
}
void special_weapon_charge_draw(Particle *particles, Control_32b6d0 *control)
{
    extern const MatrixView special_weapon_view_matrix;
    extern const MatrixView special_weapon_screen_matrix;
    extern const MatrixView special_weapon_first_eye_matrix;
    extern const MatrixView special_weapon_second_eye_matrix;
    VectorView center, direction, lower, upper, screenLower, screenUpper;
    VectorView color, tag;
    FloatBits q, s0, t0, s1, t1;
    int i, within, count, offset;
    float bound, elapsed, texStart, texEnd;
    void *packet;

    bound = 40.0f;
    elapsed = 1.0f + bound * control->time;
    within = 1;
    if (bound <= elapsed)
        within = 0;
    count = (int)(within ? elapsed : bound);

    i = 0;
    if (i < count) {
        offset = 0;
        do {
            updateParticle((Particle *)((char *)particles + offset), control, &direction);
            ++i;
            offset += sizeof(Particle);
        } while (i < count);
    }

    color = special_weapon_charge_particle_color;
    q.f = 1.0f;
    tag = special_weapon_charge_gif_tag;
    packet = effect_packet_get_current(2);
    sceVif1PkOpenGifTag(packet, tag.aligned);
    if (special_weapon_charge_is_mode_1_alt) {
        texStart = 0.25f;
        texEnd = 0.28125f;
    } else {
        texStart = 0.28125f;
        texEnd = 0.3125f;
    }

    for (i = 0; i < 40; i++) {
        if (particles[i].active != 1)
            continue;
        if (i & 1)
            sh3_transform_vector(&particles[i].position, &special_weapon_second_eye_matrix, &center);
        else
            sh3_transform_vector(&particles[i].position, &special_weapon_first_eye_matrix, &center);
        sh3_transform_vector(&center, &special_weapon_view_matrix, &center);
        sh3_copy_quad(&lower, &center);
        sh3_copy_quad(&upper, &center);
        growBounds(&lower, &upper, &particles[i]);

        sceVu0RotTransPers(&screenLower, &special_weapon_screen_matrix, &lower, 1);
        sceVu0RotTransPers(&screenUpper, &special_weapon_screen_matrix, &upper, 1);
        if (screenLower.color[3] <= 10 || screenUpper.color[3] <= 10)
            continue;
        if (screenLower.color[2] <= 0 || screenUpper.color[2] <= 0)
            continue;
        if (screenLower.color[0] <= 0x5000 || screenLower.color[0] >= 0xb000)
            continue;
        if (screenLower.color[1] <= 0x5000 || screenLower.color[1] >= 0xb000)
            continue;
        if (screenUpper.color[0] <= 0x5000 || screenUpper.color[0] >= 0xb000)
            continue;
        if (screenUpper.color[1] <= 0x5000 || screenUpper.color[1] >= 0xb000)
            continue;

        sceVif1PkAddGsData(packet, 0x56);
        sceVif1PkAddGsData(packet, (unsigned long long)color.color[0] |
                             (unsigned long long)color.color[1] << 8 |
                             (unsigned long long)color.color[2] << 16 |
                             (unsigned long long)particles[i].opacity << 24 |
                             (unsigned long long)q.bits << 32);
        t0.f = 0.125f;
        s0.f = texStart;
        sceVif1PkAddGsData(packet, s0.bits | (unsigned long long)t0.bits << 32);
        sceVif1PkAddGsData(packet, (unsigned long long)screenLower.color[0] |
                             (unsigned long long)screenLower.color[1] << 16 | (unsigned long long)screenLower.color[2] << 32);
        t1.f = 0.1875f;
        s1.f = texEnd;
        sceVif1PkAddGsData(packet, s1.bits | (unsigned long long)t1.bits << 32);
        sceVif1PkAddGsData(packet, (unsigned long long)screenUpper.color[0] |
                             (unsigned long long)screenUpper.color[1] << 16 | (unsigned long long)screenUpper.color[2] << 32);
    }
    sceVif1PkCloseGifTag(packet);
}

void special_weapon_charge_init(int arg0,int arg1)
{
    int iVar1;
    int iVar2;
    int iVar3;

    memory_clear(arg0,0x640);
    iVar1 = 0;
    iVar2 = 0;
    do {
        iVar3 = (int)arg0 + iVar2;
        iVar1 = iVar1 + 8;
        *(int *)(iVar3 + 0x504) = 0;
        *(int *)(iVar3 + 0x500) = 0;
        iVar2 = iVar2 + 0x100;
        *(int *)(iVar3 + 0x50c) = 0x3f800000;
        *(int *)(iVar3 + 0x524) = 0;
        *(int *)(iVar3 + 0x520) = 0;
        *(int *)(iVar3 + 0x52c) = 0x3f800000;
        *(int *)(iVar3 + 0x544) = 0;
        *(int *)(iVar3 + 0x540) = 0;
        *(int *)(iVar3 + 0x54c) = 0x3f800000;
        *(int *)(iVar3 + 0x564) = 0;
        *(int *)(iVar3 + 0x560) = 0;
        *(int *)(iVar3 + 0x56c) = 0x3f800000;
        *(int *)(iVar3 + 0x584) = 0;
        *(int *)(iVar3 + 0x580) = 0;
        *(int *)(iVar3 + 0x58c) = 0x3f800000;
        *(int *)(iVar3 + 0x5a4) = 0;
        *(int *)(iVar3 + 0x5a0) = 0;
        *(int *)(iVar3 + 0x5ac) = 0x3f800000;
        *(int *)(iVar3 + 0x5c4) = 0;
        *(int *)(iVar3 + 0x5c0) = 0;
        *(int *)(iVar3 + 0x5cc) = 0x3f800000;
        *(int *)(iVar3 + 0x5e4) = 0;
        *(int *)(iVar3 + 0x5e0) = 0;
        *(int *)(iVar3 + 0x5ec) = 0x3f800000;
    } while (iVar1 < 2);
    iVar2 = iVar1 * 0x20;
    for (; iVar1 < 10; iVar1 = iVar1 + 1) {
        iVar3 = (int)arg0 + iVar2;
        *(int *)(iVar3 + 0x504) = 0;
        *(int *)(iVar3 + 0x500) = 0;
        iVar2 = iVar2 + 0x20;
        *(int *)(iVar3 + 0x50c) = 0x3f800000;
    }
    *(int *)(arg1 + 0x2c) = 1;
}

void special_weapon_charge_update(int arg0,int arg1)
{
    extern volatile float special_weapon_charge_sound_volume;
    extern unsigned char special_weapon_eyes_center[];
    int iVar1;
    float volume;
    int sound;

    iVar1 = (int)arg1;
    *(float *)(iVar1 + 0x20) += special_weapon_frame_seconds;
    ++*(int *)(iVar1 + 0x28);
    special_weapon_charge_draw((Particle *)arg0,(Control_32b6d0 *)arg1);
    volume = special_weapon_charge_sound_volume;
    sound = special_weapon_charge_sound_voice;
    sound_se_update_at(0x2b47, volume, special_weapon_eyes_center, 0, 0, sound, 10000.0f);
}

void special_weapon_charge_finish(int arg0,int arg1)
{
    int iVar1;

    iVar1 = (int)arg1;
    *(float *)(iVar1 + 0x24) = *(float *)(iVar1 + 0x24) + special_weapon_frame_seconds;
    special_weapon_charge_draw((Particle *)arg0,(Control_32b6d0 *)arg1);
    if (!(*(float *)(iVar1 + 0x24) < 1.0f)) {
        *(int *)(iVar1 + 0x2c) = 3;
    }
}

static void special_weapon_beam_init(Vec4 *v, Obj *o) {
    int i;
    for (i = 0; i < 21; i++) {
        v[i].x = 0.0f;
        v[i].y = 0.0f;
        v[i].z = 250.0f * (float)i;
        v[i].w = 1.0f;
    }
    v[21].y = 0.0f;
    v[21].x = 0.0f;
    v[21].w = 1.0f;
    v[23].y = 0.0f;
    v[23].x = 0.0f;
    v[23].w = 1.0f;
    o->flag = 1;
}

void special_weapon_beam_update(int arg0,int arg1)
{
    int lVar1;
    int iVar2;

    iVar2 = (int)arg1;
    *(float *)(iVar2 + 0x20) = *(float *)(iVar2 + 0x20) + special_weapon_frame_seconds;
    *(int *)(iVar2 + 0x28) = *(int *)(iVar2 + 0x28) + 1;
    special_weapon_beam_draw((Ribbon *)arg0,(const Control *)arg1);
    lVar1 = player_is_not_exhausted();
    if (lVar1 == 0) {
        *(int *)(iVar2 + 0x2c) = 2;
    }
}

void special_weapon_beam_finish(int a0, Obj2 *o) {
    extern char special_weapon_eyes_center[];
    o->f24 += special_weapon_frame_seconds;
    special_weapon_beam_draw((Ribbon *)a0, (const Control *)o);
    if (o->f24 >= 1.0f) {
        o->f2C = 3;
    }
    if (special_weapon_charge_is_mode_1 == 0 && special_weapon_beam_sound_voice != 0) {
        special_weapon_beam_sound_volume -= 0.9f * special_weapon_frame_seconds;
        if (special_weapon_beam_sound_volume < 0.0f) {
            sound_se_stop(0x2B48, special_weapon_beam_sound_voice);
            special_weapon_beam_sound_voice = 0;
            special_weapon_beam_sound_volume = 0.0f;
        } else {
            sound_se_update_at(0x2B48, special_weapon_beam_sound_volume, special_weapon_eyes_center, 0, 0, special_weapon_beam_sound_voice, 10000.0f);
        }
    }
}

/* Signature provisional. */ static void special_weapon_beam_hit_init(int unused, int *p) { p[11] = 1; }

void special_weapon_beam_hit_update(int a0, Obj2 *o) {
    extern char special_weapon_draw_color[];
    Vec4 r;

    o->f24 = 500.0f * (0.1f + 0.005f * (float)o->f28);

    special_weapon_draw_alpha = 0x78 - o->f28 * 6;
    if (o->f28 <= 0) {
        r.x = 0.5f;
        r.y = 0.25f;
        r.z = 0.5625f;
        r.w = 0.375f;
    } else if (o->f28 < 2) {
        r.x = 0.5625f;
        r.y = 0.25f;
        r.z = 0.625f;
        r.w = 0.375f;
    } else if (o->f28 < 4) {
        r.x = 0.625f;
        r.y = 0.25f;
        r.z = 0.6875f;
        r.w = 0.375f;
    } else if (o->f28 < 8) {
        r.x = 0.6875f;
        r.y = 0.25f;
        r.z = 0.75f;
        r.w = 0.375f;
    } else {
        r.x = 0.5f;
        r.y = 0.375f;
        r.z = 0.5625f;
        r.w = 0.5f;
    }
    special_weapon_draw_sprite(o->f24, (const float *)o, (const float *)&r, (const int *)special_weapon_draw_color, o->f28, 0);
    o->f28++;
    if (*&o->f28 >= 0x14) {
        o->f2C = 3;
    }
}

#define true 1
#define false 0
static void special_weapon_attack_init(void **handle, void *data)
{
    *handle = NULL;

    (((int*) data)[11] = 1);
}
#undef true
#undef false

void special_weapon_attack_update(int *counter, State *state)
{
    extern const MatrixView special_weapon_first_eye_matrix;
    extern const MatrixView special_weapon_second_eye_matrix;
    extern float special_weapon_aim_angles;
    MatrixView midpoint;
    VectorView angles, burst;
    float random;
    int i, variant;
    volatile float *azimuth;

    {
        const void *from;
        const void *to;

        /* This assignment order only affects address register choice. */
        to = &special_weapon_first_eye_matrix;
        from = &special_weapon_second_eye_matrix;
        sh3_matrix_mix(from, to, 0.5f, &midpoint);
    }
    switch (special_weapon_bolt_fire_pattern) {
    case 0:
        break;
    case 1:
        if (*counter % 10 != 0)
            break;
        random = math_random_float();
        for (i = 0; i < 2; ++i) {
            variant = i ? 0 : 1;
            angles.component[0] = 0.785398185f + special_weapon_aim_angles;
            if (variant == 0) {
                angles.component[1] = special_weapon_aim_yaw + 3.14159274f * (0.2f + 0.2f * random);
            } else {
                angles.component[1] = special_weapon_aim_yaw - 3.14159274f * (0.2f + 0.2f * random);
            }
            angles.component[0] = math_wrap_angle(angles.component[0]);
            azimuth = &angles.component[1];
            *azimuth = math_wrap_angle(*azimuth);
            angles.component[3] = 1.0f;
            angles.component[2] = 0.0f;
            special_weapon_fire_bolt(variant, 0, &angles);
        }
        break;
    case 2:
        if (state->timer > 1.0f)
            state->timer = 0.0f;
        if (0.0f == state->timer) {
            burst = special_weapon_burst_angles_template;
            burst.component[0] = special_weapon_aim_angles;
            burst.component[1] = special_weapon_aim_yaw;
            if (player_is_not_exhausted()) {
                for (i = 0; i < 8; ++i)
                    special_weapon_fire_bolt(2, i, &burst);
            }
        }
        break;
    }

    switch (special_weapon_orb_fire_mode) {
    case 1:
    case 2:
        if (*counter % 10 == 0)
            special_weapon_fire_orb(special_weapon_orb_fire_mode);
        break;
    }
    if (special_weapon_beam_fire_mode == 2)
        special_weapon_fire_beam(special_weapon_beam_fire_mode);
    ++*counter;
    state->timer += special_weapon_frame_seconds;
}

#pragma divbyzerocheck on
void special_weapon_bolt_init(Effect *effect, Setup *setup)
{
    extern const MatrixView special_weapon_first_eye_matrix;
    extern const MatrixView special_weapon_second_eye_matrix;
    VectorView basis = special_weapon_bolt_origin_offset;
    VectorView direction = special_weapon_bolt_aim_offset;
    MatrixView mixture;
    ActorTable scratch, *stack = &scratch;
    ActorTable *initial = &special_weapon_bolt_init_targets_template;
    int i;
    int count = 0;
    float angle;

    stack->words = initial->words;
    switch (setup->mode) {
    case 0:
        sh3_transform_vector(&basis, &special_weapon_first_eye_matrix, &effect->trail[0]);
        break;
    case 1:
        sh3_transform_vector(&basis, &special_weapon_second_eye_matrix, &effect->trail[0]);
        break;
    default: {
        const void *from, *to;
        void *out;
        out = &mixture;
        to = &special_weapon_first_eye_matrix;
        from = &special_weapon_second_eye_matrix;
        sh3_matrix_mix(from, to, 0.5f, out);
        effect->trail[0].component[0] = mixture.row[3].component[0];
        effect->trail[0].component[1] = mixture.row[3].component[1];
        effect->trail[0].component[2] = mixture.row[3].component[2];
        effect->trail[0].component[3] = 1.0f;
        break;
    }
    }

    for (i = 1; i < 21; ++i)
        sh3_transfer_quad(&effect->trail[0], &effect->trail[i]);
    effect->status = 0;
    effect->directionalFlag = 0;
    if (setup->mode >= 2) {
        effect->range = 2.5f;
        effect->intensity = 0.7f;
        sh3_transfer_quad(&basis, &effect->offsets);
        sh3_transfer_quad(&effect->trail[0], &effect->anchor);
        sh3_transform_vector(&direction, &mixture, &effect->direction);
        effect->directionalFlag = 1;

        angle = 0.392699093f + (3.14159274f * (float)(setup->mode - 2)) / 4.0f;
        effect->offsets.component[0] = 100.0f * math_sin(angle);
        angle = 0.392699093f + (3.14159274f * (float)(setup->mode - 2)) / 4.0f;
        effect->offsets.component[1] = 100.0f * math_cos(angle);
        effect->offsets.component[2] = 0.0f;
        effect->offsets.component[3] = 1.0f;
    } else {
        effect->range = 3.25f;
        for (i = 0; i < 5; ++i) {
            if ((scratch.actors[i] = battle_get_listed_target(i, 1)) == 0)
                break;
            ++count;
        }
        if (count != 0) {
            effect->selected = scratch.actors[(math_random_int() >> 10) % count];
            effect->selectedFlag = 1;
            sh3_transfer_quad(&effect->selected->body_center, &effect->direction);
        }
        if (effect->selectedFlag == 0) {
            if (0.0f == setup->orientation)
                sh3_transform_vector(&direction, &special_weapon_first_eye_matrix, &effect->direction);
            else
                sh3_transform_vector(&direction, &special_weapon_second_eye_matrix, &effect->direction);
        }
        effect->intensity = 0.3f;
    }
    setup->initialized = 1;
}
#pragma divbyzerocheck reset

void special_weapon_bolt_follow_target(Actor2 *actor, const Timer *event)
{
    if (actor->selected) {
        if (event->state == 1 && battle_is_character_dead(actor->body_previous_clip)) {
            actor->selected = 0;
            actor->body_previous_clip = 0;
        } else {
            sh3_copy_quad(&actor->position_2b0, &actor->body_previous_clip->body_center);
        }
    }
}

/* SH3_RODATA 0x003abbb0 */
/* SH3_RODATA 0x003abbc0 */
void special_weapon_bolt_draw_burst(Effect_32d810 *p, Timer *unused2)
{
    if (p->frame < 20) {
        static const Color initial = {128,128,128,128};
        Color color = initial;
        Vector uv;
        static const struct Tables {Vector r[4];} source = { {
            {{0.5f,0.125f,0.5625f,0.25f}},
            {{0.5625f,0.25f,0.5f,0.125f}},
            {{0.5f,0.25f,0.5625f,0.125f}},
            {{0.5625f,0.125f,0.5f,0.25f}}
        }};
        struct Tables table = source;
        int i, end;
        float size;
        i = p->frame - 6;
        if (p->frame < 7) i = 0;
        else i = i < 3 ? i : 3;
        end = p->frame >= 3 ? 4 : p->frame + 1;
        for (; i < end; ++i) {
            if (i == 3) {
                size = 500.0f * (0.15f + 0.06f * (p->frame - 3));
                color.a = 114 - 7 * (p->frame - i);
            } else {
                size = 500.0f * (0.15f + 0.03f * p->frame);
                color.a = 127 - 21 * (p->frame - i);
            }
            sh3_copy_quad(&uv, &table.r[p->variant]);
            uv.f.x += 0.0625f * i;
            uv.f.z += 0.0625f * i;
            special_weapon_draw_sprite(size, (const float *)p->position, (const float *)&uv, (const int *)&color, i, 0);
        }
        ++p->frame;
    }
}

#pragma divbyzerocheck on
void special_weapon_bolt_update(Actor2 *effect, Timer *timer)
{
    int i;
    int count = 0;
    SampleTable options, *stack = &options;
    SampleTable *initial = &special_weapon_bolt_targets_template;
    stack->words = initial->words;
    special_weapon_bolt_follow_target(effect, timer);
    if (timer->elapsed >= effect->nextUpdate && effect->selected == 0) {
        for (i = 0; i < 5; ++i) {
            if (!(options.samples[i] = battle_get_listed_target(i, 1)))
                break;
            ++count;
        }
        if (count) {
            effect->body_previous_clip = options.samples[(math_random_int() >> 10) % count];
            effect->selected = 1;
            sh3_copy_quad(&effect->position_2b0, &effect->body_previous_clip->body_center);
        }
        effect->nextUpdate += 0.3f;
    }

    special_weapon_bolt_move_draw((Effect2 *)effect, timer);
    i = 0;
    if (sh3_distance3(effect->position.component, effect->position_2b0.component) <= 200.0f) {
        effect->position_2b0.component[3] = 200.0f;
        battle_queue_attack_directed(effect, &effect->rotation, &effect->position_2b0, 50);
        i = 1;
        sh3_copy_quad(&effect->start, &effect->origin);
        {
            Trail *trail = &effect->trail;
            sh3_scale_xyz(&effect->hit_direction, &trail->reverse, -1.0f);
            trail->frame = 0;
            effect->trail.variant = (math_random_int() >> 10) & 3;
        }
    }

    if (timer->elapsed > 2.5f || i) {
        if (!effect->selected)
            timer->elapsed = 0.0f;
        timer->state = 2;
    }
}
#pragma divbyzerocheck reset

void special_weapon_bolt_finish(Effect2 *trail, Timer *event)
{
    event->elapsed += special_weapon_frame_seconds;
    if (trail->selected) {
        int i = 20;
        int offset = sizeof(VectorView) * 20;
        trail->firstSegment += 2;
        do {
            Effect2 *destination = (Effect2 *)((char *)trail + offset);
            Effect2 *source = (Effect2 *)((char *)trail + sizeof(VectorView) * (i - 2));
            sh3_copy_quad(&destination->positions[0], &source->positions[0]);
            sh3_copy_quad(&destination->normals[0], &source->normals[0]);
            offset -= sizeof(VectorView);
            --i;
        } while (i >= 2);
        special_weapon_bolt_move_draw(trail, event);
        special_weapon_bolt_draw_burst((Effect_32d810 *)trail, event);
    } else {
        special_weapon_bolt_follow_target((Actor2 *)trail, event);
        special_weapon_bolt_move_draw(trail, event);
    }

    if (trail->selected) {
        if (trail->frame >= 20)
            event->state = 3;
    } else if (!(event->elapsed < 1.0f)) {
        event->state = 3;
    }
}

void special_weapon_orb_init(Object *object, Setup_32dd50 *setup)
{
    extern const MatrixView special_weapon_first_eye_matrix[2];
    MatrixView midpoint;
    const VectorView *position;

    {
        const void *from;
        const void *to;
        void *out;

        /* This assignment order only affects address register choice. */
        out = &midpoint;
        to = &special_weapon_first_eye_matrix[0];
        from = &special_weapon_first_eye_matrix[1];
        sh3_matrix_mix(from, to, 0.5f, out);
    }
    switch (setup->mode) {
    case 1:
        object->rotation.component[0] = 2.0f * (3.14159274f * (math_random_float() - 0.5f));
        object->rotation.component[1] = 2.0f * (3.14159274f * (math_random_float() - 0.5f));
        object->rotation.component[2] = 2.0f * (3.14159274f * (math_random_float() - 0.5f));
        object->rotation.component[3] = 1.0f;
        position = &midpoint.row[3];
        sh3_transfer_quad(position, &setup->position);
        sh3_transfer_quad(position, &object->position);
        break;
    case 2:
        object->rotation.component[0] = 0.0f;
        object->rotation.component[1] = 0.0f;
        object->rotation.component[2] = 0.0f;
        object->rotation.component[3] = 1.0f;
        position = &midpoint.row[3];
        sh3_transfer_quad(position, &setup->position);
        sh3_transfer_quad(position, &object->position);
        break;
    }
    object->field22 = 0;
    object->fieldf4 = 0;
    setup->initialized = 1;
}

static inline unsigned long long color_32df20(unsigned int q)
{
    extern int special_weapon_draw_color;
    extern int special_weapon_draw_green;
    return (unsigned long long)special_weapon_draw_color |
           ((unsigned long long)special_weapon_draw_green << 8) |
           ((unsigned long long)special_weapon_draw_blue << 16) |
           ((unsigned long long)special_weapon_draw_alpha << 24) |
           ((unsigned long long)q << 32);
}
static inline unsigned long long st_32df20(float q, float s, float t)
{
    FloatBits v, u;
    v.f = t * q;
    u.f = s * q;
    return u.bits | ((unsigned long long)v.bits << 32);
}
static inline unsigned long long spriteSt(float s, float t)
{
    FloatBits v, u;
    v.f = t;
    u.f = s;
    return u.bits | ((unsigned long long)v.bits << 32);
}
static inline float snapDepth(float depth, float bias)
{
    return (float)(int)(depth * (1.0f + bias));
}
void special_weapon_orb_update(Shard *shard, Motion *motion)
{
    extern const VectorView special_weapon_camera_position;
    extern const MatrixView special_weapon_world_screen_matrix;
    extern const MatrixView special_weapon_view_matrix;
    extern const MatrixView special_weapon_screen_matrix;
    VectorView points[12];
    MatrixView rotation;
    VectorView surfaceNormal, edgeA, edgeB, randomDirection, nextPosition;
    VectorView screen[12], faceCenters[20], trianglesTag;
    VectorView center, view, lower, upper, screenLower, screenUpper, spriteColor, spriteTag;
    FloatBits q[3], spriteQ;
    float texA, texB, texC, scale, width;
    int i;
    void *packet, *glowPacket;
    int *opacity, *lowerY, *lowerZ, *upperY;

    battle_collect_effect_hits(&shard->hit);
    switch (shard->hit.kind) {
    default:
        break;
    case 1:
    case 3: {
        VectorView *direction = &motion->direction;
        motion->mode = 2;
        sh3_vu_scale3(direction, direction, -1.0f);
        break;
    }
    case 2:
        sh3_direction3(&shard->hit.polygon[0], &shard->hit.polygon[1], &edgeA);
        sh3_direction3(&shard->hit.polygon[0], &shard->hit.polygon[2], &edgeB);
        sh3_cross3(&surfaceNormal, &edgeA, &edgeB);
        sh3_vu_normalize3(&surfaceNormal, &surfaceNormal);
        sh3_scale_xyzw(&surfaceNormal, &edgeA,
                       sh3_fpu_dot3(motion->direction.component, surfaceNormal.component));
        sh3_relative3(&edgeA, &motion->direction, &edgeB);
        sh3_xyz_add(&motion->direction, &edgeA, &edgeB);
        sh3_scale_xyzw(&motion->direction, &motion->direction, -1.0f);
        shard->hit.kind = 0;
        break;
    }

    switch (motion->mode) {
    default:
        break;
    case 1:
        motion->elapsed += special_weapon_frame_seconds;
        ++shard->frames;
        sh3_copy_quad(&shard->previous, &motion->position);
        motion->position.component[0] += motion->direction.component[0] *
                                ((1250.0f + 600.0f * motion->elapsed) * special_weapon_frame_seconds);
        motion->position.component[1] += motion->direction.component[1] *
                                ((1250.0f + 600.0f * motion->elapsed) * special_weapon_frame_seconds);
        motion->position.component[2] += motion->direction.component[2] *
                                ((1250.0f + 600.0f * motion->elapsed) * special_weapon_frame_seconds);
        special_weapon_draw_alpha = 112;
        break;
    case 2:
        motion->slowdown += special_weapon_frame_seconds;
        sh3_copy_quad(&shard->previous, &motion->position);
        motion->position.component[0] += motion->direction.component[0] *
                                ((750.0f - 100.0f * motion->slowdown) * special_weapon_frame_seconds);
        motion->position.component[1] += motion->direction.component[1] *
                                ((750.0f - 100.0f * motion->slowdown) * special_weapon_frame_seconds);
        motion->position.component[2] += motion->direction.component[2] *
                                ((750.0f - 100.0f * motion->slowdown) * special_weapon_frame_seconds);
        special_weapon_draw_alpha = 127 - (int)(222.0f * motion->slowdown);
        break;
    }

    scale = 0.5f * motion->elapsed;
    scale = 0.2f > scale ? scale : 0.2f;
    shard->rotation.component[0] = math_wrap_angle(shard->rotation.component[0] += 3.1415927f * special_weapon_frame_seconds);
    shard->rotation.component[1] = math_wrap_angle(shard->rotation.component[1] += 3.1415927f * special_weapon_frame_seconds);
    shard->rotation.component[2] = math_wrap_angle(shard->rotation.component[2] += 3.1415927f * special_weapon_frame_seconds);

    sh3_vu_identity4(&rotation);
    math_angles_to_matrix(&rotation, &shard->rotation);
    width = 500.0f * scale;
    for (i = 0; i < 12; ++i) {
        sh3_scale_xyzw(&special_weapon_orb_vertices[i], &points[i], 500.0f * scale);
        sh3_transform_vector(&points[i], &rotation, &points[i]);
        sh3_xyz_add(&points[i], &motion->position, &points[i]);
    }

    if ((math_random_int() >> 10) & 1) {
        randomDirection.component[0] = math_random_float() - 0.5f;
        randomDirection.component[1] = math_random_float() - 0.5f;
        randomDirection.component[2] = math_random_float() - 0.5f;
        randomDirection.component[3] = 1.0f;
        sh3_vu_normalize3(&randomDirection, &randomDirection);
        special_weapon_spawn_spark(motion->texture, &motion->position, &randomDirection, 0.5f + math_random_float());
    }

    if (motion->mode == 1) {
        if (!(motion->elapsed < 1.5f)) {
            motion->mode = 2;
        } else {
            sh3_copy_quad(&nextPosition, &motion->position);
            battle_queue_attack_directed(&shard->hit, &shard->previous, &nextPosition, 51);
        }
    }

    if (motion->texture >= 2) {
        texA = 0.375f;
        texB = 0.4375f;
        texC = 0.40625f;
    } else {
        texA = 0.3125f;
        texB = 0.375f;
        texC = 0.34375f;
    }
    for (i = 0; i < 12; ++i) {
        sceVu0RotTransPers(&screen[i], &special_weapon_world_screen_matrix, &points[i], 1);
    }
    for (i = 0; i < 20; ++i) {
        faceCenters[i].color[0] = (int)(0.33f * (screen[special_weapon_orb_triangles[i].a].color[0] + screen[special_weapon_orb_triangles[i].b].color[0] +
                                           screen[special_weapon_orb_triangles[i].c].color[0]));
        faceCenters[i].color[1] = (int)(0.33f * (screen[special_weapon_orb_triangles[i].a].color[1] + screen[special_weapon_orb_triangles[i].b].color[1] +
                                           screen[special_weapon_orb_triangles[i].c].color[1]));
    }

    packet = effect_packet_get_current(2);
    trianglesTag = special_weapon_orb_mesh_gif_tag;
    sceVif1PkOpenGifTag(packet, trianglesTag.aligned);
    for (i = 0; i < 20; ++i) {
        if (screen[special_weapon_orb_triangles[i].a].color[3] <= 10)
            continue;
        if (screen[special_weapon_orb_triangles[i].b].color[3] <= 10)
            continue;
        if (screen[special_weapon_orb_triangles[i].c].color[3] <= 10)
            continue;
        if (screen[special_weapon_orb_triangles[i].a].color[2] <= 0)
            continue;
        if (screen[special_weapon_orb_triangles[i].b].color[2] <= 0)
            continue;
        if (screen[special_weapon_orb_triangles[i].c].color[2] <= 0)
            continue;
        if (faceCenters[i].color[0] <= 0x5000 || faceCenters[i].color[0] >= 0xb000)
            continue;
        if (faceCenters[i].color[1] <= 0x5000 || faceCenters[i].color[1] >= 0xb000)
            continue;

        q[0].f = 1.0f / screen[special_weapon_orb_triangles[i].a].color[3];
        q[1].f = 1.0f / screen[special_weapon_orb_triangles[i].b].color[3];
        q[2].f = 1.0f / screen[special_weapon_orb_triangles[i].c].color[3];
        sceVif1PkAddGsData(packet, 0x5b);

        sceVif1PkAddGsData(packet, st_32df20(q[0].f, texA, 1.0f));
        sceVif1PkAddGsData(packet, color_32df20(q[0].bits));
        sceVif1PkAddGsData(packet, xyz(&screen[special_weapon_orb_triangles[i].a]));

        sceVif1PkAddGsData(packet, st_32df20(q[1].f, texB, 1.0f));
        sceVif1PkAddGsData(packet, color_32df20(q[1].bits));
        sceVif1PkAddGsData(packet, xyz(&screen[special_weapon_orb_triangles[i].b]));

        sceVif1PkAddGsData(packet, st_32df20(q[2].f, texC, 0.875f));
        sceVif1PkAddGsData(packet, color_32df20(q[2].bits));
        sceVif1PkAddGsData(packet, xyz(&screen[special_weapon_orb_triangles[i].c]));
    }
    sceVif1PkCloseGifTag(packet);

    spriteQ.f = 1.0f;
    width = 500.0f * (0.03f + scale);
    spriteColor = special_weapon_orb_glow_color;
    glowPacket = effect_packet_get_current(2);
    spriteTag = special_weapon_orb_glow_gif_tag;
    if (motion->texture >= 2) {
        texA = 0.75f;
        texB = 1.0f;
    } else {
        texA = 0.5f;
        texB = 0.75f;
    }
    opacity = &spriteColor.color[3];
    *opacity = 112 - (int)(208.0f * motion->slowdown);
    sh3_copy_quad(&center, &motion->position);
    sh3_relative3(&motion->position, &special_weapon_camera_position, &view);
    sh3_vu_normalize3(&view, &view);
    sh3_transform_vector(&center, &special_weapon_view_matrix, &center);
    sh3_copy_quad(&lower, &center);
    sh3_copy_quad(&upper, &center);
    lower.component[0] -= width;
    lower.component[1] -= width;
    upper.component[0] += width;
    upper.component[1] += width;
    sceVu0RotTransPers(&screenLower, &special_weapon_screen_matrix, &lower, 1);
    sceVu0RotTransPers(&screenUpper, &special_weapon_screen_matrix, &upper, 1);
    lower.component[2] = snapDepth(lower.component[2], special_weapon_depth_bias);
    upper.component[2] = snapDepth(upper.component[2], special_weapon_depth_bias);

    if (screenLower.color[3] <= 100)
        goto finish;
    if (screenUpper.color[3] <= 100)
        goto finish;
    lowerZ = &screenLower.color[2];
    if (*lowerZ <= 0)
        goto finish;
    /* The original really tests the lower depth twice. The upper one was probably intended. */
    if (*lowerZ <= 0)
        goto finish;
    if (screenLower.color[0] <= 0x5000)
        goto finish;
    if (screenUpper.color[0] >= 0xb000)
        goto finish;
    lowerY = &screenLower.color[1];
    if (*lowerY <= 0x5000)
        goto finish;
    upperY = &screenUpper.color[1];
    if (*upperY >= 0xb000)
        goto finish;

    sceVif1PkOpenGifTag(glowPacket, spriteTag.aligned);
    sceVif1PkAddGsData(glowPacket, 0x56);
    sceVif1PkAddGsData(glowPacket, (unsigned long long)spriteColor.color[0] |
                         ((unsigned long long)spriteColor.color[1] << 8) |
                         ((unsigned long long)spriteColor.color[2] << 16) |
                         ((unsigned long long)*opacity << 24) |
                         ((unsigned long long)spriteQ.bits << 32));
    sceVif1PkAddGsData(glowPacket, spriteSt(texA, 0.5f));
    sceVif1PkAddGsData(glowPacket, (unsigned long long)screenLower.color[0] |
                         ((unsigned long long)*lowerY << 16) |
                         ((unsigned long long)*lowerZ << 32));
    sceVif1PkAddGsData(glowPacket, spriteSt(texB, 1.0f));
    sceVif1PkAddGsData(glowPacket, (unsigned long long)screenUpper.color[0] |
                         ((unsigned long long)*upperY << 16) |
                         ((unsigned long long)screenUpper.color[2] << 32));
    sceVif1PkCloseGifTag(glowPacket);
finish:
    return;
}

 void special_weapon_orb_finish(void *p,char*q){special_weapon_orb_update((Shard *)p,(Motion *)q); if(*(float*)(q+0x24)>=0.5f) *(int*)(q+0x2c)=3;}

/* Signature provisional. */ static void special_weapon_spark_init(int *p) { p[11] = 1; }

void special_weapon_spark_update(Particle_32edc0 *p)
{
    extern unsigned special_weapon_draw_color;
    float uv[4];
    p->age+=special_weapon_frame_seconds;
    p->pos[0]+=special_weapon_frame_seconds*(p->dir[0]*(500.0f*p->speed));
    p->pos[1]+=special_weapon_frame_seconds*(p->dir[1]*(500.0f*p->speed));
    p->pos[2]+=special_weapon_frame_seconds*(p->dir[2]*(500.0f*p->speed));
    p->speed+=-2.0f*special_weapon_frame_seconds;
    if(p->speed<0.0f || p->age>=1.5f) p->state=3;
    uv[0]=0.25f+0.03125f*(unsigned)(7.5f*p->age);
    uv[2]=0.28125f+0.03125f*(unsigned)(7.5f*p->age);
    if(p->type>=2){
        uv[1]=0.0625f;
        uv[3]=0.125f;
    } else {
        uv[1]=0.0f;
        uv[3]=0.0625f;
    }
    {
        Color_32edc0 color=special_weapon_spark_color;
        color.channel[0]=special_weapon_draw_color;
        color.channel[1]=((unsigned int)special_weapon_draw_green);
        color.channel[2]=((unsigned int)special_weapon_draw_blue);
        special_weapon_draw_sprite(500.0f*(0.06f*p->speed), p->pos,uv,(int *)&color,0,0);
    }
}

void special_weapon_turning_quads_init(int arg0,int arg1)
{
    int iVar1;
    int iVar2;

    iVar2 = 0;
    iVar1 = 0;
    do {
        memory_clear(arg0 + iVar2 + 0x180,0x10);
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + 0x10;
    } while (iVar1 < 3);
    *(int *)(arg1 + 0x2c) = 1;
}

/* The verified caller 003304f0 also passes the source payload, which this
 * routine does not use. */
void special_weapon_turning_quads_update(Payload *payload, Payload *source)
{
    extern const MatrixView special_weapon_first_eye_matrix;
    VectorView step;
    MatrixView rotation;
    MatrixView middle;
    VectorView color = special_weapon_turning_quad_color;
    VectorView uv0 = special_weapon_turning_quad_left_uv;
    VectorView uv1 = special_weapon_turning_quad_right_uv;
    QuadView shape = special_weapon_turning_quad_corners;
    VectorView *angle;
    int i, j;

    /* Both inputs are the same matrix, so the blend returns it unchanged. */
    sh3_matrix_mix(&special_weapon_first_eye_matrix, &special_weapon_first_eye_matrix, 0.5f, &middle);

    for (i = 0; i < 3; ++i) {
        switch (i) {
        case 0:
            step.component[0] = 0.5f * special_weapon_frame_seconds;
            step.component[1] = special_weapon_frame_seconds;
            step.component[2] = 0.5f * special_weapon_frame_seconds;
            break;
        case 1:
            step.component[0] = -0.8f * special_weapon_frame_seconds;
            step.component[1] = -1.0f * special_weapon_frame_seconds;
            step.component[2] = 1.2f * special_weapon_frame_seconds;
            break;
        case 2:
            step.component[0] = 1.2f * special_weapon_frame_seconds;
            step.component[1] = 1.5f * special_weapon_frame_seconds;
            step.component[2] = -1.5f * special_weapon_frame_seconds;
            break;
        }

        angle = &payload->angle[i];
        sh3_xyz_add(angle, angle, &step);
        payload->angle[i].component[0] = math_wrap_angle(payload->angle[i].component[0]);
        payload->angle[i].component[1] = math_wrap_angle(payload->angle[i].component[1]);
        payload->angle[i].component[2] = math_wrap_angle(payload->angle[i].component[2]);
        sh3_vu_identity4(&rotation);
        math_angles_to_matrix(&rotation, angle);

        for (j = 0; j < 4; ++j) {
            sh3_transform_vector(&shape.corner[j], &rotation, &payload->current[i].corner[j]);
            sh3_xyz_add(&payload->current[i].corner[j], &middle.row[3], &payload->current[i].corner[j]);
            if (player_mirror_is_stopped() == 0)
                sh3_transfer_quad(&payload->current[i].corner[j], &payload->mirrored[i].corner[j]);
        }

        special_weapon_draw_turning_quad(payload->current[i].corner[0].component, payload->current[i].corner[1].component,
                     payload->current[i].corner[2].component, payload->current[i].corner[3].component,
                     uv0.component, uv1.component, color.color, 2);

        if (player_mirror_is_stopped() == 0) {
            switch (special_weapon_mirror_axis) {
            case 1:
                payload->mirrored[i].corner[0].component[0] = special_weapon_mirror_position + (special_weapon_mirror_position - payload->current[i].corner[0].component[0]);
                payload->mirrored[i].corner[1].component[0] = special_weapon_mirror_position + (special_weapon_mirror_position - payload->current[i].corner[1].component[0]);
                payload->mirrored[i].corner[2].component[0] = special_weapon_mirror_position + (special_weapon_mirror_position - payload->current[i].corner[2].component[0]);
                payload->mirrored[i].corner[3].component[0] = special_weapon_mirror_position + (special_weapon_mirror_position - payload->current[i].corner[3].component[0]);
                break;
            case 3:
                payload->mirrored[i].corner[0].component[2] = special_weapon_mirror_position + (special_weapon_mirror_position - payload->current[i].corner[0].component[2]);
                payload->mirrored[i].corner[1].component[2] = special_weapon_mirror_position + (special_weapon_mirror_position - payload->current[i].corner[1].component[2]);
                payload->mirrored[i].corner[2].component[2] = special_weapon_mirror_position + (special_weapon_mirror_position - payload->current[i].corner[2].component[2]);
                payload->mirrored[i].corner[3].component[2] = special_weapon_mirror_position + (special_weapon_mirror_position - payload->current[i].corner[3].component[2]);
                break;
            }
        }

        special_weapon_draw_turning_quad(payload->mirrored[i].corner[0].component, payload->mirrored[i].corner[1].component,
                     payload->mirrored[i].corner[2].component, payload->mirrored[i].corner[3].component,
                     uv0.component, uv1.component, color.color, 1);
    }
}

void special_weapon_reset(void)
{
    extern int special_weapon_charge_sound_volume;
    special_weapon_turning_quads_are_active=0;
    special_weapon_beam_state=0;
    special_weapon_attack_state=0;
    special_weapon_charge_state=0;
    if (special_weapon_beam_sound_voice) sound_se_stop(0x2b48, special_weapon_beam_sound_voice);
    if (special_weapon_charge_sound_voice) sound_se_stop(0x2b47, special_weapon_charge_sound_voice);
    special_weapon_charge_sound_voice=0;
    special_weapon_charge_sound_volume=0;
    special_weapon_beam_sound_voice=0;
    special_weapon_beam_sound_volume_alt=0;
}

static inline int start_ambient(float range, float volume, void *position, int sound, float *gain) {
    *gain = volume;
    return sound_se_play_at(sound, position, 0, 0, volume, range);
}
void special_weapon_start_charge(int mode) {
    extern int special_weapon_draw_color;
    extern char special_weapon_eyes_center;
    Params p;
    float range;
    float volume = 0.3f;

    p = special_weapon_charge_request_template;
    if (special_weapon_charge_state == mode) {
        return;
    }
    special_weapon_charge_state = mode;
    if (mode == 2) {
        special_weapon_charge_is_mode_1 = 0;
        special_weapon_draw_color = 0x80;
        special_weapon_draw_green = 0x80;
        special_weapon_draw_blue = 0x80;
        special_weapon_draw_alpha = 0x80;
    } else {
        special_weapon_draw_color = 0x80;
        special_weapon_draw_green = 0x80;
        special_weapon_draw_blue = 0x80;
        special_weapon_draw_alpha = 0x80;
        special_weapon_charge_is_mode_1 = 1;
    }
    p.f4 = 0x35;
    p.f8 = 0;
    p.fC = 0;
    p.f30 = 0;
    p.f34 = 0;
    p.f38 = 0;
    p.f3C = 0;
    effect_create(&p);
    if (special_weapon_charge_sound_voice != 0) {
        sound_se_stop(0x2B47, special_weapon_charge_sound_voice);
    }
    special_weapon_charge_sound_voice = start_ambient(range = 10000.0f, volume, &special_weapon_eyes_center, 0x2B47, &special_weapon_charge_sound_volume_alt);
}

void special_weapon_spawn_beam_hit(const VectorView *position, const VectorView *direction)
{
    extern int effect_create(Descriptor *);
    Descriptor command = special_weapon_beam_hit_request_template;
    command.command = 59;
    command.mode = 0;
    command.state = 0;
    sh3_copy_quad(&command.position, position);
    command.position.point.w = 1.0f;
    sh3_copy_quad(&command.direction, direction);
    command.direction.point.w = 1.0f;
    command.flags[0] = 0;
    command.flags[1] = 0;
    command.flags[2] = 0;
    command.flags[3] = 0;
    effect_create(&command);
}

void special_weapon_stop_charge(void) {
    extern int special_weapon_charge_sound_voice;
    extern float special_weapon_charge_sound_volume;
    extern float special_weapon_eyes_center[];
    special_weapon_charge_state = 0;
    if (special_weapon_charge_sound_voice != 0) {
        special_weapon_charge_sound_volume -= 0.3f * special_weapon_frame_seconds;
        if (special_weapon_charge_sound_volume < 0.0f) {
            sound_se_stop(0x2b47, special_weapon_charge_sound_voice);
            special_weapon_charge_sound_voice = 0;
            special_weapon_charge_sound_volume = 0.0f;
        } else {
            sound_se_update_at(0x2b47, special_weapon_charge_sound_volume, special_weapon_eyes_center, 0, 0, special_weapon_charge_sound_voice, 10000.0f);
        }
    }
}

 void special_weapon_reset_charge(void){
    extern int special_weapon_charge_sound_volume;special_weapon_charge_state=-1;if(special_weapon_charge_sound_voice){sound_se_stop(0x2b47, special_weapon_charge_sound_voice); special_weapon_charge_sound_voice=0;special_weapon_charge_sound_volume=0;}}

void special_weapon_start_attack(int a0, unsigned char a1) {
    Params p;

    p = special_weapon_attack_request_template;
    if (special_weapon_attack_state == a0) {
        return;
    }
    if (a0 == 2) {
        if (a1 == 4) {
            special_weapon_beam_fire_mode = 2;
            special_weapon_bolt_fire_pattern = 0;
            special_weapon_orb_fire_mode = 0;
        } else {
            special_weapon_bolt_fire_pattern = 2;
            special_weapon_orb_fire_mode = 2;
            special_weapon_beam_fire_mode = 0;
        }
    } else {
        if (a1 == 4) {
            special_weapon_bolt_fire_pattern = 0;
            special_weapon_orb_fire_mode = 1;
            special_weapon_beam_fire_mode = 0;
        } else {
            special_weapon_orb_fire_mode = 0;
            special_weapon_bolt_fire_pattern = 1;
            special_weapon_beam_fire_mode = 0;
        }
    }
    special_weapon_attack_state = a0;
    p.f4 = 0x36;
    p.f8 = 0;
    p.fC = 0;
    p.f30 = 0;
    p.f3C = 0;
    effect_create(&p);
}

void special_weapon_fire_bolt(int variant, int silent, const VectorView *direction)
{
    extern const Descriptor_32f9f0 special_weapon_bolt_request_template;
    extern VectorView special_weapon_eyes_center;
    extern int effect_create(Descriptor_32f9f0 *);
    extern int sound_se_play_at(int, VectorView *, int, int, float, float);
    Descriptor_32f9f0 command = special_weapon_bolt_request_template;
    if (player_is_not_exhausted() || silent) {
        float value;
        int sound, volume;
        command.mode = 0;
        command.command = 55;
        command.state = 0;
        command.position.component[0] = 0.0f;
        sh3_copy_quad(&command.direction, direction);
        command.flags[0] = 0;
        command.variant = variant + silent;
        command.flags[1] = 0;
        command.reserved = 0;
        effect_create(&command);
        value = player_add_special_weapon_tiredness(0x32);
        if (silent == 0) {
            sound = 0x2b4a;
            if (variant == 2)
                sound = 0x2b4b;
            volume = (int)value;
            sound_se_play_at(sound, &special_weapon_eyes_center, 0, volume <= 999 ? volume : 1000, 1.0f, 10000.0f);
        }
    }
}

void special_weapon_fire_orb(int variant)
{
    extern Emitter special_weapon_eyes_center;
    extern int effect_create(Descriptor_32fb10 *);
    extern int sound_se_play_at(int, VectorView *, int, int, float, float);
    Descriptor_32fb10 command = special_weapon_orb_request_template;
    if (player_is_not_exhausted()) {
        float value;
        int sound, volume;
        VectorView *direction;
        command.mode = 0;
        command.command = 56;

        direction = &command.direction;
        command.state = 0;
        sh3_transfer_quad(&special_weapon_eyes_center.direction, direction);
        command.flags[0] = 0;
        command.flags[1] = 0;
        command.variant = variant;
        command.reserved = 0;
        effect_create(&command);
        value = player_add_special_weapon_tiredness(0x33);
        sound = 0x2b49;
        if (variant == 2)
            sound = 0x2b4c;
        volume = (int)value;
        sound_se_play_at(sound, &special_weapon_eyes_center.sound, 0, volume <= 999 ? volume : 1000, 1.0f, 10000.0f);
    }
}

void special_weapon_spawn_spark(int parent, const VectorView *position, const VectorView *direction, float scale)
{
    extern int effect_create(EffectRequest *);
    EffectRequest command = special_weapon_spark_request_template;
    command.effect_class = 57;
    command.object_id = 0;
    command.id_output = 0;
    sh3_copy_quad(&(*(VectorView *)&command.position), position);
    sh3_copy_quad(&(*(VectorView *)&command.direction), direction);
    command.variant = parent;
    command.scale = scale;
    (*(int *)&command.intensity) = 0;
    command.index = 0;
    effect_create(&command);
}

static inline int start_ambient_32fc90(float range, float volume, char *position, int sound, float *gain) {
    *gain = volume;
    return sound_se_play_at(sound, position, 0, 0, volume, range);
}
void special_weapon_fire_beam(int a0) {
    extern char special_weapon_eyes_center[];
    Params p;
    float range;

    p = special_weapon_beam_request_template;
    if (player_is_not_exhausted() != 0) {
        player_add_special_weapon_tiredness(0x35);
        if (special_weapon_beam_state != a0) {
            special_weapon_beam_state = a0;
            p.f4 = 0x3A;
            p.f8 = 0;
            p.fC = 0;
            p.f30 = 0;
            p.f34 = 0;
            p.f38 = 0;
            p.f3C = 0;
            effect_create(&p);
            if (special_weapon_charge_is_mode_1 == 0) {
                if (special_weapon_beam_sound_voice != 0) {
                    sound_se_stop(0x2B48, special_weapon_beam_sound_voice);
                }

                special_weapon_beam_sound_voice = start_ambient_32fc90(range = 10000.0f, 0.9f, special_weapon_eyes_center, 0x2B48, &special_weapon_beam_sound_volume);
            }
        }
    }
}

void special_weapon_stop_attack(void) { special_weapon_attack_state=0; special_weapon_beam_state=0; }

void special_weapon_reset_attack(void)
{
    special_weapon_attack_state = 0xffffffff;
    special_weapon_beam_state = 0xffffffff;
    if ((((int)special_weapon_charge_is_mode_1_alt) == 0) && (special_weapon_beam_sound_voice != 0)) {
        sound_se_stop(0x2b48, special_weapon_beam_sound_voice);
        special_weapon_beam_sound_voice = 0;
        special_weapon_beam_sound_volume_alt = 0;
    }
}

void special_weapon_start_turning_quads(float arg0, int arg1) {
    Param p = special_weapon_turning_request_template;
    if (special_weapon_turning_quads_are_active == 0) {
        special_weapon_mirror_position = arg0;
        special_weapon_turning_quads_are_active = 1;
        special_weapon_mirror_axis = arg1;
        p.f4 = 0x3C;
        p.f8 = 0;
        p.fc = 0;
        p.f38 = 0;
        p.f3c = 0;
        effect_create((Params *)&p);
    }
}

/* Address and signature provisional. */ void special_weapon_stop_turning_quads(void) { *(int *)0x1f6ce10 = 0; }

 int special_weapon_charge_begin(int x) {
     special_weapon_begin_draw(x); return 0x1; }

int special_weapon_charge_step(Obj_32fee0 *a0, Obj_32fee0 *a1) {
    if (special_weapon_charge_state == 0 && a1->f3C == 1) {
        a1->f3C = 2;
    }
    if (special_weapon_charge_state == -1) {
        a1->f3C = 3;
    }
    switch (a1->f3C) {
        case 0:
            special_weapon_charge_init((int)a0->f10, (int)a1->f10);
            break;
        case 1:
            special_weapon_charge_update((int)a0->f10, (int)a1->f10);
            break;
        case 2:
            special_weapon_charge_finish((int)a0->f10, (int)a1->f10);
            break;
        case 3:
            *(int *)a0 = 0;
            break;
    }
    return 1;
}

 int special_weapon_beam_begin(int x) {
     special_weapon_begin_draw(x); return 0x1; }

int special_weapon_beam_step(unsigned int destinationAddress, Obj_32fee0 *a1) {
    /* The first argument is a raw address in the PS2 ABI. */
    int *a0 = (int *)destinationAddress;

    if (special_weapon_beam_state <= 0 && a1->f3C == 1) {
        a1->f3C = 2;
    }
    if (special_weapon_beam_state == -1) {
        a1->f3C = 3;
    }
    switch (a1->f3C) {
        case 0:
            special_weapon_beam_init((Vec4 *)(a0 + 4), ((Obj *)a1->f10));
        case 1:
            special_weapon_beam_update((int)((char *)(a0 + 4)), (int)a1->f10);
            break;
        case 2:
            special_weapon_beam_finish((int)((char *)(a0 + 4)), (Obj2 *)a1->f10);
            break;
        case 3:
            *a0 = 0;
            break;
    }
    return 1;
}

 int special_weapon_beam_hit_begin(int x) {
     special_weapon_begin_draw(x); return 0x1; }

int special_weapon_beam_hit_step(int *a0, Obj_32fee0 *a1) {
    if (special_weapon_beam_state == -1) {
        a1->f3C = 3;
    }
    switch (a1->f3C) {
        case 0:
            special_weapon_beam_hit_init(0, (int *)a1->f10);
        case 1:
            special_weapon_beam_hit_update(0, (Obj2 *)a1->f10);
            break;
        case 3:
            *a0 = 0;
            break;
    }
    return 1;
}

 int special_weapon_attack_begin(int x) {
     special_weapon_begin_draw(x); return 0x1; }

int special_weapon_attack_step(unsigned int destinationAddress, Obj_32fee0 *a1) {
    /* Treat the first input as a raw object address. */
    Obj_32fee0 *a0 = (Obj_32fee0 *)destinationAddress;
    int state;
    if (special_weapon_attack_state <= 0 && a1->f3C == 1) {
        a1->f3C = 2;
    }
    state = a1->f3C;
    switch (state) {
        case 0:
            special_weapon_attack_init((void **)a0->f10, (void *)a1->f10);
        case 1:
            special_weapon_attack_update((int *)a0->f10, (State *)a1->f10);
            break;
        case 2:
            *(int *)a0 = 0;
            break;
    }
    return 1;
}

 int special_weapon_bolt_begin(int x) {
     special_weapon_begin_draw(x); return 0x1; }

int special_weapon_bolt_step(void *first, void *second)
{
    Task *task = first;
    Task *state = second;
    if (special_weapon_attack_state == -1) state->phase = 3;
    switch (state->phase) {
    case 0:
        special_weapon_bolt_init((Effect *)task->payload, (Setup *)state->payload);
        /* Fall through. */
    case 1:
        special_weapon_bolt_update((Actor2 *)task->payload, (Timer *)state->payload);
        break;
    case 2:
        special_weapon_bolt_finish((Effect2 *)task->payload, (Timer *)state->payload);
        break;
    case 3:
        task->active = 0;
        break;
    }
    return 1;
}

 int special_weapon_orb_begin(int x) {
     special_weapon_begin_draw(x); return 0x1; }

int special_weapon_orb_step(void *first, void *second)
{
    Task *task = first;
    Task *state = second;
    if (special_weapon_attack_state == -1) state->phase = 3;
    switch (state->phase) {
    case 0:
        special_weapon_orb_init((Object *)task->payload, (Setup_32dd50 *)state->payload);
        /* Fall through. */
    case 1:
        special_weapon_orb_update((Shard *)task->payload, (Motion *)state->payload);
        break;
    case 2:
        special_weapon_orb_finish(task->payload, (char *)state->payload);
        break;
    case 3:
        task->active = 0;
        break;
    }
    return 1;
}

 int special_weapon_spark_begin(int x) {
     special_weapon_begin_draw(x); return 0x1; }

int special_weapon_spark_step(int *a0, Obj_32fee0 *a1) {
    if (special_weapon_attack_state == -1) {
        a1->f3C = 3;
    }
    switch (a1->f3C) {
        case 0:
            special_weapon_spark_init((int *)a1->f10);
        case 1:
            special_weapon_spark_update((Particle_32edc0 *)a1->f10);
            break;
        case 3:
            *a0 = 0;
            break;
    }
    return 1;
}

void special_weapon_set_turning_quad_blend(int a0) {
    Tag tag = special_weapon_turning_blend_gif_tag;
    sceVif1PkOpenGifTag((void *)a0, tag.q);
    sceVif1PkAddGsAD(a0, 0x42, 0x44);
    sceVif1PkAddGsAD(a0, 0x47, 0x70003);
    sceVif1PkCloseGifTag((void *)a0);
}

int special_weapon_turning_quads_begin(void)
{
    int uVar1;

    uVar1 = (int)effect_packet_open(2, 5, 0);
    special_weapon_set_turning_quad_blend(uVar1);
    uVar1 = (int)effect_packet_open(1, 5, 0);
    special_weapon_set_turning_quad_blend(uVar1);
    special_weapon_setup_frame();
    return 1;
}

int special_weapon_turning_quads_step(unsigned int destinationAddress, Object_3304f0 *source)
{
    Object_3304f0 *destination = (Object_3304f0 *)destinationAddress;
    if (special_weapon_turning_quads_are_active == 0) {
        source->state = 2;
    }
    switch (source->state) {
    case 0:
        special_weapon_turning_quads_init((int)destination->payload, (int)source->payload);
        /* fall through */
    case 1:
        special_weapon_turning_quads_update((Payload *)destination->payload, (Payload *)source->payload);
        break;
    case 2:
        destination->active = 0;
        break;
    }
    return 1;
}

/* Raw bits of a texture coordinate, as stored in a packet register. */
static inline unsigned int float_word(float value)
{
    union { float f; unsigned int word; } raw;
    raw.f = value;
    return raw.word;
}
/* Projects a square around a point and draws it as a textured sprite.
   Returns 0 when it is off screen, 2 when it is inside the central area
   and 1 otherwise. Parameter names are inferred from use. */
int special_weapon_draw_sprite(float radius, const float *position, const float *uv, const int *color,
                 int layer, int check_center)
{
    extern float special_weapon_view_matrix[4][4];
    extern float special_weapon_screen_matrix[4][4];
    Vector_330580 center, lower, upper;
    IntVector screen_lower, screen_upper;
    Tag_330580 tag;
    void *packet;
    float q;

    packet = effect_packet_get_current(2);
    tag = special_weapon_sprite_gif_tag;
    q = 1.0f;
    if (layer == -1)
        sh3_transfer_quad(position, center);
    else
        sh3_transform_vector(position, special_weapon_view_matrix, center);

    sh3_transfer_quad(center, lower);
    sh3_transfer_quad(center, upper);
    lower[0] -= radius;
    lower[1] -= radius;
    upper[0] += radius;
    upper[1] += radius;
    if (layer != 0) {
        lower[2] -= 5.0f * layer;
        upper[2] -= 5.0f * layer;
    }

    sceVu0RotTransPers(screen_lower, special_weapon_screen_matrix, lower, 1);
    sceVu0RotTransPers(screen_upper, special_weapon_screen_matrix, upper, 1);

    if (screen_lower[3] >= (int)special_weapon_near_distance && screen_lower[2] > 0 && screen_lower[0] > 0x5000 && screen_upper[0] < 0xb000
        && screen_lower[1] > 0x5000 && screen_upper[1] < 0xb000) {
        sceVif1PkOpenGifTag(packet, tag.quad);
        sceVif1PkAddGsData(packet, 0x56);
        sceVif1PkAddGsData(packet, color[0] | ((u64)color[1] << 8) | ((u64)color[2] << 16)
                             | ((u64)color[3] << 24) | ((u64)*(unsigned int *)&q << 32));
        sceVif1PkAddGsData(packet, float_word(uv[0]) | ((u64)float_word(uv[1]) << 32));
        sceVif1PkAddGsData(packet, screen_lower[0] | ((u64)screen_lower[1] << 16)
                             | ((u64)screen_lower[2] << 32));
        sceVif1PkAddGsData(packet, float_word(uv[2]) | ((u64)float_word(uv[3]) << 32));
        sceVif1PkAddGsData(packet, screen_upper[0] | ((u64)screen_upper[1] << 16)
                             | ((u64)screen_upper[2] << 32));
        sceVif1PkCloseGifTag(packet);
        if (check_center && screen_lower[0] > 0x6c00 && screen_upper[0] < 0x9400
                && screen_lower[1] > 0x6c00 && screen_upper[1] < 0x9400)
            return 2;
        return 1;
    }
    return 0;
}

void special_weapon_draw_turning_quad(float *a,float *b,float *c,float *d,float *uv0,float *uv1,int *color,int channel)
{
    extern float special_weapon_world_screen_matrix[];
    int p0[4],p1[4],p2[4],p3[4];
    void *pkt=effect_packet_get_current(channel);
    Vector header=special_weapon_turning_quad_gif_tag;
    Scalar q[4];
    Scalar s0,t0,s1,t1,s2,t2,s3,t3;
    sceVu0RotTransPers(p0,special_weapon_world_screen_matrix,a,1);
    sceVu0RotTransPers(p1,special_weapon_world_screen_matrix,b,1);
    sceVu0RotTransPers(p2,special_weapon_world_screen_matrix,c,1);
    sceVu0RotTransPers(p3,special_weapon_world_screen_matrix,d,1);
    q[0].value=1.0f/p0[3];
    q[1].value=1.0f/p1[3];
    q[2].value=1.0f/p2[3];
    q[3].value=1.0f/p3[3];
    if(p0[3]<(int)special_weapon_near_distance) return;
    if(p2[3]<(int)special_weapon_near_distance) return;
    if(p0[2]<=0) return;
    if(p2[2]<=0) return;
    if(p0[0]<=0x6000) return;
    if(p0[0]>=0xa000) return;
    if(p0[1]<=0x6000) return;
    if(p0[1]>=0xa000) return;
    if(p2[0]<=0x6000) return;
    if(p2[0]>=0xa000) return;
    if(p2[1]<=0x6000) return;
    if(p2[1]>=0xa000) return;
    sceVif1PkOpenGifTag(pkt,header.quad);
    sceVif1PkAddGsData(pkt,0x55);
    DRAW(0,p0,uv0,0);
    DRAW(1,p1,uv0,2);
    DRAW(2,p2,uv1,0);
    DRAW(3,p3,uv1,2);
    sceVif1PkCloseGifTag(pkt);
}

/* Address and signature provisional. */ void special_weapon_reset_draw_flag(void) { *(int *)0x1f6d258 = 0; }
