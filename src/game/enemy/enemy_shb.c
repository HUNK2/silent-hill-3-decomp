/* enemy/enemy_shb: 0x002d20b0 to 0x002d6fb0. The grouping is well supported. */

#include "character.h"
#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-fpr-v1.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-lerp-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/enemy/enemy_shb.h"
#include "game/combat/battle_attack_queue.h"
#include "game/combat/battle_interface.h"
#include "game/effect/effect_requests.h"
#include "game/enemy/enemy_manager.h"
#include "game/main/frame_time.h"
#include "game/save/game_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct Node Node;
typedef struct Object2 Object2;
typedef struct Segment Segment;
typedef struct Obj2 Obj2;
typedef struct Context Context;

/* Object fields, handler signatures and settings provisional. */
#define FIELD(p, offset, type) (*(type *)((char *)(p) + (offset)))
#define F(p, offset) FIELD(p, offset, float)
#define H(p, offset) FIELD(p, offset, unsigned short)
typedef void (*Callback)(void *);
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: shb_restart_loop_sound_on_activate @ 0x002d2420 (52 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): 2391c0c7130ec2dbdd4ffe07890c0915e1ca483dd565a7e05fe2e6c0309fb37b
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
typedef struct { u8 pad[0xa4]; u16 loop_sound_state; } S;
typedef struct { char p[0xa0]; int loop_sound_handle; unsigned short loop_sound_state; } Obj;

typedef struct JointView {
    int index;
    struct JointView *next;
    unsigned char fields[8];
    Matrix matrix;
} JointView;
typedef struct {
    unsigned char reserved[0x40];
    Matrix world_matrix;
    JointView *first_joint;
} Motion;
/* Field meaning and linked declarations are provisional. */
typedef struct { int unknown[2]; int phase; } Object;
typedef struct {
    char pad0[0x19C];
    float health;
    float max_health;
} Sub;
typedef struct {
    int f0;
    Sub *f4;
    char pad8[0x156];
    short f15E;
} Obj_2d2760;
typedef struct {
    int f0;
    Sub *f4;
    char pad8[0x80];
    float f88;
    char pad8C[0x34];
    float fC0;
    float fC4;
    float fC8;
    int padCC;
    float fD0;
    char padD4[0x8A];
    short f15E;
} Obj_2d2820;
/* Inferred hit response states and counter types. The return value of 002d6de0 is unused here. */

struct Context {
    int update_callback;
    Character *character;
    int fields[23];
    unsigned short rapid_hit_count;
    unsigned short rapid_hit_limit;
    unsigned short handgun_hit_count;
    unsigned short handgun_hit_limit;
    unsigned short sink_request_count;
    unsigned short other;
    int data70;
    float upper_duration;
    int data78;
    int previous_hit_type;
    unsigned short kill_counted;
    char reserved82[0xe];
    float provoke_damage;
    float provoke_threshold;
    float stagger_damage;
    float stagger_threshold;
    int loop_sound_handle;
    unsigned short loop_sound_state;
    char reserveda6[0xae];
    unsigned short data154;
    unsigned short state_156;
};
struct Node {
    int unknown;
    Node *joint;
    char beforePosition[56];
    Vector position;
};
struct Object2 {
    char prefix[64];
    Matrix world_matrix;
    Node *first_joint;
    Vector body_center;
};
/* Inferred wall quads, header bit meanings unknown. Coordinates and
   edge order follow the observed local points and four corner stores. */

typedef struct {
    unsigned char kind, enabled;
    short id;
    int count, flags, extra;
    Vector corner[4];
} Face;
typedef struct Entity_2d3bc0 Entity_2d3bc0;
typedef struct {
    int update_callback;
    Entity_2d3bc0 *character;
} Object_2d3bc0;
typedef struct Ent {
    char pad0[0x104];
    int f104;
} Ent;
typedef struct Obj_2d4350 {
    char update_callback[4];
    Ent *character;
    char pad1[0x6c];
    float upper_duration;
    float form_timer;
    char pad2[0x8];
    float attack_cooldown;
    char pad3[0xd4];
    unsigned short action_step;
} Obj_2d4350;
typedef struct { int update_callback; float *character; char pad[0x48]; float phase_timer; char gap[0x108]; unsigned short action_step; } Entity_2d4480;

struct Obj2 {
    char update_callback[4];
    void *character;
    char reserved08[0x5c];
    short rapid_hit_count;
    char rapid_hit_limit[2];
    short handgun_hit_count;
    char reserved6a[0x6];
    float lower_duration;
    float upper_duration;
    float form_timer;
    char pad3[8];
    float attack_cooldown;
    float attack_cooldown_duration;
    char pad4[72];
    short followup_spray_is_used;
    char pad5[134];
    unsigned short action_step;
};
/* The action, state and playback fields are inferred from similar handlers. */
/* Field purpose and the selector meaning remain provisional. */
struct Segment {
    int update_callback;
    void *character;
    char reserved08[0x64];
    short sink_request_count;
    char pad2[10];
    float form_timer;
    char pad3[8];
    float attack_cooldown;
    float attack_cooldown_duration;
    char reserved8c[0x24];
    float start[4];
    float end[4];
    float followup_spray_chance;
    unsigned short followup_spray_is_used;
    char gap[134];
    unsigned short action_step;
};
/* Object and callee declarations are provisional. */
typedef struct Object_2d4bf0 Object_2d4bf0;
typedef struct { char pad[0x20]; float position[4]; char unknown[4]; float angle; } S_2d54c0;
typedef struct Obj_2d5740 {
    char update_callback[4];
    void *character;
    char pad1[0x64];
    unsigned short sink_request_count;
    char pad2[0xa];
    int f78;
    char pad3[0x8];
    float attack_cooldown;
    float attack_cooldown_duration;
    char pad4[0xd0];
    unsigned short action_step;
} Obj_2d5740;
/* The two offsets are relative to the current animation. Effect argument roles are inferred. */
typedef struct {
    int update_callback;
    void *character;
    char reserved08[0x64];
    unsigned short sink_request_count;
    char reserved6e[0x0a];
    int timer;
    char reserved7c[8];
    float attack_cooldown, attack_cooldown_duration;
    char reserved8c[0xd0];
    unsigned short action_step;
} Object_2d5aa0;

typedef struct {
    int update_callback;
    void *character;
    char reserved[0x38];
    Vector position;
} Object_2d5dd0;
/* Inferred movement phases. Cases 4 and 5 repeat two axis divisions.
   Inferred actor and animation offsets. Animation must extend beyond frame 17. */
typedef struct Body Body;
typedef struct {
    int update_callback;
    Body *character;
    char fields[0x38],work[0x2c];
    unsigned short sink_request_count;
    char unknown[10];
    int timer;
    char reserved[8];
    float attack_cooldown,attack_cooldown_duration;
    char data[0xd0];
    unsigned short action_step;
} Actor;
typedef struct Obj_2d6270 {
    char update_callback[4];
    void *character;
    char pad1[0x64];
    unsigned short sink_request_count;
    char pad2[0xa];
    int f78;
    char pad3[0x8];
    float attack_cooldown;
    float attack_cooldown_duration;
    char pad4[0x44];
    float followup_spray_chance;
    unsigned short followup_spray_is_used;
    char pad5[0x86];
    unsigned short action_step;
} Obj_2d6270;
typedef struct { int words[3]; } Entry;
typedef struct {
    unsigned char pad0[0x4];
    void *sub;
    unsigned char pad8[0x98];
    int fa0;
    unsigned short fa4;
} Obj_2d6e80;

extern void sceVu0ApplyMatrix(Vector *, const Matrix *, const Vector *);
extern int sound_se_play_at(int, void *, int, int, float, float);
extern int sound_se_update_at(int, float, float *, int, int, int, float);
extern void player_get_position(void *);
extern void game_data_count_enemy_kill(int, int);
extern float math_wrap_angle(float);
extern float math_vector_heading(Vector *);
extern int math_random_int(void);
extern float math_random_float(void);
extern int collision_add_dynamic_walls(void);
extern void *character_get_animation_data(void *);
extern void character_set_update_callback(void *, void (*)(void *));
extern void character_start_animation(void *, int, int, const void *, void *);
extern void character_set_animation_speed(void *, int);
extern int character_is_animation_finished(void *);
extern unsigned short character_get_animation_length(void *);
extern unsigned short character_get_animation_frame(void *);
extern void battle_clear_hit(void *);
extern void battle_attack_clear(Object_2d4bf0 *object, int slot);
extern int battle_queue_attack_directed(void *, Vector *, Vector *, int);
extern void battle_collect_hits(Character *);
extern void enemy_clear_hit_result(Damage *);
extern void enemy_save_previous_transform(Sub *);
extern void enemy_submit_body_collision(Entity_2d3bc0 *, Vector *, int, Vector *, int, void (*)(void), float, float, float, float);
extern float enemy_get_distance_to_player_xz(void *);
extern float enemy_get_angle_to_player(void *);
extern int enemy_test_sector(const float *,const float *,float,float,float);
extern int enemy_is_player_in_cone(const float *position,void *unused2,float angle,float arc,float range);
extern void enemy_set_state(void *, int);
extern void enemy_set_action(void *, int);
extern void enemy_set_update_callback(void *, void (*)(void *));
extern void effect_request_hit_impact(Damage *,Vector *,int);
extern void shb_start_animation_callback(Object *object);
extern void shb_update_easy(Obj_2d2760 *o);
extern void shb_update_normal(Obj_2d2820 *o);
extern void shb_update_hard(Obj_2d2820 *o);
extern void shb_handle_damage(Context *p);
extern int shb_check_death(Context *entity, unsigned short arg1);
extern int shb_check_provoked(Context *p);
extern int shb_check_stagger(Context *a0);
extern void shb_get_lower_joint_position(Vector *result, const Object2 *object);
extern void shb_build_walls(Face *faces, float dx, float dz, float depth, float span);
extern void shb_update_lower_collision(Object_2d3bc0 *object);
extern void shb_update_upper_collision(Object_2d3bc0 *object, float x, float y, float z);
extern void shb_blend_center_point_to_lower(Object2 *object, float weight);
extern void shb_blend_center_point_to_upper(Object2 *object, float weight);
extern void shb_action_lower_idle(Obj_2d4350 *a0, float f12);
extern void shb_action_lower_recover(Entity_2d4480 *p);
extern void shb_action_rise(Obj2 *a0);
extern void shb_action_rise_and_attack(Obj2 *a0);
extern void shb_action_upper_idle(Segment *a0);
extern void shb_action_sink(Obj2 *a0);
extern void shb_action_sink_and_attack(Obj2 *a0);
extern void shb_submit_lower_strike_attacks(Object_2d4bf0 *object);
extern void shb_action_lower_strike(Segment *p);
extern void shb_action_lower_strike_hard(Segment *p);
extern void shb_spray_at_random_point(const Segment *segment, int selector);
extern void shb_action_lower_spray_positive(Segment *p);
extern void shb_action_lower_spray_positive_hard(Segment *p);
extern void shb_action_lower_spray_negative(Segment *p);
extern void shb_action_lower_spray_negative_hard(Segment *p);
extern void shb_submit_positive_attacks(Object_2d4bf0 *object);
extern void shb_action_attack_positive_side(Obj_2d5740 *a0);
extern void shb_submit_negative_attacks(Object_2d4bf0 *object);
extern void shb_action_attack_negative_side(Object_2d5aa0 *object);
extern void shb_submit_ahead_attack(Object_2d5dd0 *object);
extern void shb_action_attack_ahead(Actor *e);
extern void shb_action_upper_spray_positive(Obj_2d6270 *a0);
extern void shb_action_upper_spray_negative(Obj_2d6270 *a0);
extern void shb_action_flinch(Segment *p);
extern void shb_action_flinch_rapid(Obj2 *a0);
extern void shb_action_flinch_left(Obj2 *a0);
extern void shb_action_flinch_right(Obj2 *a0);
extern void shb_action_flinch_then_attack(Obj2 *a0);
extern void shb_action_flinch_heavy_a(Obj2 *a0);
extern void shb_action_flinch_heavy_b(Obj2 *a0);
extern int shb_play_sound(int arg0, char *arg1, float scale0);
extern void shb_update_loop_sound(Obj_2d6e80 *obj);
extern void shb_stop_loop_sound(Context *p);
extern Entry enemy_animation_table[];
extern const char shb_start_animation_clip[];
extern const Vector shb_attack_ray_end_offset;

