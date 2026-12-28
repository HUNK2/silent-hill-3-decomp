/* lighting/shadow_stage_rules: 0x00177d30 to 0x00186280. The grouping is likely. */

#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-fpr-v1.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-length-v1.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/lighting/shadow_stage_rules.h"
#include "game/cutscene/cutscene_play.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/effect/blood_pool_effect.h"
#include "game/lighting/flashlight.h"
#include "game/lighting/shadow_settings.h"

typedef struct Obj Obj;

typedef struct Actor Actor;
typedef struct Object Object;

struct Sub17 {
    char pad0[0x1c0];
    int f1c0;
};
/* Sequence-specific offsets and record selection. Field names provisional. */
struct Actor {
    struct Sub17 *sub;
    unsigned short id;
    short key;
    int data[2];
    float distance;
    char pad14[4];
    short f18;
    short f1a;
    short f1c;
    short f1e;
    char reserved20[0x10];
    float offset[4];
    signed char state;
    signed char variant;
};
/* Inferred stage-dependent object placement and visibility. Stage
   and room codes, radius and flag names, helper meanings and the
   overwritten vector entries are provisional. Position outputs
   assume valid object and destination pointers. */

struct Obj {
    char head[12];
    float radius;
    char pad10[6];
    short flags;
    char reserved18[0x6];
    short flag;
    Vec4 pos;
    Vec4 rot;
};

/* Large record selector. Actor and timing field names provisional. */
typedef union { __int128 quad; unsigned part[4]; } Parameters;
/* Inferred scene timing, actor layout, flags and cue parameters. The duplicate calls around frame 658 appear on separate branches in the target. */
/* Sequence-specific vector and mode selection. Field names provisional. */

typedef struct { int fields[10]; void *data; } Model;
typedef struct Actor_180770 {
    short index,id;
    int data[2];
    unsigned short kind,sub;
    short words[3],flags,other[3],state;
    Vector position;
    int fields[35];
    struct Actor_180770 *next;
    int reserved[143];
    Model *model_record;
} Actor_180770;

struct Object {
    int data[3];
    unsigned short kind;
    short id;
    char reserved10[0x10];
    Vector position;
};
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: shadow_character_add_flags @ 0x00185820 (24 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): b50f51d3c76a5e483436ade25105476333d84feef3029939ac8aadd409f1d435
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    char reserved[0x20];
    Vector position;
} Body;
typedef struct {
    const Body *body;
} Actor_1859b0;

typedef struct {
    char pad0[4];
    short kind, id;
} Actor_185ae0;
typedef struct {
    char pad0[0xc];
    unsigned short kind, id;
} Actor_185ed0;
typedef struct {
    char pad[0x20];
    float position[4];
} Origin;
typedef struct {
    const Origin *origin;
    unsigned short type;
    char pad6[0x4a];
    float position[4];
} Source;
typedef struct {
    char pad[0xc];
    unsigned int amount;
} Output;
typedef union { float v[4]; unsigned int word[4]; __int128 raw; } Vector_178060;
typedef struct { Vector_178060 col[4]; } Matrix_178060;
typedef union { unsigned int field[4]; __int128 raw; } Ambience;
typedef struct {
    char padding[0x20];
    Vector_178060 position;
} Listener;
typedef struct {
    Listener *listener;
    unsigned short kind;
    short instance;
    char pad08[8];
    float range;
    char pad14[0x1c];
    Vector_178060 direction;
    char reserved40;
    signed char mode;
    char pad42[14];
    Vector_178060 position;
} Source_178060;

extern int rand(void);
extern void sceVu0ApplyMatrix(Vector *, const Matrix *, const Vector *);
extern void sceVu0Normalize(Vec4 *, Vec4 *);
extern void sceVu0AddVector(Vec4 *, Vec4 *, Vec4 *);
extern void sceVu0SubVector(Vec4 *, const Vec4 *, const Vec4 *);
extern void sceVu0ScaleVector(Vec4 *, Vec4 *, float);
extern Actor_180770 *character_get_first(void);
extern void character_get_joint_matrix(void *, short, short, unsigned int);
extern void shadow_rules_apply_room_character(Source_178060 *source, unsigned int category, int location);
extern void shadow_rules_apply_room_background(Obj *o,int stage,int room);
extern void shadow_rules_apply_cutscene_character(Actor *actor, int event);
extern void shadow_rules_apply_cutscene_background(Actor_180770 *p,int scene);
extern void shadow_rules_offset_cutscene_joints(Actor *actor, int event);
extern void shadow_offset_from_camera(Vector *out, const Actor_185ae0 *actor, float length);
extern void shadow_offset_from_camera_3d(Vector *out, const Actor_185ae0 *actor, float length);
extern void shadow_rules_set_overhead_light(const Object *object, short *type, Vector *position, float *direction, int force);
extern void shadow_point_ahead_of_player(float *out, const Actor_185ed0 *actor, float length, float elevation);
extern int shadow_add_caster(Actor_180770 *,void *,int,Vector *,Vector *,Vector *,int);
extern int shadow_background_hide_begin(short);
extern int shadow_background_hide_part(short,short);
extern int shadow_hide_parts_begin(unsigned short, short);
extern int shadow_hide_part(unsigned short, short, short);
extern int shadow_background_move_begin(int);
extern int shadow_background_move_part(short,short,short);
extern int shadow_offset_joints_begin(unsigned short,short);
extern int shadow_offset_joint(unsigned short,short,short);
extern void shadow_get_stage_and_room(int *, int *);
extern void shadow_rules_get_stage_and_room(int *, int *);
extern unsigned char game_data_get_costume(void);
extern int game_data_is_extra_available(int);
extern int global_flag_is_set(int);
extern void camera_get_position(void *);
extern void light_get_spots_world(Matrix *, float *);
extern void shadow_get_color(Parameters *);
extern void shadow_set_color(__int128);
extern void shadow_set_map_color(__int128);
extern void character_get_position(Vec4 *,int,int);
extern Vec4 shadow_area_default_params;
extern int shadow_rules_background_flag_4_is_on;
extern Vector shadow_rules_room_map_color;
extern Parameters shadow_cutscene_character_color_initial;
extern Vector shadow_cutscene_3_map_color;
extern Vector shadow_cutscene_3_light_position;
extern Vector shadow_cutscene_3_light_direction;
extern int shadow_cutscene_joint_offset_is_large;
extern int shadow_camera_offset_mode;
extern Vector shadow_point_ahead_forward_axis;
extern unsigned event_flags_768;
extern int shadow_cutscene_blood_puddle_step;
extern float shadow_cutscene_frame;
extern signed char shadow_weapon_spray_is_active;
extern Ambience shadow_room_character_color_initial;
extern double fabs(double);
extern void shadow_rules_fade_by_distance(Output *out, int amount, const Source *source, float minimum, float nearDistance, float farDistance);