void shb_update_upper_collision(Object_2d3bc0 *object, float x, float y, float z)
{
    extern void collision_add_dynamic_walls(void);
    extern unsigned char shb_dynamic_walls[];
    Vector nearPoint, farPoint;
    shb_get_upper_joint_position(&nearPoint, object->character);
    sh3_copy_quad(&farPoint, &nearPoint);
    nearPoint.v[1] += 25.0f;
    farPoint.v[1] += 180.0f;
    enemy_submit_body_collision(object->character, &nearPoint, 2, &farPoint, 2,
        shb_collision_callback, 50.0f, 25.0f, 360.0f, 180.0f);
    shb_build_walls((Face *)shb_dynamic_walls, x, y, 1.0f, z);
    collision_add_dynamic_walls();
}

void shb_init(void *object)
{
    extern void shb_update_easy(void *);
    extern void shb_update_normal(void *);
    extern void shb_update_hard(void *);
    extern void shb_start_animation_callback(void *);
    void *actor = FIELD(object, 4, void *);
    switch (game_data_get_action_level()) {
    case 0:
    case 1:
        enemy_set_update_callback(object, shb_update_easy);
        F(actor, 0x19c) = F(actor, 0x1a0) = 6000.0f + 300.0f * (math_random_float() - 0.5f);
        F(object, 0x94) = 150.0f;
        F(object, 0x9c) = 20.0f;
        H(object, 0x66) = 7;
        H(object, 0x6a) = 10;
        F(object, 0x70) = 10.0f;
        F(object, 0x88) = 9.0f;
        F(object, 0xc0) = 0.4f;
        F(object, 0xb0) = 0.4f;
        F(object, 0xc4) = 0.6f;
        F(object, 0xb4) = 0.6f;
        F(object, 0xc8) = 0.6f;
        F(object, 0xb8) = 0.6f;
        F(object, 0xd0) = -1.0f;
        break;
    case 2:
        enemy_set_update_callback(object, shb_update_normal);
        F(actor, 0x19c) = F(actor, 0x1a0) = 8000.0f + 300.0f * (math_random_float() - 0.5f);
        F(object, 0x94) = 200.0f;
        F(object, 0x9c) = 25.0f;
        H(object, 0x66) = 4;
        H(object, 0x6a) = 5;
        F(object, 0x70) = 20.0f;
        F(object, 0x88) = 8.0f;
        F(object, 0xc0) = 0.35f;
        F(object, 0xb0) = 0.35f;
        F(object, 0xc4) = 0.525f;
        F(object, 0xb4) = 0.525f;
        F(object, 0xc8) = 0.525f;
        F(object, 0xb8) = 0.525f;
        F(object, 0xd0) = -1.0f;
        break;
    case 3:
        enemy_set_update_callback(object, shb_update_hard);
        F(actor, 0x19c) = F(actor, 0x1a0) = 10000.0f + 300.0f * (math_random_float() - 0.5f);
        F(object, 0x94) = 250.0f;
        F(object, 0x9c) = 30.0f;
        H(object, 0x66) = 2;
        H(object, 0x6a) = 2;
        F(object, 0x70) = 40.0f;
        F(object, 0x88) = 6.0f;
        F(object, 0xc0) = 0.35f;
        F(object, 0xb0) = 0.35f;
        F(object, 0xc4) = 0.525f;
        F(object, 0xb4) = 0.525f;
        F(object, 0xc8) = 0.525f;
        F(object, 0xb8) = 0.525f;
        F(object, 0xd0) = 0.5f;
        break;
    default:
        enemy_set_update_callback(object, shb_update_hard);
        F(actor, 0x19c) = F(actor, 0x1a0) = 10000.0f + 300.0f * (math_random_float() - 0.5f);
        F(object, 0x94) = 250.0f;
        F(object, 0x9c) = 30.0f;
        H(object, 0x66) = 2;
        H(object, 0x6a) = 2;
        F(object, 0x70) = 40.0f;
        F(object, 0x88) = 6.0f;
        F(object, 0xc0) = 0.35f;
        F(object, 0xb0) = 0.35f;
        F(object, 0xc4) = 0.525f;
        F(object, 0xb4) = 0.525f;
        F(object, 0xc8) = 0.525f;
        F(object, 0xb8) = 0.525f;
        F(object, 0xd0) = 0.5f;
        break;
    }
    F(object, 0x150) = 0;
    H(object, 0x15e) = 0;
    character_set_update_callback(actor, shb_start_animation_callback);
    enemy_set_action(object, 0);
    enemy_set_state(object, 0);
    F(object, 0x90) = 0;
    F(object, 0x98) = 0;
    F(object, 0x78) = F(object, 0x70);
    F(object, 0x84) = F(object, 0x88);
    H(object, 0x80) = 0;
    H(object, 0x64) = 0;
    H(object, 0x68) = 0;
    H(object, 0x6c) = 0;
    H(object, 0xd4) = 0;
    shb_set_loop_sound_lower(object);
    F(actor, 0x104) = 0;
    F(actor, 0x110) = F(actor, 0x34);
}

#define true 1
#define false 0
void shb_restart_loop_sound_on_activate(S *a0) {
    if (a0->loop_sound_state == 2) {
        a0->loop_sound_state = 1;
    } else if (a0->loop_sound_state == 4) {
        a0->loop_sound_state = 3;
    }
}
#undef true
#undef false

void shb_stop_sounds_on_deactivate(Obj *o) {
    if (o->loop_sound_state == 2) sound_se_stop(0x42e0, o->loop_sound_handle);
    else if (o->loop_sound_state == 4) sound_se_stop(0x42e1, o->loop_sound_handle);
    effect_stop_enemy_214_spray_sounds();
}

/* SH3_RODATA 0x003c77c0 */
void shb_get_attack_ray(Vector *origin, Vector *direction, const Motion *motion, int attachment)
{
    Vector point, tip, delta;
    Matrix world, jointMatrix;
    Vector reference;
    int depth;
    int i;
    JointView *joint;

    reference = shb_attack_ray_end_offset;
    sh3_copy_matrix4(&world, &motion->world_matrix);
    joint = motion->first_joint;
    /* Depth is defined for the attachment IDs used by the original dispatch. */
    switch (attachment) {
    case 194:
        depth = 19;
        break;
    case 192:
    case 195:
        depth = 28;
        break;
    case 193:
    case 196:
        depth = 30;
        break;
    case 197:
        depth = 18;
        break;
    case 198:
        depth = 27;
        break;
    case 199:
        depth = 29;
        break;
    case 200:
        depth = 17;
        break;
    }
    for (i = 0; i < depth; ++i)
        joint = joint->next;

    sh3_copy_matrix4(&jointMatrix, &joint->matrix);
    sh3_copy_quad(&point, &joint->matrix.row[3]);
    jointMatrix.row[3].v[3] = 1.0f;
    jointMatrix.row[3].v[2] = 0.0f;
    jointMatrix.row[3].v[1] = 0.0f;
    jointMatrix.row[3].v[0] = 0.0f;
    sceVu0ApplyMatrix(&point, &world, &point);
    sh3_copy_quad(origin, &point);
    sceVu0ApplyMatrix(&tip, &jointMatrix, &reference);
    tip.v[0] += joint->matrix.row[3].v[0];
    tip.v[1] += joint->matrix.row[3].v[1];
    tip.v[2] += joint->matrix.row[3].v[2];
    tip.v[3] = joint->matrix.row[3].v[3];
    sceVu0ApplyMatrix(&tip, &world, &tip);
    sh3_vec_direction(&point, &tip, &delta);
    sh3_vu_normalize3(direction, &delta);
}

void shb_start_animation_callback(Object *object)
{
    switch (object->phase) {
    case 0:
        character_start_animation(object, 0, 0, shb_start_animation_clip, character_get_animation_data(object));
        ++object->phase;
        break;
    case 1:
        break;
    }
}

void shb_update_easy(Obj_2d2760 *o) {
    Sub *s;

    game_data_add_time(4);
    enemy_save_previous_transform(o->f4);
    shb_update_timers((float *)o);
    shb_handle_damage((Context *)o);
    shb_run_action_easy((unsigned short *)o);
    shb_update_loop_sound((Obj_2d6e80 *)o);
    s = o->f4;
    {
        int low = s->health > 0.5f * s->max_health ? 0 : 1;
        if (low) {
            o->f15E = 2;
            return;
        }
        if (s->health <= 0.75f * s->max_health) {
            o->f15E = 1;
        }
    }
}

void shb_update_normal(Obj_2d2820 *o) {
    Sub *s;
    int low;

    game_data_add_time(4);
    enemy_save_previous_transform(o->f4);
    shb_update_timers((float *)o);
    shb_handle_damage((Context *)o);
    shb_run_action_normal((unsigned short *)o);
    shb_update_loop_sound((Obj_2d6e80 *)o);
    s = o->f4;
    low = s->health > 0.5f * s->max_health ? 0 : 1;
    if (low) {
        o->f15E = 2;
        o->fC0 = 0.25f;
        o->fC4 = 0.375f;
        o->fC8 = 0.375f;
        o->f88 = 7.0f;
        o->fD0 = 1.0f;
    } else if (s->health <= 0.75f * s->max_health) {
        o->f15E = 1;
        o->fC0 = 0.3f;
        o->fC4 = 0.45f;
        o->fC8 = 0.45f;
        o->f88 = 7.5f;
        o->fD0 = 0.5f;
    }
}

void shb_update_hard(Obj_2d2820 *o) {
    Sub *s;
    int low;

    game_data_add_time(4);
    enemy_save_previous_transform(o->f4);
    shb_update_timers((float *)o);
    shb_handle_damage((Context *)o);
    shb_run_action_hard((unsigned short *)o);
    shb_update_loop_sound((Obj_2d6e80 *)o);
    s = o->f4;
    low = s->health > 0.5f * s->max_health ? 0 : 1;
    if (low) {
        o->f15E = 2;
        o->fC0 = 0.1f;
        o->fC4 = 0.15f;
        o->fC8 = 0.15f;
        o->f88 = 5.0f;
        o->fD0 = 1.0f;
    } else if (s->health <= 0.75f * s->max_health) {
        o->f15E = 1;
        o->fC0 = 0.2f;
        o->fC4 = 0.3f;
        o->fC8 = 0.3f;
        o->f88 = 5.0f;
        o->fD0 = 1.0f;
    }
}

void shb_update_timers(float *p)
{
    p[0x78/4] -= frame_get_seconds();
    if (p[0x78/4]<=0.0f) p[0x78/4]=0.0f;
    p[0x84/4] -= frame_get_seconds();
    if (p[0x84/4]<=0.0f) p[0x84/4]=0.0f;
}