/* SH3_RODATA 0x003be8e0 */
void shadow_rules_set_cutscene_light(Object *actor, short *kind, Vector *point, Vector *axis, int event)
{
    int mode, enabled, result;
    unsigned short id;
    float timer, tick;
    Matrix pose7, list8[2], pose36, pose62, pose63;
    Vector origin;
    float values8[2];
    timer = cutscene_get_frame();
    if (timer == 0.0f) timer = cutscene_stream_get_frame();
    mode = game_data_get_costume();
    enabled = game_data_is_extra_available(10);
    if (mode > 3) mode = 4;
    tick = cutscene_get_frame();
    if (tick == 0.0f) tick = cutscene_stream_get_frame();
    shadow_cutscene_frame = tick;
    point->v[3] = 1.0f;
    switch (event) {
    case 1:
        *kind = 2;
        break;
    case 2:
        if (mode == 3) {
            shadow_point_ahead_of_player((float *)point,(Actor_185ed0 *)actor,1000.0f,-1000.0f);
            *kind = 4;
        }
        if (timer > 192.0f) {
            *kind = 6;
        }
        break;
    case 4:
        if (actor->kind == 0x100) {
            result = shadow_rules_frame_in_range(0x861,0x87d);
            if ((result != 0) || (timer > 3402.0f)) {
                *kind = 6;
            }
            else {
                result = shadow_rules_frame_in_range(0xbda,0xc64);
                if ((result != 0) || (shadow_rules_frame_in_range(0xd4a,0xe06) != 0)) {
                    *kind = 4;
                    if (timer > 3402.0f) {
                        point->v[0] = -16895.0f;
                        point->v[1] = -5215.0f;
                        point->v[2] = -53116.0f;
                    }
                }
                else {
                    result = shadow_rules_frame_in_range(299,0x739);
                    if (result != 0) {
                        *kind = 4;
                        point->v[0] = -24310.0f;
                        point->v[1] = -5215.0f;
                        point->v[2] = -55880.0f;
                    }
                    else {
                        *kind = 1;
                    }
                }
            }
            if ((mode == 3) && (shadow_rules_frame_in_range(0xc64,0xccc) != 0)) {
                *kind = 6;
            }
        }
        else if (actor->kind == 0x101) {
            result = shadow_rules_frame_in_range(0x534,0x582);
            if (result != 0) {
                *kind = 6;
            }
            else {
                if (timer > 3402.0f) {
                    *kind = 4;
                    point->v[0] = -16895.0f;
                    point->v[1] = -5215.0f;
                    point->v[2] = -53116.0f;
                }
            }
            if (enabled != 0) {
                result = shadow_rules_frame_in_range(0x86,0x127);
                if (result != 0) {
                    point->v[0] += 1150.0f;
                    point->v[1] += 1000.0f;
                    point->v[2] -= 500.0f;
                }
                else {
                    result = shadow_rules_frame_in_range(0x8ed,0xbcb);
                    if (result != 0) {
                        *kind = 6;
                    }
                }
            }
        }
        break;
    case 5:
        point->v[0] = 60000.0f;
        point->v[1] = -10000.0f;
        point->v[2] = 18500.0f;
        axis->v[0] = 0.0f;
        axis->v[1] = 1.0f;
        axis->v[2] = 0.0f;
        if (timer > 1861.0f) {
            axis->v[1] = 1.0f;
            axis->v[2] = -0.2f;
        }
        *kind = 3;
        if ((actor->kind == 0x202) && (timer > 1832.0f)) {
            *kind = 6;
        }
        if (timer < 229.0f && (actor->kind == 0x100 || actor->kind == 0x202 || actor->kind == 0x1004)) {
            *kind = 6;
        }
        break;
    case 7:
        *kind = 4;
        if (actor->kind == 0x100) {
            point->v[0] = 19400.0f;
            point->v[1] = -2000.0f;
            point->v[2] = 22900.0f;
            if (timer > 2831.0f) {
                point->v[2] = 23400.0f;
            }
        }
        else {
            result = shadow_rules_frame_in_range(0x333,0x3d7);
            if (result != 0) {
                point->v[0] = 19700.0f;
                point->v[1] = -2000.0f;
                point->v[2] = 22100.0f;
            }
            else {
                result = shadow_rules_frame_in_range(0x3d7,0x40f);
                if (result != 0) {
                    *kind = 6;
                }
                else {
                    result = shadow_rules_frame_in_range(0x72a,0x7c5);
                    if (result != 0) {
                        character_get_joint_matrix(&pose7,actor->kind,actor->id,5);
                        point->v[0] = 19680.0f;
                        point->v[1] = -2500.0f;
                        point->v[2] = (pose7.row[3].v[2] - 22250.0f) * 7.0f + 22500.0f + 700.0f;
                    }
                    else {
                        point->v[0] = 19400.0f;
                        point->v[1] = -2000.0f;
                        point->v[2] = 22500.0f;
                    }
                }
            }
            if (timer > 2241.0f) {
                *kind = 3;
                point->v[0] = 19400.0f;
                point->v[1] -= 10000.0f;
                point->v[2] = 22900.0f;
                axis->v[2] = 0.0f;
                axis->v[0] = 0.0f;
                axis->v[1] = 1.0f;
            }
        }
        break;
    case 8:
        if (actor->kind == 0x100) {
            light_get_spots_world(list8, values8);
            point->quad = list8[0].row[2].quad;
            *kind = 4;
            result = shadow_rules_frame_in_range(0x351,900);
            if (result != 0) {
                *kind = 6;
            }
        }
        break;
    case 9:
        if (timer > 178.0f) {
            *kind = 6;
        }
        break;
    case 0xc:
        if (((timer < 351.0f) || (shadow_rules_frame_in_range(0x329,0x389) != 0)) || (timer > 1950.0f)) {
            *kind = 6;
        }
        else {
            *kind = 2;
        }
        if (actor->kind == 0x210) {
            *kind = 6;
        }
        break;
    case 0xe:
        if (actor->kind == 0x100) {
            if (timer > 230.0f) {
                point->v[2] = -17600.0f;
            }
            result = shadow_rules_frame_in_range(0xa4a,0xc9f);
            if (result != 0) {
                point->v[0] += 1000.0f;
                point->v[2] += 1000.0f;
            }
            else {
                result = shadow_rules_frame_in_range(0xc9f,0xe91);
                if (result != 0) {
                    point->v[2] -= 3000.0f;
                }
            }
            result = shadow_is_costume_1_or_2(mode);
            if ((result == 0) && (shadow_rules_frame_in_range(0x379,0x579) != 0)) {
                *kind = 6;
            }
        }
        else if (actor->kind == 0x101) {
            *kind = 4;
            point->v[1] = -3500.0f;
            point->v[2] += -3000.0f;
        }
        result = shadow_rules_frame_in_range(0x579,0x6a3);
        if (result != 0) {
            point->v[1] = -6000.0f;
        }
        break;
    case 0x16:
        point->v[0] = -99900.0f;
        point->v[1] = -1500.0f;
        point->v[2] = 61650.0f;
        result = shadow_rules_frame_in_range(0xaa,0x111);
        if (result != 0) {
            *kind = 6;
        }
        break;
    case 0x1b:
        if (timer <= 291.0f) {
            *kind = 1;
        }
        else {
            result = shadow_rules_frame_in_range(0x123,0x2ed);
            if (result != 0) {
                *kind = 6;
            }
        }
        break;
    case 0x1e:
        *kind = 1;
        if (timer > 283.0f) {
            *kind = 6;
        }
        break;
    case 0x1f:
        if (actor->kind == 0x103) {
            *kind = 4;
            point->v[0] = -18993.72f;
            point->v[1] = -781.6649f;
            point->v[2] = 60766.84f;
            result = shadow_rules_frame_in_range(0x3fb,0x6ad);
            if (result != 0) {
                *kind = 6;
            }
            else {
                result = shadow_rules_frame_in_range(0x698,0xa36);
                if (result != 0) {
                    point->v[0] += 400.0f;
                }
                else {
                    result = shadow_rules_frame_in_range(0xa36,0xadb);
                    if (result != 0) {
                        *kind = 6;
                    }
                    else {
                        result = shadow_rules_frame_in_range(0xc73,0xca7);
                        if (result != 0) {
                            *kind = 6;
                        }
                        else {
                            result = shadow_rules_frame_in_range(0xdab,0xe44);
                            if (result != 0) {
                                *kind = 6;
                            }
                            else {
                                result = shadow_rules_frame_in_range(0xf48,0x109e);
                                if (result != 0) {
                                    *kind = 6;
                                }
                            }
                        }
                    }
                }
            }
        }
        else {
            point->v[0] = -18943.72f;
            point->v[1] = -681.6649f;
            point->v[2] = 60766.84f;
            result = shadow_rules_frame_in_range(0x1fb,0x26b);
            if (result != 0) {
                *kind = 4;
                point->v[0] += 500.0f;
            }
        }
        break;
    case 0x22:
        if (timer > 164.0f) {
            *kind = 6;
        }
        else {
            shadow_point_ahead_of_player((float *)point,(Actor_185ed0 *)actor,1000.0f,-1000.0f);
        }
        break;
    case 0x23:
        if (actor->kind == 0x100) result = 1;
        else result = 0;
        if (result != 0) {
            point->v[0] = 20003.05f;
            point->v[1] = -872.285f;
            point->v[2] = -20693.94f;
            if (timer < 900.0f) {
                *kind = 6;
            }
            if (timer > 1320.0f) {
                point->v[0] += 50.0f;
                point->v[2] += 120.0f;
            }
        }
        else {
            shadow_rules_set_overhead_light(actor, kind, point, (float *)axis, 0);
        }
        break;
    case 0x24:
        id = actor->kind;
        if ((id == 0x100) || (id == 0x1007)) {
            *kind = 4;
            point->v[0] = -16970.0f;
            point->v[1] = -1285.0f;
            point->v[2] = 19592.0f;
            result = shadow_rules_frame_in_range(0x72a,0x7c6);
            if (result != 0) {
                point->v[0] += 1000.0f;
            }
            else {
                result = shadow_rules_frame_in_range(0x95d,0x9ac);
                if (result != 0) {
                    *kind = 6;
                }
                else {
                    result = shadow_rules_frame_in_range(0xa47,0xa72);
                    if (result != 0) {
                        *kind = 6;
                    }
                    else {
                        if (timer > 2674.0f) {
                            *kind = 6;
                        }
                    }
                }
            }
            if ((actor->kind == 0x1007) && (shadow_rules_frame_in_range(0x72a,0x7b6) != 0)) {
                *kind = 6;
            }
        }
        else if (id == 0x102) {
            if (timer <= 197.0f) {
                *kind = 6;
            }
            else {
                result = shadow_rules_frame_in_range(0x79e,0x897);
                if (result != 0) {
                    *kind = 6;
                }
                else {
                    character_get_joint_matrix(&pose36,0x100,0,4);
                    point->v[0] = pose36.row[3].v[0];
                    point->v[1] = pose36.row[3].v[1];
                    point->v[2] = pose36.row[3].v[2];
                    *kind = 4;
                }
            }
        }
        else {
            *kind = 6;
        }
        break;
    case 0x25:
        point->v[0] = 20153.05f;
        point->v[1] = -872.285f;
        point->v[2] = -20813.94f;
        *kind = 4;
        if ((actor->kind == 0x100) && (timer < 252.0f)) {
            *kind = 6;
        }
        break;
    case 0x26:
        *kind = 4;
        point->v[0] = 23800.0f;
        point->v[1] = -1400.0f;
        point->v[2] = 18200.0f;
        if (actor->kind == 0x100) {
            point->v[2] += 200.0f;
            result = shadow_rules_frame_in_range(0x7ad,0x988);
            if (result != 0) {
                point->v[0] -= 100.0f;
                point->v[2] -= 190.0f;
            }
            result = shadow_rules_frame_in_range(0xab9,0xd66);
            if (result != 0) {
                *kind = 6;
            }
            else {
                if (timer > 3681.0f) {
                    point->v[0] += -300.0f;
                    point->v[2] += -100.0f;
                }
            }
        }
        else {
            result = shadow_rules_frame_in_range(0x988,0xab9);
            if (result != 0) {
                point->v[0] += 100.0f;
                point->v[1] += 500.0f;
                point->v[2] += 400.0f;
            }
            else {
                if (timer > 3681.0f) {
                    *kind = 6;
                }
            }
        }
        break;
    case 0x27:
        id = actor->kind;
        if (id == 0x100) {
            if (timer <= 95.0f) {
                point->v[1] -= 100.0f;
            }
            result = shadow_rules_frame_in_range(0x104,0x15e);
            if (result != 0) {
                *kind = 6;
            }
            else {
                if (timer > 1260.0f) {
                    *kind = 6;
                }
            }
        }
        else if (id == 0x101) {
            point->v[0] = -15975.15f;
            point->v[1] = -695.0617f;
            point->v[2] = -55050.51f;
            if (timer <= 95.0f) {
                *kind = 6;
            }
            else {
                result = shadow_rules_frame_in_range(0x1a3,0x437);
                if (result != 0) {
                    *kind = 6;
                }
            }
        }
        else if (id == 0x1012) {
            result = shadow_rules_frame_in_range(0x1a3,0x437);
            if (result != 0) {
                *kind = 6;
            }
        }
        else if ((id == 0x1011) && (shadow_rules_frame_in_range(0x442,0x4ed) != 0)) {
            point->v[0] = -15975.15f;
            point->v[1] = -695.0617f;
            point->v[2] = -55050.51f;
        }
        break;
    case 0x29:
        if (actor->kind == 0x100) {
            point->v[0] = 20390.0f;
            point->v[1] = -1200.0f;
            point->v[2] = -21101.0f;
            if (timer > 1901.0f) {
                point->v[2] -= 150.0f;
            }
        }
        else {
            *kind = 6;
        }
        break;
    case 0x2b:
        if (actor->kind == 0x100) {
            point->v[0] += 600.0f;
            result = shadow_rules_frame_in_range(0x160,0x29d);
            if (result != 0) {
                *kind = 6;
            }
            else {
                result = shadow_rules_frame_in_range(0x5e0,0xd0d);
                if (result != 0) {
                    *kind = 6;
                }
                else {
                    result = shadow_rules_frame_in_range(0xd0d,0xffb);
                    if (result != 0) {
                        point->v[0] += 100.0f;
                        point->v[1] -= 100.0f;
                    }
                    else {
                        if (timer > 4362.0f) {
                            *kind = 6;
                        }
                    }
                }
            }
        }
        break;
    case 0x2c:
        result = shadow_rules_frame_in_range(0x4ba,0x772);
        if ((result != 0) || (shadow_rules_frame_in_range(0xb21,0xf92) != 0)) {
            *kind = 6;
        }
        else {
            point->v[0] = -20050.0f;
            point->v[1] = -1000.0f;
            if (timer < 375.0f) {
                point->v[2] = 60300.0f;
            }
            else {
                point->v[2] = 61100.0f;
            }
            point->v[3] = 1.0f;
            *kind = 4;
        }
        break;
    case 0x2e:
        if (actor->kind == 0x100) {
            shadow_point_ahead_of_player((float *)point,(Actor_185ed0 *)actor,1000.0f,-1000.0f);
            *kind = 4;
            result = shadow_rules_frame_in_range(0x397,0x414);
            if ((result != 0) || (shadow_rules_frame_in_range(0xa90,0xc16) != 0)) {
                *kind = 6;
            }
            else {
                result = shadow_rules_frame_in_range(0x6b6,0x714);
                if (result != 0) {
                    point->v[0] += 100.0f;
                }
                else {
                    result = shadow_rules_frame_in_range(0x989,0xa48);
                    if (result != 0) {
                        point->v[0] = -21465.0f;
                        point->v[1] = -1625.0f;
                        point->v[2] = -20277.0f;
                    }
                    else {
                        result = shadow_rules_frame_in_range(0x1102,0x121a);
                        if (result != 0) {
                            point->v[2] -= 200.0f;
                        }
                    }
                }
            }
            result = shadow_is_costume_1_or_2(mode);
            if ((result == 0) && (timer > 2704.0f)) {
                *kind = 6;
            }
        }
        else if (timer <= 4634.0f) {
            *kind = 6;
        }
        break;
    case 0x2f:
        result = shadow_rules_frame_in_range(0x1bb,0x3cb);
        if (result != 0) {
            *kind = 6;
        }
        break;
    case 0x30:
        if (actor->kind == 0x103) {
            point->v[0] = 19829.56f;
            point->v[1] = -644.4679f;
            point->v[2] = -21409.33f;
            if (timer <= 275.0f) {
                *kind = 6;
            }
            else {
                result = shadow_rules_frame_in_range(0x113,0x407);
                if (result != 0) {
                    point->v[0] -= 200.0f;
                    point->v[1] -= 100.0f;
                }
                else {
                    if (timer > 1684.0f) {
                        *kind = 6;
                    }
                }
            }
        }
        else {
            *kind = 6;
        }
        break;
    case 0x31:
        if (actor->kind == 0x103) {
            *kind = 4;
            if (timer < 190.0f) {
                point->v[0] = 19847.0f;
                point->v[1] = -664.0f;
                point->v[2] = -21409.0f;
            }
            else {
                result = shadow_rules_frame_in_range(0x4c3,0x825);
                if (result != 0) {
                    point->v[0] = 19404.0f;
                    point->v[1] = -902.0f;
                    point->v[2] = -20026.0f;
                }
                else {
                    point->v[0] = 19404.0f;
                    point->v[1] = -902.0f;
                    point->v[2] = -19026.0f;
                }
            }
        }
        else {
            *kind = 4;
            if (timer <= 189.0f) {
                *kind = 6;
            }
            else {
                result = shadow_rules_frame_in_range(0xbd,0x109);
                if ((result != 0) || (shadow_rules_frame_in_range(0x824,0x9cd) != 0)) {
                    point->v[0] = 20904.0f;
                    point->v[1] = -902.0f;
                    point->v[2] = -18526.0f;
                }
                else {
                    point->v[0] = 19404.0f;
                    point->v[1] = -902.0f;
                    point->v[2] = -19026.0f;
                }
            }
            result = shadow_is_costume_1_or_2(mode);
            if ((result == 0) && (shadow_rules_frame_in_range(0xbd,0x109) != 0)) {
                *kind = 6;
            }
        }
        break;
    case 0x32:
        *kind = 2;
        break;
    case 0x34:
        id = actor->kind;
        if (id == 0x100) {
            *kind = 6;
        }
        else if (id == 0x101) {
            if (enabled != 0) {
                *kind = 6;
            }
            else {
                point->v[0] = -60550.0f;
                point->v[1] = -1500.0f;
                point->v[2] = 59220.0f;
                if (timer <= 344.0f) {
                    point->v[2] -= 800.0f;
                }
                else if (timer > 1710.0f) {
                    point->v[1] -= 4000.0f;
                    point->v[2] += 4500.0f;
                }
                *kind = 4;
                result = shadow_rules_frame_in_range(0x158,0x58f);
                if (result != 0) {
                    *kind = 6;
                }
                else {
                    if (timer > 2400.0f) {
                        *kind = 6;
                    }
                }
            }
        }
        else if (id == 0x102) {
            *kind = 6;
        }
        break;
    case 0x3e:
        if (actor->kind == 0x100) {
            point->v[0] = -60550.0f;
            point->v[1] = -1500.0f;
            point->v[2] = 59220.0f;
            result = shadow_rules_frame_in_range(0x17d,0x2c5);
            if (result != 0) {
                *kind = 6;
            }
            else {
                result = shadow_rules_frame_in_range(0x2c5,0x4ff);
                if (result != 0) {
                    point->v[0] = -59550.0f;
                }
                else {
                    result = shadow_rules_frame_in_range(0x83d,0x8f1);
                    if (result != 0) {
                        shadow_point_ahead_of_player((float *)point,(Actor_185ed0 *)actor,1000.0f,-700.0f);
                    }
                    else {
                        if (timer > 6070.0f) {
                            *kind = 6;
                        }
                    }
                }
            }
        }
        else if (actor->kind == 0x104) {
            result = shadow_rules_frame_in_range(0x4f3,0x851);
            if ((result != 0) || (shadow_rules_frame_in_range(0xb69,0xc7f) != 0)) {
                character_get_joint_matrix(&pose62,0x100,0,4);
                point->v[0] = pose62.row[3].v[0];
                point->v[1] = pose62.row[3].v[1];
                point->v[2] = pose62.row[3].v[2];
                *kind = 4;
            }
            else {
                *kind = 6;
            }
        }
        break;
    case 0x3f:
        if (actor->kind == 0x104) {
            if (timer > 236.0f) {
                *kind = 6;
            }
            else {
                character_get_joint_matrix(&pose63,0x100,0,4);
                point->v[0] = pose63.row[3].v[0];
                point->v[1] = pose63.row[3].v[1];
                point->v[2] = pose63.row[3].v[2];
                *kind = 4;
            }
        }
        break;
    case 0x42:
        result = shadow_rules_frame_in_range(0x48a,0x890);
        if (((result != 0) || (shadow_rules_frame_in_range(0x10c4,0x124a) != 0)) ||
              (shadow_rules_frame_in_range(0x1470,0x14eb) != 0)) {
            *kind = 6;
        }
        point->v[1] -= 1400.0f;
        if (actor->kind == 0x102) {
            if (((timer < 728.0f) || (shadow_rules_frame_in_range(0x48a,0x890) != 0)) ||
                  ((shadow_rules_frame_in_range(0x9bc,0xa6b) != 0 || (timer > 4292.0f)))) {
                *kind = 6;
            }
        }
        else if (timer > 4682.0f) {
            *kind = 6;
        }
        break;
    case 0x43:
    case 0x44:
    case 0x45:
        *kind = 6;
        break;
    case 0x46:
        id = actor->kind;
        if (id == 0x100) {
            if (timer <= 472.0f) {
                point->v[0] = 21370.0f;
                point->v[1] = -469.0f;
                point->v[2] = 98801.0f;
            }
            result = shadow_rules_frame_in_range(0x3d0,0x4eb);
            if (result != 0) {
                point->v[1] = -719.0f;
            }
            else {
                result = shadow_rules_frame_in_range(0xb5d,0x1021);
                if (result != 0) {
                    *kind = 6;
                }
                else {
                    result = shadow_rules_frame_in_range(0x1446,0x14b3);
                    if (result != 0) {
                        point->v[1] = -719.0f;
                    }
                    else {
                        result = shadow_rules_frame_in_range(0x156c,0x1a6a);
                        if (result != 0) {
                            result = shadow_rules_frame_in_range(0x184f,0x191d);
                            if (result != 0) {
                                *kind = 6;
                            }
                            point->v[1] = -819.0f;
                        }
                        else {
                            if (timer > 6763.0f) {
                                point->v[0] -= 100.0f;
                                point->v[1] = -819.0f;
                            }
                        }
                    }
                }
            }
        }
        else if (id == 0x103) {
            result = shadow_rules_frame_in_range(0x4eb,0x789);
            if (result != 0) {
                *kind = 6;
            }
            else {
                result = shadow_rules_frame_in_range(0xb5d,0xea5);
                if (result != 0) {
                    *kind = 6;
                }
                else {
                    result = shadow_rules_frame_in_range(0x144f,0x14a4);
                    if (result != 0) {
                        *kind = 6;
                    }
                    else {
                        if (timer > 5899.0f) {
                            point->v[0] = 21469.8f;
                            point->v[1] = -468.5542f;
                            point->v[2] = 98601.0f;
                        }
                    }
                }
            }
        }
        else if (id == 0x1031) {
            result = shadow_rules_frame_in_range(0x4eb,0x789);
            if (result != 0) {
                *kind = 6;
            }
            else {
                result = shadow_rules_frame_in_range(0xb5d,0xea5);
                if (result != 0) {
                    *kind = 6;
                }
                else {
                    if (timer > 5899.0f) {
                        point->v[0] = 21469.8f;
                        point->v[1] = -468.5542f;
                        point->v[2] = 98601.0f;
                    }
                }
            }
        }
        else if (id == 0x1018) {
            *kind = 6;
        }
        break;
    case 0x48:
        id = actor->kind;
        if (id == 0x100) {
            result = shadow_rules_frame_in_range(0x1194,0x170b);
            if (result != 0) {
                point->v[0] = 20000.0f;
                point->v[1] = -1113.0f;
                point->v[2] = -18782.0f;
                *kind = 4;
            }
            else {
                result = shadow_rules_frame_in_range(0x161b,0x19c7);
                if (result != 0) {
                    *kind = 6;
                }
                else {
                    result = shadow_rules_frame_in_range(0x19fe,0x1b66);
                    if (result != 0) {
                        point->v[0] = 20000.0f;
                        point->v[1] = -1113.0f;
                        point->v[2] = -18782.0f;
                        *kind = 4;
                    }
                    else {
                        result = shadow_rules_frame_in_range(0x2115,0x2b46);
                        if (result != 0) {
                            point->v[0] = 20000.0f;
                            point->v[1] = -1113.0f;
                            point->v[2] = -18782.0f;
                            *kind = 4;
                        }
                        else {
                            result = shadow_rules_frame_in_range(0x2b47,0x2c97);
                            if (result != 0) {
                                *kind = 6;
                            }
                            else {
                                result = shadow_rules_frame_in_range(0x2c97,0x2f28);
                                if (result != 0) {
                                    point->v[0] = 20000.0f;
                                    point->v[1] = -1113.0f;
                                    point->v[2] = -18782.0f;
                                    *kind = 4;
                                }
                                else {
                                    result = shadow_rules_frame_in_range(0x2f27,0x30dd);
                                    if (result != 0) {
                                        *kind = 6;
                                    }
                                    else {
                                        if (timer > 12509.0f) {
                                            point->v[0] = 20000.0f;
                                            point->v[1] = -1113.0f;
                                            point->v[2] = -18782.0f;
                                            *kind = 4;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (id == 0x103) {
            if (timer <= 1069.0f) {
                point->v[0] = 20000.0f;
                point->v[1] = -1113.0f;
                point->v[2] = -18782.0f;
            }
            else {
                result = shadow_rules_frame_in_range(0xe69,0x11f5);
                if (result != 0) {
                    *kind = 6;
                }
                else {
                    result = shadow_rules_frame_in_range(0x11f6,0x161a);
                    if (result != 0) {
                        point->v[0] = 20000.0f;
                        point->v[1] = -1113.0f;
                        point->v[2] = -19782.0f;
                        *kind = 4;
                    }
                    else {
                        result = shadow_rules_frame_in_range(0x161b,0x2165);
                        if (result != 0) {
                            *kind = 6;
                        }
                        else {
                            if (timer > 8549.0f) {
                                point->v[0] = 20000.0f;
                                point->v[1] = -1113.0f;
                                point->v[2] = -19782.0f;
                                *kind = 4;
                            }
                        }
                    }
                }
            }
        }
        else if (id == 0x102) {
            point->v[0] = 20000.0f;
            point->v[1] = -1113.0f;
            point->v[2] = -19782.0f;
            *kind = 4;
            if (timer < 2000.0f) {
                *kind = 6;
            }
            else {
                result = shadow_rules_frame_in_range(0xd5a,0x11ad);
                if (result != 0) {
                    *kind = 6;
                }
                else {
                    result = shadow_rules_frame_in_range(0x16c0,0x211b);
                    if (result != 0) {
                        *kind = 6;
                    }
                    else {
                        result = shadow_rules_frame_in_range(0x2403,0x2773);
                        if (result != 0) {
                            *kind = 6;
                        }
                        else {
                            result = shadow_rules_frame_in_range(0x2773,0x28a5);
                            if (result != 0) {
                                point->v[0] = 19250.0f;
                                point->v[1] = -1113.0f;
                                point->v[2] = -19782.0f;
                            }
                            else {
                                result = shadow_rules_frame_in_range(0x28a5,0x2b47);
                                if (result != 0) {
                                    *kind = 6;
                                }
                                else {
                                    if (timer > 12289.0f) {
                                        *kind = 6;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (id == 0x1018) {
            *kind = 6;
        }
        break;
    case 0x49:
        if (actor->kind == 0x100) {
            if (timer > 209.0f) {
                *kind = 6;
            }
        }
        else if (actor->kind == 0x103) {
            *kind = 6;
        }
        else {
            point->v[1] -= 1000.0f;
        }
        break;
    case 0x4a:
        *kind = 4;
        id = actor->kind;
        if (id == 0x100) {
            result = shadow_rules_frame_in_range(0x3fb,0x59a);
            if (result != 0) {
                *kind = 6;
            }
            else {
                if (timer > 5439.0f) {
                    *kind = 6;
                }
            }
        }
        else if (id == 0x102) {
            point->v[0] = 20000.0f;
            point->v[1] = -1113.0f;
            point->v[2] = -19782.0f;
            result = shadow_rules_frame_in_range(0x77,299);
            if (result != 0) {
                *kind = 6;
            }
            else {
                result = shadow_rules_frame_in_range(0x5f9,0x883);
                if (result != 0) {
                    *kind = 6;
                }
                else {
                    result = shadow_rules_frame_in_range(0xa59,0xb28);
                    if (result != 0) {
                        *kind = 6;
                    }
                    else {
                        result = shadow_rules_frame_in_range(0xd1f,0xfc6);
                        if (result != 0) {
                            *kind = 6;
                        }
                        else {
                            result = shadow_rules_frame_in_range(0x10a2,0x10fd);
                            if (result != 0) {
                                *kind = 6;
                            }
                            else {
                                result = shadow_rules_frame_in_range(0x13b9,0x148b);
                                if (result != 0) {
                                    *kind = 6;
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (id == 0x103) {
            *kind = 6;
        }
        break;
    case 0x4c:
        result = shadow_rules_frame_in_range(0x1aa,0x1e4);
        if (result != 0) {
            *kind = 6;
        }
        else {
            result = shadow_rules_frame_in_range(0x33d,0x3df);
            if (result != 0) {
                *kind = 6;
            }
            else {
                *kind = 4;
            }
        }
        break;
    case 0x4d:
        if (actor->kind == 0x100) {
            result = shadow_rules_frame_in_range(0x162,0x243);
            if (result != 0) {
                *kind = 6;
            }
            else {
                result = shadow_rules_frame_in_range(0x365,0x652);
                if (result != 0) {
                    *kind = 6;
                }
                else {
                    result = shadow_rules_frame_in_range(0x849,0x9f0);
                    if (result != 0) {
                        *kind = 6;
                    }
                }
            }
        }
        break;
    case 0x4e:
        if (actor->kind == 0x100) {
            if (timer <= 803.0f) {
                point->v[0] = -106743.0f;
                point->v[1] = -1646.0f;
                point->v[2] = -20585.0f;
                *kind = 4;
            }
            else {
                result = shadow_rules_frame_in_range(0x31a,0x3ce);
                if (result != 0) {
                    *kind = 6;
                }
                else {
                    result = shadow_rules_frame_in_range(0x499,0x643);
                    if (result != 0) {
                        shadow_point_ahead_of_player((float *)point,(Actor_185ed0 *)actor,1000.0f,-700.0f);
                        *kind = 4;
                    }
                    else {
                        result = shadow_rules_frame_in_range(0x643,0x7bf);
                        if (result != 0) {
                            point->v[0] = -101165.0f;
                            point->v[1] = -1400.0f;
                            point->v[2] = -20896.0f;
                            *kind = 4;
                        }
                        else {
                            if (timer > 2188.0f) {
                                shadow_point_ahead_of_player((float *)point,(Actor_185ed0 *)actor,1000.0f,-700.0f);
                                point->v[2] -= 200.0f;
                                *kind = 4;
                            }
                        }
                    }
                }
            }
        }
        else if (actor->kind == 0x105) {
            result = shadow_rules_frame_in_range(0x3cd,0x499);
            if ((result != 0) || (shadow_rules_frame_in_range(0x7bf,0x8a2) != 0)) {
                point->v[0] -= 1000.0f;
                point->v[1] -= 500.0f;
            }
            *kind = 4;
        }
        break;
    case 0xa:
        result = shadow_rules_frame_in_range(0x11,0x12e);
        if (result != 0) {
            *kind = 6;
        }
        break;
    case 0xb:
        if (timer < 240.0f) {
            *kind = 6;
        }
        if ((actor->kind == 0x1013) || (actor->kind == 0x1014)) {
            *kind = 6;
        }
        break;
    case 0x10:
        point->v[0] = -65853.0f;
        point->v[1] = -2472.0f;
        point->v[2] = 19660.0f;
        break;
    case 0x11:
        if (timer <= 420.0f) {
            point->v[0] = -13050.0f;
            point->v[1] = -975.0f;
            point->v[2] = 61550.0f;
        }
        else {
            point->v[0] = -12750.0f;
        }
        *kind = 4;
        break;
    case 0x12:
        *kind = 6;
        break;
    case 0x14:
        if (timer >= 82.0f) {
            point->v[0] = -13489.91f;
            point->v[1] = -954.4135f;
            point->v[2] = 21091.32f;
            *kind = 4;
        }
        break;
    case 0x18:
        if (timer < 182.0f) {
            *kind = 6;
        }
        point->v[0] = -17770.0f;
        point->v[1] = -1675.0f;
        point->v[2] = 18185.0f;
        break;
    case 0x19:
        if (timer > 94.0f) {
            point->v[1] -= 500.0f;
        }
        break;
    case 0x1a:
        point->v[0] = 58291.52f;
        point->v[1] = -1028.299f;
        point->v[2] = 20999.01f;
        *kind = 4;
        break;
    case 0x20:
        *kind = 6;
        break;
    case 0x21:
        if (actor->kind == 0x102f) {
            if (timer <= 78.0f) {
                *kind = 6;
            }
            else {
                point->v[0] = 61785.0f;
                point->v[1] = -730.0f;
                point->v[2] = 101122.0f;
                *kind = 4;
            }
            result = shadow_is_costume_1_or_2(mode);
            if (result != 0) {
                if (timer > 427.0f) {
                    point->v[0] -= 100.0f;
                }
            }
            else if (timer > 209.9f) {
                point->v[1] -= 100.0f;
            }
        }
        else if (actor->kind == 0x102e) {
            *kind = 6;
        }
        if (actor->kind == 0x100) {
            result = shadow_is_costume_1_or_2(mode);
            if (result != 0) {
                if (timer > 427.0f) {
                    point->v[0] -= 100.0f;
                }
            }
            else if (timer > 209.9f) {
                point->v[1] -= 100.0f;
            }
        }
        break;
    case 0x2a:
        camera_get_position(&origin);
        if (origin.v[1] > -700.0f) {
            *kind = 6;
        }
        break;
    case 0x35:
        *kind = 1;
        break;
    case 0x33:
        if (mode == 3) {
            shadow_point_ahead_of_player((float *)point,(Actor_185ed0 *)actor,1000.0f,-1000.0f);
            *kind = 4;
        }
        result = shadow_rules_frame_in_range(200,299);
        if (result != 0) {
            *kind = 6;
        }
        break;
    case 0x40:
        if ((mode == 4) && (shadow_rules_frame_in_range(0x118,0x150) != 0)) {
            *kind = 6;
        }
        break;
    case 0x41:
        if (actor->kind == 0x100) {
            point->v[0] = 19600.0f;
            point->v[1] = -1340.0f;
            point->v[2] = -100000.0f;
            if ((mode == 3) && (timer <= 649.0f)) {
                *kind = 6;
            }
        }
        else if (actor->kind == 0x215) {
            point->v[0] = 20703.0f;
            point->v[1] = -1188.0f;
            point->v[2] = -101982.0f;
            *kind = 4;
        }
        break;
    case 0x47:
        if (timer < 266.0f) {
            *kind = 6;
        }
        break;
    case 0x4f:
        if (actor->kind == 0x100) {
            *kind = 6;
        }
        else {
            point->v[1] += 300.0f;
        }
        break;
    case 0x52:
        point->v[1] += 200.0f;
        break;
    }
}

int shadow_rules_uses_costume_data(int arg0)
{
    unsigned uVar1;
    int iVar2;

    if (arg0 != 0) {
        uVar1 = game_data_get_costume();
        if (((uVar1 & 0xff) == 1) || (uVar1 = game_data_get_costume(), (uVar1 & 0xff) == 2)) {
            iVar2 = 1;
        }
        else {
            iVar2 = 0;
        }
    }
    else {
        iVar2 = 0;
    }
    return iVar2;
}

void shadow_rules_apply_character(Actor *a0) {
    int s0 = cutscene_get_id();
    int v1, v2;
    shadow_get_stage_and_room(&v1, &v2);
    a0->distance = 5000.0f;
    shadow_character_add_flags((short *)a0, 4);
    if (a0->variant == 4) {
        shadow_character_add_flags((short *)a0, 5);
    }
    if (a0->variant == 1 || a0->variant == 2 || a0->variant == 3) {
        a0->f18 = 0;
    }
    if ((a0->sub->f1c0 & 2) || (a0->sub->f1c0 & 2) || (a0->sub->f1c0 & 4) || (a0->sub->f1c0 & 8)) {
        a0->f1c = 0;
        a0->distance = 300.0f;
    }
    a0->f1e = shadow_character_uses_direct_build(a0->id);
    if (s0 != 0) {
        a0->f1c = 0;
        shadow_rules_apply_cutscene_character(a0, s0);
    } else {
        shadow_rules_apply_room_character((Source_178060 *)a0, v1, v2);
    }
}

void shadow_rules_apply_background(Obj *o) {
    int r;
    int a;
    int b;

    r = cutscene_get_id();
    shadow_rules_get_stage_and_room(&a, &b);
    o->flags &= ~8;
    if (shadow_rules_background_flag_4_is_on != 0) {
        o->flags |= 4;
    } else {
        o->flags &= ~4;
    }
    o->radius = 6000.0f;
    if (r != 0) {
        shadow_rules_apply_cutscene_background((Actor_180770 *)o, r);
    } else {
        shadow_rules_apply_room_background(o, a, b);
    }
}

/* SH3_RODATA 0x003be7e0 */
/* This wrapper and the values assigned inside five calls below were chosen only
   for the order of the constant loads. */
static inline void configureAttenuation(float near,int amount,Ambience *ambience,const Source_178060 *source,float floor,float far)
{
    shadow_rules_fade_by_distance((Output *)ambience,amount,(const Source *)source,floor,near,far);
}

void shadow_rules_apply_room_character(Source_178060 *source, unsigned int category, int location)
{
    extern int shadow_room_joint_offset_is_enabled;
    extern void character_get_joint_matrix(Matrix_178060 *, short, short, unsigned int);
    extern double float_to_double(float);
    extern int softfloat_is_double_greater(double, double);
    extern float acosf(float);
    extern void shadow_offset_from_camera_by_mode(Vector_178060 *, Source_178060 *, float);
    extern int shadow_hide_part(unsigned short, short, short);
    extern int shadow_offset_joints_begin(unsigned short, short);
    Vector_178060 ear;
    Ambience ambience;
    Vector_178060 direction;
    Matrix_178060 transform;
    int enable, spatial;
    float scale, distance;
    unsigned short rangeSetting;
    unsigned int maxRange;

    enable = 1;
    spatial = enable;
    maxRange = (rangeSetting=5000);
    scale = 60.0f;
    ambience = shadow_room_character_color_initial;
    shadow_get_color((Parameters *)&ambience);
    if (shadow_room_joint_offset_is_enabled == 0)
        enable = 0;
    camera_get_position(&ear);

    if (source->kind == 0x100) {
        character_get_joint_matrix(&transform, 0x100, 0, 9);
        sceVu0SubVector((Vec4 *)&direction, (const Vec4 *)&ear, (const Vec4 *)&transform.col[3]);
        distance = sh3_length_xyz(direction.v);
        if (softfloat_is_double_greater(fabs(float_to_double(distance)), (double)0.01f)) {
            float inclination = acosf(direction.v[1] / distance);
            if (!(inclination <= 2.5f)) {
                scale *= 4.896553f + -1.5586212f * inclination;
                if (!(scale <= 60.0f))
                    scale = 60.0f;
                else if (scale < 0.0f)
                    scale = 0.0f;
            }
        }
    }

    switch (category) {
    case 1:
        switch (location) {
        case 0x2e:
            shadow_rules_fade_by_distance((Output *)&ambience, 80, (const Source *)source, 0.0f, 800.0f, 1800.0f);
            break;
        case 0xe2:
            ambience.field[3] = 35;
            break;
        case 0xef:
            enable = 0;
            ambience.field[3] = 40;
            break;
        case 0xf2:
            if (source->kind == 0x100) {
                if (source->mode == 4) {
                    if (!(source->listener->position.v[2] <= 65000.0f))
                        shadow_rules_fade_by_distance((Output *)&ambience, 80, (const Source *)source, 0.1f, 800.0f, 1500.0f);
                    else
                        shadow_rules_fade_by_distance((Output *)&ambience, 80, (const Source *)source, 0.1f, 1500.0f, 2500.0f);
                } else {
                    ambience.field[3] = 8;
                }
                if (source->listener->position.v[0] < -28770.0f)
                    ambience.field[3] = 0;
            }
            break;
        }
        break;
    case 2:
        switch (location) {
        case 0x11:
            if (shadow_rules_value_in_range(source->listener->position.v[2], 16800.0f, 18000.0f))
                enable = 0;
            break;
        case 0x12:
            enable = 0;
            break;
        case 0x21:
            if (flashlight_is_on()) {
                ambience.field[3] = 80;
            } else if (!(source->listener->position.v[2] <= 15500.0f)) {
                Ambience *mix;
                int volume;
                float floor;
                float far;
                shadow_rules_fade_by_distance((Output *)(mix = &ambience), volume = 80, (const Source *)source, floor = 0.0f, 1500.0f, far = 3000.0f);
            } else if (shadow_rules_value_in_range(source->listener->position.v[2], 13100.0f, 14100.0f)) {
                ambience.field[3] = 40;
            } else {
                ambience.field[3] = 0;
            }
            if (source->kind == 0x102d)
                spatial = 0;
            break;
        case 0x22:
            if (!(source->listener->position.v[0] <= 53000.0f)) {
                enable = 1;
                break;
            }
            enable = 0;
            break;
        case 0x2e:
            scale = 10.0f;
            break;
        case 0xf2:
            source->range = 2000.0f;
            break;
        case 0xfd:
            spatial = 0;
            break;
        case 0xfe:
            maxRange = (rangeSetting=10000);
            break;
        }
        break;
    case 3:
        switch (location) {
        case 0x21:
        case 0xff:
        case 0x1f:
        case 0x1e:
            ambience.field[3] = 45;
            break;
        case 0x13:
        case 0x1d:
        case 0xfd:
        case 0xf3:
            enable = 2;
            ambience.field[3] = 30;
            break;
        case 0xf1:
            spatial = 0;
            break;
        case 0xf2:
            spatial = 0;
            enable = 2;
            break;
        }
        break;
    case 4:
        switch (location) {
        case 0x11:
        case 0x2f:
        case 0x32:
            enable = 2;
            break;
        case 0x1e:
            if (source->kind == 4)
                enable = 0;
            if (!(ear.v[1] <= -1000.0f)) {
                shadow_hide_player_parts_a();
                shadow_hide_player_parts_b();
                shadow_hide_player_parts_c();
                shadow_hide_part(0x100, 0, 4);
                shadow_hide_part(0x100, 0, 0);
                shadow_hide_part(0x100, 0, 1);
            }
            break;
        case 0xd2:
            ambience.field[3] = 50;
            break;
        case 0xee:
            enable = 2;
            break;
        case 0xfd:
            if (!(source->listener->position.v[0] <= -20100.0f)
                && source->listener->position.v[1] < 10.0f)
                enable = 2;
            break;
        }
        break;
    case 6:
        switch (location) {
        case 0x3f:
            if (!flashlight_is_on()) {
                float factor = 1.0f - sh3_fpu_distance_xz(source->listener->position.v, source->position.v) / 700.0f;
                if (!(factor <= 1.0f))
                    factor = 1.0f;
                else if (factor < 0.0f)
                    factor = 0.0f;
                ambience.field[3] = sh3_fpu_to_int(80.0f * factor);
            }
            break;
        case 0x12:
        case 0x1e:
        case 0x22:
            if (source->mode == 4) {
                Ambience *mix;
                int volume;
                float near;
                shadow_rules_fade_by_distance((Output *)(mix = &ambience), volume = 80, (const Source *)source, 0.0f, near = 500.0f, 1300.0f);
            } else
                ambience.field[3] = 80;
            break;
        case 0x23:
        case 0x2e:
            if (source->mode == 4) {
                float far;
                shadow_rules_fade_by_distance((Output *)&ambience, 80, (const Source *)source, 0.0f, 1000.0f, far = 1600.0f);
            } else
                ambience.field[3] = 80;
            break;
        case 0x21:
        case 0xe1:
        case 0xf1:
        case 0xf2:
            if (source->mode == 4) {
                shadow_rules_fade_by_distance((Output *)&ambience, 80, (const Source *)source, 0.0f, 800.0f, 1500.0f);
            } else
                ambience.field[3] = 80;
            break;
        case 0xff:
            if (flashlight_is_on())
                ambience.field[3] = 80;
            else
                shadow_rules_fade_by_distance((Output *)&ambience, 80, (const Source *)source, 0.0f, 800.0f, 1500.0f);
            break;
        }
        break;
    case 7:
        switch (location) {
        case 0x11:
        case 0x12:
        case 0x21:
        case 0x2e:
        case 0x2f:
            if (flashlight_is_on())
                ambience.field[3] = 80;
            else {
                float floor;
                float far;
                configureAttenuation(1000.0f, 80, &ambience, source, floor = 0.0f, far = 2000.0f);
            }
            break;
        case 0x23:
            if (ear.v[1] < -100.0f) {
                ambience.field[3] = 80;
            } else if (source->kind == 0x100) {
                if (source->listener->position.v[0] < 61800.0f)
                    ambience.field[3] = (unsigned int)(80.0f + (source->listener->position.v[0] - 61800.0f) / 3.0f);
                else
                    ambience.field[3] = 80;
            }
            break;
        case 0x3e:
            ambience.field[3] = 40;
            break;
        case 0xd1:
            enable = 0;
            shadow_rules_fade_by_distance((Output *)&ambience, 80, (const Source *)source, 0.0f, 1000.0f, 3000.0f);
            break;
        case 0xe2:
            if (flashlight_is_on())
                ambience.field[3] = 80;
            else
                shadow_rules_fade_by_distance((Output *)&ambience, 80, (const Source *)source, 0.0f, 500.0f, 1500.0f);
            break;
        case 0xff:
            shadow_rules_fade_by_distance((Output *)&ambience, 80, (const Source *)source, 0.0f, 1000.0f, 2000.0f);
            if (flashlight_is_on())
                ambience.field[3] = 80;
            break;
        }
        break;
    case 9:
        switch (location) {
        case 0x1f:
            scale = 30.0f;
            break;
        }
        break;
    case 13:
        if (location == 0xf1) {
            if (!flashlight_is_on()) {
                enable = 0;
                shadow_rules_fade_by_distance((Output *)&ambience, 80, (const Source *)source, 0.0f, 800.0f, 2000.0f);
            } else {
                ambience.field[3] = 80;
            }
        }
        break;
    case 14:
        switch (location) {
        case 0x1e:
            if (source->mode != 2)
                enable = 0;
            break;
        case 0x1f:
        case 0x24:
            spatial = 0;
            break;
        case 0x2f:
            shadow_rules_fade_by_distance((Output *)&ambience, 80, (const Source *)source, 0.0f, 1200.0f, 2000.0f);
            break;
        case 0x34:
            break;
        case 0xdd:
            ambience.field[3] = 40;
            break;
        }
        break;
    case 15:
        if (location == 0xff && source->kind == 0x213)
            spatial = 0;
        break;
    case 16:
        switch (location) {
        case 0x1d:
            spatial = 0;
            break;
        }
        break;
    case 17:
        switch (location) {
        case 0x11:
        case 0x12:
        case 0x2e:
        case 0x3f:
        case 0xe1:
        case 0xef:
        case 0xfd:
            if (flashlight_is_on())
                ambience.field[3] = 80;
            else {
                Ambience *mix;
                int volume;
                float near;
                shadow_rules_fade_by_distance((Output *)(mix = &ambience), volume = 80, (const Source *)source, 0.0f, near = 1500.0f, 2500.0f);
            }
            break;
        case 0x2f:
            if (flashlight_is_on())
                ambience.field[3] = 80;
            else
                shadow_rules_fade_by_distance((Output *)&ambience, 80, (const Source *)source, 0.0f, 700.0f, 1800.0f);
            break;
        case 0xd1:
            source->range = 3000.0f;
            break;
        case 0xd3:
            shadow_rules_fade_by_distance((Output *)&ambience, 80, (const Source *)source, 0.0f, 2200.0f, 2800.0f);
            break;
        case 0xe2:
            source->range = 2000.0f;
            break;
        case 0xf1:
            if (flashlight_is_on())
                ambience.field[3] = 80;
            else
                shadow_rules_fade_by_distance((Output *)&ambience, 80, (const Source *)source, 0.0f, 1500.0f, 2000.0f);
            break;
        }
        break;
    case 18:
        switch (location) {
        case 0x11:
            ambience.field[3] = 50;
            break;
        }
        break;
    case 19:
        switch (location) {
        case 0x11:
            source->range = 2000.0f;
            break;
        case 0x12:
        case 0x1e:
        case 0x22:
            enable = 0;
            break;
        case 0xf1:
            spatial = 0;
            ambience.field[3] = 80;
            break;
        }
        break;
    }

    if (enable && !global_flag_is_set(11)) {
        if (source->kind != 0x100) {
            int supported;
            int classification = (short)source->kind >> 8;
            if (classification == 8)
                supported = 1;
            else
                supported = 0;
            if (!supported)
                goto finish;
        }
        if (!(source->mode == 1 || source->mode == 2 || (enable == 2 && source->mode == 4)))
            goto finish;
        shadow_offset_from_camera_by_mode(&source->direction, source, scale);
        {
            float verticalOffset=sh3_fpr_bits(0u);
            source->direction.v[1] = sh3_fpr_bits(source->direction.word[1]) - -verticalOffset;
        }
        if (source->kind == 0x100) {
            shadow_offset_joints_begin(0x100, 0);
            shadow_offset_joint(0x100, 0, 0);
            shadow_offset_joint(0x100, 0, 1);
            shadow_offset_joint(0x100, 0, 3);
            shadow_offset_joint(0x100, 0, 4);
            shadow_offset_joint(0x100, 0, 5);
            shadow_offset_joint(0x100, 0, 6);
            shadow_offset_joint(0x100, 0, 9);
            shadow_offset_joint(0x100, 0, 10);
            shadow_offset_joint(0x100, 0, 14);
            shadow_offset_joint(0x100, 0, 18);
            shadow_offset_joint(0x100, 0, 21);
            shadow_offset_joint(0x100, 0, 26);
            shadow_offset_joint(0x100, 0, 27);
            shadow_offset_joint(0x100, 0, 32);
            shadow_offset_joint(0x100, 0, 37);
            shadow_offset_joint(0x100, 0, 38);
            shadow_offset_joint(0x100, 0, 39);
            shadow_offset_joint(0x100, 0, 41);
        } else {
            shadow_offset_joints_begin(source->kind, source->instance);
            {
                const volatile Source_178060 *state = source;
                int instance = state->instance;
                int kind = state->kind;
                shadow_offset_joint(kind, instance, 999);
            }
        }
    }
finish:
    if (source->mode == 4)
        source->range = (float)(unsigned int)maxRange;
    if (!spatial)
        shadow_character_add_flags((s16 *)source, 1);
    if (shadow_weapon_spray_is_active == 1)
        shadow_character_add_flags((s16 *)source, 2);
    if (global_flag_is_set(11))
        shadow_character_add_flags((s16 *)source, 1);
    shadow_set_color(ambience.raw);
}

/* SH3_RODATA 0x003be830 */
void shadow_rules_apply_room_background(Obj *o,int stage,int room)
{
    Vec4 p;
    int mode=1;
    camera_get_position(&p);
    switch(stage){
    case 1:
        mode=0;
        switch(room){
        case 0x2e:
            o->pos.x=59791.5195f; o->pos.y=-650.0f; o->pos.z=-61830.0f;
            if(p.y<-1500.0f) mode=2; else mode=0;
            break;
        case 0xe1:
            o->pos.x=-60100.0f; o->pos.y=-2867.5f; o->pos.z=21000.0f;
            break;
        case 0xe2: mode=2; break;
        }
        break;
    case 2:
        mode=0;
        switch(room){
        case 0x12:
            shadow_background_hide_begin(0x12);
            shadow_background_hide_part(0x12,0);
            shadow_background_hide_part(0x12,1);
            shadow_background_hide_part(0x12,2);
            break;
        case 0x1f:
            o->pos.x=18307.0f; o->pos.y=-1118.0f; o->pos.z=-17222.0f;
            break;
        case 0x22:
            shadow_background_hide_begin(0x22);
            shadow_background_hide_part(0x22,0);
            shadow_background_hide_part(0x22,1);
            o->flag=0;
            break;
        case 0x2e:
            o->pos.x=58586.0f; o->pos.y=-884.0f; o->pos.z=-59600.0f;
            o->flag=0;
            break;
        case 0xef:
            if(!flashlight_is_on()){
                o->pos.x=-60000.0f; o->pos.y=-860.0f; o->pos.z=-18782.5f;
            }
            mode=0;
            break;
        }
        break;
    case 3:
        mode=0;
        switch(room){
        case 0x11:
            o->radius=12000;
            if(o->pos.y>-300.0f) o->pos.y=-300.0f;
            break;
        case 0x1f: case 0xe2: case 0xf1: o->radius=12000; break;
        case 0x2e:
            o->radius=10000;
            if(shadow_rules_value_in_range(p.z,-59650,-59200)) mode=1;
            break;
        case 0xe1: o->radius=18000; break;
        case 0xf2:{
            Vec4 q;
            o->radius=12000;
            character_get_position(&q,256,0);
            if(q.z>62800 && q.x>p.x){
                shadow_background_hide_begin(0xf2);
                shadow_background_hide_part(0xf2,37);
            }
            if(q.z>60000 && q.y>100) mode=2;
            if(shadow_rules_value_in_range(p.x,-12687,-12670) && shadow_rules_value_in_range(p.y,-1255,-1245) &&
               shadow_rules_value_in_range(p.z,60530,60540)) mode=2;
            break;
        }
        }
        break;
    case 4:
        mode=0;
        switch(room){
        case 0x1d:
            if(flashlight_is_on()){
                Vec4 q;
                character_get_position(&q,256,0);
                if(q.y<-1350) o->pos.y-=100;
            }else{
                o->pos.x=22900.0f; o->pos.y=-3000.0f; o->pos.z=-100500.0f;
            }
            break;
        case 0x3f: o->pos.y-=200; break;
        case 0x13: case 0x22: case 0x2e: o->radius=10000; break;
        case 0xf1: o->radius=18000; break;
        case 0xf2: if(p.y>-500) mode=2; else mode=0; break;
        case 0xfd: if(p.z<-101000) mode=2; else mode=0; break;
        }
        break;
    case 5:
        mode=0;
        switch(room){
        case 0x11: o->radius=10000; break;
        case 0x12: case 0x1f: case 0xfe: mode=0; break;
        case 0xf1: o->radius=10000; break;
        }
        break;
    case 6:
        mode=0;
        switch(room){
        case 0x11: case 0x22: case 0x23: case 0x2f:
        case 0x3e: case 0xf2: case 0xf3: case 0xff: mode=0; break;
        case 0x12: o->radius=10000; break;
        case 0x1e: o->radius=10000; break;
        case 0x1f:
            if(!flashlight_is_on()){
                o->pos.x=18795.0f; o->pos.y=-1083.0f; o->pos.z=-20845.0f;
            }
            break;
        case 0x21: o->radius=7000; break;
        case 0x3f: if(p.y>-200) mode=2; else mode=0; break;
        }
        break;
    case 7:
        mode=0;
        switch(room){
        case 0x11: o->radius=8000; break;
        case 0x21: case 0xe1: case 0xef: o->radius=10000; break;
        case 0x2e: case 0x2f: case 0x31: o->radius=12000; break;
        case 0x22:
            if(p.x<58220 && p.y>-2800){
                shadow_background_hide_begin(0x22);
                shadow_background_hide_part(0x22,22);
                shadow_background_hide_part(0x22,23);
                shadow_background_hide_part(0x22,7);
                shadow_background_hide_part(0x22,8);
                shadow_background_hide_part(0x22,9);
                shadow_background_hide_part(0x22,10);
            }
            mode=0;
            break;
        case 0x23:
            if(p.y<-100) mode=0;
            else mode=2;
            break;
        case 0xd2:
            if(p.y<-1100){
                shadow_background_hide_begin(0xd2);
                shadow_background_hide_part(0xd2,5);
                shadow_background_hide_part(0xd2,14);
            }
            mode=0;
            break;
        case 0x3e: case 0xdf: case 0xe2: case 0xf1: mode=0; break;
        case 0xee: o->radius=8000; break;
        }
        break;
    case 8:
        if(room==0xf1){
            if(p.y<-1100){
                Vec4 q;
                float amount;
                character_get_position(&q,256,0);
                amount=(q.z-34500.0f)/5.0f;
                if(amount<-500) amount=-500;
                else if(amount>0) amount=0;
                o->pos.y+=amount;
            }
            mode=0;
        }
        break;
    case 9:
        mode=0;
        switch(room){
        case 0xf1: case 0xff: mode=0; o->radius=10000; break;
        }
        break;
    case 11:
        if(room==0x1f){
            o->pos.x=19404.0f; o->pos.y=-902.0f; o->pos.z=-19026.0f;
            mode=0;
            o->flag=0;
        }
        break;
    case 13: mode=0; break;
    case 14:
        mode=0;
        switch(room){
        case 0x24: break;
        case 0x2f: if(p.y<-1100) mode=2; else mode=0; break;
        case 0x34: o->pos.x=100377.0f; o->pos.y=-1603.0f; o->pos.z=138108.0f; break;
        case 0x44: o->pos.x=140540.0f; o->pos.y=-4703.0f; o->pos.z=135578.0f; break;
        case 0x53: o->pos.x=179900.0f; o->pos.y=-1538.0f; o->pos.z=98222.0f; break;
        case 0xc3: o->pos.x=-139921.203f; o->pos.y=-1541.52002f; o->pos.z=97706.5234f; break;
        case 0xcc: o->pos.x=-139747.703f; o->pos.y=-1454.0f; o->pos.z=-142456.0f; break;
        case 0xcd: o->pos.x=-140547.406f; o->pos.y=-1454.0f; o->pos.z=-102456.0f; break;
        case 0xd3: o->pos.x=-99979.0781f; o->pos.y=-1545.0f; o->pos.z=97706.0f; break;
        case 0xed: if(p.y>-7200) mode=2; else mode=0; break;
        case 0xf2: case 0xfe: mode=0; break;
        }
        break;
    case 16:
        mode=0;
        switch(room){
        case 0x12: case 0xde: o->radius=8000; break;
        case 0x1d:
            if(!flashlight_is_on()){
                o->pos.x=20000.0f; o->pos.y=-2750.0f; o->pos.z=-99423.0f;
            }
            break;
        case 0x22:
            if(p.y>-300 && flashlight_is_on()) mode=2;
            else mode=0;
            if(!flashlight_is_on()){
                o->pos.x=59600.0f; o->pos.y=-2000.0f; o->pos.z=59480.0f;
            }else{
                Vec4 q;
                character_get_position(&q,256,0);
                if(q.z<59435){
                    float amount=59435.0f-q.z;
                    if(amount>400) amount=400;
                    o->pos.y+=amount;
                }
            }
            break;
        case 0xf1: o->radius=8000; break;
        case 0x31: case 0x32: mode=2; break;
        }
        break;
    case 17:
        switch(room){
        case 0x12: case 0x21: case 0x22: case 0xe3: case 0xf1: case 0xf2:
            mode=0;
            break;
        case 0x13:
            if(p.y>-900 && p.y<-850){
                shadow_background_hide_begin(0x13);
                shadow_background_hide_part(0x13,1);
                o->pos.y-=100;
            }
            mode=0;
            break;
        case 0x1d: mode=2; break;
        case 0xd1: o->radius=3000; break;
        case 0xee: mode=0; o->radius=15000; break;
        case 0xf3:
            mode=0;
            if((event_flags_768>>31)&1){
                o->pos.x=-22000.0f; o->pos.y=-2000.0f; o->pos.z=99800.0f;
            }else if(p.y>-750) o->pos.y-=100;
            break;
        case 0xfd: mode=2; break;
        }
        break;
    case 18:
        mode=0;
        switch(room){
        case 0x11:
            o->pos.x=20000.0f; o->pos.y=-3565.18701f; o->pos.z=27413.1797f;
            break;
        }
        break;
    case 19:
        mode=0;
        switch(room){
        case 0x12:
            if(!flashlight_is_on()){
                o->pos.x=19213.2305f; o->pos.y=-756.375f; o->pos.z=60610.5781f;
            }
            mode=0;
            break;
        case 0x21: case 0xdf: case 0xee: case 0xf1: mode=0; break;
        case 0x31:
            if(shadow_rules_value_in_range(p.x,100355,100365) && shadow_rules_value_in_range(p.y,970,987) &&
               shadow_rules_value_in_range(p.z,21605,21617)) mode=2;
            else if(shadow_rules_value_in_range(p.x,98470,98480) && shadow_rules_value_in_range(p.y,-4088,-4070) &&
                    shadow_rules_value_in_range(p.z,21605,21617)) mode=2;
            break;
        case 0x1d:
            shadow_background_move_begin(0x1d);
            shadow_background_move_part(0x1d,20,1);
            shadow_background_move_part(0x1d,21,2);
            break;
        case 0x1e:{
            Vector args=shadow_rules_room_map_color;
            o->pos.y-=100;
            shadow_set_map_blur_count(5);
            shadow_set_map_color(args.quad);
            if(p.y>-400){
                shadow_background_hide_begin(0x1e);
                shadow_background_hide_part(0x1e,3);
            }
            break;
        }
        case 0x22:
            if(!flashlight_is_on()){
                o->pos.x=59246.0195f; o->pos.y=-756.374512f; o->pos.z=60759.0195f;
            }
            mode=0;
            break;
        case 0xef: if(p.y<-2300) mode=2; else mode=0; break;
        case 0xf2:
            if(!flashlight_is_on()){
                o->pos.x=-20722.6797f; o->pos.y=-756.374512f; o->pos.z=60755.2109f;
            }
            mode=0;
            break;
        }
        break;
    case 0: break;
    }
    o->pos.w=1;
    o->rot.w=0;
    if(shadow_weapon_spray_is_active==1) mode=2;
    if(mode==0) shadow_background_add_flags((short *)o,1);
    else if(mode==2) shadow_background_add_flags((short *)o,2);
}

/* SH3_RODATA 0x003be880 */

typedef struct {
    int header[3];
    unsigned short kind;
    short id;
    unsigned char other[16];
    Vector position;
    unsigned char fields[0x190];
    unsigned int status_flags;
} Actor_17a5b0;

static inline int insideRange(float value,float upper,float lower)
{
    return shadow_rules_value_in_range(value,lower,upper);
}

static inline void set_xyz(Vector *p, float x, float y, float z)
{
    p->v[0] = x;
    p->v[1] = y;
    p->v[2] = z;
}

static inline void set_xy_with_origin_z(Vector *point,const Actor_17a5b0 *actor,float x,float y)
{
    point->v[0]=x;
    point->v[1]=y;
    point->v[2]=actor->position.v[2];
}

void shadow_rules_set_room_light(Actor_17a5b0 *actor, short *kind, Vector *point, Vector *direction,
                  int unused, int sequence, int event)
{
    extern unsigned int event_flags_768;
    extern void shadow_rules_move_point_toward(Vector *, const Vector *, float);
    extern void shadow_rules_set_overhead_light(Actor_17a5b0 *, short *, Vector *, Vector *, int);
    extern void character_get_joint_matrix(Matrix *, short, short, unsigned int);
    extern void shadow_rules_death_scene_stub(Vector *, short *, int, int);
    Matrix pose;
    Vector camera;
    Vector scaled;
    int useDefault = 0;
    int checkActor = 0;
    int separateMode = global_flag_is_set(11);

    if (shadow_weapon_spray_is_active == 1)
        *kind = 6;
    if (*kind == 5) {
        *kind = 4;
        return;
    }
    camera_get_position(&camera);
    if (!separateMode) {
        switch (sequence) {
        case 1:
            switch (event) {
            case 0x11: case 0x1e: case 0xd1: case 0xee:
                useDefault = 1;
                break;
            case 0x12:
                useDefault = 1;
                break;
            case 0x2f: case 0xe1:
                shadow_rules_set_overhead_light(actor, kind, point, direction, 0);
                break;
            case 0xe2:
                useDefault = 1;
                break;
            case 0xef:
                point->v[0] = actor->position.v[0];
                point->v[1] -= 1000.0f;
                break;
            case 0xfd:
                if (shadow_rules_value_in_range(camera.v[1], -1450.0f, -1350.0f))
                    set_xyz(point, -18400.0f, -600.0f, -102125.0f);
                else
                    set_xyz(point, -19623.5f, -4000.0f, -96400.0f);
                if (actor->position.v[2] < -102500.0f && !(camera.v[1] <= -1350.0f))
                    *kind = 6;
                break;
            case 0xff: {
                register const Vector *origin;
                register Vector *offset;
                register float distance;
                ((volatile Vector *)direction)->v[0] = 0.9f;
                ((volatile Vector *)direction)->v[1] = 0.43f;
                offset = (Vector *)(unsigned)&scaled;
                distance = -10000.0f;
                ((volatile Vector *)direction)->v[2] = 0.0f;
                sh3_vu_scale4(offset, direction, distance);
                origin = &actor->position;
                sh3_vu_add4(point, offset, origin);
                *kind = 3;
                break;
            }
            }
            break;
        case 2:
            switch (event) {
            case 0x11:
                if (*kind == 4) {
                    if (!shadow_rules_value_in_range(actor->position.v[2], 16800.0f, 18000.0f))
                        *kind = 6;
                    else
                        point->v[2] = actor->position.v[2];
                }
                break;
            case 0x1d:
                if (flashlight_is_on())
                    checkActor = 1;
                break;
            case 0x1f:
                if (*kind == 4) {
                    point->v[0] -= 500.0f;
                    point->v[1] -= 500.0f;
                    point->v[2] = actor->position.v[2];
                }
                break;
            case 0x21:
                if (flashlight_is_on()) {
                    checkActor = 1;
                } else if (!(actor->position.v[2] <= 16400.0f)) {
                    float offset = actor->position.v[0] - 65000.0f;
                    if (offset < 0.0f)
                        offset = 0.0f;
                    point->v[2] = 16400.0f - offset;
                } else if (shadow_rules_value_in_range(actor->position.v[2], 15500.0f, 16400.0f)) {
                    point->v[2] = actor->position.v[2];
                } else if (shadow_rules_value_in_range(actor->position.v[2], 14100.0f, 15500.0f)) {
                    *kind = 6;
                } else if (shadow_rules_value_in_range(actor->position.v[2], 13100.0f, 14100.0f)) {
                    point->v[2] = actor->position.v[2];
                } else if (actor->position.v[2] < 13100.0f) {
                    *kind = 6;
                }
                break;
            case 0x22:
                if (!(actor->position.v[0] <= 53000.0f))
                    *kind = 6;
                break;
            case 0x2e:
                if (actor->kind == 0x100 ? 1 : 0) {
                    character_get_joint_matrix(&pose, (short)actor->kind, actor->id, 0);
                    point->v[0] = pose.row[3].v[0] - 1000.0f;
                    point->v[2] = pose.row[3].v[2];
                }
                break;
            case 0x2f:
                if (actor->kind == 0x100)
                    *kind = 2;
                if (*kind == 4) {
                    point->quad = actor->position.quad;
                    point->v[1] -= 2000.0f;
                }
                break;
            case 0x3f:
                if (actor->kind == 0x100 || (((short)actor->kind >> 8) == 8 ? 1 : 0))
                    *kind = 2;
                else
                    *kind = 6;
                break;
            case 0xdf:
                if (!(camera.v[1] <= -300.0f))
                    *kind = 6;
                else
                    *kind = 2;
                break;
            case 0xe1:
                if (flashlight_is_on())
                    checkActor = 1;
                else
                    *kind = 6;
                break;
            case 0xee:
                if (!flashlight_is_on()) {
                    set_xyz(point, -60000.0f, -1450.0f, -60000.0f);
                    *kind = 4;
                } else if (!(point->v[1] <= -500.0f)) {
                    point->v[1] = -800.0f;
                }
                break;
            case 0xef:
                point->v[0] = actor->position.v[0];
                if (!(camera.v[1] <= -1300.0f))
                    *kind = 2;
                break;
            case 0xfd:
                if (flashlight_is_on()) {
                    checkActor = 1;
                    break;
                }
                if (!(actor->position.v[2] <= -100000.0f)) {
                    if (shadow_rules_value_in_range(actor->position.v[2], -97900.0f, -96900.0f)) {
                        if (*kind == 4)
                            point->v[2] = actor->position.v[2];
                    } else if ((actor->kind == 0x100 ? 1 : 0) ||
                               (((short)actor->kind >> 8) == 8 ? 1 : 0)) {
                        *kind = 2;
                    } else if (*kind == 4) {
                        *kind = 6;
                    }
                } else if (*kind == 4) {
                    point->v[1] -= 500.0f;
                }
                if (!(point->v[1] <= -500.0f))
                    point->v[1] = -700.0f;
                break;
            case 0xf1:
                if (flashlight_is_on())
                    useDefault = 1;
                break;
            case 0xfe:
                if (flashlight_is_on()) {
                    checkActor = 1;
                    break;
                }
                if (*kind == 4) {
                    if (actor->position.v[2] < -60500.0f &&
                        shadow_rules_value_in_range(actor->position.v[0], -23500.0f, -21600.0f)) {
                        point->v[0] = actor->position.v[0];
                        point->v[1] -= 500.0f;
                    } else if (!(actor->position.v[2] <= -58000.0f) &&
                               actor->position.v[0] < -19000.0f) {
                        point->v[0] = actor->position.v[0];
                        point->v[1] -= 500.0f;
                    } else if (!(actor->position.v[2] <= -54500.0f) &&
                               !(actor->position.v[0] <= -13000.0f)) {
                        point->v[1] -= 500.0f;
                    } else if (actor->kind == 0x100) {
                        if (flashlight_is_on())
                            *kind = 2;
                        else
                            *kind = 6;
                    } else {
                        *kind = 6;
                    }
                }
                break;
            }
            break;
        case 3:
            switch (event) {
            case 0x13:
                *kind = 4;
                set_xyz(point, actor->position.v[0], -1848.7f, 100000.0f);
                break;
            case 0x1d:
                *kind = 4;
                set_xyz(point, actor->position.v[0], -1848.7f, -100000.0f);
                break;
            case 0xf3:
                *kind = 4;
                set_xyz(point, actor->position.v[0], -1848.7f, 100000.0f);
                break;
            case 0xfd:
                *kind = 4;
                set_xyz(point, actor->position.v[0], -1848.7f, -100000.0f);
                break;
            case 0x2e:
                if (*kind == 4)
                    useDefault = 1;
                break;
            case 0xe1:
                if (flashlight_is_on()) {
                    checkActor = 1;
                } else {
                    point->v[0] = actor->position.v[0];
                    point->v[1] -= 500.0f;
                }
                break;
            case 0xf2:
                if (actor->position.v[2] < 59500.0f) {
                    if (flashlight_is_on())
                        checkActor = 1;
                    else if (*kind == 4)
                        point->v[1] -= 500.0f;
                } else if (*kind == 4) {
                    set_xyz(point, actor->position.v[0], -1475.0f, 62000.0f);
                }
                if (actor->position.v[1] < -10.0f && *kind == 4)
                    useDefault = 1;
                break;
            }
            break;
        case 4:
            switch (event) {
            case 0x11:
                if ((actor->kind == 0x100 ? 1 : 0) ||
                    (((short)actor->kind >> 8) == 8 ? 1 : 0)) {
                    if (actor->position.v[0] < 18800.0f) {
                        *kind = 2;
                    } else {
                        set_xy_with_origin_z(point, actor, 19100.0f, -1500.0f);
                        *kind = 4;
                    }
                }
                break;
            case 0x1d:
                set_xyz(point, 22900.0f, -3000.0f, -100500.0f);
                break;
            case 0x1e:
                if (*kind == 4) {
                    if (camera.v[1] < -1000.0f) {
                        if (flashlight_is_on())
                            *kind = 2;
                        else
                            *kind = 6;
                    } else {
                        point->v[1] += 300.0f;
                    }
                }
                break;
            case 0x2e:
                if (!(actor->position.v[2] <= -57000.0f) &&
                    !(actor->position.v[0] <= 55000.0f) && *kind == 4) {
                    point->v[0] += 300.0f;
                    point->v[2] = actor->position.v[2];
                } else {
                    checkActor = 1;
                }
                break;
            case 0x2f:
                set_xy_with_origin_z(point, actor, 59400.0f, -1300.0f);
                break;
            case 0x32:
                if (actor->kind == 0x100 || (((short)actor->kind >> 8) == 8 ? 1 : 0)) {
                    if (camera.v[1] < -4900.0f)
                        *kind = 2;
                    else if (!(actor->position.v[1] <= -15.0f))
                        point->v[2] = actor->position.v[2];
                    else
                        *kind = 2;
                }
                break;
            case 0x3f:
                useDefault = 1;
                break;
            case 0xd2:
                useDefault = 1;
                break;
            case 0xee:
                if (!(actor->position.v[0] <= -55000.0f)) {
                    if (*kind == 4)
                        set_xyz(point, actor->position.v[0], -1500.0f, -60800.0f);
                } else {
                    checkActor = 1;
                }
                break;
            case 0xf1:
                shadow_rules_set_overhead_light(actor, kind, point, direction, 0);
                break;
            case 0xf2:
                if (point->v[0] < -20500.0f || actor->position.v[0] < -19500.0f) {
                    *kind = 2;
                    if (!(camera.v[1] <= -500.0f))
                        *kind = 6;
                } else {
                    *kind = 2;
                }
                break;
            case 0xfd:
                if (camera.v[2] < -101000.0f || actor->position.v[0] < -21800.0f) {
                    *kind = 2;
                } else if (!(actor->position.v[0] <= -20100.0f) && actor->position.v[1] < 10.0f) {
                    *kind = 4;
                    set_xyz(point, actor->position.v[0], -1500.0f, -100600.0f);
                } else {
                    *kind = 2;
                }
                break;
            case 0xfe:
                checkActor = 1;
                break;
            }
            break;
        case 5:
            switch (event) {
            case 0xf1:
                if (!(actor->position.v[0] <= -18700.0f) && actor->position.v[2] < 18800.0f) {
                    set_xyz(point, -17770.0f, -1275.0f, 18185.0f);
                    *kind = 4;
                } else if ((actor->kind == 0x100 ? 1 : 0) ||
                           (((short)actor->kind >> 8) == 8 ? 1 : 0)) {
                    *kind = 2;
                } else {
                    checkActor = 1;
                }
                break;
            case 0xf2:
                if (actor->kind == 0x100 ? 1 : 0) {
                    *kind = 2;
                } else if (actor->kind == 0x205) {
                    if (*kind == 4) {
                        character_get_joint_matrix(&pose, 0x100, 0, 4);
                        point->quad = pose.row[3].quad;
                    } else if (*kind == 0) {
                        *kind = 4;
                    }
                    point->v[2] = actor->position.v[2] - 300.0f;
                    if (actor->position.v[2] < 55500.0f ||
                        !(camera.v[1] <= -1100.0f) || !flashlight_is_on())
                        *kind = 6;
                }
                break;
            }
            break;
        case 6:
            switch (event) {
            case 0x1e: case 0x12: case 0x22: case 0x23: case 0x2e: case 0xf1: case 0xf2:
                checkActor = 1;
                break;
            case 0x13: case 0x2f:
                useDefault = 1;
                break;
            case 0xe1:
                if (flashlight_is_on()) {
                    checkActor = 1;
                } else if (*kind == 4 && !(point->v[1] <= -700.0f)) {
                    point->v[1] = -1000.0f;
                    point->v[2] += 500.0f;
                }
                break;
            case 0x1f:
                if (flashlight_is_on() && (actor->kind == 0x100 ||
                                      (((short)actor->kind >> 8) == 8 ? 1 : 0)))
                    *kind = 2;
                break;
            case 0x21:
                if (flashlight_is_on()) {
                    if (actor->kind == 0x100 || (((short)actor->kind >> 8) == 8 ? 1 : 0)) {
                        *kind = 2;
                    } else {
                        Matrix otherPose;
                        character_get_joint_matrix(&otherPose, 0x100, 0, 4);
                        point->quad = otherPose.row[3].quad;
                        *kind = 4;
                    }
                } else if (actor->position.v[0] < 59400.0f &&
                           shadow_rules_value_in_range(actor->position.v[2], 20300.0f, 21500.0f)) {
                    set_xyz(point, 58291.52f, -1028.3f, 20999.0f);
                    *kind = 4;
                }
                break;
            case 0x3f:
                if (!(camera.v[1] <= -200.0f))
                    *kind = 6;
                else if (shadow_rules_value_in_range(camera.v[1], -905.0f, -895.0f))
                    *kind = 6;
                else
                    checkActor = 1;
                break;
            case 0xf3:
                if (!(camera.v[1] <= -300.0f))
                    *kind = 6;
                break;
            case 0xff:
                checkActor = 1;
                break;
            }
            break;
        case 7:
            switch (event) {
            case 0x11: case 0x12: case 0x21: case 0x2e: case 0x2f:
                if (flashlight_is_on())
                    checkActor = 1;
                break;
            case 0x22:
                if (flashlight_is_on())
                    checkActor = 1;
                else
                    *kind = 6;
                break;
            case 0x23:
                if (camera.v[1] < -100.0f)
                    *kind = 2;
                else
                    point->v[2] += 200.0f;
                break;
            case 0x31:
                if ((((short)actor->kind >> 8) == 2 ? 1 : 0))
                    *kind = 6;
                break;
            case 0x3e:
                set_xyz(point, 100000.0f, -728.5f, -57700.0f);
                break;
            case 0xd1:
                point->v[0] = actor->position.v[0];
                break;
            case 0xe2:
                if (flashlight_is_on())
                    checkActor = 1;
                else if (!(actor->position.v[2] <= 60000.0f))
                    *kind = 6;
                break;
            case 0xff:
                if (!(camera.v[1] <= -700.0f)) {
                    if (*kind == 4 && !(point->v[1] <= -500.0f))
                        point->v[1] = -800.0f;
                } else if (flashlight_is_on()) {
                    checkActor = 1;
                    if ((((short)actor->kind >> 8) == 2 ? checkActor : 0))
                        point->v[1] -= 200.0f;
                } else if (*kind == 4 && !(point->v[1] <= -500.0f)) {
                    point->v[1] = -800.0f;
                }
                break;
            }
            break;
        case 8:
            switch (event) {
            case 0xf1:
                checkActor = 1;
                break;
            }
            break;
        case 9:
            switch (event) {
            case 0xff: case 0x1f: case 0x11: case 0x1e:
                useDefault = 1;
                break;
            case 0xf1:
                if (flashlight_is_on()) {
                    checkActor = 1;
                    if ((((short)actor->kind >> 8) == 2 ? checkActor : 0))
                        shadow_rules_move_point_toward(point, &actor->position, -500.0f);
                }
                break;
            }
            break;
        case 11:
            if (event == 0x1f)
                shadow_rules_set_overhead_light(actor, kind, point, direction, 0);
            break;
        case 13:
            if (event == 0xf1 && flashlight_is_on())
                checkActor = 1;
            break;
        case 14:
            switch (event) {
            case 0x2f:
                if (!(camera.v[1] <= -500.0f))
                    *kind = 2;
                break;
            case 0x34:
                point->v[0] = actor->position.v[0];
                break;
            case 0x53:
                point->v[0] = actor->position.v[0];
                break;
            case 0x44:
                point->v[1] -= 500.0f;
                break;
            case 0xcc:
                *kind = 4;
                set_xyz(point, actor->position.v[0], -1454.0f, -142456.0f);
                if (!(camera.v[1] <= -500.0f))
                    *kind = 6;
                break;
            case 0xcd:
                *kind = 4;
                set_xyz(point, actor->position.v[0], -1454.0f, -102456.0f);
                break;
            case 0xd3:
                set_xyz(point, -99921.0f, -1545.0f, 97706.0f);
                *kind = 4;
                break;
            }
            break;
        case 16:
            switch (event) {
            case 0x1d:
                if (flashlight_is_on()) {
                    if ((actor->kind == 0x100 ? 1 : 0) ||
                        (((short)actor->kind >> 8) == 8 ? 1 : 0)) {
                        if (!(actor->position.v[1] <= -5400.0f))
                            *kind = 6;
                    } else if (actor->kind == 0x101f) {
                        character_get_joint_matrix(&pose, 0x100, 0, 4);
                        point->quad = pose.row[3].quad;
                    }
                } else {
                    set_xyz(point, 20000.0f, -2750.0f, -99423.0f);
                }
                break;
            case 0x1f:
                useDefault = 1;
                break;
            case 0x22:
                if (flashlight_is_on())
                    useDefault = 1;
                break;
            case 0x32:
                *kind = 2;
                break;
            case 0xe1:
                if ((actor->kind == 0x101f || actor->kind == 0x101c) &&
                    point->v[0] < -60500.0f)
                    point->v[0] = -60500.0f;
                break;
            }
            break;
        case 17:
            switch (event) {
            case 0x1f:
                useDefault = 1;
                break;
            case 0x11: case 0x2e: case 0x2f: case 0x31: case 0xe1: case 0xf2: case 0xfd:
                if (flashlight_is_on())
                    checkActor = 1;
                break;
            case 0x12:
                if (flashlight_is_on())
                    useDefault = 1;
                else if (*kind == 4 && !(point->v[1] <= -500.0f))
                    *kind = 6;
                break;
            case 0x13:
                if (actor->kind == 0x100 ? 1 : 0)
                    *kind = 2;
                else if (actor->kind == 0x1043)
                    *kind = 6;
                break;
            case 0x1d:
                if (actor->kind == 0x209)
                    *kind = 6;
                break;
            case 0x1e:
                useDefault = 1;
                break;
            case 0x21:
                if (!(camera.v[0] <= 58000.0f))
                    *kind = 2;
                break;
            case 0x22:
                if (actor->kind == 0x100 || (((short)actor->kind >> 8) == 8 ? 1 : 0))
                    *kind = 2;
                break;
            case 0x3f:
                if (flashlight_is_on())
                    checkActor = 1;
                break;
            case 0xd1:
                if (actor->kind == 0x100)
                    *kind = 6;
                else if (*kind != 0)
                    *kind = 6;
                break;
            case 0xe2:
                if ((actor->kind == 0x100 || (((short)actor->kind >> 8) == 8 ? 1 : 0)) &&
                    flashlight_is_on())
                    *kind = 2;
                if (actor->kind == 0x104) {
                    Matrix playerPose;
                    character_get_joint_matrix(&playerPose, 0x100, 0, 4);
                    point->quad = playerPose.row[3].quad;
                    *kind = 4;
                }
                break;
            case 0xef:
                if (flashlight_is_on())
                    checkActor = 1;
                else if (actor->position.v[1] < -400.0f)
                    set_xyz(point, -59995.0f, -1914.6f, -21606.7f);
                break;
            case 0xf1:
                if (flashlight_is_on()) {
                    checkActor = 1;
                } else if (actor->position.v[2] < 20000.0f) {
                    if (actor->position.v[0] < -20200.0f)
                        set_xyz(point, -21410.0f, -1620.0f, 18600.0f);
                    else if (shadow_rules_value_in_range(actor->position.v[0], -19800.0f, -17500.0f))
                        set_xyz(point, -18610.0f, -1620.0f, 18600.0f);
                    else if (!(actor->position.v[0] <= -17000.0f))
                        set_xyz(point, -15810.0f, -1620.0f, 18600.0f);
                    else
                        *kind = 6;
                } else if (!(actor->position.v[2] <= 20800.0f)) {
                    if (actor->position.v[0] < -20200.0f)
                        set_xyz(point, -21410.0f, -1620.0f, 22200.0f);
                    else if (!(actor->position.v[0] <= -19800.0f))
                        set_xyz(point, -18610.0f, -1620.0f, 22200.0f);
                    else
                        *kind = 6;
                }
                break;
            case 0xf3:
                if (((event_flags_768 >> 31) & 1U) == 0 &&
                    (actor->kind == 0x100 || (((short)actor->kind >> 8) == 8 ? 1 : 0)))
                    *kind = 2;
                break;
            case 0xfe:
                if (flashlight_is_on())
                    checkActor = 1;
                else
                    useDefault = 1;
                break;
            case 0xff:
                if (flashlight_is_on())
                    checkActor = 1;
                else
                    useDefault = 1;
                break;
            }
            break;
        case 19: {
            float upper,lower;
            switch (event) {
            case 0x11:
                if ((((short)actor->kind >> 8) == 2 ? 1 : 0)) {
                    Matrix actorPose;
                    unsigned int flags;
                    character_get_joint_matrix(&actorPose, (short)actor->kind, actor->id, 0);
                    flags = actor->status_flags;
                    if (flags & 2U)
                        goto blocked;
                    if ((flags & 2U) || (flags & 4U) || (flags & 8U) || (flags & 16U) ||
                        !(actorPose.row[3].v[1] <= -100.0f)) {
                    blocked:
                        *kind = 6;
                    } else {
                        useDefault = 1;
                    }
                } else {
                    useDefault = 1;
                }
                break;
            case 0x13:
                if (insideRange(camera.v[1],upper=-1400.0f,-1500.0f))
                    set_xyz(point, 21469.8f, -468.5542f, 98601.0f);
                else
                    set_xyz(point, 20000.0f, -2984.61f, 100000.0f);
                break;
            case 0x1d:
                if (!(camera.v[1] <= -900.0f)) {
                    *kind = 6;
                } else if (actor->position.v[0] < 16000.0f) {
                    if (!(actor->position.v[0] <= 14600.0f) &&
                        (shadow_rules_value_in_range(actor->position.v[2], -100600.0f, -100000.0f) ||
                         insideRange(actor->position.v[2],-97100.0f,lower=-97700.0f))) {
                        set_xy_with_origin_z(point, actor, 15994.5f, -920.0f);
                    } else if (actor->position.v[0] < 14500.0f &&
                               (insideRange(actor->position.v[2],-100000.0f,lower=-100600.0f) ||
                                insideRange(actor->position.v[2],-97100.0f,lower=-97700.0f))) {
                        set_xy_with_origin_z(point, actor, 13194.5f, -920.0f);
                    } else {
                        useDefault = 1;
                    }
                } else {
                    useDefault = 1;
                }
                break;
            case 0x1e:
                point->v[1] -= 100.0f;
                break;
            case 0x1f:
                if (!(actor->kind == 0x100 ? 1 : 0) &&
                    !(((short)actor->kind >> 8) == 8 ? 1 : 0))
                    *kind = 6;
                break;
            case 0x21:
                if (flashlight_is_on())
                    checkActor = 1;
                break;
            case 0x31:
                useDefault = 1;
                break;
            case 0x3f:
                if (actor->kind == 0x205)
                    *kind = 6;
                else
                    useDefault = 1;
                break;
            case 0xd1:
                if ((actor->kind == 0x100 ? 1 : 0) ||
                    (((short)actor->kind >> 8) == 8 ? 1 : 0)) {
                    if (shadow_rules_value_in_range(actor->position.v[0], -100500.0f, -99900.0f)) {
                        point->v[0] = actor->position.v[0];
                        *kind = 4;
                    } else {
                        *kind = 2;
                    }
                } else if (actor->kind == 0x101f) {
                    *kind = 6;
                }
                break;
            case 0xe1:
                if (actor->position.v[0] < -62500.0f &&
                    insideRange(actor->position.v[2],upper=23900.0f,23200.0f))
                    break;
                if (!flashlight_is_on())
                    *kind = 6;
                else
                    checkActor = 1;
                break;
            case 0xe2:
                if (camera.v[1] < -1600.0f) {
                    set_xyz(point, -61085.01f, -967.1118f, -61404.98f);
                    *kind = 4;
                } else if (!(actor->position.v[0] <= -59000.0f) &&
                           shadow_rules_value_in_range(actor->position.v[2], 58000.0f, 58700.0f)) {
                    set_xyz(point, -59500.0f, -877.1118f, 58425.0f);
                    *kind = 4;
                } else if (!flashlight_is_on()) {
                    *kind = 6;
                } else {
                    checkActor = 1;
                }
                break;
            case 0xef:
                if (shadow_rules_value_in_range(actor->position.v[2], -15900.0f, -15300.0f)) {
                    set_xyz(point, -62400.0f, -800.0f, -15600.0f);
                    *kind = 4;
                } else if (!flashlight_is_on()) {
                    *kind = 6;
                } else {
                    checkActor = 1;
                }
                break;
            case 0xf1:
                checkActor = 1;
                break;
            case 0xfd:
                useDefault = 1;
                break;
            case 0xfe:
                if ((actor->kind == 0x100 ? 1 : 0) ||
                    (((short)actor->kind >> 8) == 8 ? 1 : 0)) {
                    if (!(actor->position.v[2] <= -59000.0f) &&
                        shadow_rules_value_in_range(actor->position.v[0],-22400.0f,-19600.0f)) {
                        point->v[0] = actor->position.v[0];
                    } else if (insideRange(actor->position.v[2],upper=-61300.0f,-62000.0f)) {
                        set_xy_with_origin_z(point, actor, -24000.0f, -900.0f);
                    } else {
                        useDefault = 1;
                    }
                } else if (actor->kind == 0x203 || actor->kind == 0x101f) {
                    *kind = 6;
                }
                break;
            case 0xff:
                if ((actor->kind == 0x100 ? 1 : 0) ||
                    (((short)actor->kind >> 8) == 8 ? 1 : 0)) {
                    if (!(actor->position.v[2] <= -19200.0f) &&
                        insideRange(actor->position.v[0],upper=-18200.0f,-21000.0f)) {
                        point->v[0] = actor->position.v[0];
                    } else if (actor->position.v[0] < -21000.0f &&
                               shadow_rules_value_in_range(actor->position.v[2], -21900.0f, -21300.0f)) {
                        set_xy_with_origin_z(point, actor, -22400.0f, -800.0f);
                    } else {
                        useDefault = 1;
                    }
                }
                break;
            }
            break;
        }
        case 20:
            switch (event) {
            case 0x11:
                point->v[1] -= 300.0f;
                break;
            }
            break;
        }
    }

    if (useDefault)
        shadow_rules_set_overhead_light(actor, kind, point, direction, 0);
    if (checkActor && flashlight_is_on()) {
        unsigned short id = actor->kind;
        if (id == 0x100 ? 1 : 0)
            *kind = 2;
        else if ((((short)id >> 8) == 2 ? 1 : 0) && *kind == 4)
            *kind = 6;
    }
    if (*kind == 2 && (((short)actor->kind >> 8) == 2 ? 1 : 0))
        *kind = 6;

    if (separateMode)
        shadow_rules_death_scene_stub(point, kind, sequence, event);
    point->v[3] = 1.0f;
    direction->v[3] = 0.0f;
}

/* Signature provisional. */ void shadow_rules_death_scene_stub(Vector *unused1, short *unused2, int unused3, int unused4) {  }

void shadow_rules_apply_cutscene_character(Actor *actor, int event)
{
    int mode;
    int result;
    int id;
    float timer, tick;
    Parameters settings;
    timer = cutscene_get_frame();
    if (timer == 0.0f) timer = cutscene_stream_get_frame();
    settings = shadow_cutscene_character_color_initial;
    mode = game_data_get_costume();
    game_data_is_extra_available(10);
    if (mode > 3) mode = 4;
    tick = cutscene_get_frame();
    if (tick == 0.0f) tick = cutscene_stream_get_frame();
    shadow_cutscene_frame = tick;
    shadow_get_color(&settings);
    switch (event) {
    case 1:
        result = shadow_rules_frame_in_range(0x24b,0x417);
        if (result != 0) {
            settings.part[3] = 0x1e;
        }
        else {
            settings.part[3] = 0x3c;
        }
        shadow_hide_parts_begin(0x100,0);
        shadow_hide_part(actor->id,0,0x1a);
        shadow_hide_part(actor->id,0,0x25);
        shadow_hide_part(actor->id,0,0x27);
        if (timer > 1047.0f) {
            shadow_hide_part(actor->id,0,4);
        }
        break;
    case 3:
        result = shadow_rules_frame_in_range(0x153,0x40b);
        if (result != 0) {
            shadow_hide_parts_begin(0x100,0);
            shadow_hide_part(0x100,0,0);
            shadow_hide_part(0x100,0,1);
            shadow_hide_part(0x100,0,3);
            shadow_hide_part(0x100,0,5);
            shadow_hide_part(0x100,0,10);
            shadow_hide_part(0x100,0,0xe);
            shadow_hide_part(0x100,0,0x15);
            shadow_hide_part(0x100,0,0x1b);
        }
        else {
            if (timer > 1349.0f) {
                shadow_hide_parts_begin(0x100,0);
                shadow_hide_part(0x100,0,3);
                shadow_hide_part(0x100,0,5);
                shadow_hide_part(0x100,0,10);
                shadow_hide_part(0x100,0,0xe);
                shadow_hide_part(0x100,0,0x15);
                shadow_hide_part(0x100,0,0x1b);
            }
        }
        break;
    case 4:
        settings.part[3] = 0x1e;
        if (actor->id == 0x100) {
            shadow_hide_parts_begin(0x100,0);
            result = shadow_rules_frame_in_range(0x16d,0x291);
            if (result != 0) {
                shadow_hide_player_parts_c();
            }
            result = shadow_rules_frame_in_range(0x286,0x581);
            if (result != 0) {
                result = shadow_is_costume_1_or_2(mode);
                if (result != 0) {
                    shadow_hide_part(actor->id,0,1);
                }
            }
            else {
                result = shadow_rules_frame_in_range(0x736,0xba8);
                if (result != 0) {
                    shadow_hide_part(actor->id,0,4);
                }
            }
            result = shadow_rules_frame_in_range(0x16d,0x291);
            if ((result != 0) || (result = shadow_rules_frame_in_range(0x5b2,0x63f), result != 0)) {
                shadow_hide_player_parts_a();
            }
            result = shadow_rules_frame_in_range(0x85c,0x883);
            if ((result != 0) || (result = shadow_rules_frame_in_range(0xcd0,0xe04), result != 0)) {
                shadow_hide_player_parts_b();
            }
            if (mode == 4) {
                result = shadow_rules_frame_in_range(0x16d,0x291);
                if (result != 0) {
                    shadow_hide_player_parts_b();
                    shadow_hide_part(0x100,0,4);
                }
                else {
                    result = shadow_rules_frame_in_range(0x2db,0x31e);
                    if (result != 0) {
                        shadow_hide_part(0x100,0,0x27);
                    }
                    else {
                        result = shadow_rules_frame_in_range(0xc64,0xccc);
                        if (result != 0) {
                            shadow_hide_player_parts_a();
                        }
                    }
                }
            }
        }
        else if ((actor->id == 0x101) &&
                        (result = shadow_rules_frame_in_range(0x86,299), result != 0)) {
            shadow_hide_parts_begin(0x101,0);
            shadow_hide_part(actor->id,0,1);
            shadow_hide_part(actor->id,0,5);
            shadow_hide_part(actor->id,0,8);
            shadow_hide_part(actor->id,0,0x1a);
            shadow_hide_part(actor->id,0,0x32);
            shadow_hide_part(actor->id,0,0x34);
            shadow_hide_part(actor->id,0,0x38);
            shadow_hide_part(actor->id,0,0x39);
            shadow_hide_part(actor->id,0,0x3c);
            shadow_hide_part(actor->id,0,0x3f);
        }
        break;
    case 5:
        settings.part[3] = 0x32;
        if (actor->id == 0x100) {
            shadow_hide_parts_begin(0x100,0);
            result = shadow_rules_frame_in_range(0x4bb,0x513);
            if (result != 0) {
                shadow_hide_part(0x100,0,9);
                shadow_hide_part(0x100,0,0x12);
                shadow_hide_player_parts_b();
                shadow_hide_player_parts_c();
                if ((mode == 4) || (mode == 3)) {
                    shadow_hide_part(0x100,0,6);
                }
            }
            else {
                result = shadow_rules_frame_in_range(0x513,0x5aa);
                if (result != 0) {
                    shadow_hide_part(0x100,0,9);
                    shadow_hide_part(0x100,0,6);
                    shadow_hide_part(0x100,0,4);
                    shadow_hide_part(0x100,0,0);
                }
                else {
                    result = shadow_rules_frame_in_range(0x60d,0x692);
                    if (result != 0) {
                        shadow_hide_player_parts_b();
                        shadow_hide_player_parts_c();
                    }
                    else {
                        result = shadow_rules_frame_in_range(0x693,0x745);
                        if (result != 0) {
                            shadow_hide_part(0x100,0,9);
                            shadow_hide_part(0x100,0,6);
                            shadow_hide_part(0x100,0,4);
                            shadow_hide_part(0x100,0,0);
                            shadow_hide_player_parts_b();
                            shadow_hide_player_parts_c();
                        }
                        else {
                            if (timer > 1880.0f) {
                                shadow_hide_player_parts_a();
                            }
                        }
                    }
                }
            }
        }
        else if ((actor->id == 0x202) &&
                        (result = shadow_rules_frame_in_range(0x2df,0x323), result != 0)) {
            shadow_hide_parts_begin(0x202,0);
            shadow_hide_part(0x202,0,0xc);
            shadow_hide_part(0x202,0,0xe);
            shadow_hide_part(0x202,0,0x10);
        }
        break;
    case 7:
        settings.part[3] = 0x1e;
        shadow_hide_parts_begin(0x100,0);
        shadow_hide_part(0x100,0,9);
        if (actor->id == 0x100) {
            result = shadow_rules_frame_in_range(0x7c5,0x9ab);
            if (result != 0) {
                shadow_hide_player_parts_b();
                shadow_hide_player_parts_c();
            }
            result = shadow_is_costume_1_or_2(mode);
            if ((result == 0) && (result = shadow_rules_frame_in_range(0x9bf,0xb0f), result != 0)) {
                shadow_hide_player_parts_b();
                shadow_hide_player_parts_c();
                shadow_hide_part(0x100,0,6);
            }
        }
        else if ((actor->id == 0x102) &&
                        (result = shadow_rules_frame_in_range(0x72a,0x7c5), result != 0)) {
            shadow_hide_parts_begin(0x102,0);
            shadow_hide_part(0x102,0,7);
        }
        break;
    case 8:
        if ((actor->id == 0x100) &&
              (result = shadow_rules_frame_in_range(0x16e,0x1ef), result != 0)) {
            shadow_hide_player_parts_c();
        }
        break;
    case 0xc:
        settings.part[3] = 0x28;
        break;
    case 0xd:
        settings.part[3] = 0x28;
        shadow_hide_parts_begin(0x100,0);
        shadow_hide_part(0x100,0,9);
        shadow_hide_part(0x100,0,6);
        if (timer > 434.0f) {
            shadow_hide_part(0x100,0,0x12);
            shadow_hide_player_parts_c();
        }
        break;
    case 0xe:
        result = shadow_rules_frame_in_range(0x71b,0x973);
        if (result != 0) {
            settings.part[3] = 0x32;
            result = shadow_is_costume_1_or_2(mode);
            if (result == 0) {
                settings.part[3] = 0x28;
            }
        }
        else {
            result = shadow_rules_frame_in_range(0xa4a,3000);
            if (result != 0) {
                settings.part[3] = 0x32;
            }
            else {
                result = shadow_rules_frame_in_range(3000,0xc9e);
                if (result != 0) {
                    settings.part[3] = 0x32 - ((int)timer + -3000);
                }
                else {
                    settings.part[3] = 0x28;
                }
            }
        }
        if (settings.part[3] == 0) {
            settings.part[3] = 0;
        }
        if (actor->id == 0x100) {
            shadow_hide_parts_begin(0x100,0);
            result = shadow_rules_frame_in_range(0x71b,0x991);
            if (result != 0) {
                shadow_hide_part(0x100,0,9);
            }
            else {
                result = shadow_rules_frame_in_range(0xa4a,0xe6b);
                if (result != 0) {
                    shadow_hide_part(0x100,0,9);
                    shadow_hide_player_parts_b();
                    shadow_hide_player_parts_c();
                    if (timer > 3231.0f) {
                        shadow_hide_part(0x100,0,0x12);
                        shadow_hide_part(0x100,0,6);
                    }
                }
            }
            result = shadow_is_costume_1_or_2(mode);
            if (result == 0) {
                result = shadow_rules_frame_in_range(0x71b,0x973);
                if (result != 0) {
                    shadow_hide_part(0x100,0,4);
                }
                if ((mode == 4) && (result = shadow_rules_frame_in_range(0xa4a,0xc9f), result != 0)) {
                    shadow_hide_part(0x100,0,6);
                }
            }
        }
        else {
            shadow_hide_parts_begin(0x101,0);
            result = shadow_rules_frame_in_range(0x973,0xa59);
            if (result != 0) {
                shadow_hide_part(0x101,0,0x3c);
            }
        }
        break;
    case 0x16:
        break;
    case 0x1b:
        if (timer <= 291.0f) {
            settings.part[3] = 0x46;
        }
        else if (timer > 749.0f) {
            settings.part[3] = 0x50;
        }
        else {
            settings.part[3] = 0x28;
        }
        break;
    case 0x1e:
        if (timer < 284.0f) {
            settings.part[3] = 0x50;
        }
        else {
            settings.part[3] = 0x28;
        }
        if (timer >= 284.0f) {
            shadow_hide_player_parts_a();
            shadow_hide_player_parts_b();
            shadow_hide_player_parts_c();
        }
        if ((mode == 4) && (timer > 603.0f)) {
            shadow_hide_part(0x100,0,4);
        }
        break;
    case 0x1f:
        settings.part[3] = 0x1e;
        result = shadow_rules_frame_in_range(0x739,0x1026);
        if (result != 0) {
            settings.part[3] = 0x32;
        }
        if ((timer > 4570.0f) && (settings.part[3] = 0x1e - (int)(timer - 4570.0f), settings.part[3] == 0)) {
            settings.part[3] = 0;
        }
        if ((actor->id == 0x100) && (timer > 4254.0f)) {
            shadow_hide_player_parts_b();
            shadow_hide_part(0x100,0,4);
            result = shadow_is_costume_1_or_2(mode);
            if (result == 0) {
                shadow_hide_player_parts_a();
            }
        }
        break;
    case 0x22:
        settings.part[3] = 0x32;
        break;
    case 0x23:
        settings.part[3] = 0x3c;
        result = shadow_rules_frame_in_range(0x528,0x9b8);
        if (result != 0) {
            shadow_hide_player_parts_a();
        }
        else {
            if (timer > 2586.0f) {
                shadow_hide_player_parts_a();
                shadow_hide_player_parts_b();
                shadow_hide_player_parts_c();
                shadow_hide_part(0x100,0,4);
                shadow_hide_part(0x100,0,0);
                shadow_hide_part(0x100,0,1);
            }
        }
        if ((mode == 3) && (result = shadow_rules_frame_in_range(0x4d7,0x528), result != 0)) {
            shadow_hide_player_parts_a();
        }
        break;
    case 0x24:
        result = shadow_rules_frame_in_range(0xc5,0x2f0);
        if (result != 0) {
            settings.part[3] = 0x32;
        }
        else {
            result = shadow_rules_frame_in_range(0xa47,0xa72);
            if (result != 0) {
                settings.part[3] = 0x37;
                actor->distance = 30.0f;
            }
            else {
                settings.part[3] = 0x50;
            }
        }
        if (actor->id == 0x100) {
            result = shadow_rules_frame_in_range(0x30,0x82);
            if (result != 0) {
                shadow_hide_parts_begin(0x100,0);
                shadow_hide_part(0x100,0,9);
            }
            else {
                result = shadow_rules_frame_in_range(0xc5,0x2f0);
                if (result != 0) {
                    shadow_hide_player_parts_a();
                    shadow_hide_player_parts_b();
                    shadow_hide_player_parts_c();
                    shadow_hide_part(0x100,0,4);
                    shadow_hide_part(0x100,0,1);
                    shadow_hide_part(0x100,0,0);
                    shadow_hide_part(0x100,0,3);
                    shadow_hide_part(0x100,0,5);
                }
                else {
                    result = shadow_rules_frame_in_range(0x72a,0x7c6);
                    if (result != 0) {
                        shadow_hide_parts_begin(0x100,0);
                        shadow_hide_part(0x100,0,0x29);
                    }
                }
            }
        }
        else if (actor->id == 0x211) {
            shadow_hide_parts_begin(0x211,0);
            shadow_hide_part(0x211,0,6);
            shadow_hide_part(0x211,0,9);
        }
        break;
    case 0x25:
        settings.part[3] = 0x32;
        if (actor->id == 0x101) {
            shadow_hide_parts_begin(0x101,0);
            result = shadow_rules_frame_in_range(0xed,0x1f2);
            if (result != 0) {
                shadow_hide_part(0x101,0,0x1a);
                shadow_hide_part(0x101,0,8);
                shadow_hide_part(0x101,0,5);
            }
            else {
                result = shadow_rules_frame_in_range(0x332,0x400);
                if (result != 0) {
                    shadow_hide_part(0x101,0,0x32);
                }
            }
        }
        else if (timer < 226.0f) {
            shadow_hide_parts_begin(0x100,0);
            shadow_hide_part(0x100,0,1);
            shadow_hide_part(0x100,0,3);
            shadow_hide_part(0x100,0,5);
            shadow_hide_part(0x100,0,10);
            shadow_hide_part(0x100,0,0xe);
            shadow_hide_part(0x100,0,0x15);
            shadow_hide_part(0x100,0,0x1b);
        }
        break;
    case 0x26:
        result = shadow_rules_frame_in_range(0x473,0x7ad);
        if (result != 0) {
            tick = 0.33333334f * (timer - 1540.0f);
            if (tick < 0.0f) tick = 0.0f;
            else if (tick > 40.0f) tick = 40.0f;
            settings.part[3] = (unsigned)tick;
        }
        else {
            settings.part[3] = 0x28;
        }
        if (actor->id == 0x100) {
            shadow_hide_parts_begin(0x100,0);
            result = shadow_rules_frame_in_range(0x5f5,0x7ad);
            if (result == 0) {
                shadow_hide_part(0x100,0,9);
                result = shadow_rules_frame_in_range(0x473,0x7ad);
                if (result != 0) {
                    shadow_hide_part(0x100,0,0x12);
                    shadow_hide_part(0x100,0,6);
                }
            }
            result = shadow_rules_frame_in_range(0x29c,0x473);
            if (result != 0) {
                shadow_hide_part(0x100,0,0x20);
            }
        }
        break;
    case 0x27:
        settings.part[3] = 0x32;
        if (actor->id == 0x100) {
            if (timer <= 95.0f) {
                actor->distance = 2000.0f;
            }
            result = shadow_rules_frame_in_range(0x1a3,0x44c);
            if (result != 0) {
                shadow_hide_player_parts_a();
                shadow_hide_player_parts_b();
                shadow_hide_player_parts_c();
                shadow_hide_part(0x100,0,4);
                shadow_hide_part(0x100,0,0);
                shadow_hide_part(0x100,0,1);
                shadow_hide_part(0x100,0,3);
                shadow_hide_part(0x100,0,5);
            }
        }
        else if ((actor->id == 0x101) &&
                        (result = shadow_rules_frame_in_range(0x152,0x18d), result != 0)) {
            shadow_hide_parts_begin(0x101,0);
            shadow_hide_part(0x101,0,0x3f);
            shadow_hide_part(0x101,0,0x39);
            shadow_hide_part(0x101,0,0x34);
        }
        break;
    case 0x29:
        settings.part[3] = 0x32;
        if (actor->id == 0x100) {
            shadow_hide_parts_begin(0x100,0);
            result = shadow_rules_frame_in_range(0x202,0x343);
            if ((result != 0) || (timer > 1901.0f)) {
                shadow_hide_part(0x100,0,9);
                shadow_hide_part(0x100,0,0x12);
            }
            if (timer < 515.0f) {
                shadow_hide_part(0x100,0,0x20);
            }
        }
        break;
    case 0x2b:
        shadow_hide_parts_begin(0x100,0);
        shadow_hide_player_parts_c();
        result = shadow_rules_frame_in_range(0x397,0x5e0);
        if (result == 0) {
            shadow_hide_player_parts_a();
        }
        result = shadow_rules_frame_in_range(0xba4,0xd0d);
        if (result != 0) {
            shadow_hide_part(0x100,0,4);
            shadow_hide_part(0x100,0,0);
            shadow_hide_part(0x100,0,1);
            shadow_hide_part(0x100,0,0x26);
            shadow_hide_part(0x100,0,0x29);
        }
        else {
            if (timer > 5289.0f) {
                shadow_hide_part(0x100,0,0x1a);
            }
        }
        break;
    case 0x2c:
        settings.part[3] = 0x32;
        shadow_hide_player_parts_b();
        shadow_hide_player_parts_c();
        shadow_hide_part(0x100,0,9);
        result = shadow_is_costume_1_or_2(mode);
        if (result == 0) {
            shadow_hide_part(0x100,0,6);
        }
        break;
    case 0x2e:
        if (timer <= 490.0f) {
            settings.part[3] = 0x50;
        }
        else {
            result = shadow_rules_frame_in_range(0x1ea,599);
            if (result != 0) {
                settings.part[3] = 0x32 - ((unsigned)timer - 0x1ea);
            }
            else {
                result = shadow_rules_frame_in_range(0xee2,0x100e);
                if (result != 0) {
                    settings.part[3] = 0x32 - ((unsigned)timer - 0xee2);
                }
                else {
                    settings.part[3] = 0x32;
                }
            }
        }
        shadow_hide_parts_begin(0x100,0);
        if (timer <= 919.0f) {
            shadow_hide_part(0x100,0,999);
        }
        shadow_hide_part(0x100,0,9);
        result = shadow_rules_frame_in_range(0x989,0xa48);
        if (result != 0) {
            shadow_hide_part(0x100,0,4);
        }
        else {
            result = shadow_rules_frame_in_range(0xd4c,0x1102);
            if (result != 0) {
                shadow_hide_part(0x100,0,4);
                shadow_hide_part(0x100,0,0);
                shadow_hide_part(0x100,0,1);
                shadow_hide_player_parts_b();
                shadow_hide_player_parts_c();
            }
        }
        if (timer > 4953.0f) {
            shadow_hide_player_parts_b();
        }
        break;
    case 0x2f:
        result = shadow_rules_frame_in_range(0x3cb,0x418);
        if (result != 0) {
            shadow_hide_player_parts_a();
        }
        else {
            if (timer > 1239.0f) {
                shadow_hide_player_parts_a();
                shadow_hide_player_parts_c();
                shadow_hide_part(0x100,0,4);
                shadow_hide_part(0x100,0,0);
            }
        }
        break;
    case 0x30:
        settings.part[3] = 0x32;
        if (actor->id == 0x103) {
            shadow_hide_parts_begin(0x103,0);
            result = shadow_rules_frame_in_range(0x113,0x276);
            if (result != 0) {
                shadow_hide_part(0x103,0,0x1e);
                shadow_hide_part(0x103,0,0x23);
                shadow_hide_part(0x103,0,0x27);
                shadow_hide_part(0x103,0,0x1c);
                shadow_hide_part(0x103,0,0x22);
                shadow_hide_part(0x103,0,0x25);
            }
            else {
                result = shadow_rules_frame_in_range(700,0x3a2);
                if (result != 0) {
                    shadow_hide_part(0x103,0,0x25);
                }
                else {
                    if (timer > 1684.0f) {
                        shadow_hide_part(0x103,0,0x1e);
                        shadow_hide_part(0x103,0,0x23);
                        shadow_hide_part(0x103,0,0x27);
                        shadow_hide_part(0x103,0,0xf);
                        shadow_hide_part(0x103,0,8);
                    }
                }
            }
            result = shadow_rules_frame_in_range(0x113,0x407);
            if (result != 0) {
                shadow_hide_part(0x103,0,0xf);
                shadow_hide_part(0x103,0,8);
            }
        }
        break;
    case 0x31:
        result = shadow_rules_frame_in_range(0x1c5,0x2e2);
        if ((result != 0) || (timer > 2084.0f)) {
            settings.part[3] = 0x1e;
        }
        else {
            settings.part[3] = 0x2d;
        }
        if ((actor->id == 0x100) && (result = shadow_rules_frame_in_range(0xbd,0x109), result != 0))
        {
            shadow_hide_player_parts_a();
        }
        break;
    case 0x32:
        if (timer <= 1032.0f) {
            settings.part[3] = 0x32;
        }
        else {
            result = shadow_rules_frame_in_range(0x408,0x470);
            if (result != 0) {
                settings.part[3] = 0x1e;
            }
            else {
                if (timer > 1136.0f) {
                    settings.part[3] = 0x50;
                }
                else {
                    settings.part[3] = 0x3c;
                }
            }
        }
        break;
    case 0x34:
        if ((actor->id == 0x101) && (timer <= 344.0f)) {
            shadow_hide_parts_begin(0x101,0);
            shadow_hide_part(0x101,0,1);
            shadow_hide_part(0x101,0,3);
            shadow_hide_part(0x101,0,4);
            shadow_hide_part(0x101,0,5);
            shadow_hide_part(0x101,0,8);
            shadow_hide_part(0x101,0,0x1a);
            shadow_hide_part(0x101,0,0x32);
            shadow_hide_part(0x101,0,0x34);
            shadow_hide_part(0x101,0,0x38);
            shadow_hide_part(0x101,0,0x39);
            shadow_hide_part(0x101,0,0x3c);
            shadow_hide_part(0x101,0,0x3f);
        }
        break;
    case 0x3e:
        result = shadow_rules_frame_in_range(0xc70,0xd33);
        if (result || shadow_rules_frame_in_range(0xaef,0xb83)) {
            settings.part[3] = 0x23;
        }
        else {
            settings.part[3] = 0x32;
        }
        if (actor->id == 0x100) {
            if (timer <= 3379.0f) {
                actor->distance = 1500.0f;
            }
            shadow_hide_parts_begin(0x100,0);
            shadow_hide_part(0x100,0,9);
            if (timer <= 381.0f) {
                shadow_hide_part(0x100,0,6);
                shadow_hide_part(0x100,0,0x12);
            }
            else {
                result = shadow_rules_frame_in_range(0x2c5,0x4ff);
                if (result != 0) {
                    shadow_hide_part(0x100,0,0x20);
                    shadow_hide_part(0x100,0,0x26);
                    shadow_hide_part(0x100,0,0x29);
                }
                else {
                    result = shadow_rules_frame_in_range(0x83d,0x901);
                    if (result != 0) {
                        shadow_hide_part(0x100,0,6);
                        shadow_hide_part(0x100,0,0x12);
                    }
                }
            }
        }
        else {
            result = shadow_rules_frame_in_range(0x8f1,0xb03);
            if (result != 0) {
                shadow_hide_parts_begin(0x104,0);
                shadow_hide_part(0x104,0,0x10);
            }
        }
        break;
    case 0x3f:
        settings.part[3] = 0x32;
        if (actor->id == 0x100) result = 1;
        else result = 0;
        if (result && (result = shadow_rules_frame_in_range(0xec,0x40f), result != 0))
        {
            shadow_hide_player_parts_a();
            shadow_hide_player_parts_b();
            shadow_hide_player_parts_c();
            shadow_hide_part(0x100,0,4);
            shadow_hide_part(0x100,0,0);
            shadow_hide_part(0x100,0,1);
            shadow_hide_part(0x100,0,3);
            shadow_hide_part(0x100,0,5);
        }
        break;
    case 0x42:
        shadow_character_add_flags((short *)actor,1);
        settings.part[3] = 0x28;
        break;
    case 0x46:
        if (timer <= 472.0f) {
            settings.part[3] = 0x1e;
        }
        else {
            result = shadow_rules_frame_in_range(0x789,0xb5d);
            if (result != 0) {
                settings.part[3] = 0x1e;
            }
            else {
                result = shadow_rules_frame_in_range(0xea5,0x1021);
                if (result != 0) {
                    settings.part[3] = 0x1e;
                }
                else {
                    result = shadow_rules_frame_in_range(0x156c,0x15a3);
                    if (result != 0) {
                        settings.part[3] = 0x1e;
                    }
                    else {
                        result = shadow_rules_frame_in_range(0x184f,0x18d1);
                        if (result != 0) {
                            settings.part[3] = 0x1e;
                        }
                        else {
                            if (timer > 6769.0f) {
                                settings.part[3] = 0x1e;
                            }
                            else {
                                settings.part[3] = 0x32;
                            }
                        }
                    }
                }
            }
        }
        if (actor->id == 0x100) {
            shadow_hide_parts_begin(0x100,0);
            shadow_hide_part(0x100,0,9);
            shadow_hide_part(0x100,0,0x12);
            shadow_hide_part(0x100,0,6);
            result = shadow_rules_frame_in_range(0x18d0,0x192a);
            if (result != 0) {
                shadow_hide_part(0x100,0,0x20);
                shadow_hide_part(0x100,0,0x26);
                shadow_hide_part(0x100,0,0x29);
            }
        }
        else if (actor->id == 0x103) {
            shadow_hide_parts_begin(0x103,0);
            result = shadow_rules_frame_in_range(0x968,0x975);
            if (result != 0) {
                shadow_hide_part(0x103,0,0x27);
            }
            else {
                result = shadow_rules_frame_in_range(0x1021,0x144f);
                if (result != 0) {
                    shadow_hide_part(0x103,0,8);
                    shadow_hide_part(0x103,0,0xf);
                    result = shadow_rules_frame_in_range(0x12c1,0x13c3);
                    if ((result != 0) || (shadow_cutscene_frame <= 4593.0f)) {
                        shadow_hide_part(0x103,0,0x1e);
                        shadow_hide_part(0x103,0,0x23);
                        shadow_hide_part(0x103,0,0x27);
                    }
                }
                else {
                    result = shadow_rules_frame_in_range(0x14a4,0x156c);
                    if (result != 0) {
                        shadow_hide_part(0x103,0,8);
                        shadow_hide_part(0x103,0,0xf);
                    }
                }
            }
        }
        break;
    case 0x48:
        result = shadow_rules_frame_in_range(0x2507,0x27f0);
        if (result != 0) {
            settings.part[3] = 0x28;
        }
        else {
            result = shadow_rules_frame_in_range(0x42d,0x6ad);
            if (result != 0) {
                settings.part[3] = 0x28;
            }
            else {
                result = shadow_rules_frame_in_range(0xd5b,0xe69);
                if (result != 0) {
                    settings.part[3] = 0x28;
                }
                else {
                    result = shadow_rules_frame_in_range(0x161b,0x16c0);
                    if (result != 0) {
                        settings.part[3] = 0x28;
                    }
                    else {
                        settings.part[3] = 0x3c;
                    }
                }
            }
        }
        result = shadow_rules_frame_in_range(0x11e4,0x16a7);
        if (result != 0) {
            shadow_character_disable_near_cap((short *)actor);
        }
        id = actor->id;
        if (id == 0x100) {
            result = shadow_rules_frame_in_range(0x11f7,0x16c0);
            if (result != 0) {
                shadow_hide_player_parts_a();
                if (timer < 5660.0f) {
                    shadow_hide_player_parts_b();
                    shadow_hide_part(0x100,0,4);
                    shadow_hide_part(0x100,0,0);
                    shadow_hide_part(0x100,0,1);
                }
                actor->distance = 1000.0f;
            }
            else {
                result = shadow_rules_frame_in_range(0x2397,0x2403);
                if (result != 0) {
                    shadow_hide_player_parts_c();
                    result = shadow_is_costume_1_or_2(mode);
                    if (result == 0) {
                        shadow_hide_part(0x100,0,9);
                    }
                }
                else {
                    result = shadow_rules_frame_in_range(0x2c97,0x2d45);
                    if (result != 0) {
                        shadow_hide_parts_begin(0x100,0);
                        shadow_hide_part(0x100,0,0);
                    }
                    else {
                        result = shadow_rules_frame_in_range(0x2d45,0x3013);
                        if (result != 0) {
                            shadow_hide_player_parts_a();
                            shadow_hide_player_parts_b();
                            shadow_hide_player_parts_c();
                            shadow_hide_part(0x100,0,4);
                            shadow_hide_part(0x100,0,0);
                            shadow_hide_part(0x100,0,1);
                            if (mode == 3) {
                                shadow_hide_part(0x100,0,3);
                                shadow_hide_part(0x100,0,5);
                            }
                            actor->distance = 200.0f;
                        }
                        else {
                            if (timer > 12509.0f) {
                                shadow_hide_parts_begin(0x100,0);
                                shadow_hide_part(0x100,0,9);
                            }
                        }
                    }
                }
            }
        }
        else if (id == 0x103) {
            shadow_hide_parts_begin(0x103,0);
            result = shadow_rules_frame_in_range(0x285,0x34c);
            if (result != 0) {
                shadow_hide_part(0x103,0,0x22);
                shadow_hide_part(0x103,0,0x25);
            }
            else {
                result = shadow_rules_frame_in_range(0x3d3,0x42d);
                if (result != 0) {
                    shadow_hide_part(0x103,0,0x27);
                }
                else {
                    result = shadow_rules_frame_in_range(0x42d,0x4fe);
                    if (result != 0) {
                        shadow_hide_part(0x103,0,0x1c);
                        shadow_hide_part(0x103,0,0x22);
                        shadow_hide_part(0x103,0,0x25);
                        if (timer <= 1172.0f) {
                            shadow_hide_part(0x103,0,0x1e);
                            shadow_hide_part(0x103,0,0x23);
                            shadow_hide_part(0x103,0,0x27);
                        }
                        else if (timer > 1221.0f) {
                            shadow_hide_part(0x103,0,0x1e);
                            shadow_hide_part(0x103,0,0x23);
                            shadow_hide_part(0x103,0,0x27);
                        }
                    }
                    else {
                        result = shadow_rules_frame_in_range(0x57a,0x6bc);
                        if (result != 0) {
                            shadow_hide_part(0x103,0,0x1c);
                            shadow_hide_part(0x103,0,0x22);
                            shadow_hide_part(0x103,0,0x25);
                        }
                        else {
                            result = shadow_rules_frame_in_range(0x7c6,0x7f4);
                            if (result != 0) {
                                shadow_hide_part(0x103,0,0x1e);
                                shadow_hide_part(0x103,0,0x23);
                                shadow_hide_part(0x103,0,0x27);
                            }
                            else {
                                result = shadow_rules_frame_in_range(0x851,0x94b);
                                if (result != 0) {
                                    shadow_hide_part(0x103,0,0x1e);
                                    shadow_hide_part(0x103,0,0x23);
                                    shadow_hide_part(0x103,0,0x27);
                                    shadow_hide_part(0x103,0,0x1c);
                                    shadow_hide_part(0x103,0,0x22);
                                    shadow_hide_part(0x103,0,0x25);
                                }
                                else {
                                    result = shadow_rules_frame_in_range(0xc74,0xd1f);
                                    if (result != 0) {
                                        shadow_hide_part(0x103,0,0xf);
                                        shadow_hide_part(0x103,0,8);
                                    }
                                    else {
                                        result = shadow_rules_frame_in_range(0xd5b,0x112f);
                                        if (result != 0) {
                                            shadow_hide_part(0x103,0,0xf);
                                            shadow_hide_part(0x103,0,8);
                                            shadow_hide_part(0x103,0,0x27);
                                        }
                                        else {
                                            result = shadow_rules_frame_in_range(0x11f6,0x161c);
                                            if (result != 0) {
                                                actor->distance = 200.0f;
                                                shadow_hide_part(0x103,0,0x1e);
                                                shadow_hide_part(0x103,0,0x23);
                                                shadow_hide_part(0x103,0,0x27);
                                                shadow_hide_part(0x103,0,4);
                                                shadow_hide_part(0x103,0,0xd);
                                                shadow_hide_part(0x103,0,0x12);
                                            }
                                            else {
                                                result = shadow_rules_frame_in_range(0x2165,0x2a2f);
                                                if (result != 0) {
                                                    actor->distance = 200.0f;
                                                }
                                                else {
                                                    if (timer > 10800.0f) {
                                                        actor->distance = 200.0f;
                                                        shadow_hide_part(0x103,0,0);
                                                        shadow_hide_part(0x103,0,1);
                                                        shadow_hide_part(0x103,0,3);
                                                        shadow_hide_part(0x103,0,4);
                                                        shadow_hide_part(0x103,0,0xb);
                                                        shadow_hide_part(0x103,0,0xd);
                                                        shadow_hide_part(0x103,0,0x10);
                                                        shadow_hide_part(0x103,0,0x12);
                                                        shadow_hide_part(0x103,0,0x25);
                                                        shadow_hide_part(0x103,0,0x27);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        else if (id == 0x102) {
            shadow_hide_parts_begin(0x102,0);
            result = shadow_rules_frame_in_range(0x171,0x2a7);
            if (result != 0) {
                shadow_hide_part(0x102,0,7);
                shadow_hide_part(0x102,0,5);
            }
            else {
                result = shadow_rules_frame_in_range(0x6ad,0x79f);
                if (result != 0) {
                    shadow_hide_part(0x102,0,7);
                    shadow_hide_part(0x102,0,5);
                    shadow_hide_part(0x102,0,0x4e);
                }
                else {
                    result = shadow_rules_frame_in_range(0x16c0,0x19fe);
                    if (result != 0) {
                        shadow_hide_part(0x102,0,7);
                        shadow_hide_part(0x102,0,5);
                    }
                    else {
                        result = shadow_rules_frame_in_range(0x2403,0x2464);
                        if (result != 0) {
                            shadow_hide_part(0x102,0,7);
                            shadow_hide_part(0x102,0,5);
                        }
                        else {
                            result = shadow_rules_frame_in_range(0x2b47,0x3001);
                            if (result != 0) {
                                shadow_hide_part(0x102,0,7);
                                shadow_hide_part(0x102,0,5);
                            }
                        }
                    }
                }
            }
        }
        break;
    case 0x49:
        settings.part[3] = 0x32;
        if (actor->id == 0x102) {
            actor->distance = 3000.0f;
            shadow_hide_parts_begin(0x102,0);
            shadow_hide_part(0x102,0,7);
            shadow_hide_part(0x102,0,5);
        }
        break;
    case 0x4a:
        result = shadow_rules_frame_in_range(0x3b8,0x3fb);
        if (result != 0) {
            settings.part[3] = 0x1e;
        }
        else {
            result = shadow_rules_frame_in_range(0x694,0x7ac);
            if (result != 0) {
                settings.part[3] = 0x1e;
            }
            else {
                result = shadow_rules_frame_in_range(0xfc6,0x103e);
                if (result != 0) {
                    settings.part[3] = 0x28;
                }
                else {
                    settings.part[3] = 0x32;
                }
            }
        }
        if (actor->id == 0x100) {
            if (timer <= 399.0f) {
                shadow_hide_player_parts_c();
            }
            else {
                result = shadow_rules_frame_in_range(0x59a,0x5f9);
                if (result != 0) {
                    shadow_hide_parts_begin(0x100,0);
                    shadow_hide_part(0x100,0,0);
                }
                else {
                    if (timer > 4158.0f) {
                        shadow_hide_player_parts_a();
                        shadow_hide_player_parts_b();
                        shadow_hide_player_parts_c();
                        shadow_hide_part(0x100,0,4);
                        shadow_hide_part(0x100,0,0);
                        shadow_hide_part(0x100,0,1);
                        shadow_hide_part(0x100,0,3);
                        shadow_hide_part(0x100,0,5);
                    }
                }
            }
            if ((mode == 3) && (result = shadow_rules_frame_in_range(0xfc6,0x103e), result != 0)) {
                shadow_hide_parts_begin(0x100,0);
                shadow_hide_part(0x100,0,9);
            }
        }
        else if (actor->id == 0x102) {
            result = shadow_rules_frame_in_range(0x3fb,0x59a);
            if (result != 0) {
                shadow_hide_parts_begin(0x102,0);
                shadow_hide_part(0x102,0,7);
            }
            else {
                result = shadow_rules_frame_in_range(0x103e,0x10a2);
                if (result != 0) {
                    shadow_hide_parts_begin(0x102,0);
                    shadow_hide_part(0x102,0,7);
                }
            }
            if (timer < 4900.0f) {
                shadow_cutscene_blood_puddle_step = 0;
            }
            result = shadow_rules_frame_in_range(0x1338,0x1339);
            if (result != 0) {
                if (shadow_cutscene_blood_puddle_step == 0) {
                    blood_puddle_add_fixed_pair();
                    shadow_cutscene_blood_puddle_step = 1;
                }
            }
            else if ((timer > 5060.0f) && (shadow_cutscene_blood_puddle_step == 1)) {
                blood_puddle_remove_fixed_pair();
                shadow_cutscene_blood_puddle_step = 2;
            }
        }
        break;
    case 0x4b:
        settings.part[3] = 0x28;
        shadow_hide_player_parts_a();
        break;
    case 0x4c:
        result = shadow_rules_frame_in_range(0x3df,0x56d);
        if (result != 0) {
            settings.part[3] = 0x32;
        }
        else {
            if (timer > 1389.0f) {
                settings.part[3] = 0x28;
            }
            else {
                settings.part[3] = 0x50;
            }
        }
        if (timer > 829.0f) {
            shadow_hide_parts_begin(0x100,0);
            shadow_hide_part(0x100,0,9);
            shadow_hide_part(0x100,0,0x12);
        }
        break;
    case 0x4d:
        result = shadow_rules_frame_in_range(0x365,0x572);
        if (result != 0) {
            settings.part[3] = 0x28;
        }
        else {
            settings.part[3] = 0x50;
        }
        result = shadow_rules_frame_in_range(0x162,0x243);
        if (result != 0) {
            shadow_hide_player_parts_a();
            shadow_hide_player_parts_b();
            shadow_hide_player_parts_c();
            shadow_hide_part(0x100,0,4);
            shadow_hide_part(0x100,0,0);
            shadow_hide_part(0x100,0,1);
        }
        else {
            if (timer > 869.0f) {
                shadow_hide_player_parts_a();
                result = shadow_rules_frame_in_range(0x652,0xb81);
                if (result != 0) {
                    shadow_hide_parts_begin(0x100,0);
                    shadow_hide_part(0x100,0,0);
                    shadow_hide_part(0x100,0,4);
                }
            }
        }
        if (mode == 4) {
            result = shadow_rules_frame_in_range(0x243,0x336);
            if (result != 0) {
                shadow_hide_player_parts_c();
                shadow_hide_part(0x100,0,4);
            }
        }
        else if ((mode == 3) && (result = shadow_rules_frame_in_range(0x9f0,0xb81), result != 0)) {
            shadow_hide_parts_begin(0x100,0);
            shadow_hide_part(0x100,0,1);
        }
        break;
    case 0x4e:
        result = shadow_rules_frame_in_range(0x643,0x7bf);
        if (result != 0) {
            settings.part[3] = 0x28;
        }
        else {
            settings.part[3] = 0x32;
        }
        if (actor->id == 0x100) {
            shadow_hide_parts_begin(0x100,0);
            result = shadow_rules_frame_in_range(0x499,0x4de);
            if (result || shadow_rules_frame_in_range(0x88c,0x946)) {
                shadow_hide_part(0x100,0,9);
                shadow_hide_part(0x100,0,0x12);
            }
            else {
                if (timer > 1246.0f) {
                    shadow_hide_parts_begin(0x100,0);
                    shadow_hide_part(0x100,0,9);
                    if (timer > 2434.0f) {
                        shadow_hide_player_parts_b();
                    }
                }
            }
            result = shadow_rules_frame_in_range(0x499,0x643);
            if ((result != 0) || (timer > 2188.0f)) {
                shadow_hide_part(0x100,0,4);
                shadow_hide_player_parts_b();
                shadow_hide_player_parts_c();
            }
        }
        else if (actor->id == 0x105) {
            shadow_hide_parts_begin(0x105,0);
            shadow_hide_part(0x105,0,0xd);
        }
        break;
    case 6:
        result = shadow_rules_frame_in_range(0x23,0xde);
        if (result != 0) {
            shadow_hide_parts_begin(0x100,0);
            shadow_hide_part(0x100,0,1);
        }
        break;
    case 0xa:
        shadow_hide_player_parts_a();
        if ((mode == 3) && (result = shadow_rules_frame_in_range(0,0x11), result != 0)) {
            shadow_hide_part(0x100,0,1);
        }
        break;
    case 0xb:
        break;
    case 0x10:
        break;
    case 0x11:
        if (timer > 420.0f) {
            settings.part[3] = 0x32;
        }
        else {
            settings.part[3] = 0x50;
        }
        if (timer > 420.0f) {
            shadow_hide_player_parts_a();
            shadow_hide_part(0x100,0,0x20);
        }
        if ((mode == 4) && (result = shadow_rules_frame_in_range(0x1a4,0x1d1), result != 0)) {
            shadow_hide_player_parts_c();
            shadow_hide_part(0x100,0,4);
        }
        break;
    case 0x12:
        break;
    case 0x14:
        settings.part[3] = 0x28;
        shadow_hide_player_parts_a();
        if (timer > 346.0f) {
            shadow_hide_player_parts_b();
            shadow_hide_player_parts_c();
        }
        if ((mode == 4) && (timer <= 81.0f)) {
            shadow_hide_part(0x100,0,4);
        }
        break;
    case 0x17:
        if (timer < 130.0f) {
            settings.part[3] = 0x50;
        }
        else {
            settings.part[3] = 10;
        }
        break;
    case 0x18:
        break;
    case 0x19:
        settings.part[3] = 0x37;
        if (timer > 94.0f) {
            shadow_hide_player_parts_b();
            shadow_hide_player_parts_c();
        }
        break;
    case 0x1a:
        if (timer > 78.0f) {
            shadow_hide_player_parts_a();
        }
        break;
    case 0x21:
        settings.part[3] = 0x3c;
        if (timer <= 209.0f) {
            shadow_hide_player_parts_a();
        }
        if (timer < 80.0f) {
            shadow_hide_player_parts_c();
        }
        break;
    case 0x35:
        settings.part[3] = 0x32;
        if (timer <= 585.0f) {
            shadow_hide_parts_begin(0x100,0);
            shadow_hide_part(0x100,0,999);
        }
        else if (mode == 3) {
            shadow_hide_parts_begin(0x100,0);
            shadow_hide_part(0x100,0,1);
        }
        break;
    case 0x40:
        settings.part[3] = 0x32;
        shadow_hide_player_parts_a();
        shadow_hide_player_parts_b();
        break;
    case 0x41:
        if (timer <= 649.0f) {
            settings.part[3] = 0x28;
        }
        else {
            result = shadow_rules_frame_in_range(0x2c7,0x2f9);
            if (result != 0) {
                settings.part[3] = 0x28;
            }
            else {
                settings.part[3] = 0x3c;
            }
        }
        shadow_hide_player_parts_a();
        if (actor->id == 0x215) {
            shadow_hide_parts_begin(0x215,0);
            shadow_hide_part(0x215,0,0x22);
            shadow_hide_part(0x215,0,0x24);
            shadow_hide_part(0x215,0,0x25);
            shadow_hide_part(0x215,0,0x26);
            result = shadow_rules_frame_in_range(0x350,0x3df);
            if (result != 0) {
                shadow_hide_part(0x215,0,9);
            }
        }
        else if ((actor->id == 0x100) && (result = shadow_rules_frame_in_range(0x2c7,0x2f9), result != 0))
        {
            shadow_hide_player_parts_b();
            shadow_hide_player_parts_c();
            shadow_hide_part(0x100,0,3);
            shadow_hide_part(0x100,0,5);
            shadow_hide_part(0x100,0,10);
            shadow_hide_part(0x100,0,0xe);
            shadow_hide_part(0x100,0,0x15);
            shadow_hide_part(0x100,0,0x1b);
        }
        break;
    case 0x4f:
        if (shadow_rules_frame_in_range(0x2b8, 0x303)) {
            if (timer > 741.0f) settings.part[3] = 80 - (unsigned)(timer - 741.0f);
            else settings.part[3] = 80;
        }
        else if (shadow_rules_frame_in_range(0x39e, 0x3b3)) {
            settings.part[3] = 70 - (unsigned)(timer - 926.0f);
        }
        else if (shadow_rules_frame_in_range(0x44f, 0x460)) {
            settings.part[3] = 70 - (unsigned)(timer - 1103.0f);
        }
        else if (shadow_rules_frame_in_range(0x504, 0x52a)) {
            settings.part[3] = 80 - (unsigned)(timer - 1292.0f);
        }
        else if (shadow_rules_frame_in_range(0x553, 0x589)) {
            if (timer > 1387.0f) settings.part[3] = 80 - (unsigned)(timer - 1387.0f);
            else settings.part[3] = 80;
        }
        else if (shadow_rules_frame_in_range(0x5d6, 0x5e6)) {
            settings.part[3] = 80 - (unsigned)(timer - 1480.0f);
        }
        else if (shadow_rules_frame_in_range(0x658, 0x67e)) {
            if (timer > 1632.0f) settings.part[3] = 80 - (unsigned)(timer - 1632.0f);
            else settings.part[3] = 80;
        }
        else if (shadow_rules_frame_in_range(0x6cf, 0x6e5)) {
            settings.part[3] = 80 - (unsigned)(timer - 1735.0f);
        }
        else settings.part[3] = 50;
        break;
    case 0x52:
        settings.part[3] = 0x32;
        break;
    }
    shadow_set_color(settings.quad);
    shadow_rules_offset_cutscene_joints(actor,event);
}

void shadow_rules_apply_cutscene_background(Actor_180770 *p,int scene)
{
    float frame=cutscene_get_frame();
    float current;
    int mode;
    if(frame==0.0f) frame=cutscene_stream_get_frame();
    mode=1;
    current=cutscene_get_frame();
    if(current==0.0f) current=cutscene_stream_get_frame();
    shadow_cutscene_frame=current;
    switch(scene){
    case 1: mode=2; break;
    case 3:{
        Vector effect=shadow_cutscene_3_map_color;
        Actor_180770 *actor;
        shadow_set_map_color(effect.quad);
        if(frame<339.0f) shadow_set_map_blur_count(0);
        else if(shadow_rules_frame_in_range(338,1035)) shadow_set_map_blur_count(7);
        else if(shadow_rules_frame_in_range(1035,1349)) shadow_set_map_blur_count(1);
        else shadow_set_map_blur_count(7);
        if(frame>1440.0f) shadow_background_add_flags((short *)p,2);
        else shadow_background_add_flags((short *)p,1);
        {
            Vector first=shadow_cutscene_3_light_position,second=shadow_cutscene_3_light_direction,out;
            actor=character_get_first();
            while(actor){
                Model *model=actor->model_record;
                if(actor->kind==0x100 && model->data)
                    shadow_add_caster(actor,model->data,4,&first,&second,&out,0);
                actor=actor->next;
            }
        }
        break;
    }
    case 8:
        p->id=45;
        shadow_background_move_begin(45);
        shadow_background_move_part(45,2,5);
        if(frame<338.0f){
            shadow_background_hide_begin(45);
            shadow_background_hide_part(45,2);
        } else if(shadow_rules_frame_in_range(400,599)){
            shadow_background_hide_begin(45);
            shadow_background_hide_part(45,2);
        } else if(frame<658.0f) shadow_background_disable_near_cap((short *)p);
        else shadow_background_disable_near_cap((short *)p);
        break;
    case 9: shadow_background_add_flags((short *)p,2); break;
    case 0x1b: p->flags|=2; break;
    case 0x1f: p->flags|=2; break;
    case 0x29:
        p->position.v[0]=19990.0f;
        p->position.v[1]=-1400.0f;
        p->position.v[2]=-21211.0f;
        mode=0;
        break;
    case 0x2b:
        p->position.v[0]=100378.0f;
        p->position.v[1]=-1504.0f;
        p->position.v[2]=138108.0f;
        if(frame<371.0f) mode=2;
        else if(shadow_rules_frame_in_range(3341,4091)) mode=2;
        else mode=0;
        break;
    case 0x2c: p->flags|=2; break;
    case 0x2e:
        if(shadow_rules_frame_in_range(1538,1584)) p->flags|=2;
        else if(shadow_rules_frame_in_range(2053,2142)) p->flags|=2;
        else p->flags|=1;
        break;
    case 0x2f:
        p->position.v[0]=-139921.203125f;
        p->position.v[1]=-1504.112060546875f;
        p->position.v[2]=-142456.203125f;
        mode=0;
        break;
    case 0x31:
        p->position.v[0]=19404.0f;
        p->position.v[1]=-902.0f;
        p->position.v[2]=-20026.0f;
        p->state=0;
        shadow_background_add_flags((short *)p,1);
        break;
    case 0x32:
        if(frame<=1136.0f) p->flags|=2;
        else p->flags|=1;
        break;
    case 0x34: p->flags|=2; break;
    case 0x3e: p->flags|=2; break;
    case 0x3f: p->flags|=2; break;
    case 0x42: p->flags|=2; break;
    case 10:
        shadow_background_hide_begin(223);
        shadow_background_hide_part(223,19);
        shadow_background_add_flags((short *)p,1);
        break;
    case 0x10: shadow_background_add_flags((short *)p,2); break;
    case 0x11: shadow_background_add_flags((short *)p,2); break;
    case 0x12: shadow_background_add_flags((short *)p,2); break;
    case 0x13: shadow_background_add_flags((short *)p,2); break;
    case 0x15:
        p->position.v[0]=100250.0f;
        p->position.v[1]=-1500.0f;
        p->position.v[2]=-20972.0f;
        shadow_background_add_flags((short *)p,1);
        break;
    case 0x18:
        p->position.v[0]=-17270.0f;
        p->position.v[1]=-1275.0f;
        p->position.v[2]=18685.0f;
        shadow_background_add_flags((short *)p,1);
        break;
    case 0x21: shadow_background_add_flags((short *)p,2); break;
    case 0x2a: p->position.v[0]+=10.0f; break;
    case 0x2d: shadow_background_add_flags((short *)p,2); break;
    case 0x35: p->position.v[1]-=800.0f; break;
    case 0x41: shadow_background_add_flags((short *)p,2); break;
    case 0x47:
        shadow_background_move_begin(239);
        shadow_background_move_part(239,7,1);
        if(frame>390.0f){
            shadow_background_hide_begin(239);
            shadow_background_hide_part(239,4);
            shadow_background_hide_part(239,9);
        }
        shadow_background_add_flags((short *)p,1);
        break;
    case 0x4f: shadow_background_add_flags((short *)p,2); break;
    }
    if(mode==0) shadow_background_add_flags((short *)p,1);
    else if(mode==2) shadow_background_add_flags((short *)p,2);
}

int shadow_rules_has_fixed_light(void)
{
    int group, id;
    int code=cutscene_get_id();
    if(code){
        if(cutscene_get_frame()==0.0f) cutscene_stream_get_frame();
        switch(code){
        case 5: case 0x23: case 0x29: case 0x2b: case 0x2f:
        case 0x31: case 0x32: case 0x34: case 0x15: return 1;
        }
    } else {
    shadow_rules_get_stage_and_room(&group,&id);
    switch(group){
    case 1:
        switch(id){ case 0x2e: case 0xe1: return 1; }
        break;
    case 2:
        switch(id){ case 0x2e: case 0x1f: case 0xef: return 1; }
        break;
    case 4:
        if(id==0x1d) return 1;
        break;
    case 6:
        switch(id){ case 0x1f: return 1; }
        break;
    case 9:
        if(id==0x11) return 1;
        break;
    case 0xb:
        if(id==0x1f) return 1;
        break;
    case 0xe:
        switch(id){ case 0x34: case 0x44: case 0x53: case 0xc3: case 0xcc: case 0xcd: case 0xd3: return 1; }
        break;
    case 0x10:
        switch(id){ case 0x1d: case 0x22: return 1; }
        break;
    case 0x11:
        switch(id){ case 0xf3: if((event_flags_768>>31)&1) return 1; }
        break;
    case 0x12:
        switch(id){ case 0x11: return 1; }
        break;
    case 0x13:
        switch(id){ case 0x12: case 0x22: case 0xf2: return 1; }
        break;
    }
    }
    return 0;
}

void shadow_rules_offset_cutscene_joints(Actor *actor, int event)
{
    int mode;
    int result;
    unsigned short id;
    float timer, factor;
    timer = cutscene_get_frame();
    if (timer == 0.0f) timer = cutscene_stream_get_frame();
    mode = game_data_get_costume();
    game_data_is_extra_available(10);
    if (mode > 3) mode = 4;
    actor->offset[0] = 0.0f;
    actor->offset[1] = 0.0f;
    actor->offset[2] = 0.0f;
    actor->offset[3] = 0.0f;
    switch (event) {
    case 1:
        if (timer > 1040.0f) {
            shadow_offset_joints_begin(0x100,0);
            result = shadow_is_costume_1_or_2(mode);
            if (result != 0) {
                actor->offset[0] = 10.0f;
                actor->offset[2] = 10.0f;
                shadow_offset_joint(0x100,0,1);
                shadow_offset_joint(0x100,0,0);
            }
            else {
                if (mode == 3) {
                    actor->offset[0] = -20.0f;
                    shadow_offset_joint(0x100,0,1);
                    shadow_offset_joint(0x100,0,0);
                    shadow_offset_joint(0x100,0,3);
                    shadow_offset_joint(0x100,0,5);
                    shadow_offset_joint(0x100,0,10);
                    shadow_offset_joint(0x100,0,0xe);
                }
            }
        }
        break;
    case 2:
        result = shadow_is_costume_1_or_2(mode);
        if (result != 0) {
            shadow_offset_joints_begin(0x100,0);
            actor->offset[0] = -5.0f;
            actor->offset[2] = -5.0f;
            shadow_offset_joint(0x100,0,1);
        }
        break;
    case 4:
        if (actor->id == 0x100) {
            result = shadow_rules_frame_in_range(0x5b2,0x640);
            if (result != 0) {
                shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,20.0f);
            }
            else {
                shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,50.0f);
            }
            shadow_offset_joints_begin(0x100,0);
            shadow_offset_joint(0x100,0,9);
            shadow_offset_joint(0x100,0,0x12);
            shadow_offset_joint(0x100,0,6);
            result = shadow_rules_frame_in_range(0x5b2,0x640);
            if (result != 0) {
                shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,10.0f);
                shadow_offset_joint(0x100,0,4);
            }
            else {
                result = shadow_rules_frame_in_range(0xc44,0xccd);
                if (result != 0) {
                    result = shadow_rules_frame_in_range(0xc45,0xc46);
                    if (result != 0) {
                        shadow_cutscene_joint_offset_is_large = rand() % 2;
                    }
                    if (shadow_cutscene_joint_offset_is_large != 0) {
                        shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,35.0f);
                        shadow_offset_joint(0x100,0,4);
                    }
                    else {
                        shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,5.0f);
                        shadow_offset_joint(0x100,0,4);
                        shadow_offset_joint(0x100,0,0);
                    }
                }
            }
        }
        break;
    case 5:
        if (actor->id == 0x100) {
            shadow_offset_joints_begin(0x100,0);
            if (timer < 1060.0f) {
                shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,20.0f);
                shadow_offset_joint(0x100,0,999);
            }
            else {
                result = shadow_rules_frame_in_range(0x513,0x5aa);
                if (result != 0 || shadow_rules_frame_in_range(0x694,0x745) != 0) {
                    shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,20.0f);
                    shadow_offset_joint(0x100,0,0x20);
                    shadow_offset_joint(0x100,0,0x1a);
                }
                else {
                    result = shadow_rules_frame_in_range(0x60d,0x693);
                    if (result != 0) {
                        shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,20.0f);
                        shadow_offset_joint(0x100,0,9);
                        shadow_offset_joint(0x100,0,6);
                    }
                    else {
                        result = shadow_rules_frame_in_range(0x693,0x745);
                        if (result != 0) {
                            shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,50.0f);
                            shadow_offset_joint(0x100,0,4);
                            shadow_offset_joint(0x100,0,0);
                            shadow_offset_joint(0x100,0,9);
                            shadow_offset_joint(0x100,0,6);
                        }
                        else {
                            if (timer > 1861.0f) {
                                shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,20.0f);
                                shadow_offset_joint(0x100,0,9);
                                shadow_offset_joint(0x100,0,0x12);
                                shadow_offset_joint(0x100,0,6);
                                shadow_offset_joint(0x100,0,3);
                            }
                        }
                    }
                }
            }
        }
        else if (actor->id == 0x202) {
            shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,20.0f);
            shadow_offset_joints_begin(0x202,0);
            shadow_offset_joint(0x202,0,999);
        }
        break;
    case 7:
        id = actor->id;
        if (id == 0x100) {
            shadow_offset_joints_begin(0x100,0);
            shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,20.0f);
            result = shadow_rules_frame_in_range(0x9ab,0xb0f);
            if (result != 0) {
                shadow_offset_joint(actor->id,0,999);
            }
            result = shadow_rules_frame_in_range(0x668,0x72c);
            if (result != 0) {
                shadow_offset_joint(actor->id,0,0x20);
                shadow_offset_joint(actor->id,0,0x26);
                shadow_offset_joint(actor->id,0,0x29);
            }
            result = shadow_rules_frame_in_range(0x40f,0x4a5);
            if ((result != 0) || (timer > 2831.0f)) {
                shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,5.0f);
                shadow_offset_joint(actor->id,0,4);
                shadow_offset_joint(actor->id,0,0);
                shadow_offset_joint(actor->id,0,1);
            }
        }
        else if ((id == 0x102) || (id == 0x102)) {
            shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,3.0f);
            shadow_offset_joints_begin(actor->id,0);
            result = shadow_rules_frame_in_range(0x144,699);
            if (result != 0) {
                shadow_offset_joint(actor->id,0,7);
            }
            else {
                result = shadow_rules_frame_in_range(0x4a5,0x67b);
                if (result != 0) {
                    shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,4.0f);
                    shadow_offset_joint(actor->id,0,7);
                }
                else {
                    result = shadow_rules_frame_in_range(0x82e,0x9b1);
                    if (result != 0) {
                        shadow_offset_from_camera_3d((Vector *)actor->offset,(Actor_185ae0 *)actor,20.0f);
                        shadow_offset_joint(actor->id,0,2);
                        shadow_offset_joint(actor->id,0,3);
                    }
                }
            }
            if (timer > 2241.0f) {
                shadow_offset_joint(actor->id,0,999);
            }
            else {
                shadow_offset_joint(actor->id,0,5);
                shadow_offset_joint(actor->id,0,7);
            }
            if (timer > 2094.0f) {
                shadow_hide_parts_begin(actor->id,0);
                shadow_hide_part(actor->id,0,2);
                shadow_hide_part(actor->id,0,3);
                shadow_hide_part(actor->id,0,5);
                shadow_hide_part(actor->id,0,7);
            }
        }
        break;
    case 8:
        if (actor->id == 0x100) {
            if (timer < 116.0f) {
                actor->offset[2] = 10.0f;
                if (mode == 3) {
                    actor->offset[2] = 15.0f;
                }
                shadow_offset_joints_begin(0x100,0);
                shadow_offset_joint(0x100,0,0);
                shadow_offset_joint(0x100,0,1);
            }
            else {
                result = shadow_rules_frame_in_range(0x532,0x5d1);
                if (result != 0) {
                    actor->offset[0] = -5.0f;
                    actor->offset[1] = 10.0f;
                    actor->offset[2] = 1.0f;
                    shadow_offset_joints_begin(0x100,0);
                    shadow_offset_joint(0x100,0,0x29);
                    shadow_offset_joint(0x100,0,0x20);
                    shadow_offset_joint(0x100,0,0x26);
                }
            }
            if (mode == 4) {
                result = shadow_rules_frame_in_range(0x16c,0x292);
                if (result != 0) {
                    actor->offset[2] = -8.0f;
                    shadow_offset_joints_begin(0x100,0);
                    shadow_offset_joint(0x100,0,4);
                }
            }
        }
        break;
    case 9:
        shadow_offset_joints_begin(0x100,0);
        shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,10.0f);
        shadow_offset_joint(0x100,0,999);
        break;
    case 0xc:
        if (timer < 640.0f) {
            shadow_offset_joints_begin(0x100,0);
            actor->offset[2] = -15.0f;
            shadow_offset_joint(0x100,0,999);
        }
        break;
    case 0xd:
        shadow_offset_joints_begin(0x100,0);
        actor->offset[1] = -15.0f;
        shadow_offset_joint(0x100,0,0x12);
        break;
    case 0xe:
        result = shadow_rules_frame_in_range(0xc9f,0xe69);
        if (result != 0) {
            shadow_offset_joints_begin(0x100,0);
            actor->offset[0] = 2.0f;
            actor->offset[1] = 2.0f;
            actor->offset[2] = 1.0f;
            shadow_offset_joint(0x100,0,4);
        }
        break;
    case 0x1b:
        result = shadow_is_costume_1_or_2(mode);
        if ((result != 0) && (timer <= 291.0f)) {
            shadow_offset_joints_begin(0x100,0);
            actor->offset[2] = -35.0f;
            shadow_offset_joint(0x100,0,4);
            shadow_offset_joint(0x100,0,0);
            shadow_offset_joint(0x100,0,1);
        }
        break;
    case 0x23:
        if (actor->id == 0x100) result = 1;
        else result = 0;
        if (result != 0) {
            result = shadow_rules_frame_in_range(0x528,0x9b9);
            if (result != 0) {
                shadow_offset_joints_begin(0x100,0);
                actor->offset[1] = 20.0f;
                actor->offset[2] = 10.0f;
                shadow_offset_joint(0x100,0,4);
                shadow_offset_joint(0x100,0,0);
            }
        }
        break;
    case 0x24:
        if (actor->id == 0x100) {
            result = shadow_rules_frame_in_range(0x72a,0x7c6);
            if (result != 0) {
                shadow_offset_joints_begin(0x100,0);
                actor->offset[0] = -15.0f;
                shadow_offset_joint(0x100,0,0x20);
            }
        }
        break;
    case 0x25:
        shadow_offset_joints_begin(0x101,0);
        result = shadow_rules_frame_in_range(0xed,0x153);
        if (result != 0) {
            actor->offset[1] = 10.0f;
            shadow_offset_joint(0x101,0,0x34);
        }
        else {
            result = shadow_rules_frame_in_range(0x39c,0x648);
            if (result != 0) {
                actor->offset[1] = 20.0f;
                shadow_offset_joint(0x101,0,0x1a);
                shadow_offset_joint(0x101,0,8);
            }
            else {
                result = shadow_rules_frame_in_range(0x648,0x724);
                if ((result != 0) && (timer > 1700.0f)) {
                    factor = (timer - 1700.0f) / 80.0f;
                    if (factor > 1.0f) factor = 1.0f;
                    actor->offset[0] = factor * 10.0f;
                    actor->offset[2] = factor * -15.0f;
                    shadow_offset_joint(0x101,0,0x32);
                    shadow_offset_joint(0x101,0,0x38);
                    shadow_offset_joint(0x101,0,0x3c);
                }
            }
        }
        break;
    case 0x26:
        result = shadow_rules_frame_in_range(0x29c,0x473);
        if (result != 0) {
            shadow_offset_joints_begin(0x100,0);
            actor->offset[0] = 3.0f;
            actor->offset[1] = 5.0f;
            actor->offset[2] = 1.0f;
            shadow_offset_joint(0x100,0,4);
        }
        result = shadow_rules_frame_in_range(0x473,0x7bf);
        if (result != 0) {
            shadow_offset_joints_begin(0x101,0);
            actor->offset[0] = -5.0f;
            actor->offset[1] = -7.0f;
            actor->offset[2] = -5.0f;
            shadow_offset_joint(0x101,0,5);
            shadow_offset_joint(0x101,0,0x39);
            shadow_offset_joint(0x101,0,0x38);
        }
        break;
    case 0x29:
        if (actor->id == 0x101) {
            shadow_offset_joints_begin(0x101,0);
            shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,15.0f);
            shadow_offset_joint(0x101,0,0x1a);
        }
        else {
            shadow_offset_joints_begin(0x100,0);
            actor->offset[2] = -10.0f;
            shadow_offset_joint(0x100,0,10);
            shadow_offset_joint(0x100,0,3);
            shadow_offset_joint(0x100,0,0xe);
            shadow_offset_joint(0x100,0,5);
        }
        break;
    case 0x2b:
        shadow_offset_joints_begin(0x100,0);
        shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,10.0f);
        shadow_offset_joint(0x100,0,0x20);
        shadow_offset_joint(0x100,0,0x26);
        shadow_offset_joint(0x100,0,0x29);
        break;
    case 0x2f:
        if (timer <= 443.0f) {
            shadow_offset_joints_begin(0x100,0);
            if (timer <= 307.0f) {
                actor->offset[0] = 15.0f;
                actor->offset[1] = 20.0f;
            }
            else {
                result = shadow_rules_frame_in_range(0x133,0x1bb);
                if (result != 0) {
                    actor->offset[0] = 30.0f;
                    actor->offset[1] = 20.0f;
                    actor->offset[2] = 10.0f;
                }
            }
            shadow_offset_joint(0x100,0,1);
            shadow_offset_joint(0x100,0,0);
        }
        if (timer > 971.0f) {
            shadow_offset_joints_begin(0x100,0);
            shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,10.0f);
            shadow_offset_joint(0x100,0,999);
        }
        break;
    case 0x30:
        if (actor->id == 0x103) {
            shadow_offset_joints_begin(0x103,0);
            result = shadow_rules_frame_in_range(0x113,0x407);
            if (result != 0) {
                actor->offset[0] = -10.0f;
                shadow_offset_joint(0x103,0,8);
            }
            else {
                result = shadow_rules_frame_in_range(0x407,0x5db);
                if (result != 0) {
                    actor->offset[0] = 7.0f;
                    actor->offset[1] = 10.0f;
                    shadow_offset_joint(0x103,0,0xf);
                    result = shadow_rules_frame_in_range(0x520,0x586);
                    if (result != 0) {
                        shadow_offset_joint(0x103,0,0x1c);
                        shadow_offset_joint(0x103,0,0x22);
                        shadow_offset_joint(0x103,0,0x25);
                    }
                }
            }
        }
        break;
    case 0x31:
        if (actor->id == 0x100) {
            shadow_offset_joints_begin(0x100,0);
            result = shadow_rules_frame_in_range(0x1c5,0x4c3);
            if (result != 0) {
                actor->offset[0] = -10.0f;
                actor->offset[2] = 7.0f;
                shadow_offset_joint(0x100,0,4);
            }
        }
        break;
    case 0x32:
        result = shadow_rules_frame_in_range(0x151,499);
        if (result != 0) {
            shadow_offset_joints_begin(0x100,0);
            actor->offset[1] = 15.0f;
            shadow_offset_joint(0x100,0,4);
        }
        else {
            if (timer > 499.0f) {
                shadow_offset_joints_begin(0x100,0);
                actor->offset[1] = 15.0f;
                shadow_offset_joint(0x100,0,0x20);
            }
        }
        break;
    case 0x34:
        if ((actor->id == 0x101) && (timer <= 344.0f)) {
            shadow_offset_joints_begin(0x101,0);
            actor->offset[1] = -15.0f;
            shadow_offset_joint(0x101,0,0x16);
            shadow_offset_joint(0x101,0,0x18);
            shadow_offset_joint(0x101,0,0x29);
            shadow_offset_joint(0x101,0,0x2c);
        }
        break;
    case 0x3e:
        result = shadow_rules_frame_in_range(0xadd,0xe58);
        if (result != 0) {
            shadow_offset_joints_begin(0x100,0);
            actor->offset[0] = -5.0f;
            actor->offset[2] = -5.0f;
            shadow_offset_joint(0x100,0,0x1a);
            shadow_offset_joint(0x100,0,0x25);
        }
        result = shadow_is_costume_1_or_2(mode);
        if (result != 0) {
            result = shadow_rules_frame_in_range(0x2c5,0x4ff);
            if (result != 0) {
                shadow_offset_joints_begin(0x100,0);
                actor->offset[0] = -3.0f;
                shadow_offset_joint(0x100,0,0x12);
                shadow_offset_joint(0x100,0,6);
                shadow_offset_joint(0x100,0,4);
            }
        }
        else {
            if (mode == 4) {
                result = shadow_rules_frame_in_range(0x2c5,0x4ff);
                if (result != 0) {
                    shadow_offset_joints_begin(0x100,0);
                    shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,15.0f);
                    shadow_offset_joint(0x100,0,4);
                }
            }
        }
        break;
    case 0x42:
        if (actor->id == 0x100) {
            result = shadow_rules_frame_in_range(0x124a,0x1470);
            if ((result != 0) || (timer > 5355.0f)) {
                shadow_offset_joints_begin(0x100,0);
                actor->offset[0] = -5.0f;
                actor->offset[1] = 10.0f;
                actor->offset[2] = 15.0f;
                if (timer > 5000.0f) {
                    actor->offset[2] += 7.0f;
                }
                shadow_offset_joint(0x100,0,4);
                shadow_offset_joint(0x100,0,0);
            }
            else {
                result = shadow_rules_frame_in_range(0x39f,0x48a);
                if (result != 0) {
                    actor->offset[1] = -10.0f;
                    shadow_offset_joints_begin(0x100,0);
                    shadow_offset_joint(0x100,0,0x27);
                }
            }
        }
        else {
            result = shadow_rules_frame_in_range(0x890,0x9bc);
            if (result != 0) {
                shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,5.0f);
                shadow_offset_joints_begin(actor->id,0);
                shadow_offset_joint(actor->id,0,2);
            }
        }
        break;
    case 0x48:
        id = actor->id;
        if (id == 0x103) {
            result = shadow_rules_frame_in_range(0x29b,0x337);
            if (result != 0) {
                shadow_offset_joints_begin(0x103,0);
                actor->offset[0] = 10.0f;
                actor->offset[1] = -10.0f;
                shadow_offset_joint(0x103,0,0x23);
            }
            else {
                result = shadow_rules_frame_in_range(0x79f,0x865);
                if (result != 0) {
                    shadow_offset_joints_begin(0x103,0);
                    actor->offset[0] = 15.0f;
                    actor->offset[2] = -17.0f;
                    shadow_offset_joint(0x103,0,0x23);
                }
                else {
                    result = shadow_rules_frame_in_range(0x866,0x955);
                    if (result != 0) {
                        shadow_offset_joints_begin(0x103,0);
                        actor->offset[0] = -5.0f;
                        actor->offset[2] = -15.0f;
                        shadow_offset_joint(0x103,0,0x1c);
                        shadow_offset_joint(0x103,0,0x22);
                    }
                }
            }
        }
        else if (id == 0x100) {
            result = shadow_rules_frame_in_range(0x2c97,0x2d45);
            if (result != 0) {
                shadow_offset_joints_begin(0x100,0);
                actor->offset[0] = -10.0f;
                actor->offset[1] = 20.0f;
                shadow_offset_joint(0x100,0,4);
            }
        }
        else if (id == 0x102) {
            result = shadow_rules_frame_in_range(0x27f0,0x28a5);
            if (result != 0) {
                shadow_offset_joints_begin(0x102,0);
                actor->offset[0] = -15.0f;
                actor->offset[1] = 35.0f;
                shadow_offset_joint(0x102,0,0);
                shadow_offset_joint(0x102,0,3);
            }
        }
        break;
    case 0x4a:
        if (actor->id == 0x100) {
            result = shadow_rules_frame_in_range(0x59a,0x5f9);
            if (result != 0) {
                shadow_offset_joints_begin(0x100,0);
                actor->offset[0] = -10.0f;
                actor->offset[1] = 20.0f;
                shadow_offset_joint(0x100,0,4);
            }
            else {
                result = shadow_rules_frame_in_range(0x694,0x7ac);
                if (result != 0) {
                    shadow_offset_joints_begin(0x100,0);
                    actor->offset[0] = -10.0f;
                    actor->offset[1] = 20.0f;
                    shadow_offset_joint(0x100,0,4);
                    shadow_offset_joint(0x100,0,0);
                }
            }
        }
        break;
    case 0x4c:
        if ((actor->id != 0x100) && (actor->id == 0x212)) {
            result = shadow_rules_frame_in_range(0x17d,0x1aa);
            if (result != 0) {
                shadow_offset_joints_begin(0x212,0);
                actor->offset[0] = -20.0f;
                shadow_offset_joint(0x212,0,3);
                shadow_offset_joint(0x212,0,0x10);
            }
        }
        break;
    case 0x4d:
        if (mode == 4) {
            result = shadow_rules_frame_in_range(0x336,0x365);
            if (result != 0) {
                shadow_offset_joints_begin(0x100,0);
                actor->offset[0] = -6.0f;
                actor->offset[2] = -7.0f;
                shadow_offset_joint(0x100,0,0x20);
                shadow_offset_joint(0x100,0,0x26);
                shadow_offset_joint(0x100,0,0x29);
            }
        }
        break;
    case 0x4e:
        result = shadow_rules_frame_in_range(0x931,0x99a);
        if (result != 0) {
            shadow_offset_joints_begin(0x105,0);
            actor->offset[1] = 10.0f;
            shadow_offset_joint(0x105,0,0x20);
            shadow_offset_joint(0x105,0,0x22);
            shadow_offset_joint(0x105,0,5);
        }
        break;
    case 6:
        shadow_offset_joints_begin(0x100,0);
        result = shadow_rules_frame_in_range(0x23,0xde);
        if (result != 0) {
            actor->offset[1] = 5.0f;
            shadow_offset_joint(0x100,0,4);
            shadow_offset_joint(0x100,0,0);
        }
        else {
            if (timer > 222.0f) {
                actor->offset[0] = 0.0f;
                actor->offset[1] = 0.0f;
                actor->offset[2] = -2.0f;
                shadow_offset_joint(0x100,0,0x1a);
            }
        }
        break;
    case 0xa:
        if (timer < 20.0f) {
            shadow_offset_joints_begin(0x100,0);
            shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,30.0f);
            shadow_offset_joint(0x100,0,999);
        }
        break;
    case 0x10:
        if (timer > 552.0f) {
            shadow_offset_joints_begin(0x100,0);
            actor->offset[1] = 30.0f;
            shadow_offset_joint(0x100,0,4);
            shadow_offset_joint(0x100,0,0);
        }
        break;
    case 0x11:
        if (timer <= 420.0f) {
            shadow_offset_joints_begin(0x100,0);
            actor->offset[0] = -5.0f;
            shadow_offset_joint(0x100,0,4);
            shadow_offset_joint(0x100,0,0);
            result = shadow_rules_frame_in_range(0xae,0x127);
            if (result != 0) {
                actor->offset[1] = -10.0f;
                shadow_offset_joint(0x100,0,1);
            }
        }
        break;
    case 0x14:
        result = shadow_rules_frame_in_range(0x51,0xa4);
        if (result != 0) {
            shadow_offset_joints_begin(0x100,0);
            actor->offset[0] = 10.0f;
            shadow_offset_joint(0x100,0,0x20);
            shadow_offset_joint(0x100,0,0x1a);
        }
        break;
    case 0x18:
        shadow_offset_joints_begin(0x100,0);
        shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,20.0f);
        shadow_offset_joint(0x100,0,999);
        break;
    case 0x19:
        if (timer > 94.0f) {
            shadow_offset_joints_begin(0x100,0);
            actor->offset[0] = -10.0f;
            actor->offset[1] = 10.0f;
            shadow_offset_joint(0x100,0,4);
            shadow_offset_joint(0x100,0,0);
        }
        break;
    case 0x1a:
        shadow_offset_joints_begin(0x100,0);
        shadow_offset_from_camera_3d((Vector *)actor->offset,(Actor_185ae0 *)actor,10.0f);
        shadow_offset_joint(0x100,0,999);
        break;
    case 0x21:
        result = shadow_rules_frame_in_range(0x4f,0x5d);
        if (result != 0) {
            shadow_offset_joints_begin(0x100,0);
            actor->offset[1] = 10.0f;
            shadow_offset_joint(0x100,0,4);
        }
        break;
    case 0x2a:
        if (actor->variant == 2) {
            shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,20.0f);
            shadow_offset_joints_begin(0x100,0);
            shadow_offset_joint(0x100,0,999);
        }
        break;
    case 0x33:
        shadow_offset_joints_begin(0x100,0);
        actor->offset[2] = actor->offset[2] - 15.0f;
        shadow_offset_joint(0x100,0,0);
        shadow_offset_joint(0x100,0,1);
        break;
    case 0x35:
        if (timer > 585.0f) {
            shadow_offset_joints_begin(0x100,0);
            actor->offset[0] = -20.0f;
            actor->offset[1] = 10.0f;
            shadow_offset_joint(0x100,0,0);
            shadow_offset_joint(0x100,0,1);
        }
        break;
    case 0x47:
        shadow_offset_joints_begin(0x100,0);
        shadow_offset_from_camera((Vector *)actor->offset,(Actor_185ae0 *)actor,30.0f);
        shadow_offset_joint(0x100,0,999);
        break;
    }
}

#define true 1
#define false 0
void shadow_character_add_flags(s16 *a0, s16 a1) {
    a0[0x1a / 2] |= a1;
    a0[0xe / 2] = 1;
}
#undef true
#undef false

void shadow_background_add_flags(short *p, int x) { p[11] |= x; p[4]=1; }

/* SH3_RODATA 0x003bea30 */
/* The group-2 switch has distinct branches with identical return values. */
static inline int isGroup(unsigned short code, int group)
{
    if (((short)code >> 8) == group) return 1;
    return 0;
}
int shadow_character_uses_direct_build(unsigned short code)
{
    if (isGroup(code, 1)) return 1;
    if (isGroup(code, 2)) {
        switch (code) {
        case 512: case 513: case 514: case 515: case 516: case 517: case 518:
        case 520: case 521: case 522: case 523: case 524:
            return 0;
        default:
            return 0;
        }
    }
    if (isGroup(code, 8)) return 1;
    return 1;
}

void shadow_rules_get_area_params(float unused1, float unused2, Vec4 *out, int type, int unused5)
{
    *out = shadow_area_default_params;
    switch (type) {
    case 12:
        out->z = 24.0f;
        break;
    case 14:
        out->y = 5.0f;
        out->z = 5.0f;
        break;
    case 3:
        out->y = 24.0f;
        out->z = 24.0f;
        break;
    case 1:
        out->y = 36.0f;
        out->z = 36.0f;
        break;
    }
}

void shadow_offset_from_camera_by_mode(Vector *out, const Actor_1859b0 *actor, float length)
{
    Vector origin;

    int mode = shadow_camera_offset_mode;
    if (mode == 1) {
        camera_get_position(&origin);
        sh3_vu_sub4(out, &actor->body->position, &origin);
        out->v[3] = 0.0f;
        sh3_vu_normalize3(out, out);
        sh3_vu_scale4(out, out, length);
    } else if (mode == 2) {
        camera_get_position(&origin);
        sh3_vu_sub4(out, &actor->body->position, &origin);
        sh3_vu_normalize3(out, out);
        sh3_vu_scale4(out, out, length);
        out->v[1] = 0.0f;
        out->v[3] = 0.0f;
    } else {
        out->v[0] = 0.0f;
        out->v[1] = 0.0f;
        out->v[2] = 0.0f;
        out->v[3] = 0.0f;
    }
}

/* The translation row and the output have quadword alignment. */
void shadow_offset_from_camera(Vector *out, const Actor_185ae0 *actor, float length)
{
    Vector origin;
    Matrix transform;
    camera_get_position(&origin);
    character_get_joint_matrix(&transform, actor->kind, actor->id, 0);
    sh3_vec_direction(&origin, &transform.row[3], out);
    out->v[1] = 0.0f;
    out->v[3] = 0.0f;
    sh3_vu_normalize3(out, out);
    sh3_vu_scale4(out, out, length);
}

/* The translation row and the output have quadword alignment. */
void shadow_offset_from_camera_3d(Vector *out, const Actor_185ae0 *actor, float length)
{
    Vector origin;
    Matrix transform;
    camera_get_position(&origin);
    character_get_joint_matrix(&transform, actor->kind, actor->id, 0);
    sh3_vec_direction(&origin, &transform.row[3], out);
    out->v[3] = 0.0f;
    sh3_vu_normalize3(out, out);
    sh3_vu_scale4(out, out, length);
}

/* Signature provisional. */ void shadow_character_disable_near_cap(short *p) { p[12] = 0; }

/* Signature provisional. */ void shadow_background_disable_near_cap(short *p) { p[10] = 0; }

/* Field types and callback signatures are inferred from register use. */

int shadow_rules_value_in_range(float scale0, float scale1, float scale2)
{
    if (!(scale0 <= scale1)) {
        if ((scale0 <= scale2)) {
            return 1;
        }
    }
    return 0;
}

int shadow_rules_frame_in_range(unsigned start,unsigned end)
{
    if (shadow_cutscene_frame > start && shadow_cutscene_frame <= end) return 1;
    return 0;
}

static inline void setDefault(const Object *object, short *type, Vector *position, float *direction)
{
    *type = 3;
    direction[0] = 0.0f;
    direction[1] = 1.0f;
    direction[2] = 0.0f;
    position->quad = object->position.quad;
    position->f.y -= 10000.0f;
}
void shadow_rules_set_overhead_light(const Object *object, short *type, Vector *position, float *direction, int force)
{
    int first, second;
    int f = global_flag_is_set(0x0b);
    unsigned short id;
    int category;
    if (force)
        goto forced;
    id = object->kind;
    if (id == 0x100)
        goto categoryTwo;
    category = ((short)id >> 8) == 8 ? 1 : 0;
    if (!category)
        goto checkState;
categoryTwo:
    *type = 2;
    goto done;
checkState:
    shadow_get_stage_and_room(&first, &second);
    if ((first == 1 && second == 0xee) || object->kind == 0x200 || f) {
        *type = 4;
    position->quad = object->position.quad;
    position->f.y -= 3000.0f;
    direction[0] = 0.0f;
    direction[1] = 1.0f;
    direction[2] = 0.0f;
    } else {
        setDefault(object, type, position, direction);
    }
    goto done;
forced:
    setDefault(object, type, position, direction);
done:
    return;
}

/* The vector's W lane is preserved in memory by the normalization step. */
void shadow_point_ahead_of_player(float *out, const Actor_185ed0 *actor, float length, float elevation)
{
    Matrix transform;
    Vector direction = shadow_point_ahead_forward_axis;
    Vector *projected;
    int kind = 0x100;

    if (actor->kind != kind || actor->id != 0)
        return;

    character_get_joint_matrix(&transform, kind, 0, 4);
    sceVu0ApplyMatrix(&direction, &transform, &direction);
    direction.v[1] = 0.0f;
    sh3_vu_normalize3(projected = &direction, &direction);
    sh3_vu_scale4(projected, projected, length);
    out[0] = transform.row[3].v[0] + direction.v[0];
    out[1] = transform.row[3].v[1] + elevation;
    out[2] = transform.row[3].v[2] + direction.v[2];
}

void shadow_hide_player_parts_a(void)
{
    shadow_hide_parts_begin(0x100,0);
    shadow_hide_part(0x100,0,0x9);
    shadow_hide_part(0x100,0,0x12);
    shadow_hide_part(0x100,0,0x6);
}

void shadow_hide_player_parts_b(void)
{
    shadow_hide_parts_begin(0x100,0);
    shadow_hide_part(0x100,0,0x1a);
    shadow_hide_part(0x100,0,0x25);
    shadow_hide_part(0x100,0,0x27);
}

void shadow_hide_player_parts_c(void)
{
    shadow_hide_parts_begin(0x100,0);
    shadow_hide_part(0x100,0,0x20);
    shadow_hide_part(0x100,0,0x26);
    shadow_hide_part(0x100,0,0x29);
}

int shadow_is_costume_1_or_2(int x) {
    if (x == 1 || x == 2) {
        return 1;
    }
    return 0;
}

/* The ranges and stored output field describe the observed attenuation curve. */
void shadow_rules_fade_by_distance(Output *out, int amount, const Source *source,
                  float minimum, float nearDistance, float farDistance)
{
    if (source->type == 0x100) {
        float distance = sh3_distance3(source->position, source->origin->position);
        float slope = (minimum - 1.0f) / (farDistance - nearDistance);
        float factor = 1.0f + slope * (distance - nearDistance);

        if (factor < minimum)
            factor = minimum;
        if (!(factor <= 1.0f))
            factor = 1.0f;
        else if (factor < 0.0f)
            factor = 0.0f;
        out->amount = (unsigned int)((float)amount * factor);
    }
}

void shadow_rules_move_point_toward(Vec4 *arg0, const Vec4 *arg1, float arg2) {
    Vec4 v;
    sceVu0SubVector(&v, arg1, arg0);
    v.y = 0.0f;
    sceVu0Normalize(&v, &v);
    sceVu0ScaleVector(&v, &v, arg2);
    sceVu0AddVector(arg0, arg0, &v);
}

/* The two selectors and the position lookup mode are provisional. */
int shadow_rules_is_special_area(int type, int id)
{
    Vec4 pos;
    switch (type) {
    case 12:
        return 1;
    case 1:
        if (id == 30) {
            if (cutscene_get_id() != 0)
                return 0;
            character_get_position(&pos, 0x100, 0);
            if (pos.y < -1000.0f)
                return 1;
        }
        break;
    case 14:
        if (id == 31)
            return 1;
        break;
    case 3:
        if (flashlight_is_on() == 0) {
            switch (id) {
            case 33:
            case 255:
            case 31:
            case 254:
                return 1;
            }
        }
        break;
    }
    return 0;
}