/* SH3_RODATA 0x003c77f0 */
void shb_handle_damage(Context *p)
{
    extern int shb_play_sound(int arg0, char *arg1, float scale0);
    Character *actor=p->character;
    Damage *hit;
    Vector position;
    int type;
    float angle;
    battle_collect_hits(actor);
    hit=&actor->damage;
    type=battle_attack_get_hit_type(hit->attack);
    shb_get_upper_joint_position((Vector *)&position,actor);
    switch(p->state_156){
    case 0:
        if(type){
            shb_add_provoke_damage((unsigned char *)p);
            if(shb_check_provoked(p)){
                enemy_set_action(p,2);
                enemy_set_state(p,7);
                p->upper_duration=40.0f;
            }
            if(hit->attack==0x25) effect_request_hit_impact(hit,&hit->direction,0);
            else if(hit->attack!=0x26 && p->previous_hit_type!=type) effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 1:
        switch(type){
        case 1:
            shb_apply_damage((unsigned char *)p);
            if(shb_check_death(p,hit->attack)){
                enemy_set_action(p,13);
            } else {
                if(shb_check_stagger(p)){
                    enemy_set_action(p,13);
                    enemy_set_state(p,3);
                }
                if(hit->attack==1 || hit->attack==2 || hit->attack==0x46 || hit->attack==0x47){
                    p->handgun_hit_count++;
                    if(p->handgun_hit_count>=p->handgun_hit_limit){
                        p->sink_request_count++;
                        p->handgun_hit_count=0;
                        shb_start_upper_attack((unsigned char *)p);
                    }
                }
                shb_play_sound(0x42e5, (void *)(&position), 1.0f);
            }
            if(hit->attack==0x25) effect_request_hit_impact(hit,&hit->direction,0);
            else if(hit->attack!=0x26) effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 2:
            shb_apply_damage((unsigned char *)p);
            if(shb_check_death(p,hit->attack)){
                enemy_set_action(p,13);
            } else {
                if(shb_check_stagger(p)){
                    enemy_set_action(p,13);
                    enemy_set_state(p,4);
                }
                if(p->previous_hit_type!=type) shb_play_sound(0x42e5, (void *)(&position), 1.0f);
            }
            if(p->previous_hit_type!=type) effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 3:
            shb_apply_damage((unsigned char *)p);
            if(shb_check_death(p,hit->attack)){
                enemy_set_action(p,17);
            } else {
                if(shb_check_stagger(p)){
                    enemy_set_action(p,17);
                    if(hit->attack==4){
                        enemy_set_state(p,5);
                        p->sink_request_count=1;
                    } else enemy_set_state(p,3);
                }
                shb_play_sound(0x42e8, (void *)(&position), 1.0f);
            }
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 4:
            shb_apply_damage((unsigned char *)p);
            angle=math_wrap_angle(math_vector_heading(&hit->direction)-actor->rotation.v[1]);
            if(shb_check_death(p,hit->attack)){
                if(angle<=0.0f) enemy_set_action(p,15);
                else enemy_set_action(p,16);
            } else {
                if(shb_check_stagger(p)){
                    if(angle<=0.0f) enemy_set_action(p,15);
                    else enemy_set_action(p,16);
                    enemy_set_state(p,3);
                }
                shb_play_sound(0x42e8, (void *)(&position), 1.0f);
            }
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 5:
            shb_apply_damage((unsigned char *)p);
            angle=math_wrap_angle(math_vector_heading(&hit->direction)-actor->rotation.v[1]);
            if(shb_check_death(p,hit->attack)){
                if(angle<=0.0f) enemy_set_action(p,15);
                else enemy_set_action(p,16);
            } else {
                if(shb_check_stagger(p)){
                    if(angle<=0.0f) enemy_set_action(p,15);
                    else enemy_set_action(p,16);
                    enemy_set_state(p,4);
                }
                if(p->previous_hit_type!=type) shb_play_sound(0x42e8, (void *)(&position), 1.0f);
            }
            if(p->previous_hit_type!=type) effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 6:
            shb_apply_damage((unsigned char *)p);
            if(shb_check_death(p,hit->attack)){
                switch(hit->attack){
                case 0x15: case 0x24: case 0x3c: case 0x44:
                    enemy_set_action(p,18);
                    break;
                case 0x16: case 0x3d: case 0x45:
                    enemy_set_action(p,19);
                    break;
                }
            } else {
                if(shb_check_stagger(p)){
                    switch(hit->attack){
                    case 0x15: case 0x24: case 0x3c: case 0x44:
                        enemy_set_action(p,18);
                        enemy_set_state(p,3);
                        break;
                    case 0x16: case 0x3d: case 0x45:
                        enemy_set_action(p,19);
                        enemy_set_state(p,3);
                        break;
                    }
                }
                shb_play_sound(0x42e8, (void *)(&position), 1.0f);
            }
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 7:
            shb_apply_damage((unsigned char *)p);
            if(shb_check_death(p,hit->attack)){
                switch(hit->attack){
                case 0x1e: case 0x2f:
                    enemy_set_action(p,18);
                    break;
                case 0x1d: case 0x2e:
                    enemy_set_action(p,19);
                    break;
                }
            } else {
                if(shb_check_stagger(p)){
                    switch(hit->attack){
                    case 0x1e: case 0x2f:
                        enemy_set_action(p,18);
                        enemy_set_state(p,4);
                        break;
                    case 0x1d: case 0x2e:
                        enemy_set_action(p,19);
                        enemy_set_state(p,4);
                        break;
                    }
                }
                if(p->previous_hit_type!=type) shb_play_sound(0x42e8, (void *)(&position), 1.0f);
            }
            if(p->previous_hit_type!=type) effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 8:
            shb_apply_damage((unsigned char *)p);
            if(shb_check_death(p,hit->attack)){
                enemy_set_action(p,14);
            } else {
                if(shb_check_stagger(p)){
                    enemy_set_action(p,14);
                    enemy_set_state(p,6);
                    p->rapid_hit_count++;
                    if(p->rapid_hit_count>30) p->rapid_hit_count=30;
                }
                if(p->previous_hit_type!=type) shb_play_sound(0x42e5, (void *)(&position), 1.0f);
            }
            if(p->previous_hit_type!=type) effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        }
        break;
    case 4:
        switch(type){
        case 2: case 5: case 7:
            hit->health-=hit->amount;
            shb_check_death(p,hit->attack);
            break;
        }
        break;
    case 5:
        if(hit->attack==4){
            hit->health-=hit->amount;
            if(!shb_check_death(p,hit->attack)) effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 6:
        if(type==8){
            hit->health-=hit->amount;
            if(!shb_check_death(p,hit->attack)){
                p->rapid_hit_count++;
                if(p->rapid_hit_count%3==0){
                    enemy_set_action(p,14);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                    shb_play_sound(0x42e5, (void *)(&position), 1.0f);
                }
                if(p->rapid_hit_count>=p->rapid_hit_limit){
                    p->sink_request_count++;
                    p->rapid_hit_count=0;
                    shb_start_upper_attack((unsigned char *)p);
                }
            }
        }
        break;
    }
    p->previous_hit_type=type;
    enemy_clear_hit_result(hit);
}

void shb_add_provoke_damage(unsigned char * object0)
{
    unsigned char * value0;
    float value1;
    float value2;

    value0 = *(unsigned char * *)(object0 + 4);
    value1 = *(float *)(object0 + 0x90);
    value2 = *(float *)(value0 + 0x178);
    *(float *)(object0 + 0x90) = (value1 + value2);
    player_get_position((object0 + 16));
}

void shb_apply_damage(unsigned char *object0) {
    unsigned char *value0 = *(unsigned char **)(object0 + 4);
    *(float *)(value0 + 0x19c) -= *(float *)(value0 + 0x178);
    *(float *)(object0 + 0x98) += *(float *)(value0 + 0x17c);
    player_get_position(object0 + 16);
}

int shb_check_death(Context *entity, unsigned short arg1)
{
    int result;
    Character *animation = entity->character;
    Damage *status = &animation->damage;
    if (status->health <= 0.0f) {
        status->health = -1.0f;
        if (entity->kill_counted == 0) {
            game_data_count_enemy_kill(0x214, arg1);
            entity->kill_counted = 1;
        }
        enemy_set_state(entity, 8);
        enemy_set_boss_defeated(5);
        shb_stop_loop_sound(entity);
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

 int shb_check_provoked(Context *p) { int r=0; if (!(p->provoke_damage < p->provoke_threshold)) { p->provoke_damage=0; p->stagger_damage=0; r=1; } return r; }

#define true 1
#define false 0
int shb_check_stagger(Context *a0) {
    int ret = 0;
    if (a0->stagger_damage >= a0->stagger_threshold) {
        a0->stagger_damage -= a0->stagger_threshold;
        if (a0->stagger_damage > 2.0f * a0->stagger_threshold) {
            a0->stagger_damage = 2.0f * a0->stagger_threshold;
        }
        ret = 1;
    }
    return ret;
}
#undef true
#undef false

/* The source matrix, joint position, and destination are aligned. */
void shb_get_upper_joint_position(Vector *result, const void *record)
{
    Matrix matrix;
    const Object2 *object = record;
    int i;
    sh3_copy_matrix4(&matrix, &object->world_matrix);
    record = object->first_joint;
    for (i = 0; i < 17; ++i)
        record = ((const Node *)record)->joint;

    sh3_copy_quad(result, &((const Node *)record)->position);
    sceVu0ApplyMatrix(result, &matrix, result);
}

/* The source matrix and both vector addresses are aligned. */
void shb_get_lower_joint_position(Vector *result, const Object2 *object)
{
    Matrix matrix;
    sh3_copy_matrix4(&matrix, &object->world_matrix);
    sh3_copy_quad(result, &object->first_joint->joint->position);
    sceVu0ApplyMatrix(result, &matrix, result);
}

void shb_build_walls(Face *faces, float dx, float dz, float depth, float span)
{
    Vector p0, p1, p2, p3, p4, p5, p6, p7, p8, p9;
    int i;
    for (i=0; i<8; ++i) {
        faces[i].kind=1;
        faces[i].enabled=1;
        faces[i].id=0;
        faces[i].count=4;
        faces[i].flags=4096;
        faces[i].extra=0;
    }
    p0.v[0] = 18600.0f+dx;
    p0.v[1] = -500.0f;
    p0.v[2] = 24300.0f;
    p0.v[3] = 1.0f;
    p1.v[0] = 18600.0f+dx;
    p1.v[1] = -500.0f;
    p1.v[2] = 24300.0f-100.0f*depth;
    p1.v[3] = 1.0f;
    p2.v[0] = 19400.0f+dx;
    p2.v[1] = -500.0f;
    p2.v[2] = 24300.0f-100.0f*depth;
    p2.v[3] = 1.0f;
    p3.v[0] = 19750.0f+dx;
    p3.v[1] = -500.0f;
    p3.v[2] = 24300.0f-300.0f*depth+dz;
    p3.v[3] = 1.0f;
    p4.v[0] = 19950.0f+dx+35.0f*span;
    p4.v[1] = -500.0f;
    p4.v[2] = 24300.0f-825.0f*depth+dz+130.0f*span;
    p4.v[3] = 1.0f;
    p5.v[0] = 20200.0f+dx-35.0f*span;
    p5.v[1] = -500.0f;
    p5.v[2] = 24300.0f-825.0f*depth+dz+130.0f*span;
    p5.v[3] = 1.0f;
    p6.v[0] = 20350.0f+dx;
    p6.v[1] = -500.0f;
    p6.v[2] = 24300.0f-450.0f*depth+dz;
    p6.v[3] = 1.0f;
    p7.v[0] = 20650.0f+dx;
    p7.v[1] = -500.0f;
    p7.v[2] = 24300.0f-100.0f*depth;
    p7.v[3] = 1.0f;
    p8.v[0] = 21500.0f+dx;
    p8.v[1] = -500.0f;
    p8.v[2] = 24300.0f-100.0f*depth;
    p8.v[3] = 1.0f;
    p9.v[0] = 21500.0f+dx;
    p9.v[1] = -500.0f;
    p9.v[2] = 24300.0f;
    p9.v[3] = 1.0f;
    sh3_copy_quad(&faces[0].corner[0], &p0);
    sh3_copy_quad(&faces[0].corner[1], &p1);
    sh3_copy_quad(&faces[0].corner[2], &p1);
    faces[0].corner[2].v[1] = 0.0f;
    sh3_copy_quad(&faces[0].corner[3], &p0);
    faces[0].corner[3].v[1] = 0.0f;
    sh3_copy_quad(&faces[1].corner[0], &p8);
    sh3_copy_quad(&faces[1].corner[1], &p9);
    sh3_copy_quad(&faces[1].corner[2], &p9);
    faces[1].corner[2].v[1] = 0.0f;
    sh3_copy_quad(&faces[1].corner[3], &p8);
    faces[1].corner[3].v[1] = 0.0f;
    sh3_copy_quad(&faces[2].corner[0], &p1);
    sh3_copy_quad(&faces[2].corner[1], &p8);
    sh3_copy_quad(&faces[2].corner[2], &p8);
    faces[2].corner[2].v[1] = 0.0f;
    sh3_copy_quad(&faces[2].corner[3], &p1);
    faces[2].corner[3].v[1] = 0.0f;
    sh3_copy_quad(&faces[3].corner[0], &p2);
    sh3_copy_quad(&faces[3].corner[1], &p3);
    sh3_copy_quad(&faces[3].corner[2], &p3);
    faces[3].corner[2].v[1] = 0.0f;
    sh3_copy_quad(&faces[3].corner[3], &p2);
    faces[3].corner[3].v[1] = 0.0f;
    sh3_copy_quad(&faces[4].corner[0], &p6);
    sh3_copy_quad(&faces[4].corner[1], &p7);
    sh3_copy_quad(&faces[4].corner[2], &p7);
    faces[4].corner[2].v[1] = 0.0f;
    sh3_copy_quad(&faces[4].corner[3], &p6);
    faces[4].corner[3].v[1] = 0.0f;
    sh3_copy_quad(&faces[5].corner[0], &p3);
    sh3_copy_quad(&faces[5].corner[1], &p4);
    sh3_copy_quad(&faces[5].corner[2], &p4);
    faces[5].corner[2].v[1] = 0.0f;
    sh3_copy_quad(&faces[5].corner[3], &p3);
    faces[5].corner[3].v[1] = 0.0f;
    sh3_copy_quad(&faces[6].corner[0], &p5);
    sh3_copy_quad(&faces[6].corner[1], &p6);
    sh3_copy_quad(&faces[6].corner[2], &p6);
    faces[6].corner[2].v[1] = 0.0f;
    sh3_copy_quad(&faces[6].corner[3], &p5);
    faces[6].corner[3].v[1] = 0.0f;
    sh3_copy_quad(&faces[7].corner[0], &p4);
    sh3_copy_quad(&faces[7].corner[1], &p5);
    sh3_copy_quad(&faces[7].corner[2], &p5);
    faces[7].corner[2].v[1] = 0.0f;
    sh3_copy_quad(&faces[7].corner[3], &p4);
    faces[7].corner[3].v[1] = 0.0f;
    faces[8].kind=0;
    faces[8].enabled=0;
    faces[8].id=0;
    faces[8].count=0;
    faces[8].flags=0;
    faces[8].extra=0;
    for (i=0; i<4; ++i) {
        faces[8].corner[i].v[0] = 0.0f;
        faces[8].corner[i].v[1] = 0.0f;
        faces[8].corner[i].v[2] = 0.0f;
        faces[8].corner[i].v[3] = 1.0f;
    }
}

void shb_collision_callback(void) {}

static inline void startTransition(Entity_2d3bc0 *entity, Vector *nearPoint, Vector *farPoint,
    float farDistance, float nearDistance)
{
    enemy_submit_body_collision(entity, nearPoint, 2, farPoint, 2,
        shb_collision_callback, nearDistance, 25.0f, farDistance, 250.0f);
}
/* Both vectors use the stack's quadword alignment. */
void shb_update_lower_collision(Object_2d3bc0 *object)
{
    Vector nearPoint, farPoint;
    float farDistance;
    shb_get_lower_joint_position(&nearPoint, (Object2 *)object->character);
    sh3_copy_quad(&farPoint, &nearPoint);
    nearPoint.v[1] += 25.0f;
    farPoint.v[1] += 250.0f;
    startTransition(object->character, &nearPoint, &farPoint, farDistance = 500.0f, 50.0f);
}

int shb_update_walls_sinking(void *unused1, float x) {
    extern char shb_dynamic_walls[];
     shb_build_walls((Face *)shb_dynamic_walls,0.0f,0.0f,1.0f-x,0.0f); return collision_add_dynamic_walls(); }

int shb_update_walls_rising(void *unused1, float x) {
    extern char shb_dynamic_walls[];
     shb_build_walls((Face *)shb_dynamic_walls,0.0f,0.0f,x,0.0f); return collision_add_dynamic_walls(); }

void shb_update_lower_center_point(int arg0)
{
    shb_get_lower_joint_position((Vector *)((arg0 + 0x90)), (Object2 *)arg0);
}

void shb_update_upper_center_point(int arg0)
{
    shb_get_upper_joint_position((Vector *)((arg0 + 0x90)), (void *)arg0);
}

void shb_blend_center_point_to_lower(Object2 *object, float weight)
{
    Vector from, to;
    shb_get_upper_joint_position(&from, object);
    shb_get_lower_joint_position(&to, object);
    sh3_lerp3(&from, &to, weight, &object->body_center);
}

void shb_blend_center_point_to_upper(Object2 *object, float weight)
{
    Vector to, from;
    shb_get_upper_joint_position(&to, object);
    shb_get_lower_joint_position(&from, object);
    sh3_lerp3(&from, &to, weight, &object->body_center);
}

/* SH3_RODATA 0x003c7820 */
void shb_run_action_easy(unsigned short *p)
{
    switch(p[0x15a/2]){
    case 0: shb_action_lower_idle((Obj_2d4350 *)p,30.0f); return;
    case 1: shb_action_lower_recover((Entity_2d4480 *)p); break;
    case 2: shb_action_rise((Obj2 *)p); break;
    case 3: shb_action_upper_idle((Segment *)p); break;
    case 4: shb_action_sink((Obj2 *)p); break;
    case 5: shb_action_lower_strike((Segment *)p); break;
    case 6: shb_action_lower_spray_positive((Segment *)p); break;
    case 7: shb_action_lower_spray_negative((Segment *)p); break;
    case 8: shb_action_attack_positive_side((Obj_2d5740 *)p); break;
    case 9: shb_action_attack_negative_side((Object_2d5aa0 *)p); break;
    case 10: shb_action_attack_ahead((Actor *)p); break;
    case 11: shb_action_upper_spray_positive((Obj_2d6270 *)p); break;
    case 12: shb_action_upper_spray_negative((Obj_2d6270 *)p); break;
    case 13: shb_action_flinch((Segment *)p); break;
    case 14: shb_action_flinch_rapid((Obj2 *)p); break;
    case 15: shb_action_flinch_left((Obj2 *)p); break;
    case 16: shb_action_flinch_right((Obj2 *)p); break;
    case 17: shb_action_flinch_then_attack((Obj2 *)p); break;
    case 18: shb_action_flinch_heavy_a((Obj2 *)p); break;
    case 19: shb_action_flinch_heavy_b((Obj2 *)p); break;
    }
}

/* SH3_RODATA 0x003c7870 */
void shb_run_action_normal(unsigned short *p)
{
    switch(p[0x15a/2]){
    case 0: shb_action_lower_idle((Obj_2d4350 *)p,20.0f); return;
    case 1: shb_action_lower_recover((Entity_2d4480 *)p); break;
    case 2: shb_action_rise((Obj2 *)p); break;
    case 3: shb_action_upper_idle((Segment *)p); break;
    case 4: shb_action_sink((Obj2 *)p); break;
    case 5: shb_action_lower_strike((Segment *)p); break;
    case 6: shb_action_lower_spray_positive((Segment *)p); break;
    case 7: shb_action_lower_spray_negative((Segment *)p); break;
    case 8: shb_action_attack_positive_side((Obj_2d5740 *)p); break;
    case 9: shb_action_attack_negative_side((Object_2d5aa0 *)p); break;
    case 10: shb_action_attack_ahead((Actor *)p); break;
    case 11: shb_action_upper_spray_positive((Obj_2d6270 *)p); break;
    case 12: shb_action_upper_spray_negative((Obj_2d6270 *)p); break;
    case 13: shb_action_flinch((Segment *)p); break;
    case 14: shb_action_flinch_rapid((Obj2 *)p); break;
    case 15: shb_action_flinch_left((Obj2 *)p); break;
    case 16: shb_action_flinch_right((Obj2 *)p); break;
    case 17: shb_action_flinch_then_attack((Obj2 *)p); break;
    case 18: shb_action_flinch_heavy_a((Obj2 *)p); break;
    case 19: shb_action_flinch_heavy_b((Obj2 *)p); break;
    }
}

/* SH3_RODATA 0x003c78c0 */
void shb_run_action_hard(unsigned short *p)
{
    switch(p[0x15a/2]){
    case 0: shb_action_lower_idle((Obj_2d4350 *)p,10.0f); return;
    case 1: shb_action_lower_recover((Entity_2d4480 *)p); break;
    case 2: shb_action_rise_and_attack((Obj2 *)p); break;
    case 3: shb_action_upper_idle((Segment *)p); break;
    case 4: shb_action_sink_and_attack((Obj2 *)p); break;
    case 5: shb_action_lower_strike_hard((Segment *)p); break;
    case 6: shb_action_lower_spray_positive_hard((Segment *)p); break;
    case 7: shb_action_lower_spray_negative_hard((Segment *)p); break;
    case 8: shb_action_attack_positive_side((Obj_2d5740 *)p); break;
    case 9: shb_action_attack_negative_side((Object_2d5aa0 *)p); break;
    case 10: shb_action_attack_ahead((Actor *)p); break;
    case 11: shb_action_upper_spray_positive((Obj_2d6270 *)p); break;
    case 12: shb_action_upper_spray_negative((Obj_2d6270 *)p); break;
    case 13: shb_action_flinch((Segment *)p); break;
    case 14: shb_action_flinch_rapid((Obj2 *)p); break;
    case 15: shb_action_flinch_left((Obj2 *)p); break;
    case 16: shb_action_flinch_right((Obj2 *)p); break;
    case 17: shb_action_flinch_then_attack((Obj2 *)p); break;
    case 18: shb_action_flinch_heavy_a((Obj2 *)p); break;
    case 19: shb_action_flinch_heavy_b((Obj2 *)p); break;
    }
}

void shb_action_lower_idle(Obj_2d4350 *a0, float f12) {
    Ent *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        ent->f104 = 0;
        shb_play_animation((char *)a0, 0x14e9, 1);
        a0->action_step++;
    case 1:
        break;
    }
    if (a0->attack_cooldown <= 0.0f) {
        if (shb_is_player_in_front((unsigned char *)ent)) {
            enemy_set_action(a0, 5);
        } else if (shb_is_player_on_positive_side((int)ent)) {
            enemy_set_action(a0, 6);
        } else {
            enemy_set_action(a0, 7);
        }
    }
    if (a0->form_timer <= 0.0f) {
        enemy_set_action(a0, 2);
        enemy_set_state(a0, 7);
        a0->form_timer = 0.0f;
        a0->upper_duration = f12;
    }
    shb_update_lower_collision((Object_2d3bc0 *)a0);
    shb_update_lower_center_point((int)ent);
}

void shb_action_lower_recover(Entity_2d4480 *p)
{
    float *a=p->character;
    float delta,timer;
    switch(p->action_step){
    case 0:
        a[0x104/4]=0.0f;
        p->phase_timer=1.0f;
        ++p->action_step;
    case 1:
        delta=frame_get_seconds();
        timer=p->phase_timer-delta;
        p->phase_timer=timer;
        if(timer<=0.0f){
            shb_play_animation((char *)p,0x14fb,1);
            p->phase_timer=0.0f;
            ++p->action_step;
        }
        break;
    case 2:
        if(character_is_animation_finished(a)) enemy_set_action(p,0);
        break;
    }
    shb_update_lower_collision((Object_2d3bc0 *)p);
    shb_update_lower_center_point((int)a);
}

void shb_action_rise(Obj2 *a0) {
    extern int shb_play_sound(int arg0, char *arg1, float scale0);
    void *ent = a0->character;
    Vector buf;
    int frame, total;
    float values[2];
    float t;
    switch (a0->action_step) {
    case 0:
        shb_play_animation((char *)a0, 0x14ea, 1);
        enemy_set_state(a0, 7);
        shb_stop_loop_sound((Context *)a0);
        shb_get_upper_joint_position((Vector *)&buf, ent);
        shb_play_sound(0x42e6, (void *)(&buf), 1.0f);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 3);
            enemy_set_state(a0, 1);
            a0->form_timer = a0->upper_duration;
            a0->attack_cooldown = a0->attack_cooldown_duration;
            a0->rapid_hit_count = 0;
            a0->handgun_hit_count = 0;
            a0->followup_spray_is_used = 0;
            shb_set_loop_sound_upper((unsigned short *)a0);
        }
        break;
    }
    frame = (unsigned short)character_get_animation_frame(ent);
    total = (unsigned short)character_get_animation_length(ent);
    values[0] = sh3_fpr_bits(frame);
    values[1] = sh3_fpr_bits(total);
    t = sh3_fpr_convert(values[0]) / sh3_fpr_convert(values[1]);
    shb_update_walls_rising(a0, t);
    shb_blend_center_point_to_upper(ent, t);
}

void shb_action_rise_and_attack(Obj2 *a0) {
    extern int shb_play_sound(int arg0, char *arg1, float scale0);
    void *ent = a0->character;
    Vector buf;
    int frame, total;
    float values[2];
    float t;

    switch (a0->action_step) {
    case 0:
        shb_play_animation((char *)a0, 0x14ea, 1);
        enemy_set_state(a0, 7);
        shb_stop_loop_sound((Context *)a0);
        shb_get_upper_joint_position((Vector *)&buf, ent);
        shb_play_sound(0x42e6, (void *)(&buf), 1.0f);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            if (shb_is_player_strictly_on_positive_side((void *)ent)) {
                enemy_set_action(a0, 8);
            } else {
                enemy_set_action(a0, 9);
            }
            a0->form_timer = a0->upper_duration;
            a0->attack_cooldown = a0->attack_cooldown_duration;
            a0->rapid_hit_count = 0;
            a0->handgun_hit_count = 0;
            a0->followup_spray_is_used = 0;
            shb_set_loop_sound_upper((unsigned short *)a0);
        }
        break;
    }
    frame = (unsigned short)character_get_animation_frame(ent);
    total = (unsigned short)character_get_animation_length(ent);
    values[0] = sh3_fpr_bits(frame);
    values[1] = sh3_fpr_bits(total);
    t = sh3_fpr_convert(values[0]) / sh3_fpr_convert(values[1]);
    shb_update_walls_rising(a0, t);
    shb_blend_center_point_to_upper(ent, t);
}

void shb_action_upper_idle(Segment *a0) {
    void *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        shb_play_animation((char *)a0, 0x14eb, 1);
        a0->action_step++;
    case 1:
        break;
    }
    if (a0->attack_cooldown <= 0.0f) {
        shb_start_upper_attack((unsigned char *)a0);
    }
    if (a0->form_timer <= 0.0f) {
        enemy_set_action(a0, 4);
        enemy_set_state(a0, 7);
        a0->form_timer = 0.0f;
        a0->sink_request_count = 0;
    }
    shb_update_upper_collision((Object_2d3bc0 *)a0, 0.0f, 0.0f, 0.0f);
    shb_update_upper_center_point((int)ent);
}

void shb_action_sink(Obj2 *a0) {
    void *ent = a0->character;
    int frame, total;
    float values[2],t;
    switch (a0->action_step) {
    case 0:
        shb_play_animation((char *)a0, 0x14ec, 1);
        enemy_set_state(a0, 7);
        shb_stop_loop_sound((Context *)a0);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 0);
            enemy_set_state(a0, 0);
            a0->form_timer = a0->lower_duration;
            a0->attack_cooldown = a0->attack_cooldown_duration;
            a0->followup_spray_is_used = 0;
            shb_set_loop_sound_lower((unsigned short *)a0);
        }
        break;
    }
    frame = (unsigned short)character_get_animation_frame(ent);
    total = (unsigned short)character_get_animation_length(ent);
    values[0] = sh3_fpr_bits(frame);
    values[1] = sh3_fpr_bits(total);
    t = sh3_fpr_convert(values[0]) / sh3_fpr_convert(values[1]);
    shb_update_walls_sinking(a0, t);
    shb_blend_center_point_to_lower(ent, t);
}

void shb_action_sink_and_attack(Obj2 *a0) {
    extern void shb_stop_loop_sound(Obj2 *);
    void *ent = a0->character;
    int frame;
    unsigned short total;
    float values[2],t;
    switch (a0->action_step) {
    case 0:
        shb_play_animation((char *)a0, 0x14ec, 1);
        enemy_set_state(a0, 7);
        shb_stop_loop_sound(a0);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 5);
            enemy_set_state(a0, 0);
            a0->form_timer = a0->lower_duration;
            a0->attack_cooldown = a0->attack_cooldown_duration;
            a0->followup_spray_is_used = 0;
            shb_set_loop_sound_lower((unsigned short *)a0);
        }
        break;
    }
    frame = (unsigned short)character_get_animation_frame(ent);
    total = (unsigned short)character_get_animation_length(ent);
    values[0] = sh3_fpr_bits(frame);
    values[1] = sh3_fpr_bits(total);
    t = sh3_fpr_convert(values[0]) / sh3_fpr_convert(values[1]);
    shb_update_walls_sinking(a0, t);
    shb_blend_center_point_to_lower(ent, t);
}

int shb_is_player_in_front(unsigned char * object0)
{
    float value0;

    value0 = *(float *)(object0 + 0x34);
    return enemy_is_player_in_cone((const float *)(object0 + 0x20), object0, value0, 1.5707964f, 1900.0f);
}

int shb_is_player_on_positive_side(int arg0)
{
    float fVar1;

    fVar1 = enemy_get_angle_to_player((void *)(arg0 + 0x20));
    fVar1 = math_wrap_angle(fVar1 - *(float *)(arg0 + 0x34));
    {
        int result = 1;
        if (fVar1 < 0.0f) result = 0;
        return result;
    }
}

void shb_submit_lower_strike_attacks(Object_2d4bf0 *object)
{
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0xc0, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0xc1, 1);
}

void shb_action_lower_strike(Segment *p)
{
    extern int shb_play_sound(int arg0, char *arg1, float scale0);
    void *actor = p->character;
    float position[4];
    switch (p->action_step) {
    case 0:
        shb_play_animation((char *)p, 0x14ed, 1);
        battle_clear_hit(actor);
        shb_get_upper_joint_position((Vector *)position, actor);
        shb_play_sound(0x42e7, (void *)position, 1.0f);
        ++p->action_step;
        /* Fall through. */
    case 1:
        shb_submit_lower_strike_attacks(actor);
        ++p->action_step;
        break;
    case 2:
        shb_submit_lower_strike_attacks(actor);
        if (character_is_animation_finished(actor)) {
            enemy_set_action(p, 1);
            p->attack_cooldown = p->attack_cooldown_duration;
        }
        break;
    }
    shb_update_lower_collision((Object_2d3bc0 *)p);
    shb_update_lower_center_point((int)actor);
}

void shb_action_lower_strike_hard(Segment *p)
{
    extern int shb_play_sound(int arg0, char *arg1, float scale0);
    void *actor = p->character;
    float position[4];
    switch (p->action_step) {
    case 0:
        shb_play_animation((char *)p, 0x14ed, 1);
        battle_clear_hit(actor);
        shb_get_upper_joint_position((Vector *)position, actor);
        shb_play_sound(0x42e7, (void *)position, 1.0f);
        ++p->action_step;
        /* Fall through. */
    case 1:
        shb_submit_lower_strike_attacks(actor);
        ++p->action_step;
        break;
    case 2:
        shb_submit_lower_strike_attacks(actor);
        if (character_is_animation_finished(actor)) {
            if (math_random_float() <= 0.5f)
                enemy_set_action(p, 1);
            else
                enemy_set_action(p, 0);
            p->attack_cooldown = p->attack_cooldown_duration;
        }
        break;
    }
    shb_update_lower_collision((Object_2d3bc0 *)p);
    shb_update_lower_center_point((int)actor);
}

void shb_spray_at_random_point(const Segment *segment, int selector)
{
    float t = math_random_float();
    effect_request_enemy_214_spray(selector,
                 segment->start[0] + t * (segment->end[0] - segment->start[0]),
                 segment->start[1] + t * (segment->end[1] - segment->start[1]),
                 segment->start[2] + t * (segment->end[2] - segment->start[2]));
}

void shb_action_lower_spray_positive(Segment *p)
{
    void *actor = p->character;
    switch (p->action_step) {
    case 0:
        shb_play_animation((char *)p, 0x14ee, 1);
        shb_spray_at_random_point(p, 0);
        ++p->action_step;
        /* Fall through. */
    case 1:
        ++p->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (!p->followup_spray_is_used && math_random_float() <= p->followup_spray_chance) {
                if ((math_random_int() >> 10) & 1)
                    enemy_set_action(p, 7);
                else
                    enemy_set_action(p, 6);
                p->followup_spray_is_used = 1;
                break;
            }
            enemy_set_action(p, 1);
            p->attack_cooldown = p->attack_cooldown_duration;
            p->followup_spray_is_used = 0;
        }
        break;
    }
    shb_update_lower_collision((Object_2d3bc0 *)p);
    shb_update_lower_center_point((int)actor);
}

void shb_action_lower_spray_positive_hard(Segment *p)
{
    void *actor = p->character;
    switch (p->action_step) {
    case 0:
        shb_play_animation((char *)p, 0x14ee, 1);
        shb_spray_at_random_point(p, 0);
        ++p->action_step;
        /* Fall through. */
    case 1:
        ++p->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (!p->followup_spray_is_used && math_random_float() <= p->followup_spray_chance) {
                if ((math_random_int() >> 10) & 1)
                    enemy_set_action(p, 7);
                else
                    enemy_set_action(p, 6);
                p->followup_spray_is_used = 1;
                break;
            }
            if (math_random_float() <= 0.5f)
                enemy_set_action(p, 1);
            else
                enemy_set_action(p, 0);
            p->attack_cooldown = p->attack_cooldown_duration;
            p->followup_spray_is_used = 0;
        }
        break;
    }
    shb_update_lower_collision((Object_2d3bc0 *)p);
    shb_update_lower_center_point((int)actor);
}

void shb_action_lower_spray_negative(Segment *p)
{
    void *actor = p->character;
    switch (p->action_step) {
    case 0:
        shb_play_animation((char *)p, 0x14ef, 1);
        shb_spray_at_random_point(p, 1);
        ++p->action_step;
        /* Fall through. */
    case 1:
        ++p->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (!p->followup_spray_is_used && math_random_float() <= p->followup_spray_chance) {
                if ((math_random_int() >> 10) & 1)
                    enemy_set_action(p, 7);
                else
                    enemy_set_action(p, 6);
                p->followup_spray_is_used = 1;
                break;
            }
            enemy_set_action(p, 1);
            p->attack_cooldown = p->attack_cooldown_duration;
            p->followup_spray_is_used = 0;
        }
        break;
    }
    shb_update_lower_collision((Object_2d3bc0 *)p);
    shb_update_lower_center_point((int)actor);
}

void shb_action_lower_spray_negative_hard(Segment *p)
{
    void *actor = p->character;
    switch (p->action_step) {
    case 0:
        shb_play_animation((char *)p, 0x14ef, 1);
        shb_spray_at_random_point(p, 1);
        ++p->action_step;
        /* Fall through. */
    case 1:
        ++p->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (!p->followup_spray_is_used && math_random_float() <= p->followup_spray_chance) {
                if ((math_random_int() >> 10) & 1)
                    enemy_set_action(p, 7);
                else
                    enemy_set_action(p, 6);
                p->followup_spray_is_used = 1;
                break;
            }
            if (math_random_float() <= 0.5f)
                enemy_set_action(p, 1);
            else
                enemy_set_action(p, 0);
            p->attack_cooldown = p->attack_cooldown_duration;
            p->followup_spray_is_used = 0;
        }
        break;
    }
    shb_update_lower_collision((Object_2d3bc0 *)p);
    shb_update_lower_center_point((int)actor);
}

void shb_start_upper_attack(unsigned char *arg0)
{
    void *uVar1;
    int lVar2;

    uVar1 = *(void **)(arg0 + 4);
    lVar2 = shb_is_player_directly_ahead(uVar1);
    if (lVar2 != 0) {
        enemy_set_action(arg0,10);
    }
    else {
        lVar2 = shb_is_player_strictly_on_positive_side((void *)((int)uVar1));
        if (lVar2 != 0) {
            lVar2 = shb_is_player_in_positive_side_reach(uVar1);
            if (lVar2 != 0) {
                enemy_set_action(arg0,8);
            }
            else {
                enemy_set_action(arg0,0xb);
            }
        }
        else {
            lVar2 = shb_is_player_in_negative_side_reach(uVar1);
            if (lVar2 != 0) {
                enemy_set_action(arg0,9);
            }
            else {
                enemy_set_action(arg0,0xc);
            }
        }
    }
}

static inline int inRange(const float *position, void *object, float angle, float range, float arc)
{
    return enemy_is_player_in_cone(position, object, angle, arc, range);
}
int shb_is_player_directly_ahead(void *arg)
{
    S_2d54c0 *p = arg;
    float range;
    return inRange(p->position, p, p->angle, range = 1900.0f, 0.1f);
}

int shb_is_player_strictly_on_positive_side(char *arg0)
{
    float fVar1;

    fVar1 = enemy_get_angle_to_player((void *)(arg0 + 0x20));
    fVar1 = math_wrap_angle(fVar1 - *(float *)(arg0 + 0x34));
    {
        int result = 1;
        if (fVar1 <= 0.0f) result = 0;
        return result;
    }
}

static inline float angularLimit(float span, float base, float edge, float angle)
{
    float delta = edge - angle;
    edge = delta / edge;
    delta = span * edge;
    delta = base + delta;
    return delta;
}
int shb_is_player_in_positive_side_reach(char *object)
{
    extern float enemy_get_angle_to_player(void *);
    float angle = math_wrap_angle(enemy_get_angle_to_player((void *)(object + 0x20)) - *(float *)(object + 0x34));
    if (angle <= 0.87f) {
        float distance = enemy_get_distance_to_player_xz(object + 0x20);
        float edge, base;
        float limit = angularLimit(1150.0f, base = 1550.0f, edge = 0.87f, angle);
        if (distance <= limit)
            return 1;
    }
    return 0;
}

static inline float angularLimit_2d5600(float span, float base, float edge, float angle)
{
    float delta = edge + angle;
    edge = delta / edge;
    delta = span * edge;
    delta = base + delta;
    return delta;
}
int shb_is_player_in_negative_side_reach(char *object)
{
    extern float enemy_get_angle_to_player(void *);
    float angle = math_wrap_angle(enemy_get_angle_to_player((void *)(object + 0x20)) - *(float *)(object + 0x34));
    if (!(angle < -0.87f)) {
        float distance = enemy_get_distance_to_player_xz(object + 0x20);
        float edge, base;
        float limit = angularLimit_2d5600(1450.0f, base = 1550.0f, edge = 0.87f, angle);
        if (distance <= limit)
            return 1;
    }
    return 0;
}

void shb_submit_positive_attacks(Object_2d4bf0 *object)
{
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0xc2, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0xc3, 1);
    battle_attack_clear(object, 2);
    battle_queue_attack(object, 0, 0xc4, 2);
}

/* Animation frame ranges and displacement roles are inferred. */
static inline float ratio(int numerator, int denominator)
{
    return sh3_fpr_convert(sh3_fpr_bits(numerator)) / sh3_fpr_convert(sh3_fpr_bits(denominator));
}
void shb_action_attack_positive_side(Obj_2d5740 *a0) {
    extern int shb_play_sound(int arg0, char *arg1, float scale0);
    void *ent = a0->character;
    unsigned int frame; /* passed whole to the raw FPR transfer, compared as signed */
    int end;
    float x = 0.0f;
    switch (a0->action_step) {
    case 0:
        shb_play_animation((char *)a0, 0x14f0, 1);
        enemy_set_state(a0, 2);
        battle_clear_hit(ent);
        {
            float pos[4];
            shb_get_upper_joint_position((Vector *)pos, ent);
            shb_play_sound(0x42e7, (void *)pos, 1.0f);
        }
        a0->action_step++;
    case 1: {
        shb_submit_positive_attacks(ent);
        frame = character_get_animation_frame(ent);
        if ((int)frame >= 3) {
            x = -200.0f + 1000.0f * ratio(frame - 3, 9);
            a0->action_step++;
        } else {
            x = -200.0f * (sh3_fpr_convert(sh3_fpr_bits(frame)) / sh3_fpr_convert(sh3_fpr_bits(3)));
        }
        break;
    }
    case 2: {
        shb_submit_positive_attacks(ent);
        frame = character_get_animation_frame(ent);
        if ((int)frame >= 12) {
            end = character_get_animation_length(ent);
            x = 800.0f - 800.0f * ratio(frame - 12, end - 12);
            a0->action_step++;
        } else {
            x = -200.0f + 1000.0f * ratio(frame - 3, 9);
        }
        break;
    }
    case 3: {
        shb_submit_positive_attacks(ent);
        frame = character_get_animation_frame(ent);
        end = character_get_animation_length(ent);
        x = 800.0f - 800.0f * ratio(frame - 12, end - 12);
        if (character_is_animation_finished(ent)) {
            if (a0->sink_request_count > 0) {
                enemy_set_action(a0, 4);
                enemy_set_state(a0, 7);
                a0->f78 = 0;
                a0->sink_request_count = 0;
            } else {
                enemy_set_action(a0, 3);
                enemy_set_state(a0, 1);
                a0->attack_cooldown = a0->attack_cooldown_duration;
            }
            x = 0.0f;
        }
        break;
    }
    }
    shb_update_upper_collision((Object_2d3bc0 *)a0, x, 0.0f, 0.0f);
    shb_update_upper_center_point((int)ent);
}

void shb_submit_negative_attacks(Object_2d4bf0 *object)
{
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0xc5, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0xc6, 1);
    battle_attack_clear(object, 2);
    battle_queue_attack(object, 0, 0xc7, 2);
}

static inline float frame_ratio(int numerator, int denominator)
{
    return sh3_fpr_convert(sh3_fpr_bits(numerator)) / sh3_fpr_convert(sh3_fpr_bits(denominator));
}
static inline void remaining_motion(int index, int span, float *vertical, float *forward)
{
    *vertical = -250.0f - -250.0f * frame_ratio(index, span);
    *forward = -400.0f - -400.0f * frame_ratio(index, span);
}
void shb_action_attack_negative_side(Object_2d5aa0 *object)
{
    extern int shb_play_sound(int arg0, char *arg1, float scale0);
    void *actor = object->character;
    float vertical = 0.0f;
    float forward = vertical;
    unsigned int frame; /* passed whole to the raw FPR transfer, compared as signed */
    int span;

    switch (object->action_step) {
    case 0: {
        float pos[4];
        shb_play_animation((char *)object, 0x14f1, 1);
        enemy_set_state(object, 2);
        battle_clear_hit(actor);
        shb_get_upper_joint_position((Vector *)pos, actor);
        shb_play_sound(0x42e7, (void *)pos, 1.0f);
        ++object->action_step;
    }
    case 1:
        shb_submit_negative_attacks(actor);
        frame = character_get_animation_frame(actor);
        if ((int)frame >= 4) {
            vertical = -250.0f * frame_ratio(frame - 4, 2);
            forward = -400.0f;
            ++object->action_step;
        } else {
            vertical = 0.0f;
            forward = -400.0f * (sh3_fpr_convert(sh3_fpr_bits(frame)) / sh3_fpr_convert(sh3_fpr_bits(4)));
        }
        break;
    case 2:
        shb_submit_negative_attacks(actor);
        frame = character_get_animation_frame(actor);
        if ((int)frame >= 6) {
            span = character_get_animation_length(actor);
            remaining_motion(frame - 6, span - 6, &vertical, &forward);
            ++object->action_step;
        } else {
            vertical = -250.0f * frame_ratio(frame - 4, 2);
            forward = -400.0f;
        }
        break;
    case 3:
        shb_submit_negative_attacks(actor);
        frame = character_get_animation_frame(actor);
        span = character_get_animation_length(actor);
        remaining_motion(frame - 6, span - 6, &vertical, &forward);
        if (character_is_animation_finished(actor)) {
            if (object->sink_request_count > 0) {
                enemy_set_action(object, 4);
                enemy_set_state(object, 7);
                object->timer = 0;
                object->sink_request_count = 0;
            } else {
                enemy_set_action(object, 3);
                enemy_set_state(object, 1);
                object->attack_cooldown = object->attack_cooldown_duration;
            }
            forward = vertical = 0.0f;
        }
        break;
    }

    shb_update_upper_collision((Object_2d3bc0 *)object, vertical, forward, 0.0f);
    shb_update_upper_center_point((int)actor);
}

void shb_submit_ahead_attack(Object_2d5dd0 *object)
{
    Vector position;
    volatile float *w;
    void *source = object->character;
    shb_get_upper_joint_position((Vector *)&position, source);
    *(w = &position.f.w) = 250.0f;
    battle_queue_attack_directed(object->character, &object->position, &position, 200);
    *w = 1.0f;
    sh3_copy_quad(&object->position, &position);
}

/* SH3_RODATA 0x003c7910 */
static inline void land_motion(int tick, int duration, float *x, float *y)
{
    *x = -250.0f - -250.0f * (sh3_fpr_convert(sh3_fpr_bits(tick)) / sh3_fpr_convert(sh3_fpr_bits(duration)));
    *y = -50.0f - -50.0f * (sh3_fpr_convert(sh3_fpr_bits(tick)) / sh3_fpr_convert(sh3_fpr_bits(duration)));
}
static inline void fall_motion(int tick, int duration, float *x, float *y, float *ratio)
{
    *ratio = sh3_fpr_convert(sh3_fpr_bits(tick)) / sh3_fpr_convert(sh3_fpr_bits(duration));
    *x = -250.0f - -250.0f * *ratio;
    *y = -50.0f + -400.0f * *ratio;
}
void shb_action_attack_ahead(Actor *e)
{
    Body *b = e->character;
    float x = 0.0f;
    float y = x;
    float ratio = x;
    unsigned int frame; /* passed whole to the raw FPR transfer, compared as signed */
    int start = 3, peak = 5, fall = 10, land = 17;

    switch (e->action_step) {
    case 0:
        shb_play_animation((char *)e, 0x14f2, 1);
        enemy_set_state(e, 2);
        battle_clear_hit(b);
        shb_get_upper_joint_position((Vector *)e->work, b);
        e->action_step++;
    case 1: {
        shb_submit_ahead_attack((Object_2d5dd0 *)e);
        frame = character_get_animation_frame(b);
        x = 0.0f;
        if ((int)frame >= start) {
            ratio = 1.0f;
            e->action_step++;
        } else {
            ratio = sh3_fpr_convert(sh3_fpr_bits(frame)) / sh3_fpr_convert(sh3_fpr_bits(start));
        }
        y = -450.0f * sh3_fpr_convert(sh3_fpr_bits(frame)) / sh3_fpr_convert(sh3_fpr_bits(peak));
        break;
    }
    case 2: {
        shb_submit_ahead_attack((Object_2d5dd0 *)e);
        frame = character_get_animation_frame(b);
        if ((int)frame >= peak) {
            y = -450.0f;
            e->action_step++;
        } else {
            y = -450.0f * sh3_fpr_convert(sh3_fpr_bits(frame)) / sh3_fpr_convert(sh3_fpr_bits(peak));
        }
        ratio = 1.0f;
        break;
    }
    case 3: {
        shb_submit_ahead_attack((Object_2d5dd0 *)e);
        frame = character_get_animation_frame(b);
        if ((int)frame >= fall) {
            fall_motion(land - frame, land - fall, &x, &y, &ratio);
            e->action_step++;
        } else {
            x = 0.0f;
            y = -450.0f;
            ratio = 1.0f;
        }
        break;
    }
    case 4: {
        shb_submit_ahead_attack((Object_2d5dd0 *)e);
        frame = character_get_animation_frame(b);
        if ((int)frame >= land) {
            int end = character_get_animation_length(b);
            land_motion(frame - land, end - land, &x, &y);
            e->action_step++;
        } else {
            fall_motion(land - frame, land - fall, &x, &y, &ratio);
        }
        break;
    }
    case 5: {
        int end;
        shb_submit_ahead_attack((Object_2d5dd0 *)e);
        frame = character_get_animation_frame(b);
        end = character_get_animation_length(b);
        land_motion(frame - land, end - land, &x, &y);
        if (character_is_animation_finished(b)) {
            if (e->sink_request_count > 0) {
                enemy_set_action(e, 4);
                enemy_set_state(e, 7);
                e->timer = 0;
                e->sink_request_count = 0;
            } else {
                enemy_set_action(e, 3);
                enemy_set_state(e, 1);
                e->attack_cooldown = e->attack_cooldown_duration;
            }
            x = 0.0f;
            y = x;
        }
        break;
    }
    }
    shb_update_upper_collision((Object_2d3bc0 *)e, x, y, ratio);
    shb_update_upper_center_point((int)b);
}

/* Animation frame and displacement semantics inferred. */
static inline void apply_fade(int tick, int duration, float *x, float *y)
{
    *x = 150.0f * (sh3_fpr_convert(sh3_fpr_bits(tick)) / sh3_fpr_convert(sh3_fpr_bits(duration)));
    *y = -500.0f * (sh3_fpr_convert(sh3_fpr_bits(tick)) / sh3_fpr_convert(sh3_fpr_bits(duration)));
}
void shb_action_upper_spray_positive(Obj_2d6270 *a0) {
    void *ent = a0->character;
    float x = 0.0f;
    float y = x;
    int limit = 22;

    switch (a0->action_step) {
    case 0:
        shb_play_animation((char *)a0, 0x14f3, 1);
        enemy_set_state(a0, 2);
        shb_spray_at_random_point((Segment *)a0, 0);
        a0->action_step++;
    case 1: {
        int f = (unsigned short)character_get_animation_frame(ent);
        if (f >= limit) {
            int e = (unsigned short)character_get_animation_length(ent);
            apply_fade(e - f, e - limit, &x, &y);
            a0->action_step++;
        } else {
            apply_fade(f, limit, &x, &y);
        }
        break;
    }
    case 2: {
        int f = (unsigned short)character_get_animation_frame(ent);
        int e = (unsigned short)character_get_animation_length(ent);
        apply_fade(e - f, e - limit, &x, &y);
        if (character_is_animation_finished(ent)) {
            if (a0->followup_spray_is_used == 0 && math_random_float() <= a0->followup_spray_chance) {
                if ((math_random_int() >> 10) & 1) {
                    enemy_set_action(a0, 0xc);
                } else {
                    enemy_set_action(a0, 0xb);
                }
                a0->followup_spray_is_used = 1;
            } else {
                if (a0->sink_request_count > 0) {
                    enemy_set_action(a0, 4);
                    enemy_set_state(a0, 7);
                    a0->f78 = 0;
                    a0->sink_request_count = 0;
                } else {
                    enemy_set_action(a0, 3);
                    enemy_set_state(a0, 1);
                    a0->attack_cooldown = a0->attack_cooldown_duration;
                }
                a0->followup_spray_is_used = 0;
                x = 0.0f;
                y = x;
            }
        }
        break;
    }
    }
    shb_update_upper_collision((Object_2d3bc0 *)a0, x, y, 0.0f);
    shb_update_upper_center_point((int)ent);
}

static inline void interpolate_pair(int tick, int duration, float *x, float *y)
{
    *x = -300.0f * (sh3_fpr_convert(sh3_fpr_bits(tick)) / sh3_fpr_convert(sh3_fpr_bits(duration)));
    *y = -450.0f * (sh3_fpr_convert(sh3_fpr_bits(tick)) / sh3_fpr_convert(sh3_fpr_bits(duration)));
}
void shb_action_upper_spray_negative(Obj_2d6270 *a0) {
    void *ent = a0->character;
    float x = 0.0f;
    float y = x;
    int transition = 7;
    switch (a0->action_step) {
    case 0:
        shb_play_animation((char *)a0, 0x14f4, 1);
        enemy_set_state(a0, 2);
        shb_spray_at_random_point((Segment *)a0, 1);
        a0->action_step++;
    case 1: {
        int f = (unsigned short)character_get_animation_frame(ent);
        if (f >= transition) {
            int e = (unsigned short)character_get_animation_length(ent);
            interpolate_pair(e-f, e-transition, &x, &y);
            a0->action_step++;
        } else {
            interpolate_pair(f, transition, &x, &y);
        }
        break;
    }
    case 2: {
        int f = (unsigned short)character_get_animation_frame(ent);
        int e = (unsigned short)character_get_animation_length(ent);
        interpolate_pair(e-f, e-transition, &x, &y);
        if (character_is_animation_finished(ent)) {
            if (a0->followup_spray_is_used == 0 && math_random_float() <= a0->followup_spray_chance) {
                if ((math_random_int() >> 10) & 1) {
                    enemy_set_action(a0, 0xc);
                } else {
                    enemy_set_action(a0, 0xb);
                }
                a0->followup_spray_is_used = 1;
            } else {
                if (a0->sink_request_count > 0) {
                    enemy_set_action(a0, 4);
                    enemy_set_state(a0, 7);
                    a0->f78 = 0;
                    a0->sink_request_count = 0;
                } else {
                    enemy_set_action(a0, 3);
                    enemy_set_state(a0, 1);
                    a0->attack_cooldown = a0->attack_cooldown_duration;
                }
                a0->followup_spray_is_used = 0;
                x = 0.0f;
                y = 0.0f;
            }
        }
        break;
    }
    }
    shb_update_upper_collision((Object_2d3bc0 *)a0, x, y, 0.0f);
    shb_update_upper_center_point((int)ent);
}

void shb_action_flinch(Segment *p)
{
    void *anim=p->character;
    switch(p->action_step){
    case 0:
        shb_play_animation((char *)p,0x14f5,1);
        ++p->action_step;
    case 1:
        ++p->action_step;
        break;
    case 2:
        if(character_is_animation_finished(anim)){
            enemy_set_action(p,0x3);
            enemy_set_state(p,0x1);
        }
        break;
    }
    shb_update_upper_collision((Object_2d3bc0 *)p,0.0f,0.0f,0.0f);
    shb_update_upper_center_point((int)anim);
}

void shb_action_flinch_rapid(Obj2 *a0) {
    void *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        shb_play_animation((char *)a0, 0x14f5, 1);
        a0->action_step++;
    case 1:
        character_set_animation_speed(ent, 0x400);
        a0->action_step++;
        break;
    case 2:
        character_set_animation_speed(ent, 0x400);
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 3);
            enemy_set_state(a0, 1);
        }
        break;
    }
    shb_update_upper_collision((Object_2d3bc0 *)a0, 0.0f, 0.0f, 0.0f);
    shb_update_upper_center_point((int)ent);
}

void shb_action_flinch_left(Obj2 *a0) {
    void *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        shb_play_animation((char *)a0, 0x14f6, 1);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 3);
            enemy_set_state(a0, 1);
        }
        break;
    }
    shb_update_upper_collision((Object_2d3bc0 *)a0, 0.0f, 0.0f, 0.0f);
    shb_update_upper_center_point((int)ent);
}

void shb_action_flinch_right(Obj2 *a0) {
    void *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        shb_play_animation((char *)a0, 0x14f7, 1);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 3);
            enemy_set_state(a0, 1);
        }
        break;
    }
    shb_update_upper_collision((Object_2d3bc0 *)a0, 0.0f, 0.0f, 0.0f);
    shb_update_upper_center_point((int)ent);
}

void shb_action_flinch_then_attack(Obj2 *a0) {
    void *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        shb_play_animation((char *)a0, 0x14f8, 1);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            shb_start_upper_attack((unsigned char *)a0);
        }
        break;
    }
    shb_update_upper_collision((Object_2d3bc0 *)a0, 0.0f, 0.0f, 0.0f);
    shb_update_upper_center_point((int)ent);
}

void shb_action_flinch_heavy_a(Obj2 *a0) {
    void *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        shb_play_animation((char *)a0, 0x14f9, 1);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 3);
            enemy_set_state(a0, 1);
        }
        break;
    }
    shb_update_upper_collision((Object_2d3bc0 *)a0, 0.0f, 0.0f, 0.0f);
    shb_update_upper_center_point((int)ent);
}

void shb_action_flinch_heavy_b(Obj2 *a0) {
    void *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        shb_play_animation((char *)a0, 0x14fa, 1);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 3);
            enemy_set_state(a0, 1);
        }
        break;
    }
    shb_update_upper_collision((Object_2d3bc0 *)a0, 0.0f, 0.0f, 0.0f);
    shb_update_upper_center_point((int)ent);
}

void shb_play_animation(char *p,int id,int loop)
{
    void *result;
    Entry *entry;
    entry=&enemy_animation_table[id-5000];
    result=character_get_animation_data(*(void **)(p+4));
    character_start_animation(*(void **)(p+4),0,loop?4:2,entry,result);
    *(int *)(p+0x60)=id;
}

int shb_play_sound(int arg0, char *arg1, float scale0)
{
    return sound_se_play_at(arg0, (void *)arg1, 0, 0, scale0, 10000.0f);
}

 void shb_set_loop_sound_lower(unsigned short *p) {
     if (p[82] != 2) { shb_stop_loop_sound((Context *)p); p[82] = 1; } }

 void shb_set_loop_sound_upper(unsigned short *p) {
     if (p[82] != 4) { shb_stop_loop_sound((Context *)p); p[82] = 3; } }

void shb_update_loop_sound(Obj_2d6e80 *obj) {
    extern int shb_play_sound(int arg0, char *arg1, float scale0);
    float pos[4];
    shb_get_upper_joint_position((Vector *)pos, obj->sub);
    switch (obj->fa4) {
    case 1:
        obj->fa0 = shb_play_sound(0x42e0, (void *)pos, 1.0f);
        if (obj->fa0 != -1) {
            obj->fa4 = 2;
        }
        break;
    case 2:
        sound_se_update_at(0x42e0, 1.0f, pos, 0, 0, obj->fa0, 10000.0f);
        break;
    case 3:
        obj->fa0 = shb_play_sound(0x42e1, (void *)pos, 1.0f);
        if (obj->fa0 != -1) {
            obj->fa4 = 4;
        }
        break;
    case 4:
        sound_se_update_at(0x42e1, 1.0f, pos, 0, 0, obj->fa0, 10000.0f);
        break;
    case 5:
        break;
    }
}

void shb_stop_loop_sound(Context *p)
{
    switch(p->loop_sound_state){
    case 2: sound_se_stop(0x42e0,p->loop_sound_handle); break;
    case 4: sound_se_stop(0x42e1,p->loop_sound_handle); break;
    }
    p->loop_sound_state=5;
}
