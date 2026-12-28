/* enemy/enemy_apb: 0x00286dc0 to 0x00290d70. The grouping is well supported. */

#include "character.h"
#include "hit.h"
#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-spatial-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/enemy/enemy_apb.h"
#include "game/character/character_core.h"
#include "game/combat/battle_attack_queue.h"
#include "game/combat/battle_interface.h"
#include "game/effect/effect_requests.h"
#include "game/enemy/enemy_common.h"
#include "game/enemy/enemy_manager.h"
#include "game/inventory/inventory.h"
#include "game/main/frame_time.h"
#include "game/main/result_statistics.h"
#include "game/sound/sd_sound_control.h"

typedef struct Movement Movement;
typedef struct Motion Motion;
typedef struct Controller Controller;

typedef struct Pose Pose;

typedef struct Ent Ent;

typedef struct Context Context;

typedef struct State2 State2;

typedef struct Object2 Object2;
typedef struct Entity2 Entity2;

/* Object fields, handler signatures and settings provisional. */
#define FIELD(p, offset, type) (*(type *)((char *)(p) + (offset)))
#define F(p, offset) FIELD(p, offset, float)
#define H(p, offset) FIELD(p, offset, unsigned short)
typedef void (*Callback)(void *);
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: apb_resume_loop_sound @ 0x002870b0 (52 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): 01842984ac453fadba439ad1fbdbee4258cf44fb8ad2574fa069b1c9acb3c2a9
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
typedef struct { u8 pad[0xb8]; u16 loop_sound_state; } S;

typedef struct JointView JointView;
struct JointView {
    int unused;
    JointView *next;
    Matrix world;
};
typedef struct {
    char prefix[0x40];
    Matrix world_matrix;
    JointView *first_joint;
} Actor;
/* Field meaning and linked declarations are provisional. */
typedef struct { int unknown[2]; int phase; } Object;
/* Copy the aligned position and lower its y coordinate. */
struct Pose {
    char pad0[12];
    unsigned short kind;
    unsigned short id;
    char reserved10[0x10];
    float position[4];
    unsigned char other[96];
    float body_center[4];
    char reserveda0[0xfc];
    float health;
    float max_health;
};
typedef struct Obj {
    int f00;
    Pose *f04;
    char pad0[0x50];
    float f58;
    char pad1[0x68];
    float fc4;
    char pad2[0x8];
    float fd0;
    char pad3[0x8a];
    unsigned short f15e;
} Obj;
/* Inferred hit response state and field names. */

/* Callee declarations and the meanings of the actor fields are provisional. */

/* Layout provisional. */
struct Controller {
    int unknown;
    Character *entity;
    int data08[2];
    Vector position;
    int data20[17];
    unsigned short count;
    unsigned short data66;
    int data68[2];
    int counter;
    int data74;
    int previous;
    int data7c;
    int data80[8];
    float total;
    float limit;
    int z;
    char reservedac[0xa4];
    float probability;
    unsigned short data154;
    unsigned short state;
    unsigned short stateTime;
    unsigned short action;
    unsigned short actionTime;
    unsigned short phase;
};
struct Movement {
    char reserved00[0x28];
    float damage_amount;
    float hit_force;
    char opaque[28];
    float health;
};
struct Motion {
    char prefix[336];
    Movement movement;
};
typedef struct { int update_callback; Motion *character; char opaque[8]; float target_position[4]; char tail[0x88]; float stagger_damage; } Object_288dd0;
typedef struct {
    int update_callback;
    Motion *character;
    char opaque[0x88];
    unsigned short is_dead;
} Object_288e30;
/* Field meanings and wider state layout are provisional. */
typedef struct { float fields[44]; } State;
typedef struct Obj_288f30 {
    char pad0[0x10];
    char f10[0x14a];
    unsigned short action;
} Obj_288f30;
typedef struct {
    char beforeType[0x60];
    int current_animation;
    char beforeTime[0x3c];
    float knockdown_damage;
} State_288f90;
struct S_289060 { char a[52]; float f; char b[204]; int x; char c[8]; float g; };
typedef struct Input Input;
typedef struct {
    char hit_position[0x10];
    char hit_direction[0x10];
    unsigned short hit_attack;
} Sub150_2890c0;
typedef struct {
    char pad0[0x34];
    float f34;
    char pad38[0x118];
    Sub150_2890c0 f150;
} Sub_2890c0;
typedef struct {
    int update_callback;
    Sub_2890c0 *character;
    char pad8[0xC0];
    unsigned short fC8;
    char padCA[0x90];
    unsigned short action;
} Obj_2890c0;

/* Layout and callee signatures are provisional. */
/* The final call uses the object still in a0. Its preceding leaf preserves
   the register. Reintroduce the object parameter with the full unit. */
struct Ent {
    char reserved00[0x20];
    Vector position;
    float other;
    float yaw;
    char reserved38[0x48];
    Joint *first_joint;
    char reserved84[0x80];
    int f104;
    char reserved108[0x8];
    float move_angle;
    char reserved114[0x88];
    float health;
};

struct Context {
    int update_callback;
    Ent *character;
    char reserved08[0x8];
    Vec4 target_position;
    char reserved20[0x30];
    float phase_timer;
    float target_yaw;
    float body_height;
    char reserved5c[0x4];
    int current_animation;
    char reserved64[0xc];
    float speed;
    float attack_cooldown;
    char reserved78[0x4];
    float default_speed;
    float scale;
    float threshold;
    char reserved88[0xc];
    int chosen_attack;
    char reserved98[0x8];
    float knockdown_damage;
    float knockdown_threshold;
    float stagger_damage;
    char stagger_threshold[0x4];
    int loop_sound_handle;
    unsigned short nextPhase;
    char reservedb6[0x2];
    unsigned short loop_sound_state;
    char reservedba[0xa];
    float lying_attack_chance;
    char reservedc8[0x2];
    unsigned short fca;
    char reservedcc[0x90];
    unsigned short action_step;
    unsigned short health_stage;
};
typedef struct Sub_289240 {
    char pad0[0x20];
    char position[0x10];
} Sub_289240;
typedef struct Obj_289240 {
    int f00;
    Sub_289240 *f04;
    char pad0[0x50];
    float f58;
} Obj_289240;
typedef struct {
    char beforePosition[0x20];
    Vector position;
    char beforeSurface[0xf0];
    Vector surface;
    float ground;
} Actor_289280;

/* Update the timer when enabled and report when it reaches zero. */
struct State2 {
    char update_callback[4];
    Character *character;
    char reserved08[0x68];
    float remaining;
};
typedef struct Sub_28a680 {
    char pad0[0x20];
    char f20[0x14];
    float f34;
    char pad1[0xd8];
    float move_angle;
} Sub_28a680;
typedef struct Obj_28a680 {
    int update_callback;
    Sub_28a680 *character;
} Obj_28a680;
typedef struct Obj_28abb0 {
    int update_callback;
    Sub_28a680 *character;
    char pad0[0x156];
    unsigned short health_stage;
} Obj_28abb0;
typedef struct {
    int update_callback;
    Ent *character;
    char pad08[8];
    Vector target_position, destination;
    char pad30[0x20];
    float phase_timer;
    char pad54[0xc];
    int current_animation;
    char pad64[0x30];
    int chosen_attack;
    char pad98[0xc4];
    unsigned short action_step;
} Actor_28b0e0;

typedef struct Obj_28bb10 {
    char update_callback[0x4];
    Character *character;
    char pad1[0x8];
    Vec4 target_position;
    char pad2[0xaa];
    unsigned short fca;
} Obj_28bb10;

typedef struct {
    int update_callback;
    Character *character;
    char pad08[8];
    Vec4 target_position;
    char pad20[0xaa];
    unsigned short pending;
    char padcc[0x92];
    unsigned short health_stage;
} Actor_28c0e0;
typedef struct {
    unsigned char reserved[0x20];
    float position[4];
    float unknown;
    float angle;
} Entity_28c610;

typedef struct {
    int update_callback;
    Character *character;
    char pad08[0x48];
    float phase_timer, target_yaw;
    char pad58[0x104];
    unsigned short action_step, health_stage;
} Actor_28c670;

typedef struct Obj_28cb80 {
    char update_callback[4];
    Character *character;
    char pad1[0x154];
    unsigned short action_step;
} Obj_28cb80;

struct Obj28C {
    char update_callback[0x4];
    Character *character;
    char pad8[0x154];
    unsigned short action_step;
};
typedef struct { int update_callback; float *character; char pad[0x48]; float phase_timer; char gap[0x108]; unsigned short action_step; } Entity_28d070;
struct Obj28D {
    char update_callback[0x4];
    void *character;
    char pad8[0x6c];
    float attack_cooldown;
    char pad78[0x1c];
    int chosen_attack;
    char pad98[0xc6];
    unsigned short health_stage;
};
/* Object and callee declarations are provisional. */
typedef struct Object_28d370 Object_28d370;
typedef struct { int update_callback; float *character; char data[0x154]; unsigned short action_step; } Entity_28d3d0;
typedef struct {
    int update_callback;
    float *character;
    char beforePosition[8];
    float target_position[4];
    char beforeRange[0x54];
    float attack_cooldown;
    char beforeState[0xe4];
    unsigned short action_step;
} Entity_28d5f0;
/* Provisional actor, heading, animation and phase fields. The last call
   uses the same actor as its predecessor. At 00289180 the linked routine
   keeps a0 live across a bone lookup. 00289240 consumes that inherited a0
   at 00289240/00289260. The no-argument declaration only models the
   existing EE binary convention. Restore the explicit parameter once
   the full static context is recovered, before any portable rebuild. */

typedef struct {
    int update_callback;
    Character *character;
    char unknown[8],work[0x58];
    union { int value; short low; } rate;
    char state[0xf0];
    unsigned short action_step,health_stage;
} Actor_28da60;
typedef struct {
    unsigned char reserved00[4];
    Character *actor;
    unsigned char reserved08[8];
    Vector target;
    unsigned char reserved20[0x46];
    unsigned short previousFrame;
    unsigned char reserved68[0xf4];
    unsigned short stage;
} State_28de90;

typedef struct {
    float prefix[8];
    float position[4];
} Record;
typedef struct {
    int work; float *anim; char beforePos[8]; float pos[4]; char beforePhase[0x13c]; unsigned short phase;
} Entity_28e7c0;
typedef struct { int update_callback; float *character; float before[20],body_height,after[64]; unsigned short action_step; } Entity_28f5c0;
/* Names, field roles, and callee declarations are provisional. */

struct Object2 {
    char update_callback[4];
    Character *character;
    char pad1[340];
    unsigned short action_step;
};
typedef struct {
    int update_callback;
    float *character;
    char beforeTimer[0x48];
    float phase_timer;
    char beforeState[0x108];
    unsigned short action_step, health_stage;
} Entity_28f960;
typedef struct {
    char pad0[0x104];
    int f104;
    char pad108[0x8];
    int f110;
} Sub_2903f0;
typedef struct {
    int pad0;
    Sub_2903f0 *sub;
    char pad8[0x8A];
    unsigned short f92;
    char pad94[0xC8];
    unsigned short f15C;
} Obj_2903f0;
struct Entity2 {
    char update_callback[4];
    void *character;
    char reserved08[0x58];
    int current_animation;
    char beforeFrame[80];
    unsigned short frame;
    char reservedb6[0xa6];
    unsigned short action_step;
};
typedef struct {
    char pad0[0x104];
    float speed;
} Sub_2907f0;
typedef struct {
    int update_callback;
    Sub_2907f0 *character;
    char pad8[0x58];
    int current_animation;
} Obj_2907f0;
typedef struct { char work[0xc]; } AnimClip;
typedef struct { int update_callback; float *character; char beforeSound[0xa8]; int loop_sound_handle; unsigned short frame, phase, loop_sound_state; } Entity_290a40;
typedef struct {
    int update_callback;
    char *character;
    char pad08[0xac];
    unsigned short fb4;
    unsigned short fb6;
} Obj_290b00;

extern void sceVu0ApplyMatrix(Vector *, const Matrix *, const Vector *);
extern float cosf(float);
extern float sinf(float angle);
extern int sound_se_play_at(int, void *, int, int, float, float);
extern int sound_se_update_at(int, float, const void *, int, int, int, float);
extern void player_get_position(void *);
extern unsigned char game_data_get_action_level(void);
extern void game_data_add_time(int);
extern float math_wrap_angle(float);
extern float math_vector_heading(const Vector *);
extern void math_heading_to_scaled_vector(Vector *, float, float);
extern int math_random_int(void);
extern float math_random_float(void);
extern void collision_ray_test_floor(Hit *, void *, const Vector *, const Vector *);
extern void *character_get_animation_data(void *);
extern void character_set_update_callback(void *, void (*)(void *));
extern void character_start_animation(void *, int, int, const void *, void *);
extern char character_get_animation_mode(Character *);
extern void character_set_animation_speed(void *, int);
extern int character_is_animation_finished(void *);
extern unsigned short character_get_animation_frame(void *);
extern void battle_clear_hit(void *);
extern void battle_attack_clear(Object_28d370 *object, int slot);
extern void battle_collect_hits(Character *);
extern void effect_request_bullet_impact(Damage *,Vector *,int);
extern void enemy_clear_hit_result(Damage *);
extern void enemy_set_flags(void *, int);
extern void enemy_clear_flags(void *, int mode);
extern int enemy_turn_toward_angle(float *, float, float, float);
extern void enemy_save_previous_transform(void *);
extern void enemy_submit_body_collision(Sub_289240 *, char *, int, char *, int, void *, float, float, float, float);
extern float enemy_get_angle_to_player(const void *);
extern int enemy_can_see_player_unobstructed(void *, void *, float, float, float);
extern void enemy_set_state(void *, int);
extern void enemy_set_action(void *, int);
extern void enemy_trace_line(void *, Character *, const Vector *, const Vector *);
extern float enemy_trace_to_player(const Record *, const float *);
extern int enemy_find_detour_by_angle(Vector *, Ent *, const Vector *, const Vector *, float, float, float);
extern int enemy_find_detour_by_angle_solid(Vector *, Ent *, const Vector *, const Vector *, float, float, float);
extern int enemy_find_detour_eight_way(Vector *, Ent *, const Vector *, const Vector *, float);
extern float enemy_get_sense_scale(void *);
extern int enemy_notices_flashlight(Ent *, float);
extern void enemy_set_update_callback(void *, void *);
extern int enemy_get_heard_sound(Vector *, float *);
extern void effect_request_hit_impact(Damage *,Vector *,int);
extern void apb_update_initial_animation(Object *object);
extern void apb_update_normal(Obj *a0);
extern void apb_handle_damage(Controller *ctrl);
extern void apb_apply_damage(Object_288dd0 *object);
extern int apb_check_death(Object_288e30 *object, unsigned short unused2);
static int apb_check_knockdown(Controller *p);
extern int apb_check_stagger(State *state);
extern void apb_pursue_after_hit(Obj_288f30 *a0);
extern void apb_add_knockdown_damage(State_288f90 *state, float elapsed);
extern void apb_stop_movement(struct S_289060 *p, const Vector *unused2, float unused3);
extern void apb_set_knockback(Character *actor, Input *input, float scale);
extern int apb_can_block_hit(Obj_2890c0 *o);
extern void apb_update_height(Context *a0);
extern void apb_update_center_point(Pose *pose, float height);
extern void apb_update_collision(Obj_289240 *a0);
extern int apb_snap_to_floor_alt;
extern int apb_notice_target(Vector *result, const Context *actor, float angle, float range);
extern void apb_action_stand(Context *a0);
extern void apb_wander_walk(Context *actor, float turn_chance);
extern void apb_action_wander_easy(State2 *a0);
extern void apb_action_wander_normal(Context *a0);
extern void apb_action_wander_hard(Obj_28a680 *a0);
extern void apb_wander_run(Context *actor, float turn_chance, float intent_chance);
extern void apb_action_run_around_easy(Obj_28abb0 *a0);
extern void apb_action_run_around_normal(Context *a0);
extern void apb_action_run_around_hard(Obj_28abb0 *a0);
extern void apb_start_pursuit(Context *object, const Vec4 *position);
extern void apb_walk_to_target(Actor_28b0e0 *actor);
extern void apb_action_pursue_easy(Context *a0);
extern void apb_action_pursue_normal(Context *a0);
extern void apb_action_pursue_hard(Obj_28bb10 *a0);
extern void apb_run_to_target(Actor_28b0e0 *actor, float intent_chance);
extern void apb_action_charge_easy(Actor_28c0e0 *actor);
extern void apb_action_charge_normal(Actor_28c0e0 *actor);
extern void apb_action_charge_hard(Actor_28c0e0 *actor);
extern unsigned int apb_is_player_behind(Entity_28c610 *entity);
extern void apb_action_run_aside(Actor_28c670 *actor);
extern void apb_action_backstep(Obj_28cb80 *a0, float f12);
extern void apb_action_block(struct Obj28C *a0, float f12, float f13);
extern int apb_update_dark_timer(State2 *state);
extern void apb_action_wait_in_dark(Context *a0, float f12);
extern void apb_action_pause(Entity_28d070 *p);
extern int apb_try_attack(struct Obj28D *a0);
extern void apb_queue_close_attack(Object_28d370 *object);
extern void apb_action_attack_close(Entity_28d3d0 *p);
extern void apb_queue_double_attack(Object_28d370 *object);
extern void apb_action_attack_double(Entity_28d5f0 *p);
extern void apb_queue_mid_attack(Object_28d370 *object);
extern void apb_action_attack_mid(Entity_28d3d0 *p);
extern void apb_queue_lunge_attack(Object_28d370 *object);
extern void apb_action_attack_lunge(Actor_28da60 *actor);
extern void apb_queue_run_by_attack_positive(Object_28d370 *object);
extern void apb_queue_run_by_attack_negative(Object_28d370 *object);
extern void apb_action_attack_run_by(State_28de90 *state);
extern int apb_can_attack_from_floor(const Record *record);
extern void apb_queue_attack_face_up(Object_28d370 *object);
extern void apb_action_attack_face_up(Entity_28e7c0 *p);
extern void apb_queue_attack_on_side(Object_28d370 *object);
extern void apb_action_attack_on_side(Entity_28e7c0 *p);
extern void apb_action_run_off(Context *actor);
extern void apb_action_flinch(Context *object);
extern void apb_action_flinch_again(Context *p);
extern void apb_action_flinch_backward(Context *object);
extern void apb_action_flinch_forward(Context *object);
extern void apb_action_flinch_right(Context *object);
extern void apb_action_flinch_left(Context *object);
extern void apb_action_flinch_heavy(Context *object);
extern void apb_action_collapse(Entity_28f5c0 *p);
extern void apb_action_fall_backward(Object2 *a0);
extern void apb_action_lie_face_up(Entity_28f960 *p,float time);
extern void apb_action_lie_on_side(Entity_28f960 *p,float time);
extern void apb_action_get_up_face_up(Context *a0);
extern void apb_action_get_up_on_side(Context *a0);
extern void apb_action_down_hit_face_up(Context *object);
extern void apb_action_down_hit_face_up_again(Context *object);
extern void apb_action_down_hit_on_side(Context *object);
extern void apb_action_down_hit_on_side_again(Context *object);
extern void apb_action_lie_dying(Obj_2903f0 *o);
extern void apb_action_dying_hit_face_up(Entity2 *a0);
extern void apb_action_dying_hit_on_side(Entity2 *a0);
extern void apb_action_dead(Entity_28d070 *p);
extern int apb_approach_speed(float *p,float goal);
extern int apb_brake_to_stop(Obj_2907f0 *object);
extern void apb_apply_velocity(Object2 *object);
extern void apb_play_animation(Entity2 *p,int clip,int kind);
extern void apb_update_footsteps(Entity_290a40 *p);
extern void apb_play_run_footsteps(Obj_290b00 *a0);
extern int apb_play_sound(int arg0, float scale0, void *arg1);
extern void apb_update_loop_sound(Entity_290a40 *p);
extern void apb_stop_loop_sound(Context *p);
extern void effect_request_blood_pool(char *, Sub_2903f0 *, int);
extern AnimClip enemy_animation_table[];
extern const char ap2_initial_animation_clip[];
extern const Vector apb_attack_source_axis;
extern int OVL_01f6e770(int);
extern void OVL_01f6e7a0(int, float *);

void apb_wander_walk(Context *actor, float turn_chance)
{
    extern void enemy_set_action(Context *, int);
    Ent *motion = actor->character;
    Vector ground, ahead, hit, delta;

    switch (actor->action_step) {
    case 0:
        if (actor->current_animation != 0x149c)
            apb_play_animation((Entity2 *)actor, 0x149c, 1);
        actor->speed = actor->default_speed;
        apb_pick_attack((int)actor);
        apb_stop_loop_sound(actor);
        ++actor->action_step;
    case 1:
        actor->phase_timer = 2.0f + 4.0f * math_random_float();
        actor->target_yaw = math_wrap_angle(3.1415927f * (2.0f * math_random_float()) - 3.1415927f);
        ++actor->action_step;
    case 2:
        apb_approach_speed((float *)motion, 960.0f);
        if (enemy_turn_toward_angle(&motion->yaw, motion->yaw, actor->target_yaw, 2.0f * frame_get_seconds()))
            ++actor->action_step;
        actor->phase_timer -= frame_get_seconds();
        if (actor->phase_timer <= 0.0f) {
            if (math_random_float() <= turn_chance)
                enemy_set_action(actor, 9);
            else
                apb_start_wander((int)actor);
        }
        break;
    case 3:
        apb_approach_speed((float *)motion, 960.0f);
        actor->phase_timer -= frame_get_seconds();
        if (actor->phase_timer <= 0.0f) {
            if (math_random_float() <= turn_chance)
                enemy_set_action(actor, 9);
            else
                apb_start_wander((int)actor);
        }

        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= 150.0f;
        math_heading_to_scaled_vector(&ahead, motion->yaw, 1000.0f);
        sh3_vu_add4(&ahead, &ground, &ahead);
        switch (enemy_find_detour_by_angle(&hit, motion, &ground, &ahead, 0.31415927f, 0.15707964f, 1000.0f)) {
        case 0:
            actor->phase_timer = 2.0f + 4.0f * math_random_float();
            if ((math_random_int() >> 10) & 1)
                actor->target_yaw = math_wrap_angle(3.1415927f + motion->yaw);
            else
                actor->target_yaw = math_wrap_angle(motion->yaw - 3.1415927f);
            actor->action_step = 2;
            break;
        case 1:
            actor->phase_timer = 2.0f + 4.0f * math_random_float();
            sh3_vec_direction(&ground, &hit, &delta);
            actor->target_yaw = math_vector_heading(&delta);
            actor->action_step = 2;
            break;
        case 2:
            break;
        }
        break;
    }
}

void apb_action_pursue_easy(Context *a0) {
    extern void apb_update_collision(void);
    Ent *s = a0->character;
    Vec4 p;
    apb_walk_to_target((Actor_28b0e0 *)a0);
    s->move_angle = s->yaw;
    apb_apply_velocity((Object2 *)a0);
    apb_sync_walk_animation((int)s);
    apb_update_footsteps((Entity_290a40 *)a0);
    if (apb_is_player_melee_attack_near((Character *)s) != 0 && math_random_float() <= 0.5f) {
        enemy_set_action(a0, 6);
        apb_update_height(a0);
        apb_update_collision();
        return;
    }
    if (enemy_test_shared_flags(0x1e) == 0) {
        if (apb_try_attack((struct Obj28D *)a0) != 0) {
            apb_update_height(a0);
            apb_update_collision();
            return;
        }
    } else if (a0->fca != 0) {
        apb_start_wander((int)a0);
    }
    if (apb_notice_target((Vector *)&p, a0, 1.2566370964050293f, 3000.0f) != 0) {
        if (!(sh3_distance3(&p.x, &a0->target_position.x) < 500.0f)) {
            apb_start_pursuit(a0, &p);
        }
    }
    apb_update_height(a0);
    apb_update_collision();
}

void apb_action_charge_normal(Actor_28c0e0 *actor)
{
    extern void apb_update_collision(void);
    Character *motion = actor->character;
    Vec4 point;
    float speed;

    if (actor->health_stage == 2)
        speed = 0.5f;
    else
        speed = 0.3f;
    apb_run_to_target((Actor_28b0e0 *)actor, speed);
    motion->move_angle = motion->rotation.v[1];
    apb_apply_velocity((Object2 *)actor);
    apb_sync_run_animation((int)motion);
    apb_play_run_footsteps((Obj_290b00 *)actor);

    if (apb_is_player_melee_attack_near((Character *)motion) != 0) {
        enemy_set_action(actor, 6);
        apb_update_height((Context *)actor);
        apb_update_collision();
        return;
    }
    if (enemy_test_shared_flags(0x1e) == 0) {
        if (apb_try_attack((struct Obj28D *)actor) != 0) {
            apb_update_height((Context *)actor);
            apb_update_collision();
            return;
        }
    } else if (actor->pending != 0) {
        apb_start_wander((int)actor);
    }

    if (apb_notice_target((Vector *)&point, (const Context *)actor, 1.2566370964050293f, 3000.0f) != 0) {
        if (!(sh3_distance3(&point.x, &actor->target_position.x) < 500.0f))
            apb_start_pursuit((Context *)actor, &point);
    }
    apb_update_height((Context *)actor);
    apb_update_collision();
}

void apb_action_charge_hard(Actor_28c0e0 *actor)
{
    extern void apb_update_collision(void);
    Character *motion = actor->character;
    Vec4 point;
    float speed;

    if (actor->health_stage == 2)
        speed = 1.0f;
    else
        speed = 0.6f;
    apb_run_to_target((Actor_28b0e0 *)actor, speed);
    motion->move_angle = motion->rotation.v[1];
    apb_apply_velocity((Object2 *)actor);
    apb_sync_run_animation((int)motion);
    apb_play_run_footsteps((Obj_290b00 *)actor);

    if (apb_is_player_melee_attack_near((Character *)motion) != 0) {
        enemy_set_action(actor, 6);
        apb_update_height((Context *)actor);
        apb_update_collision();
        return;
    }
    if (enemy_test_shared_flags(0x1e) == 0) {
        if (apb_try_attack((struct Obj28D *)actor) != 0) {
            apb_update_height((Context *)actor);
            apb_update_collision();
            return;
        }
    } else if (actor->pending != 0) {
        apb_start_wander((int)actor);
    }

    if (apb_notice_target((Vector *)&point, (const Context *)actor, 1.2566370964050293f, 3000.0f) != 0) {
        if (!(sh3_distance3(&point.x, &actor->target_position.x) < 500.0f))
            apb_start_pursuit((Context *)actor, &point);
    }
    if (apb_is_near_lit_lamp((const float *)&(*(Vec4 *)&motion->position)) != 0)
        enemy_set_action(actor, 4);
    apb_update_height((Context *)actor);
    apb_update_collision();
}

int apb_can_attack_close(unsigned char * object0)
{
    unsigned char * value0;
    float value1;

    value0 = *(unsigned char * *)(object0 + 4);
    value1 = *(float *)(value0 + 0x34);
    return enemy_can_see_player_unobstructed(value0, (value0 + 0x20), value1, 1.5707964f, 960.0f);
}

void apb_init(void *object)
{
    extern void apb_update_normal(void *);
    extern void apb_update_initial_animation(void *);
    void *actor = FIELD(object, 4, void *);
    switch (game_data_get_action_level()) {
    case 0:
    case 1:
        enemy_set_update_callback(object, apb_update_easy);
        F(actor, 0x19c) = F(actor, 0x1a0) = 1500.0f + 300.0f * (math_random_float() - 0.5f);
        F(object, 0xa4) = 50.0f;
        F(object, 0xac) = 20.0f;
        F(object, 0x7c) = 2.0f;
        F(object, 0xc0) = 0.5f;
        H(object, 0xc8) = 0;
        F(object, 0xc4) = -1.0f;
        F(object, 0xd0) = -1.0f;
        enemy_set_action(object, 1);
        break;
    case 2:
        enemy_set_update_callback(object, apb_update_normal);
        F(actor, 0x19c) = F(actor, 0x1a0) = 3000.0f + 300.0f * (math_random_float() - 0.5f);
        F(object, 0xa4) = 50.0f;
        F(object, 0xac) = 25.0f;
        F(object, 0x7c) = 4.0f;
        F(object, 0xc0) = 0.3f;
        H(object, 0xc8) = 0;
        F(object, 0xc4) = -1.0f;
        F(object, 0xd0) = 0.5f;
        enemy_set_action(object, 3);
        break;
    case 3:
        enemy_set_update_callback(object, apb_update_hard);
        F(actor, 0x19c) = F(actor, 0x1a0) = 4000.0f + 300.0f * (math_random_float() - 0.5f);
        F(object, 0xa4) = 50.0f;
        F(object, 0xac) = 30.0f;
        F(object, 0x7c) = 6.0f;
        F(object, 0xc0) = 0.05f;
        H(object, 0xc8) = 1;
        F(object, 0xc4) = 0.5f;
        F(object, 0xd0) = 1.0f;
        enemy_set_action(object, 3);
        break;
    default:
        enemy_set_update_callback(object, apb_update_hard);
        F(actor, 0x19c) = F(actor, 0x1a0) = 4000.0f + 300.0f * (math_random_float() - 0.5f);
        F(object, 0xa4) = 50.0f;
        F(object, 0xac) = 30.0f;
        F(object, 0x7c) = 6.0f;
        F(object, 0xc0) = 0.05f;
        H(object, 0xc8) = 1;
        F(object, 0xc4) = 0.5f;
        F(object, 0xd0) = 1.0f;
        enemy_set_action(object, 3);
        break;
    }
    F(object, 0x150) = 0;
    F(object, 0xa0) = 0;
    F(object, 0xa8) = 0;
    H(object, 0x92) = 0;
    character_set_update_callback(actor, apb_update_initial_animation);
    H(object, 0x15e) = 1;
    enemy_set_state(object, 0);
    player_get_position((char *)object + 0x10);
    H(object, 0xb8) = 5;
    F(actor, 0x104) = 0;
    F(actor, 0x110) = F(actor, 0x34);
}

#define true 1
#define false 0
void apb_resume_loop_sound(S *a0) {
    if (a0->loop_sound_state == 2) {
        a0->loop_sound_state = 1;
    } else if (a0->loop_sound_state == 4) {
        a0->loop_sound_state = 3;
    }
}
#undef true
#undef false

void apb_suspend_loop_sound(char *p)
{
    char *t=p+0;

    if (*(unsigned short *)(p+184)==2) sound_se_stop(0x42cd,*(int *)(t+176));
    else if (*(unsigned short *)(p+184)==4) sound_se_stop(0x42cf,*(int *)(t+176));
}

/* SH3_RODATA 0x003c5ee0 */
/* Callers must supply a marker in the range 0x9a through 0xaf. */
void apb_get_attack_source(Vector *origin, Vector *direction, const Actor *actor, int marker)
{
    Vector first, second, delta;
    Matrix base, bone;
    Vector local;
    int count;
    int traversed;
    JointView *joint;

    local = apb_attack_source_axis;
    sh3_copy_matrix4(&base, &actor->world_matrix);
    joint = actor->first_joint;
    switch (marker) {
    case 0x9a: case 0x9c: case 0xa0: case 0xa4: case 0xa8: case 0xac:
        count = 25;
        break;
    case 0x9b: case 0x9d: case 0xa1: case 0xa5: case 0xa9: case 0xad:
        count = 27;
        break;
    case 0x9e: case 0xa2: case 0xa6: case 0xaa: case 0xae:
        count = 24;
        break;
    case 0x9f: case 0xa3: case 0xa7: case 0xab: case 0xaf:
        count = 26;
        break;
    }

    for (traversed = 0; traversed < count; ++traversed)
        joint = joint->next;

    sh3_copy_matrix4(&bone, &joint->world);
    sh3_copy_quad(&first, &joint->world.row[3]);
    bone.row[3].v[3] = 1.0f;
    bone.row[3].v[2] = 0.0f;
    bone.row[3].v[1] = 0.0f;
    bone.row[3].v[0] = 0.0f;
    sceVu0ApplyMatrix(&first, &base, &first);
    sh3_copy_quad(origin, &first);
    sceVu0ApplyMatrix(&second, &bone, &local);
    second.v[0] += joint->world.row[3].v[0];
    second.v[1] += joint->world.row[3].v[1];
    second.v[2] += joint->world.row[3].v[2];
    second.v[3] = joint->world.row[3].v[3];
    sceVu0ApplyMatrix(&second, &base, &second);
    sh3_vec_direction(&first, &second, &delta);
    sh3_vu_normalize3(direction, &delta);
}

void apb_update_initial_animation(Object *object)
{
    switch (object->phase) {
    case 0:
        character_start_animation(object, 0, 0, ap2_initial_animation_clip, character_get_animation_data(object));
        ++object->phase;
        break;
    case 1:
        break;
    }
}

void apb_update_easy(unsigned char *actor)
{
    unsigned char *state;

    state = *(unsigned char **)(actor + 4);
    character_set_scale_by_id((unsigned)*(unsigned short *)(state + 0xc),(unsigned)*(unsigned short *)(state + 0xe),1.2f,1.2f,1.2f);
    apb_init_target_position(actor);
    game_data_add_time(1);
    enemy_save_previous_transform(state);
    apb_update_sense_scale(actor);
    apb_update_timers((char *)actor);
    apb_handle_damage((Controller *)actor);
    apb_run_action_easy((void *)actor);
    apb_update_center_point((Pose *)state,*(float *)(actor + 0x58) * 0.75f);
    apb_update_loop_sound((Entity_290a40 *)actor);
    if (*(float *)(state + 0x19c) <= *(float *)(state + 0x1a0) * 0.5f) {
        *(unsigned short *)(actor + 0x15e) = 2;
    }
}

void apb_update_normal(Obj *a0) {
    Pose *s = a0->f04;
    character_set_scale_by_id(s->kind, s->id, 1.2f, 1.2f, 1.2f);
    apb_init_target_position((unsigned char *)a0);
    game_data_add_time(1);
    enemy_save_previous_transform(s);
    apb_update_sense_scale((unsigned char *)a0);
    apb_update_timers((char *)a0);
    apb_handle_damage((Controller *)a0);
    apb_run_action_normal((void *)a0);
    apb_update_center_point(s, 0.75f * a0->f58);
    apb_update_loop_sound((Entity_290a40 *)a0);
    if (s->health <= 0.5f * s->max_health) {
        a0->f15e = 2;
        a0->fc4 = 0.5f;
        a0->fd0 = 1.0f;
    }
}

void apb_update_hard(unsigned char *actor)
{
    unsigned char *state;

    state = *(unsigned char **)(actor + 4);
    character_set_scale_by_id((unsigned)*(unsigned short *)(state + 0xc),(unsigned)*(unsigned short *)(state + 0xe),1.2f,1.2f,1.2f);
    apb_init_target_position(actor);
    game_data_add_time(1);
    enemy_save_previous_transform(state);
    apb_update_sense_scale(actor);
    apb_update_timers((char *)actor);
    apb_handle_damage((Controller *)actor);
    apb_run_action_hard((void *)actor);
    apb_update_center_point((Pose *)state,*(float *)(actor + 0x58) * 0.75f);
    apb_update_loop_sound((Entity_290a40 *)actor);
    if (*(float *)(state + 0x19c) <= *(float *)(state + 0x1a0) * 0.5f) {
        *(unsigned short *)(actor + 0x15e) = 2;
        *(float *)(actor + 0xc4) = 1.0f;
    }
}

void apb_init_target_position(unsigned char * object0)
{
    unsigned short value0;
    int result3;

    value0 = *(unsigned short *)(object0 + 0xca);
    if (value0 == 0) {
        player_get_position((object0 + 16));
        result3 = enemy_test_shared_flags(4);
        if (result3 == 0) {
            *(short *)(object0 + 0xca) = 1;
        }
    }
}

void apb_update_sense_scale(unsigned char * object0)
{
    int value0;
    float result2;

    value0 = *(int *)(object0 + 4);
    result2 = enemy_get_sense_scale((void *)value0);
    *(float *)(object0 + 0x84) = result2;
    *(float *)(object0 + 0x80) = result2;
}

void apb_update_timers(char *p)
{
    float *a=*(float **)(p+4);
    if (!(a[0x19c/4] <= 0.0f)) {
        float dt=frame_get_seconds() * 0.5f;
        if (!(*(float *)(p+0xa0) <= dt)) *(float *)(p+0xa0) -= dt;
        else *(float *)(p+0xa0)=0.0f;
        if (!(*(float *)(p+0x74) <= 0.0f)) *(float *)(p+0x74) -= frame_get_seconds();
    }
}

/* SH3_RODATA 0x003c5f40 */
/* SH3_RODATA 0x003c5f70 */
/* SH3_RODATA 0x003c5fa0 */
/* SH3_RODATA 0x003c5fd0 */
/* SH3_RODATA 0x003c6000 */
/* SH3_RODATA 0x003c6030 */
/* SH3_RODATA 0x003c6060 */
void apb_handle_damage(Controller *ctrl)
{
    extern float math_vector_heading(Vector *);
    extern int apb_check_death(Controller *,unsigned short);
    extern void apb_stop_movement(Character *,Vector *,float);
    extern int apb_play_sound(int,float,Vector *);
    Character *actor;
    Damage *hit;
    int type, result;
    float value;
    actor = ctrl->entity;
    battle_collect_hits(actor);
    hit = &actor->damage;
    type = battle_attack_get_hit_type(hit->attack);
    switch (ctrl->state) {
    case 0:
        switch (type) {
        case 1:
            result = apb_can_block_hit((Obj_2890c0 *)ctrl);
            if (result != 0) {
                enemy_set_action(ctrl,7);
                effect_request_bullet_impact(hit,&hit->direction,0);
                apb_play_sound(0x42d3,1.0f,&actor->position);
                player_get_position(&ctrl->position);
                apb_stop_movement(actor,&hit->direction,hit->force);
            }
            else {
                apb_apply_damage((Object_288dd0 *)ctrl);
                result = apb_check_death(ctrl,hit->attack);
                if (result != 0) {
                    enemy_set_action(ctrl,0x12);
                    enemy_set_state(ctrl,0xd);
                    apb_stop_movement(actor,&hit->direction,hit->force);
                }
                else {
                    result = apb_check_stagger((State *)ctrl);
                    if (result != 0) {
                        enemy_set_action(ctrl,0x12);
                        enemy_set_state(ctrl,1);
                        apb_stop_movement(actor,&hit->direction,hit->force);
                        apb_play_sound(0x42d0,1.0f,&actor->position);
                    }
                    else {
                        apb_pursue_after_hit((Obj_288f30 *)ctrl);
                        apb_play_sound(0x42d0,1.0f,&actor->position);
                    }
                }
                if (hit->attack == 0x25) {
                    effect_request_hit_impact(hit,&hit->direction,0);
                }
                else if (hit->attack != 0x26) {
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
            }
            break;
        case 2:
            apb_apply_damage((Object_288dd0 *)ctrl);
            result = apb_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x12);
                enemy_set_state(ctrl,0xd);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
                apb_stop_movement(actor,&hit->direction,hit->force);
            }
            else {
                apb_pursue_after_hit((Obj_288f30 *)ctrl);
                if (ctrl->previous != type) {
                    apb_play_sound(0x42d0,1.0f,&actor->position);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
            }
            break;
        case 3:
            result = apb_can_block_hit((Obj_2890c0 *)ctrl);
            if (result != 0) {
                enemy_set_action(ctrl,7);
                effect_request_bullet_impact(hit,&hit->direction,0);
                apb_play_sound(0x42d3,1.0f,&actor->position);
                player_get_position(&ctrl->position);
                apb_set_knockback(actor,(Input *)&hit->direction,hit->force * 0.5f);
            }
            else {
                apb_apply_damage((Object_288dd0 *)ctrl);
                result = apb_check_death(ctrl,hit->attack);
                if (result != 0) {
                    value = cosf(0.0f);
                    result = value <= 0.0f;
                    if (result != 0) {
                        enemy_set_action(ctrl,0x1a);
                        enemy_set_state(ctrl,0xc);
                    }
                    else {
                        enemy_set_action(ctrl,0x1b);
                        enemy_set_state(ctrl,0xd);
                    }
                    if (hit->attack == 4) {
                        apb_set_knockback(actor,(Input *)&hit->direction,hit->force);
                    }
                    else {
                        apb_stop_movement(actor,&hit->direction,hit->force);
                    }
                }
                else {
                    result = apb_check_knockdown(ctrl);
                    if (result != 0) {
                        value = cosf(0.0f);
                        result = value <= 0.0f;
                        if (result != 0) {
                            enemy_set_action(ctrl,0x1a);
                        }
                        else {
                            enemy_set_action(ctrl,0x1b);
                        }
                        if (hit->attack == 4) {
                            enemy_set_state(ctrl,5);
                            apb_set_knockback(actor,(Input *)&hit->direction,hit->force);
                        }
                        else {
                            enemy_set_state(ctrl,1);
                            apb_stop_movement(actor,&hit->direction,hit->force);
                        }
                        apb_play_sound(0x42d2,1.0f,&actor->position);
                    }
                    else {
                        result = apb_check_stagger((State *)ctrl);
                        if (result != 0) {
                            value = cosf(0.0f);
                            result = value <= 0.0f;
                            if (result != 0) {
                                enemy_set_action(ctrl,0x14);
                            }
                            else {
                                enemy_set_action(ctrl,0x15);
                            }
                            if (hit->attack == 4) {
                                enemy_set_state(ctrl,3);
                                apb_set_knockback(actor,(Input *)&hit->direction,hit->force);
                            }
                            else {
                                enemy_set_state(ctrl,1);
                                apb_stop_movement(actor,&hit->direction,hit->force);
                            }
                            apb_play_sound(0x42d2,1.0f,&actor->position);
                        }
                        else {
                            apb_pursue_after_hit((Obj_288f30 *)ctrl);
                            apb_play_sound(0x42d2,1.0f,&actor->position);
                        }
                    }
                }
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            break;
        case 4:
            apb_apply_damage((Object_288dd0 *)ctrl);
            value = math_vector_heading(&hit->direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            result = apb_check_death(ctrl,hit->attack);
            if (result != 0) {
                if (value >= 0.0f) {
                    enemy_set_action(ctrl,0x16);
                }
                else {
                    enemy_set_action(ctrl,0x17);
                }
                enemy_set_state(ctrl,0xd);
                apb_stop_movement(actor,&hit->direction,hit->force);
            }
            else {
                result = apb_check_stagger((State *)ctrl);
                if (result != 0) {
                    if (value >= 0.0f) {
                        enemy_set_action(ctrl,0x16);
                    }
                    else {
                        enemy_set_action(ctrl,0x17);
                    }
                    enemy_set_state(ctrl,1);
                    apb_stop_movement(actor,&hit->direction,hit->force);
                    apb_play_sound(0x42d2,1.0f,&actor->position);
                }
                else {
                    apb_pursue_after_hit((Obj_288f30 *)ctrl);
                    apb_play_sound(0x42d2,1.0f,&actor->position);
                }
            }
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 5:
            apb_apply_damage((Object_288dd0 *)ctrl);
            value = math_vector_heading(&hit->direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            result = apb_check_death(ctrl,hit->attack);
            if (result != 0) {
                if (value >= 0.0f) {
                    enemy_set_action(ctrl,0x16);
                }
                else {
                    enemy_set_action(ctrl,0x17);
                }
                enemy_set_state(ctrl,0xd);
                apb_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = apb_check_stagger((State *)ctrl);
                if (result != 0) {
                    if (value >= 0.0f) {
                        enemy_set_action(ctrl,0x16);
                    }
                    else {
                        enemy_set_action(ctrl,0x17);
                    }
                    enemy_set_state(ctrl,2);
                    apb_stop_movement(actor,&hit->direction,hit->force);
                    apb_play_sound(0x42d2,1.0f,&actor->position);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    apb_pursue_after_hit((Obj_288f30 *)ctrl);
                    if (ctrl->previous != type) {
                        apb_play_sound(0x42d2,1.0f,&actor->position);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                }
            }
            break;
        case 6:
            apb_apply_damage((Object_288dd0 *)ctrl);
            result = apb_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x18);
                enemy_set_state(ctrl,0xd);
                apb_stop_movement(actor,&hit->direction,hit->force);
            }
            else {
                result = apb_check_stagger((State *)ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0x18);
                    enemy_set_state(ctrl,1);
                    apb_stop_movement(actor,&hit->direction,hit->force);
                    apb_play_sound(0x42d2,1.0f,&actor->position);
                }
                else {
                    apb_pursue_after_hit((Obj_288f30 *)ctrl);
                    apb_play_sound(0x42d2,1.0f,&actor->position);
                }
            }
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 7:
            apb_apply_damage((Object_288dd0 *)ctrl);
            result = apb_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x18);
                enemy_set_state(ctrl,0xd);
                apb_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = apb_check_stagger((State *)ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0x18);
                    enemy_set_state(ctrl,2);
                    apb_stop_movement(actor,&hit->direction,hit->force);
                    apb_play_sound(0x42d2,1.0f,&actor->position);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    apb_pursue_after_hit((Obj_288f30 *)ctrl);
                    if (ctrl->previous != type) {
                        apb_play_sound(0x42d2,1.0f,&actor->position);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                }
            }
            break;
        case 8:
            apb_apply_damage((Object_288dd0 *)ctrl);
            result = apb_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x12);
                enemy_set_state(ctrl,0xe);
                apb_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = apb_check_stagger((State *)ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0x12);
                    enemy_set_state(ctrl,4);
                    apb_stop_movement(actor,&hit->direction,hit->force);
                    apb_play_sound(0x42d0,1.0f,&actor->position);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    apb_pursue_after_hit((Obj_288f30 *)ctrl);
                    if (ctrl->previous != type) {
                        apb_play_sound(0x42d0,1.0f,&actor->position);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                }
            }
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
        }
        break;
    case 2:
        switch (type) {
        case 2:
        case 5:
        case 7:
            hit->health -= hit->amount;
            result = apb_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xd);
            }
            break;
        }
        break;
    case 3:
        if (hit->attack == 4) {
            apb_apply_damage((Object_288dd0 *)ctrl);
            value = math_vector_heading(&hit->direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            result = apb_check_death(ctrl,hit->attack);
            if (result != 0) {
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_action(ctrl,0x1a);
                    enemy_set_state(ctrl,0xc);
                }
                else {
                    enemy_set_action(ctrl,0x1b);
                    enemy_set_state(ctrl,0xd);
                }
            }
            else {
                result = apb_check_knockdown(ctrl);
                if (result != 0) {
                    value = cosf(value);
                    if (value <= 0.0f) {
                        enemy_set_action(ctrl,0x1a);
                    }
                    else {
                        enemy_set_action(ctrl,0x1b);
                    }
                    enemy_set_state(ctrl,5);
                }
            }
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 4:
        if (type == 8) {
            apb_apply_damage((Object_288dd0 *)ctrl);
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            result = apb_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xe);
            }
            else {
                if (ctrl->count >= 3) {
                    ctrl->count = 0;
                    enemy_set_action(ctrl,0x13);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                    apb_play_sound(0x42d0,1.0f,&actor->position);
                }
            }
            apb_stop_movement(actor,&hit->direction,hit->force);
        }
        break;
    case 5:
        if (hit->attack == 4) {
            hit->health -= hit->amount;
            result = apb_check_death(ctrl,hit->attack);
            if (result != 0) {
                if (ctrl->action == 0x1a) {
                    enemy_set_state(ctrl,0xc);
                }
                else {
                    enemy_set_state(ctrl,0xd);
                }
            }
            player_get_position(&ctrl->position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 6:
        switch (type) {
        case 1:
        case 3:
        case 4:
        case 6:
        case 9:
            hit->health -= hit->amount;
            result = apb_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xc);
            }
            else {
                if (hit->attack == 4) {
                    enemy_set_state(ctrl,10);
                }
                else {
                    enemy_set_state(ctrl,1);
                }
                apb_play_sound(0x42d2,1.0f,&actor->position);
            }
            enemy_set_action(ctrl,0x20);
            player_get_position(&ctrl->position);
            if (hit->attack == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else if (hit->attack != 0x26) {
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            break;
        case 2:
        case 5:
        case 7:
            hit->health -= hit->amount;
            result = apb_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xc);
            }
            else {
                enemy_set_state(ctrl,2);
                apb_play_sound(0x42d2,1.0f,&actor->position);
            }
            enemy_set_action(ctrl,0x20);
            player_get_position(&ctrl->position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 8:
            hit->health -= hit->amount;
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            result = apb_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xc);
            }
            else {
                enemy_set_state(ctrl,7);
                apb_play_sound(0x42d2,1.0f,&actor->position);
            }
            enemy_set_action(ctrl,0x20);
            player_get_position(&ctrl->position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 7:
        if (type == 8) {
            hit->health -= hit->amount;
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            result = apb_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xc);
            }
            else {
                if (ctrl->count >= 3) {
                    ctrl->count = 0;
                    enemy_set_action(ctrl,0x21);
                    player_get_position(&ctrl->position);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                    apb_play_sound(0x42d2,1.0f,&actor->position);
                }
            }
        }
        break;
    case 8:
        switch (type) {
        case 1:
        case 3:
        case 4:
        case 6:
        case 9:
            hit->health -= hit->amount;
            result = apb_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xd);
            }
            else {
                if (hit->attack == 4) {
                    enemy_set_state(ctrl,10);
                }
                else {
                    enemy_set_state(ctrl,1);
                }
                apb_play_sound(0x42d2,1.0f,&actor->position);
            }
            enemy_set_action(ctrl,0x22);
            player_get_position(&ctrl->position);
            if (hit->attack == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else if (hit->attack != 0x26) {
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            break;
        case 2:
        case 5:
        case 7:
            hit->health -= hit->amount;
            result = apb_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xd);
            }
            else {
                enemy_set_state(ctrl,2);
                apb_play_sound(0x42d2,1.0f,&actor->position);
            }
            enemy_set_action(ctrl,0x22);
            player_get_position(&ctrl->position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 8:
            hit->health -= hit->amount;
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            result = apb_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xd);
            }
            else {
                enemy_set_state(ctrl,9);
                apb_play_sound(0x42d2,1.0f,&actor->position);
            }
            enemy_set_action(ctrl,0x22);
            player_get_position(&ctrl->position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 9:
        if (type == 8) {
            hit->health -= hit->amount;
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            result = apb_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xd);
            }
            else {
                if (ctrl->count >= 3) {
                    ctrl->count = 0;
                    enemy_set_action(ctrl,0x23);
                    player_get_position(&ctrl->position);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                    apb_play_sound(0x42d2,1.0f,&actor->position);
                }
            }
        }
        break;
    case 0xa:
        if (hit->attack == 4) {
            hit->health -= hit->amount;
            result = apb_check_death(ctrl,hit->attack);
            if (result != 0) {
                if (ctrl->action == 0x20) {
                    enemy_set_state(ctrl,0xc);
                }
                else {
                    enemy_set_state(ctrl,0xd);
                }
            }
            player_get_position(&ctrl->position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 0xb:
        switch (type) {
        case 1:
        case 3:
        case 4:
        case 6:
        case 8:
        case 9:
            if (hit->health <= 1.0f) {
                hit->health = 1.0f;
            }
            player_get_position(&ctrl->position);
            if (hit->attack == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else if (hit->attack != 0x26) {
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            break;
        case 2:
        case 5:
        case 7:
            if (hit->health <= 1.0f) {
                hit->health = 1.0f;
            }
            if (ctrl->previous != type) {
                player_get_position(&ctrl->position);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
        }
        break;
    case 0xf:
        switch (type) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            enemy_set_action(ctrl,0x25);
            enemy_set_state(ctrl,0xc);
            if (hit->attack == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else {
                if (hit->attack != 0x26) {
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
            }
            game_data_count_enemy_kill(0x211,hit->attack);
            apb_play_sound(0x42ce,1.0f,&actor->position);
        }
        break;
    case 0x10:
        switch (type) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            enemy_set_action(ctrl,0x26);
            enemy_set_state(ctrl,0xd);
            if (hit->attack == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else {
                if (hit->attack != 0x26) {
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
            }
            game_data_count_enemy_kill(0x211,hit->attack);
            apb_play_sound(0x42ce,1.0f,&actor->position);
        }
        break;
    case 1:
    case 0xc:
    case 0xd:
    case 0xe:
        break;
    }
    ctrl->previous = type;
    enemy_clear_hit_result(hit);
}

void apb_apply_damage(Object_288dd0 *object) {
    Motion *motion = object->character;
    Movement *movement = &motion->movement;
    movement->health -= movement->damage_amount;
    apb_add_knockdown_damage((State_288f90 *)object, movement->hit_force);
    object->stagger_damage += movement->hit_force;
    player_get_position(object->target_position);
}

int apb_check_death(Object_288e30 *object, unsigned short unused2) {
    Movement *s = &object->character->movement;
    if (s->health <= 0.0f) {
        s->health = -1.0f;
        if (object->is_dead == 0)
            object->is_dead = 1;
        apb_stop_loop_sound((Context *)object);
        return 1;
    }
    return 0;
}

 static int apb_check_knockdown(Controller *p) { int result = 0; if (p->total >= p->limit) { p->total -= p->limit; p->z = 0; result = 1; } return result; }

int apb_check_stagger(State *state)
{
    int result;
    if (!(state->fields[40] < state->fields[41] &&
          state->fields[42] < state->fields[43])) {
        float limit;
        state->fields[42] -= state->fields[43];
        limit = 2.0f * state->fields[43];
        if (!(state->fields[42] <= limit))
            state->fields[42] = limit;
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

/* SH3_RODATA 0x003c60b0 */
void apb_pursue_after_hit(Obj_288f30 *a0) {
    switch (a0->action) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 8:
    case 9:
        apb_start_pursuit((Context *)a0, (const Vec4 *)a0->f10);
        break;
    case 4:
        enemy_set_action(a0, 4);
        break;
    case 5:
    case 6:
    case 7:
        break;
    }
}

void apb_add_knockdown_damage(State_288f90 *state, float elapsed)
{
    switch (state->current_animation) {
    case 0x14b3:
    case 0x14b8:
    case 0x14b9:
    case 0x14ba:
        state->knockdown_damage += 2.0f * elapsed;
        break;
    case 0x14b4:
    case 0x14bf:
    case 0x14c0:
        state->knockdown_damage += 2.0f * elapsed;
        break;
    case 0x14bd:
    case 0x14be:
        state->knockdown_damage += 1.25f * elapsed;
        break;
    default:
        state->knockdown_damage += elapsed;
        break;
    }
}

 void apb_stop_movement(struct S_289060 *p, const Vector *unused2, float unused3) { p->x = 0; p->g = p->f; }

void apb_set_knockback(Character *actor, Input *input, float scale)
{
    extern float math_vector_heading(Input *input);
    actor->speed = 20.000000f * scale;
    actor->move_angle = math_wrap_angle(math_vector_heading(input));
}

int apb_can_block_hit(Obj_2890c0 *o)
{
    extern float math_vector_heading(char *);
    Sub_2890c0 *s = o->character;
    Sub150_2890c0 *group = &s->f150;

    if (group->hit_attack == 2 || group->hit_attack == 1 || group->hit_attack == 4) {
        if (cosf(math_wrap_angle(math_vector_heading(group->hit_direction) - s->f34)) <= -0.5f) {
            if (o->fC8 == 1)
                return 1;
            if (o->action != 0xd)
                return 1;
        }
    }
    return 0;
}

void apb_update_height(Context *a0) {
    Joint *n = a0->character->first_joint;
    int i;
    for (i = 0; i < 9; i++) {
        n = n->next;
    }
    {
        Vector v;
        sh3_copy_quad(&v, &n->world.row[3]);
        a0->body_height = 30.0f - v.f.y;
    }
}

void apb_update_center_point(Pose *pose, float height)
{
    sh3_copy_quad(pose->body_center, pose->position);
    pose->body_center[1] -= height;
}

void apb_update_collision(Obj_289240 *a0) {
    enemy_submit_body_collision(a0->f04, a0->f04->position, 2, a0->f04->position, 2, &apb_snap_to_floor_alt, a0->f58, 180.0f, a0->f58, 180.0f);
}

void apb_snap_to_floor(Actor_289280 *actor)
{
    Vector start, end;
    Hit hit;
    start.v[0] = actor->position.v[0];
    start.v[1] = -500.0f + actor->position.v[1];
    start.v[2] = actor->position.v[2];
    start.v[3] = 1.0f;
    end.v[0] = actor->position.v[0];
    end.v[1] = 1500.0f + actor->position.v[1];
    end.v[2] = actor->position.v[2];
    end.v[3] = 1.0f;
    collision_ray_test_floor(&hit, 0, &start, &end);
    if (hit.kind == 1) {
        actor->position.v[1] = hit.point.v[1];
        sh3_copy_quad(&actor->surface, &hit.normal);
        actor->ground = hit.point.v[1];
    }
}

/* SH3_RODATA 0x003c60e0 */
void apb_run_action_easy(void *object)
{
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: apb_action_stand((Context *)object); break;
    case 1: apb_action_wander_easy((State2 *)object); break;
    case 2: apb_action_run_around_easy((Obj_28abb0 *)object); break;
    case 3: apb_action_pursue_easy((Context *)object); break;
    case 4: apb_action_charge_easy((Actor_28c0e0 *)object); break;
    case 5: apb_action_run_aside((Actor_28c670 *)object); break;
    case 6: apb_action_backstep((Obj_28cb80 *)object, -1.0f); break;
    case 7: apb_action_block((struct Obj28C *)object, -1.0f, -1.0f); break;
    case 8: apb_action_wait_in_dark((Context *)object, 10.0f); break;
    case 9: apb_action_pause((Entity_28d070 *)object); break;
    case 10: apb_action_attack_close((Entity_28d3d0 *)object); break;
    case 11: apb_action_attack_double((Entity_28d5f0 *)object); break;
    case 12: apb_action_attack_mid((Entity_28d3d0 *)object); break;
    case 13: apb_action_attack_lunge((Actor_28da60 *)object); break;
    case 14: apb_action_attack_run_by((State_28de90 *)object); break;
    case 15: apb_action_attack_face_up((Entity_28e7c0 *)object); break;
    case 16: apb_action_attack_on_side((Entity_28e7c0 *)object); break;
    case 17: apb_action_run_off((Context *)object); break;
    case 18: apb_action_flinch((Context *)object); break;
    case 19: apb_action_flinch_again((Context *)object); break;
    case 20: apb_action_flinch_backward((Context *)object); break;
    case 21: apb_action_flinch_forward((Context *)object); break;
    case 22: apb_action_flinch_right((Context *)object); break;
    case 23: apb_action_flinch_left((Context *)object); break;
    case 24: apb_action_flinch_heavy((Context *)object); break;
    case 25: apb_action_collapse((Entity_28f5c0 *)object); break;
    case 26: apb_action_fall_backward((Object2 *)object); break;
    case 27: apb_action_fall_forward(object); break;
    case 28: apb_action_lie_face_up((Entity_28f960 *)object, 4.0f); break;
    case 29: apb_action_lie_on_side((Entity_28f960 *)object, 4.0f); break;
    case 30: apb_action_get_up_face_up((Context *)object); break;
    case 31: apb_action_get_up_on_side((Context *)object); break;
    case 32: apb_action_down_hit_face_up((Context *)object); break;
    case 33: apb_action_down_hit_face_up_again((Context *)object); break;
    case 34: apb_action_down_hit_on_side((Context *)object); break;
    case 35: apb_action_down_hit_on_side_again((Context *)object); break;
    case 36: apb_action_lie_dying((Obj_2903f0 *)object); break;
    case 37: apb_action_dying_hit_face_up((Entity2 *)object); break;
    case 38: apb_action_dying_hit_on_side((Entity2 *)object); break;
    case 39: apb_action_dead((Entity_28d070 *)object); break;
    }
}

/* SH3_RODATA 0x003c6180 */
void apb_run_action_normal(void *object)
{
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: apb_action_stand((Context *)object); break;
    case 1: apb_action_wander_normal((Context *)object); break;
    case 2: apb_action_run_around_normal((Context *)object); break;
    case 3: apb_action_pursue_normal((Context *)object); break;
    case 4: apb_action_charge_normal((Actor_28c0e0 *)object); break;
    case 5: apb_action_run_aside((Actor_28c670 *)object); break;
    case 6: apb_action_backstep((Obj_28cb80 *)object, 0.5f); break;
    case 7: apb_action_block((struct Obj28C *)object, 0.5f, 0.5f); break;
    case 8: apb_action_wait_in_dark((Context *)object, 7.0f); break;
    case 9: apb_action_pause((Entity_28d070 *)object); break;
    case 10: apb_action_attack_close((Entity_28d3d0 *)object); break;
    case 11: apb_action_attack_double((Entity_28d5f0 *)object); break;
    case 12: apb_action_attack_mid((Entity_28d3d0 *)object); break;
    case 13: apb_action_attack_lunge((Actor_28da60 *)object); break;
    case 14: apb_action_attack_run_by((State_28de90 *)object); break;
    case 15: apb_action_attack_face_up((Entity_28e7c0 *)object); break;
    case 16: apb_action_attack_on_side((Entity_28e7c0 *)object); break;
    case 17: apb_action_run_off((Context *)object); break;
    case 18: apb_action_flinch((Context *)object); break;
    case 19: apb_action_flinch_again((Context *)object); break;
    case 20: apb_action_flinch_backward((Context *)object); break;
    case 21: apb_action_flinch_forward((Context *)object); break;
    case 22: apb_action_flinch_right((Context *)object); break;
    case 23: apb_action_flinch_left((Context *)object); break;
    case 24: apb_action_flinch_heavy((Context *)object); break;
    case 25: apb_action_collapse((Entity_28f5c0 *)object); break;
    case 26: apb_action_fall_backward((Object2 *)object); break;
    case 27: apb_action_fall_forward(object); break;
    case 28: apb_action_lie_face_up((Entity_28f960 *)object, 2.0f); break;
    case 29: apb_action_lie_on_side((Entity_28f960 *)object, 2.0f); break;
    case 30: apb_action_get_up_face_up((Context *)object); break;
    case 31: apb_action_get_up_on_side((Context *)object); break;
    case 32: apb_action_down_hit_face_up((Context *)object); break;
    case 33: apb_action_down_hit_face_up_again((Context *)object); break;
    case 34: apb_action_down_hit_on_side((Context *)object); break;
    case 35: apb_action_down_hit_on_side_again((Context *)object); break;
    case 36: apb_action_lie_dying((Obj_2903f0 *)object); break;
    case 37: apb_action_dying_hit_face_up((Entity2 *)object); break;
    case 38: apb_action_dying_hit_on_side((Entity2 *)object); break;
    case 39: apb_action_dead((Entity_28d070 *)object); break;
    }
}

/* SH3_RODATA 0x003c6220 */
void apb_run_action_hard(void *object)
{
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: apb_action_stand((Context *)object); break;
    case 1: apb_action_wander_hard((Obj_28a680 *)object); break;
    case 2: apb_action_run_around_hard((Obj_28abb0 *)object); break;
    case 3: apb_action_pursue_hard((Obj_28bb10 *)object); break;
    case 4: apb_action_charge_hard((Actor_28c0e0 *)object); break;
    case 5: apb_action_run_aside((Actor_28c670 *)object); break;
    case 6: apb_action_backstep((Obj_28cb80 *)object, 1.0f); break;
    case 7: apb_action_block((struct Obj28C *)object, 1.0f, 1.0f); break;
    case 8: apb_action_wait_in_dark((Context *)object, 3.0f); break;
    case 9: apb_action_pause((Entity_28d070 *)object); break;
    case 10: apb_action_attack_close((Entity_28d3d0 *)object); break;
    case 11: apb_action_attack_double((Entity_28d5f0 *)object); break;
    case 12: apb_action_attack_mid((Entity_28d3d0 *)object); break;
    case 13: apb_action_attack_lunge((Actor_28da60 *)object); break;
    case 14: apb_action_attack_run_by((State_28de90 *)object); break;
    case 15: apb_action_attack_face_up((Entity_28e7c0 *)object); break;
    case 16: apb_action_attack_on_side((Entity_28e7c0 *)object); break;
    case 17: apb_action_run_off((Context *)object); break;
    case 18: apb_action_flinch((Context *)object); break;
    case 19: apb_action_flinch_again((Context *)object); break;
    case 20: apb_action_flinch_backward((Context *)object); break;
    case 21: apb_action_flinch_forward((Context *)object); break;
    case 22: apb_action_flinch_right((Context *)object); break;
    case 23: apb_action_flinch_left((Context *)object); break;
    case 24: apb_action_flinch_heavy((Context *)object); break;
    case 25: apb_action_collapse((Entity_28f5c0 *)object); break;
    case 26: apb_action_fall_backward((Object2 *)object); break;
    case 27: apb_action_fall_forward(object); break;
    case 28: apb_action_lie_face_up((Entity_28f960 *)object, 0.0f); break;
    case 29: apb_action_lie_on_side((Entity_28f960 *)object, 0.0f); break;
    case 30: apb_action_get_up_face_up((Context *)object); break;
    case 31: apb_action_get_up_on_side((Context *)object); break;
    case 32: apb_action_down_hit_face_up((Context *)object); break;
    case 33: apb_action_down_hit_face_up_again((Context *)object); break;
    case 34: apb_action_down_hit_on_side((Context *)object); break;
    case 35: apb_action_down_hit_on_side_again((Context *)object); break;
    case 36: apb_action_lie_dying((Obj_2903f0 *)object); break;
    case 37: apb_action_dying_hit_face_up((Entity2 *)object); break;
    case 38: apb_action_dying_hit_on_side((Entity2 *)object); break;
    case 39: apb_action_dead((Entity_28d070 *)object); break;
    }
}

int apb_notice_target(Vector *result, const Context *actor, float angle, float range)
{
    extern int game_data_get_action_level(void);
    Ent *pose = actor->character;
    float scale = actor->scale;
    Vector reference, point;
    float amount;

    if (inventory_has_light() != 1)
        scale *= 0.5f;
    player_get_position(&reference);
    if (enemy_can_see_player(pose, &pose->position, pose->yaw, angle, range * scale)) {
        sh3_copy_quad(result, &reference);
        return 1;
    }
    if (apb_is_near_lit_lamp((const float *)&reference) &&
        (unsigned char)game_data_get_action_level() != 0 &&
        (unsigned char)game_data_get_action_level() != 1) {
        if (enemy_can_see_player(pose, &pose->position, pose->yaw, angle, range * actor->scale)) {
            sh3_copy_quad(result, &reference);
            return 1;
        }
    }
    if (enemy_notices_flashlight(pose, 5000.0f)) {
        player_get_position(result);
        return 1;
    }
    if (enemy_get_heard_sound(&point, &amount)) {
        const float *target = point.v;
        float distance = sh3_distance3(pose->position.v, target);
        float scaled = 50000.0f * amount / distance;
        if (!(scaled < 5.0f * actor->threshold)) {
            sh3_copy_quad(result, target);
            return 1;
        }
    }
    return 0;
}

int apb_is_near_lit_lamp(const float *position)
{
    int index;
    Vector other;

    for (index = 0; index < 2; ++index) {
        if (OVL_01f6e770(index)) {
            OVL_01f6e7a0(index, other.v);
            other.v[1] = position[1];
            if (sh3_distance3(position, other.v) <= 1200.0f)
                return 1;
        }
    }
    return 0;
}

void apb_action_stand(Context *a0) {
    extern void apb_update_collision(void);
    Ent *ent = a0->character;
    float buf[4];
    switch (a0->action_step) {
    case 0:
        ent->f104 = 0;
        apb_play_animation((Entity2 *)a0, 0x149b, 1);
        apb_stop_loop_sound(a0);
        a0->action_step++;
    case 1:
        break;
    }
    if (apb_notice_target((Vector *)buf, a0, 1.2566371f, 3000.0f)) {
        apb_start_pursuit(a0, (const Vec4 *)buf);
    }
    apb_apply_velocity((Object2 *)a0);
    apb_update_height(a0);
    apb_update_collision();
}

void apb_start_wander(int arg0)
{
    int lVar1;
    float fVar2;
    float fVar3;

    lVar1 = inventory_has_light();
    if (lVar1 == 1) {
        enemy_set_action((void *)arg0,1);
    }
    else {
        fVar2 = enemy_get_distance_to_player_xz((void *)((int)(*(int *)((int)arg0 + 4) + 0x20)));
        if (fVar2 <= 3000.0f) {
            fVar2 = *(float *)((int)arg0 + 0xc0);
        }
        else {
            fVar2 = 0.9f;
        }
        fVar3 = math_random_float();
        if (fVar3 <= fVar2) {
            enemy_set_action((void *)arg0,1);
        }
        else {
            enemy_set_action((void *)arg0,2);
        }
    }
}

static inline int findWithin(float range, float *position, State2 *object, float angle)
{
    return apb_notice_target((Vector *)position, (const Context *)object, angle, range);
}
void apb_action_wander_easy(State2 *a0) {
    extern void apb_update_collision(void);
    Character *ent = a0->character;
    float pos[4];
    float range;
    apb_wander_walk((Context *)a0, 0.4f);
    ent->move_angle = ent->rotation.v[1];
    apb_apply_velocity((Object2 *)a0);
    apb_sync_walk_animation((int)ent);
    apb_update_footsteps((Entity_290a40 *)a0);
    if (apb_is_player_melee_attack_near(ent) && math_random_float() <= 0.5f) {
        enemy_set_action(a0, 6);
        apb_update_height((Context *)a0);
        apb_update_collision();
        return;
    }
    if (!enemy_test_shared_flags(0x1e)) {
        if (apb_try_attack((struct Obj28D *)a0)) {
            apb_update_height((Context *)a0);
            apb_update_collision();
            return;
        }
        if (findWithin(range = 3000.0f, pos, a0, 1.2566371f)) {
            apb_start_pursuit((Context *)a0, (const Vec4 *)pos);
            apb_update_height((Context *)a0);
            apb_update_collision();
            return;
        }
    }
    if (apb_is_near_lit_lamp((const float *)ent->position.v)) {
        enemy_set_action(a0, 9);
    }
    if (apb_update_dark_timer(a0)) {
        enemy_set_action(a0, 8);
    }
    apb_update_height((Context *)a0);
    apb_update_collision();
}

void apb_action_wander_normal(Context *a0) {
    extern void apb_update_collision(void);
    Ent *ent = a0->character;
    float pos[4];
    apb_wander_walk((Context *)a0, 0.2f);
    ent->move_angle = ent->yaw;
    apb_apply_velocity((Object2 *)a0);
    apb_sync_walk_animation((int)ent);
    apb_update_footsteps((Entity_290a40 *)a0);
    if (apb_is_player_melee_attack_near((Character *)ent)) {
        enemy_set_action(a0, 6);
        apb_update_height(a0);
        apb_update_collision();
        return;
    }
    if (!enemy_test_shared_flags(0x1e)) {
        if (apb_try_attack((struct Obj28D *)a0)) {
            apb_update_height(a0);
            apb_update_collision();
            return;
        }
        if (apb_notice_target((Vector *)pos, a0, 1.2566371f, 3000.0f)) {
            apb_start_pursuit(a0, (const Vec4 *)pos);
            apb_update_height(a0);
            apb_update_collision();
            return;
        }
    }
    if (apb_update_dark_timer((State2 *)a0)) {
        enemy_set_action(a0, 8);
    }
    apb_update_height(a0);
    apb_update_collision();
}

void apb_action_wander_hard(Obj_28a680 *a0) {
    extern void enemy_set_action(Obj_28a680 *, int);
    extern void apb_update_collision(void);
    Sub_28a680 *s = a0->character;
    float tmp[4];
    apb_wander_walk((Context *)a0, -1.0f);
    s->move_angle = s->f34;
    apb_apply_velocity((Object2 *)a0);
    apb_sync_walk_animation((int)s);
    apb_update_footsteps((Entity_290a40 *)a0);
    if (apb_is_player_melee_attack_near((Character *)s) != 0) {
        enemy_set_action(a0, 6);
        apb_update_height((Context *)a0);
        apb_update_collision();
        return;
    }
    if (enemy_test_shared_flags(0x1e) == 0) {
        if (apb_try_attack((struct Obj28D *)a0) != 0) {
            apb_update_height((Context *)a0);
            apb_update_collision();
            return;
        }
        if (apb_notice_target((Vector *)tmp, (const Context *)a0, 1.2566371f, 3000.0f) != 0) {
            apb_start_pursuit((Context *)a0, (const Vec4 *)tmp);
            apb_update_height((Context *)a0);
            apb_update_collision();
            return;
        }
    }
    if (apb_update_dark_timer((State2 *)a0) != 0) {
        enemy_set_action(a0, 8);
    }
    if (apb_is_near_lit_lamp((const float *)s->f20) != 0) {
        enemy_set_action(a0, 2);
    }
    apb_update_height((Context *)a0);
    apb_update_collision();
}

void apb_wander_run(Context *actor, float turn_chance, float intent_chance)
{
    extern int apb_approach_speed(Ent *, float);
    extern void enemy_set_action(Context *, int);
    Ent *motion = actor->character;
    Vector ground, ahead, hit, delta;

    switch (actor->action_step) {
    case 0:
        if (actor->current_animation != 0x14b4)
            apb_play_animation((Entity2 *)actor, 0x14b4, 1);
        actor->speed = actor->default_speed;
        if (math_random_float() <= intent_chance)
            actor->chosen_attack = 14;
        else
            apb_pick_attack((int)actor);
        apb_stop_loop_sound(actor);
        ++actor->action_step;
    case 1:
        actor->phase_timer = 2.0f + 4.0f * math_random_float();
        actor->target_yaw = math_wrap_angle(3.1415927f * (2.0f * math_random_float()) - 3.1415927f);
        ++actor->action_step;
    case 2:
        apb_approach_speed(motion, 3000.0f);
        if (enemy_turn_toward_angle(&motion->yaw, motion->yaw, actor->target_yaw, 3.0f * frame_get_seconds()))
            ++actor->action_step;
        actor->phase_timer -= frame_get_seconds();
        if (actor->phase_timer <= 0.0f) {
            if (math_random_float() <= turn_chance)
                enemy_set_action(actor, 9);
            else
                apb_start_wander((int)actor);
        }
        break;
    case 3:
        apb_approach_speed(motion, 3000.0f);
        actor->phase_timer -= frame_get_seconds();
        if (actor->phase_timer <= 0.0f) {
            if (math_random_float() <= turn_chance)
                enemy_set_action(actor, 9);
            else
                apb_start_wander((int)actor);
        }

        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= 150.0f;
        math_heading_to_scaled_vector(&ahead, motion->yaw, 1500.0f);
        sh3_vu_add4(&ahead, &ground, &ahead);
        switch (enemy_find_detour_by_angle(&hit, motion, &ground, &ahead, 0.7853982f, 0.3926991f, 1500.0f)) {
        case 0:
            actor->phase_timer = 2.0f + 4.0f * math_random_float();
            if ((math_random_int() >> 10) & 1)
                actor->target_yaw = math_wrap_angle(3.1415927f + motion->yaw);
            else
                actor->target_yaw = math_wrap_angle(motion->yaw - 3.1415927f);
            actor->action_step = 2;
            break;
        case 1:
            actor->phase_timer = 2.0f + 4.0f * math_random_float();
            sh3_vec_direction(&ground, &hit, &delta);
            actor->target_yaw = math_vector_heading(&delta);
            actor->action_step = 2;
            break;
        case 2:
            break;
        }
        break;
    }
}

void apb_action_run_around_easy(Obj_28abb0 *a0) {
    extern void enemy_set_action(Obj_28abb0 *, int);
    extern void apb_update_collision(void);
    Sub_28a680 *s = a0->character;
    float tmp[4];
    float spd;
    if (a0->health_stage == 2) {
        spd = 0.1f;
    } else {
        spd = 0.05f;
    }
    apb_wander_run((Context *)a0, 0.4f, spd);
    s->move_angle = s->f34;
    apb_apply_velocity((Object2 *)a0);
    apb_sync_run_animation((int)s);
    apb_play_run_footsteps((Obj_290b00 *)a0);
    if (apb_is_player_melee_attack_near((Character *)s) != 0 && math_random_float() <= 0.5f) {
        enemy_set_action(a0, 6);
        apb_update_height((Context *)a0);
        apb_update_collision();
        return;
    }
    if (enemy_test_shared_flags(0x1e) == 0) {
        if (apb_try_attack((struct Obj28D *)a0) != 0) {
            apb_update_height((Context *)a0);
            apb_update_collision();
            return;
        }
        if (apb_notice_target((Vector *)tmp, (const Context *)a0, 1.2566371f, 3000.0f) != 0) {
            apb_start_pursuit((Context *)a0, (const Vec4 *)tmp);
            apb_update_height((Context *)a0);
            apb_update_collision();
            return;
        }
    }
    if (apb_is_near_lit_lamp((const float *)s->f20) != 0) {
        enemy_set_action(a0, 9);
    }
    if (apb_update_dark_timer((State2 *)a0) != 0) {
        enemy_set_action(a0, 8);
    }
    apb_update_height((Context *)a0);
    apb_update_collision();
}

void apb_action_run_around_normal(Context *a0) {
    extern void apb_update_collision(void);
    Ent *ent = a0->character;
    float pos[4];
    apb_wander_run(a0, 0.2f, a0->health_stage == 2 ? 0.5f : 0.3f);
    ent->move_angle = ent->yaw;
    apb_apply_velocity((Object2 *)a0);
    apb_sync_run_animation((int)ent);
    apb_play_run_footsteps((Obj_290b00 *)a0);
    if (apb_is_player_melee_attack_near((Character *)ent)) {
        enemy_set_action(a0, 6);
        apb_update_height(a0);
        apb_update_collision();
        return;
    }
    if (!enemy_test_shared_flags(0x1e)) {
        if (apb_try_attack((struct Obj28D *)a0)) {
            apb_update_height(a0);
            apb_update_collision();
            return;
        }
        if (apb_notice_target((Vector *)pos, (const Context *)a0, 1.2566371f, 3000.0f)) {
            apb_start_pursuit((Context *)a0, (const Vec4 *)pos);
            apb_update_height((Context *)a0);
            apb_update_collision();
            return;
        }
    }
    if (apb_update_dark_timer((State2 *)a0)) {
        enemy_set_action(a0, 8);
    }
    apb_update_height((Context *)a0);
    apb_update_collision();
}

void apb_action_run_around_hard(Obj_28abb0 *a0) {
    extern void apb_update_collision(void);
    Sub_28a680 *s = a0->character;
    float tmp[4];
    apb_wander_run((Context *)a0, -1.0f, a0->health_stage == 2 ? 1.0f : 0.6f);
    s->move_angle = s->f34;
    apb_apply_velocity((Object2 *)a0);
    apb_sync_run_animation((int)s);
    apb_play_run_footsteps((Obj_290b00 *)a0);
    if (apb_is_player_melee_attack_near((Character *)s) != 0) {
        enemy_set_action(a0, 6);
        apb_update_height((Context *)a0);
        apb_update_collision();
        return;
    }
    if (enemy_test_shared_flags(0x1e) == 0) {
        if (apb_try_attack((struct Obj28D *)a0) != 0) {
            apb_update_height((Context *)a0);
            apb_update_collision();
            return;
        }
        if (apb_notice_target((Vector *)tmp, (const Context *)a0, 1.2566371f, 3000.0f) != 0) {
            apb_start_pursuit((Context *)a0, (const Vec4 *)tmp);
            apb_update_height((Context *)a0);
            apb_update_collision();
            return;
        }
    }
    if (apb_update_dark_timer((State2 *)a0) != 0) {
        enemy_set_action(a0, 8);
    }
    if (apb_is_near_lit_lamp((const float *)s->f20) != 0) {
        enemy_set_action(a0, 2);
    }
    apb_update_height((Context *)a0);
    apb_update_collision();
}

void apb_start_pursuit(Context *object, const Vec4 *position)
{
    if (inventory_has_light() == 1) {
        enemy_set_action(object, 4);
    } else {
        enemy_set_action(object, 3);
    }
    sh3_transfer_quad(position, &object->target_position);
}

static inline int check_path(float radius, float broad, float narrow,
                             Vector *hit, Ent *motion, const Vector *ground, const Vector *end)
{
    return enemy_find_detour_by_angle(hit, motion, ground, end, broad, narrow, radius);
}
void apb_walk_to_target(Actor_28b0e0 *actor)
{
    extern int apb_approach_speed(Ent *, float);
    Ent *motion = actor->character;
    Vector result, delta, ground, end;

    switch (actor->action_step) {
    case 0:
        if (actor->current_animation != 0x149c)
            apb_play_animation((Entity2 *)actor, 0x149c, 1);
        actor->phase_timer = 0.0f;
        apb_pick_attack((int)actor);
        apb_stop_loop_sound((Context *)actor);
        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= 150.0f;
        ground.v[3] = 1.0f;
        sh3_copy_quad(&end, &actor->target_position);
        end.v[1] -= 150.0f;
        end.v[3] = 1.0f;
        if (enemy_find_detour_eight_way(&result, motion, &ground, &end, 1000.0f)) {
            result.v[1] += 150.0f;
            sh3_copy_quad(&actor->destination, &result);
            ++actor->action_step;
        } else {
            apb_start_wander((int)actor);
            return;
        }
    case 1: {
        float target, radius, broad, narrow;
        apb_approach_speed(motion, 960.0f);
        actor->phase_timer += frame_get_seconds();
        if (!(actor->phase_timer < 3.0f)) {
            actor->phase_timer = 0.0f;
            actor->action_step = 2;
        }
        sh3_vec_direction(&motion->position, &actor->destination, &delta);
        target = math_vector_heading(&delta);
        if (enemy_turn_toward_angle(&motion->yaw, motion->yaw, target, 2.0f * frame_get_seconds()))
            actor->phase_timer = 0.0f;

        if (sh3_spatial_distance(actor->target_position.v, motion->position.v) <= 500.0f) {
            apb_start_wander((int)actor);
            break;
        }

        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= 150.0f;
        ground.v[3] = 1.0f;
        if (sh3_spatial_distance(actor->destination.v, motion->position.v) <= 500.0f) {
            float angle;
            sh3_copy_quad(&end, &actor->target_position);
            end.v[1] -= 150.0f;
            end.v[3] = 1.0f;
            if (enemy_find_detour_eight_way(&result, motion, &ground, &end, 1000.0f)) {
                result.v[1] += 150.0f;
                sh3_vec_direction(&motion->position, &result, &delta);
                angle = math_wrap_angle(motion->yaw - math_vector_heading(&delta));
                if (!(angle < -0.7853982f) && angle <= 0.7853982f) {
                    apb_start_wander((int)actor);
                    break;
                }
                sh3_copy_quad(&actor->destination, &result);
            } else {
                apb_start_wander((int)actor);
            }
        } else {
            sh3_copy_quad(&end, &actor->destination);
            end.v[1] -= 150.0f;
            end.v[3] = 1.0f;
            if (check_path(radius = 1000.0f, broad = 0.31415927f, narrow = 0.15707964f, &result, motion, &ground, &end)) {
                result.v[1] += 150.0f;
                sh3_copy_quad(&actor->destination, &result);
            } else {
                apb_start_wander((int)actor);
            }
        }
        break;
    }
    case 2: {
        float target;
        apb_approach_speed(motion, 480.0f);
        actor->phase_timer += frame_get_seconds();
        if (!(actor->phase_timer < 3.0f)) {
            actor->phase_timer = 0.0f;
            apb_start_wander((int)actor);
            break;
        }
        sh3_vec_direction(&motion->position, &actor->destination, &delta);
        target = math_vector_heading(&delta);
        if (enemy_turn_toward_angle(&motion->yaw, motion->yaw, target, 2.0f * frame_get_seconds())) {
            actor->phase_timer = 0.0f;
            actor->action_step = 1;
        }

        if (sh3_spatial_distance(actor->target_position.v, motion->position.v) <= 500.0f) {
            actor->phase_timer = 0.0f;
            apb_start_wander((int)actor);
            break;
        }

        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= 150.0f;
        ground.v[3] = 1.0f;
        if (sh3_spatial_distance(actor->destination.v, motion->position.v) <= 500.0f) {
            float angle;
            sh3_copy_quad(&end, &actor->target_position);
            end.v[1] -= 150.0f;
            end.v[3] = 1.0f;
            if (enemy_find_detour_eight_way(&result, motion, &ground, &end, 1000.0f)) {
                result.v[1] += 150.0f;
                sh3_vec_direction(&motion->position, &result, &delta);
                angle = math_wrap_angle(motion->yaw - math_vector_heading(&delta));
                if (!(angle < -0.7853982f) && angle <= 0.7853982f) {
                    actor->phase_timer = 0.0f;
                    apb_start_wander((int)actor);
                    break;
                }
                sh3_copy_quad(&actor->destination, &result);
                actor->phase_timer = 0.0f;
                actor->action_step = 1;
            } else {
                actor->phase_timer = 0.0f;
                apb_start_wander((int)actor);
            }
        } else {
            sh3_copy_quad(&end, &actor->destination);
            end.v[1] -= 150.0f;
            end.v[3] = 1.0f;
            if (enemy_find_detour_by_angle(&result, motion, &ground, &end, 0.31415927f, 0.15707964f, 1000.0f)) {
                result.v[1] += 150.0f;
                sh3_copy_quad(&actor->destination, &result);
                actor->phase_timer = 0.0f;
                actor->action_step = 1;
            } else {
                actor->phase_timer = 0.0f;
                apb_start_wander((int)actor);
            }
        }
        break;
    }
    }
}

void apb_action_pursue_normal(Context *a0) {
    extern void enemy_set_action(Context *, int);
    extern void apb_update_collision(void);
    Ent *s = a0->character;
    Vec4 p;
    Vec4 *point = &p;
    apb_walk_to_target((Actor_28b0e0 *)a0);
    s->move_angle = s->yaw;
    apb_apply_velocity((Object2 *)a0);
    apb_sync_walk_animation((int)s);
    apb_update_footsteps((Entity_290a40 *)a0);
    if (apb_is_player_melee_attack_near((Character *)s) != 0) {
        enemy_set_action(a0, 6);
        apb_update_height((Context *)a0);
        apb_update_collision();
        return;
    }
    if (enemy_test_shared_flags(0x1e) == 0) {
        if (apb_try_attack((struct Obj28D *)a0) != 0) {
            apb_update_height((Context *)a0);
            apb_update_collision();
            return;
        }
    } else if (a0->fca != 0) {
        apb_start_wander((int)a0);
    }
    if (apb_notice_target((Vector *)&p, (const Context *)a0, 1.2566370964050293f, 3000.0f) != 0) {
        if (!(sh3_distance3(&p.x, &a0->target_position.x) < 500.0f)) {
            apb_start_pursuit((Context *)a0, (const Vec4 *)&p);
        }
    }
    apb_update_height((Context *)a0);
    apb_update_collision();
}

void apb_action_pursue_hard(Obj_28bb10 *a0) {
    extern void apb_update_collision(void);
    Character *s = a0->character;
    Vec4 p;
    apb_walk_to_target((Actor_28b0e0 *)a0);
    s->move_angle = s->rotation.v[1];
    apb_apply_velocity((Object2 *)a0);
    apb_sync_walk_animation((int)s);
    apb_update_footsteps((Entity_290a40 *)a0);
    if (apb_is_player_melee_attack_near((Character *)s) != 0) {
        enemy_set_action(a0, 6);
        apb_update_height((Context *)a0);
        apb_update_collision();
        return;
    }
    if (enemy_test_shared_flags(0x1e) == 0) {
        if (apb_try_attack((struct Obj28D *)a0) != 0) {
            apb_update_height((Context *)a0);
            apb_update_collision();
            return;
        }
    } else if (a0->fca != 0) {
        apb_start_wander((int)a0);
    }
    if (apb_notice_target((Vector *)&p, (const Context *)a0, 1.2566370964050293f, 3000.0f) != 0) {
        if (!(sh3_distance3(&p.x, &a0->target_position.x) < 500.0f)) {
            apb_start_pursuit((Context *)a0, (const Vec4 *)&p);
        }
    }
    if (apb_is_near_lit_lamp((const float *)&(*(Vec4 *)&s->position)) != 0) {
        enemy_set_action(a0, 4);
    }
    apb_update_height((Context *)a0);
    apb_update_collision();
}

void apb_run_to_target(Actor_28b0e0 *actor, float intent_chance)
{
    extern int apb_approach_speed(Ent *, float);
    extern void enemy_set_action(Actor_28b0e0 *, int);
    Ent *motion = actor->character;
    Vector result, delta, ground, end;

    switch (actor->action_step) {
    case 0:
        if (actor->current_animation != 0x14b4)
            apb_play_animation((Entity2 *)actor, 0x14b4, 1);
        actor->phase_timer = 0.0f;
        if (math_random_float() <= intent_chance)
            actor->chosen_attack = 14;
        else
            apb_pick_attack((int)actor);
        apb_stop_loop_sound((Context *)actor);
        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= 150.0f;
        ground.v[3] = 1.0f;
        sh3_copy_quad(&end, &actor->target_position);
        end.v[1] -= 150.0f;
        end.v[3] = 1.0f;
        if (enemy_find_detour_eight_way(&result, motion, &ground, &end, 1500.0f)) {
            result.v[1] += 150.0f;
            sh3_copy_quad(&actor->destination, &result);
            ++actor->action_step;
        } else {
            apb_start_wander((int)actor);
            return;
        }
    case 1:
        apb_approach_speed(motion, 3000.0f);
        actor->phase_timer += frame_get_seconds();
        if (!(actor->phase_timer < 3.0f)) {
            actor->phase_timer = 0.0f;
            enemy_set_action(actor, 3);
            break;
        }
        sh3_vec_direction(&motion->position, &actor->destination, &delta);
        intent_chance = math_vector_heading(&delta);
        if (enemy_turn_toward_angle(&motion->yaw, motion->yaw, intent_chance, 3.0f * frame_get_seconds()))
            actor->phase_timer = 0.0f;

        if (sh3_spatial_distance(actor->target_position.v, motion->position.v) <= 500.0f) {
            apb_start_wander((int)actor);
            break;
        }

        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= 150.0f;
        ground.v[3] = 1.0f;
        if (sh3_spatial_distance(actor->destination.v, motion->position.v) <= 500.0f) {
            float angle;
            sh3_copy_quad(&end, &actor->target_position);
            end.v[1] -= 150.0f;
            end.v[3] = 1.0f;
            if (enemy_find_detour_eight_way(&result, motion, &ground, &end, 1500.0f)) {
                result.v[1] += 150.0f;
                sh3_vec_direction(&motion->position, &result, &delta);
                angle = math_wrap_angle(motion->yaw - math_vector_heading(&delta));
                if (!(angle < -0.7853982f) && angle <= 0.7853982f) {
                    apb_start_wander((int)actor);
                    break;
                }
                sh3_copy_quad(&actor->destination, &result);
            } else {
                apb_start_wander((int)actor);
            }
        } else {
            sh3_copy_quad(&end, &actor->destination);
            end.v[1] -= 150.0f;
            end.v[3] = 1.0f;
            if (enemy_find_detour_by_angle(&result, motion, &ground, &end, 0.7853982f, 0.3926991f, 1500.0f)) {
                result.v[1] += 150.0f;
                sh3_copy_quad(&actor->destination, &result);
            } else {
                apb_start_wander((int)actor);
            }
        }
        break;
    }
}

void apb_action_charge_easy(Actor_28c0e0 *actor)
{
    extern void apb_update_collision(void);
    Character *motion = actor->character;
    Vec4 point;
    float speed;

    if (actor->health_stage == 2)
        speed = 0.1f;
    else
        speed = 0.05f;
    apb_run_to_target((Actor_28b0e0 *)actor, speed);
    motion->move_angle = motion->rotation.v[1];
    apb_apply_velocity((Object2 *)actor);
    apb_sync_run_animation((int)motion);
    apb_play_run_footsteps((Obj_290b00 *)actor);

    if (apb_is_player_melee_attack_near((Character *)motion) != 0 && math_random_float() <= 0.5f) {
        enemy_set_action(actor, 6);
        apb_update_height((Context *)actor);
        apb_update_collision();
        return;
    }
    if (enemy_test_shared_flags(0x1e) == 0) {
        if (apb_try_attack((struct Obj28D *)actor) != 0) {
            apb_update_height((Context *)actor);
            apb_update_collision();
            return;
        }
    } else if (actor->pending != 0) {
        apb_start_wander((int)actor);
    }

    if (apb_notice_target((Vector *)&point, (const Context *)actor, 1.2566370964050293f, 3000.0f) != 0) {
        if (!(sh3_distance3(&point.x, &actor->target_position.x) < 500.0f))
            apb_start_pursuit((Context *)actor, (const Vec4 *)&point);
    }
    apb_update_height((Context *)actor);
    apb_update_collision();
}

static inline int testAngle(float reach, Entity_28c610 *entity, float angle, float width)
{
    return enemy_can_see_player_unobstructed(entity, entity->position, angle, width, reach);
}
unsigned int apb_is_player_behind(Entity_28c610 *entity)
{
    float halfTurn = 3.1415927f;
    float angle = math_wrap_angle(halfTurn + entity->angle);
    float reach;
    return testAngle(reach = 1200.0f, entity, angle, 1.5707964f) != 0;
}

void apb_action_run_aside(Actor_28c670 *actor)
{
    extern void apb_update_collision(void);
    Character *motion = actor->character;
    Vector ground, ahead;
    Hit hit;
    float *homogeneous, yaw;

    switch (actor->action_step) {
    case 0:
        motion->speed = 0.0f;
        apb_play_animation((Entity2 *)actor, 0x14b5, 1);
        enemy_set_state(actor, 0x12);
        apb_stop_loop_sound((Context *)actor);
        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= 150.0f;
        ground.v[3] = 1.0f;

        if ((math_random_int() >> 10) & 1) {
            yaw = math_wrap_angle(1.5707964f + motion->rotation.v[1]);
            math_heading_to_scaled_vector(&ahead, yaw, 4100.0f);
            sh3_vu_add4(&ahead, &ground, &ahead);
            *(homogeneous = &ahead.v[3]) = 1.0f;
            enemy_trace_line(&hit, motion, &ground, &ahead);
            if (!hit.kind) {
                actor->target_yaw = yaw;
                ++actor->action_step;
                goto rotation_wait;
            }
            yaw = math_wrap_angle(motion->rotation.v[1] - 1.5707964f);
            math_heading_to_scaled_vector(&ahead, yaw, 4100.0f);
            sh3_vu_add4(&ahead, &ground, &ahead);
            *homogeneous = 1.0f;
            enemy_trace_line(&hit, motion, &ground, &ahead);
            if (!hit.kind) {
                actor->target_yaw = yaw;
                ++actor->action_step;
                goto rotation_wait;
            }
            apb_start_wander((int)actor);
            enemy_set_state(actor, 0);
            break;
        } else {
            yaw = math_wrap_angle(motion->rotation.v[1] - 1.5707964f);
            math_heading_to_scaled_vector(&ahead, yaw, 4100.0f);
            sh3_vu_add4(&ahead, &ground, &ahead);
            *(homogeneous = &ahead.v[3]) = 1.0f;
            enemy_trace_line(&hit, motion, &ground, &ahead);
            if (!hit.kind) {
                actor->target_yaw = yaw;
                ++actor->action_step;
                goto rotation_wait;
            }
            yaw = math_wrap_angle(1.5707964f + motion->rotation.v[1]);
            math_heading_to_scaled_vector(&ahead, yaw, 4100.0f);
            sh3_vu_add4(&ahead, &ground, &ahead);
            *homogeneous = 1.0f;
            enemy_trace_line(&hit, motion, &ground, &ahead);
            if (!hit.kind) {
                actor->target_yaw = yaw;
                ++actor->action_step;
                goto rotation_wait;
            }
            apb_start_wander((int)actor);
            enemy_set_state(actor, 0);
            break;
        }
    case 1:
rotation_wait:
        {
            int animation_status = character_get_animation_mode(motion);
            if (animation_status != 3 && animation_status != 4)
                ++actor->action_step;
        }
        break;
    case 2:
        if (enemy_turn_toward_angle(&motion->rotation.v[1], motion->rotation.v[1], actor->target_yaw, 4.712389f * frame_get_seconds())) {
            motion->speed = 3600.0f;
            apb_play_animation((Entity2 *)actor, 0x14b4, 0);
            apb_sync_run_animation((int)motion);
            apb_play_run_footsteps((Obj_290b00 *)actor);
            enemy_set_state(actor, 0);
            actor->target_yaw = enemy_get_angle_to_player(&motion->position);
            actor->phase_timer = 0.0f;
            ++actor->action_step;
        }
        break;
    case 3:
        actor->phase_timer += frame_get_seconds();
        if (!(actor->phase_timer < 1.0f)) {
            apb_start_wander((int)actor);
            actor->phase_timer = 0.0f;
        }

        if (apb_can_attack_close((unsigned char *)actor)) {
            if (actor->health_stage == 1)
                enemy_set_action(actor, 10);
            else
                enemy_set_action(actor, 11);
        }
        apb_sync_run_animation((int)motion);
        apb_play_run_footsteps((Obj_290b00 *)actor);
        break;
    }

    motion->move_angle = motion->rotation.v[1];
    apb_apply_velocity((Object2 *)actor);
    apb_update_height((Context *)actor);
    apb_update_collision();
}

/* SH3_RODATA 0x003c62c0 */
static inline int inRange(float radius, Character *actor, float yaw, float angle)
{
    return enemy_can_see_player_unobstructed(actor, actor->position.v, yaw, angle, radius);
}
int apb_is_player_melee_attack_near(Character *actor)
{
    if (battle_is_player_attacking()) {
        switch (battle_get_player_weapon()) {
        case 4: case 5: case 6: case 7: case 8: case 9: case 13: case 14: {
            float yaw = actor->rotation.v[1];
            float angle = 0.7853981852531433f;
            float radius;
            if (inRange(radius = 1200.0f, actor, yaw, angle))
                return 1;
            break;
        }
        case 10: case 11: case 12:
        default:
            break;
        }
    }
    return 0;
}

void apb_action_backstep(Obj_28cb80 *a0, float f12) {
    extern void apb_update_collision(void);
    Character *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        ent->speed = 0.0f;
        apb_play_animation((Entity2 *)a0, 0x14b6, 1);
        character_set_animation_speed(ent, 0x400);
        apb_stop_loop_sound((Context *)a0);
        a0->action_step++;
    case 1:
        {
            int st = character_get_animation_mode(ent);
            if (st != 3 && st != 4) {
                a0->action_step++;
            }
        }
        break;
    case 2:
        ent->speed = 1200.0f;
        if (character_is_animation_finished(ent)) {
            ent->speed = 0.0f;
            if (apb_can_attack_mid((unsigned char *)ent) && math_random_float() <= f12) {
                enemy_set_action(a0, 0xc);
            } else {
                enemy_set_action(a0, 5);
            }
        }
        break;
    }
    ent->move_angle = math_wrap_angle(3.1415927410125732f + ent->rotation.v[1]);
    apb_apply_velocity((Object2 *)a0);
    apb_update_height((Context *)a0);
    apb_update_collision();
}

void apb_action_block(struct Obj28C *a0, float f12, float f13) {
    extern void apb_update_collision(void);
    Character *sub = a0->character;
    switch (a0->action_step) {
    case 0:
        sub->rotation.v[1] = enemy_get_angle_to_player(&(*(int *)&sub->position));
        apb_play_animation((Entity2 *)a0, 0x14b7, 0);
        apb_stop_loop_sound((Context *)a0);
        a0->action_step++;
        /* fallthrough */
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(sub) != 0) {
            if (apb_can_attack_mid((unsigned char *)sub) != 0 && math_random_float() <= f12) {
                enemy_set_action(a0, 0xc);
            } else if (math_random_float() <= f13) {
                enemy_set_action(a0, 4);
            } else {
                enemy_set_action(a0, 6);
            }
        }
        break;
    }
    apb_apply_velocity((Object2 *)a0);
    apb_update_height((Context *)a0);
    apb_update_collision();
}

int apb_update_dark_timer(State2 *state)
{
    if (inventory_has_light() == 1)
        return 0;
    state->remaining -= frame_get_seconds();
    if (state->remaining <= 0.0f) {
        state->remaining = 0.0f;
        return 1;
    }
    return 0;
}

/* SH3_RODATA 0x003c62f0 */
static inline int findWithin_28ce90(float range, void *position, Context *object, float angle)
{
    return apb_notice_target((Vector *)position, (const Context *)object, angle, range);
}
void apb_action_wait_in_dark(Context *a0, float f12) {
    extern void enemy_set_action(Context *, int);
    extern void apb_update_collision(void);
    Ent *ent = a0->character;
    float buf[4];
    switch (a0->action_step) {
    case 0:
        a0->action_step++;
    case 1:
        if (apb_brake_to_stop((Obj_2907f0 *)a0)) {
            apb_play_animation((Entity2 *)a0, 0x14b9, 1);
            a0->action_step++;
        }
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            apb_play_animation((Entity2 *)a0, 0x14b8, 0);
            a0->phase_timer = 0.0f;
            apb_start_loop_sound((unsigned short *)a0);
            a0->action_step++;
        }
        break;
    case 3:
        a0->phase_timer += frame_get_seconds();
        if (!apb_update_dark_timer((State2 *)a0)) {
            apb_play_animation((Entity2 *)a0, 0x14ba, 1);
            a0->phase_timer = 0.0f;
            apb_stop_loop_sound((Context *)a0);
            a0->action_step = 4;
        } else if (a0->phase_timer >= f12) {
            apb_play_animation((Entity2 *)a0, 0x14ba, 1);
            a0->phase_timer = 0.0f;
            apb_stop_loop_sound((Context *)a0);
            a0->action_step = 5;
        }
        break;
    case 4:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 2);
        }
        break;
    case 5:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 1);
        }
        break;
    }
    ent->move_angle = ent->yaw;
    apb_apply_velocity((Object2 *)a0);
    {
        float dist;
        float ang = 1.2566371f;
        if (findWithin_28ce90(dist = 3000.0f, buf, a0, ang)) {
            apb_start_pursuit((Context *)a0, (const Vec4 *)buf);
        }
    }
    apb_update_height((Context *)a0);
    apb_update_collision();
}

void apb_action_pause(Entity_28d070 *p)
{
    extern void apb_update_collision(void);
    float *a=p->character;
    float hit[4],delta,timer;
    switch(p->action_step){
    case 0:
        apb_stop_loop_sound((Context *)p);
        ++p->action_step;
    case 1:
        if(apb_brake_to_stop((Obj_2907f0 *)p)){
            apb_play_animation((Entity2 *)p,0x14b3,1);
            p->phase_timer=2.0f;
            ++p->action_step;
        }
        break;
    case 2:
        delta=frame_get_seconds();
        timer=p->phase_timer-delta;
        p->phase_timer=timer;
        if(timer<=0.0f){
            p->phase_timer=0.0f;
            apb_start_wander((int)p);
        }
        break;
    }
    a[0x110/4]=a[13];
    apb_apply_velocity((Object2 *)p);
    if(apb_notice_target((Vector *)hit,(const Context *)p,1.25663710f,3000.0f))
        apb_start_pursuit((Context *)p,(const Vec4 *)hit);
    apb_update_height((Context *)p);
    apb_update_collision();
}

void apb_pick_attack(int arg0)
{
    float fVar1;

    fVar1 = (float)math_random_float();
    if (fVar1 <= 0.4f) {
        *(int *)(arg0 + 0x94) = 10;
    }
    else if (fVar1 <= 0.8f) {
        *(int *)(arg0 + 0x94) = 0xc;
    }
    else {
        *(int *)(arg0 + 0x94) = 0xd;
    }
}

int apb_try_attack(struct Obj28D *a0) {
    int ret = 0;
    if (a0->attack_cooldown <= 0.0f) {
        switch (a0->chosen_attack) {
        case 0xa:
            if (apb_can_attack_close((unsigned char *)a0) != 0) {
                if (a0->health_stage == 1) {
                    enemy_set_action(a0, 0xa);
                } else {
                    enemy_set_action(a0, 0xb);
                }
                ret = 1;
            }
            break;
        case 0xc:
            if (apb_can_attack_mid((unsigned char *)a0->character) != 0) {
                enemy_set_action(a0, 0xc);
                ret = 1;
            }
            break;
        case 0xd:
            if (apb_can_attack_lunge((unsigned char *)a0->character) != 0) {
                enemy_set_action(a0, 0xd);
                ret = 1;
            }
            break;
        case 0xe:
            if (apb_can_attack_run_by((char *)a0->character) != 0) {
                enemy_set_action(a0, 0xe);
                ret = 1;
            }
            break;
        }
    }
    return ret;
}

void apb_queue_close_attack(Object_28d370 *object)
{
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0x9a, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0x9b, 1);
}

void apb_action_attack_close(Entity_28d3d0 *p)
{
    extern int apb_play_sound(int,float,void *);
    extern void apb_update_collision(void);
    float *a=p->character;
    switch(p->action_step){
    case 0:
        battle_clear_hit(a);
        apb_stop_loop_sound((Context *)p);
        ++p->action_step;
    case 1: {
        float angle=enemy_get_angle_to_player(a+8);
        float delta=frame_get_seconds();
        enemy_turn_toward_angle(a+0x34/4,a[0x34/4],angle,delta*3.0f);
        if(apb_brake_to_stop((Obj_2907f0 *)p)){
            apb_play_animation((Entity2 *)p,0x149d,1);
            apb_queue_close_attack((Object_28d370 *)a);
            ++p->action_step;
        }
        break;
    }
    case 2:
        apb_queue_close_attack((Object_28d370 *)a);
        if(!(character_get_animation_frame(a)<6)){
            apb_play_sound(0x42d1,1.0f,a+8);
            ++p->action_step;
        }
        break;
    case 3:
        apb_queue_close_attack((Object_28d370 *)a);
        if(character_is_animation_finished(a)){
            enemy_set_action(p,0x11);
            player_get_position((char *)p+16);
            *(float *)((char *)p+0x74)=2.0f;
        }
        break;
    }
    a[0x110/4]=a[0x34/4];
    apb_apply_velocity((Object2 *)p);
    apb_update_height((Context *)p);
    apb_update_collision();
}

void apb_queue_double_attack(Object_28d370 *object)
{
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0x9c, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0x9d, 1);
    battle_attack_clear(object, 2);
    battle_queue_attack(object, 0, 0x9e, 2);
    battle_attack_clear(object, 3);
    battle_queue_attack(object, 0, 0x9f, 3);
}

void apb_action_attack_double(Entity_28d5f0 *p)
{
    extern int apb_play_sound(int,float,void *);
    extern void apb_update_collision(void);
    float *anim=p->character;
    switch(p->action_step){
    case 0:
        battle_clear_hit(anim);
        apb_stop_loop_sound((Context *)p);
        ++p->action_step;
    case 1: {
        float bearing=enemy_get_angle_to_player(anim+8);
        float elapsed=frame_get_seconds();
        enemy_turn_toward_angle(anim+13,anim[13],bearing,elapsed*3.0f);
        if(apb_brake_to_stop((Obj_2907f0 *)p)){
            apb_play_animation((Entity2 *)p,0x149e,1);
            apb_queue_double_attack((Object_28d370 *)anim);
            ++p->action_step;
        }
        break;
    }
    case 2:
        apb_queue_double_attack((Object_28d370 *)anim);
        if(!(character_get_animation_frame(anim)<5)){
            apb_play_sound(17105,1.0f,anim+8);
            ++p->action_step;
        }
        break;
    case 3:
        apb_queue_double_attack((Object_28d370 *)anim);
        if(!(character_get_animation_frame(anim)<19)){
            apb_play_sound(17105,1.0f,anim+8);
            ++p->action_step;
        }
        break;
    case 4:
        apb_queue_double_attack((Object_28d370 *)anim);
        if(character_is_animation_finished(anim)){
            enemy_set_action(p,17);
            player_get_position(p->target_position);
            p->attack_cooldown=2.0f;
        }
        break;
    }
    anim[0x110/4]=anim[13];
    apb_apply_velocity((Object2 *)p);
    apb_update_height((Context *)p);
    apb_update_collision();
}

int apb_can_attack_mid(unsigned char * object0)
{
    float value0;

    value0 = *(float *)(object0 + 0x34);
    return enemy_can_see_player_unobstructed(object0, (object0 + 0x20), value0, 0.7853982f, 1200.0f);
}

void apb_queue_mid_attack(Object_28d370 *object)
{
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0xa0, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0xa1, 1);
}

void apb_action_attack_mid(Entity_28d3d0 *p)
{
    extern int apb_play_sound(int,float,void *);
    extern void apb_update_collision(void);
    float *a=p->character;
    switch(p->action_step){
    case 0:
        battle_clear_hit(a);
        apb_stop_loop_sound((Context *)p);
        ++p->action_step;
    case 1: {
        float angle=enemy_get_angle_to_player(a+8);
        float delta=frame_get_seconds();
        enemy_turn_toward_angle(a+0x34/4,a[0x34/4],angle,delta*3.0f);
        if(apb_brake_to_stop((Obj_2907f0 *)p)){
            apb_play_animation((Entity2 *)p,0x149f,1);
            apb_queue_mid_attack((Object_28d370 *)a);
            ++p->action_step;
        }
        break;
    }
    case 2:
        apb_queue_mid_attack((Object_28d370 *)a);
        if(!(character_get_animation_frame(a)<12)){
            apb_play_sound(0x42d1,1.0f,a+8);
            ++p->action_step;
        }
        break;
    case 3:
        apb_queue_mid_attack((Object_28d370 *)a);
        if(character_is_animation_finished(a)){
            enemy_set_action(p,0x11);
            player_get_position((char *)p+16);
            *(float *)((char *)p+0x74)=2.0f;
        }
        break;
    }
    a[0x110/4]=a[0x34/4];
    apb_apply_velocity((Object2 *)p);
    apb_update_height((Context *)p);
    apb_update_collision();
}

int apb_can_attack_lunge(unsigned char * object0)
{
    float value0;

    value0 = *(float *)(object0 + 0x34);
    return enemy_can_see_player_unobstructed(object0, (object0 + 0x20), value0, 0.7853982f, 1620.0f);
}

void apb_queue_lunge_attack(Object_28d370 *object)
{
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0xa2, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0xa3, 1);
}

/* SH3_RODATA 0x003c6310 */
void apb_action_attack_lunge(Actor_28da60 *actor)
{
    extern void character_set_animation_speed(void *, int);
    extern void battle_clear_hit(Character *);
    extern float enemy_get_angle_to_player(float *);
    extern int character_is_animation_finished(Character *);
    extern unsigned short character_get_animation_frame(Character *);
    extern int apb_play_sound(int,float,float *);
    extern void enemy_set_action(Actor_28da60 *,int);
    extern void apb_update_collision(void);
    Character *b=actor->character;
    float angle;
    int frame;
    switch(actor->action_step){
    case 0:
        if(actor->health_stage==1) actor->rate.value=-1024;
        else actor->rate.value=0;
        apb_stop_loop_sound((Context *)actor);
        actor->action_step++;
        /* fall through */
    case 1:
        angle=enemy_get_angle_to_player(b->position.v);
        enemy_turn_toward_angle(&b->rotation.v[1],b->rotation.v[1],angle,3.0f*frame_get_seconds());
        b->move_angle=b->rotation.v[1];
        if(apb_brake_to_stop((Obj_2907f0 *)actor)){
            apb_play_animation((Entity2 *)actor,0x14bd,1);
            character_set_animation_speed(b, actor->rate.low);
            actor->action_step++;
        }
        break;
    case 2:
        angle=enemy_get_angle_to_player(b->position.v);
        enemy_turn_toward_angle(&b->rotation.v[1],b->rotation.v[1],angle,3.0f*frame_get_seconds());
        character_set_animation_speed(b, actor->rate.low);
        b->move_angle=b->rotation.v[1];
        if(character_is_animation_finished(b)){
            battle_clear_hit(b);
            apb_play_animation((Entity2 *)actor,0x14be,0);
            b->speed=900.0f;
            actor->action_step++;
        }
        break;
    case 3:
        apb_queue_lunge_attack((Object_28d370 *)b);
        frame=character_get_animation_frame(b);
        b->move_angle=b->rotation.v[1];
        if(frame>=10){
            apb_play_sound(0x42d1,1.0f,b->position.v);
            actor->action_step++;
        }
        break;
    case 4:
        apb_queue_lunge_attack((Object_28d370 *)b);
        frame=character_get_animation_frame(b);
        b->move_angle=b->rotation.v[1];
        if(frame>=14){
            b->speed=0.0f;
            actor->action_step++;
        }
        break;
    case 5:
        apb_queue_lunge_attack((Object_28d370 *)b);
        if((int)character_get_animation_frame(b)>=46){
            b->speed=2520.0f;
            b->move_angle=math_wrap_angle(3.1415927f+b->rotation.v[1]);
            actor->action_step++;
        }
        break;
    case 6:
        apb_queue_lunge_attack((Object_28d370 *)b);
        b->move_angle=math_wrap_angle(3.1415927f+b->rotation.v[1]);
        if((int)character_get_animation_frame(b)>=52){
            b->speed=0.0f;
            actor->action_step++;
        }
        break;
    case 7:
        apb_queue_lunge_attack((Object_28d370 *)b);
        if(character_is_animation_finished(b)){
            enemy_set_action(actor,2);
            player_get_position(actor->work);
        }
        break;
    }
    apb_apply_velocity((Object2 *)actor);
    apb_update_height((Context *)actor);
    apb_update_collision();
}

int apb_can_attack_run_by(char *a0) {
    unsigned short r;

    r = character_get_animation_frame(a0);
    if (r >= 0xD && r < 0x1F) {
        return enemy_can_see_player_in_ring(a0, a0 + 0x20, *(float *)(a0 + 0x34), 0.785398185f, 1800.0001f, 2400.0f);
    }
    return 0;
}

void apb_queue_run_by_attack_positive(Object_28d370 *object)
{
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0xac, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0xad, 1);
}

void apb_queue_run_by_attack_negative(Object_28d370 *object)
{
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0xae, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0xaf, 1);
}

/* SH3_RODATA 0x003c6330 */
static inline void turn_to_target(Character *actor, State_28de90 *state, Vector *difference)
{
    float targetYaw, elapsed;
    sh3_vec_direction(&actor->position, &state->target, difference);
    targetYaw = math_vector_heading(difference);
    elapsed = frame_get_seconds();
    enemy_turn_toward_angle(&actor->rotation.v[1], actor->rotation.v[1], targetYaw, 3.0f * elapsed);
}
static inline void test_waypoint(Hit *hit, Character *actor, Vector *pivot,
                                Vector *next, Vector *difference, float angle)
{
    math_heading_to_scaled_vector(next, angle, 500.0f);
    sh3_vec_direction(difference, next, next);
    sh3_vu_scale4(next, next, 2.0f);
    sh3_vec_add(pivot, next, next);
    next->v[3] = 1.0f;
    enemy_trace_line(hit, actor, pivot, next);
}
static inline void save_waypoint(State_28de90 *state, Vector *next, int stage)
{
    next->v[1] += 150.0f;
    sh3_copy_quad(&state->target, next);
    state->stage = stage;
}
void apb_action_attack_run_by(State_28de90 *state)
{
    extern int apb_play_sound(int,float,const Vector *);
    extern void apb_update_collision(void);
    Vector player, difference, pivot, next;
    Hit hit;
    Character *actor = state->actor;
    float angle;
    unsigned short frame;

    switch (state->stage) {
    case 0:
        actor->rotation.v[1] = enemy_get_angle_to_player(&actor->position);
        actor->speed = 3000.0f;
        apb_stop_loop_sound((Context *)state);
        ++state->stage;
        /* Initialize the turn immediately after entering this stage. */
    case 1:
        sh3_copy_quad(&pivot, &actor->position);
        pivot.v[1] -= 150.0f;
        pivot.v[3] = 1.0f;
        player_get_position(&player);
        sh3_vec_direction(&player, &actor->position, &difference);
        angle = math_vector_heading(&difference);

        if ((math_random_int() >> 10) & 1) {
            angle = math_wrap_angle(1.5707964f + angle);
            test_waypoint(&hit, actor, &pivot, &next, &difference, angle);
            if (!hit.kind) {
                save_waypoint(state, &next, 2);
                goto update_turn;
            }
            test_waypoint(&hit, actor, &pivot, &next, &difference, math_wrap_angle(angle - 3.1415927f));
            if (!hit.kind) {
                save_waypoint(state, &next, 5);
                goto update_turn;
            }
            apb_start_pursuit((Context *)state, (const Vec4 *)&player);
            break;
        }
        angle = math_wrap_angle(angle - 1.5707964f);
        test_waypoint(&hit, actor, &pivot, &next, &difference, angle);
        if (!hit.kind) {
            save_waypoint(state, &next, 5);
            goto update_turn;
        }
        test_waypoint(&hit, actor, &pivot, &next, &difference, math_wrap_angle(angle - 3.1415927f));
        if (!hit.kind) {
            save_waypoint(state, &next, 2);
            goto update_turn;
        }
        apb_start_pursuit((Context *)state, (const Vec4 *)&player);
        break;

    update_turn:
        turn_to_target(actor, state, &difference);
        state->previousFrame = character_get_animation_frame(actor);
        break;

    case 2:
        turn_to_target(actor, state, &difference);
        frame = character_get_animation_frame(actor);
        if (frame < state->previousFrame) {
            apb_play_animation((Entity2 *)state, 0x14bf, 0);
            battle_clear_hit(actor);
            apb_queue_run_by_attack_positive((Object_28d370 *)actor);
            apb_play_sound(0x42d1,1.0f,&actor->position);
            ++state->stage;
        } else {
            state->previousFrame = frame;
        }
        break;
    case 3:
        turn_to_target(actor, state, &difference);
        apb_queue_run_by_attack_positive((Object_28d370 *)actor);
        if (character_is_animation_finished(actor)) {
            apb_play_animation((Entity2 *)state, 0x14b4, 0);
            ++state->stage;
        }
        break;
    case 4:
        turn_to_target(actor, state, &difference);
        if (sh3_distance3(actor->position.v, state->target.v) <= 500.0f)
            apb_start_wander((int)state);
        break;
    case 5:
        turn_to_target(actor, state, &difference);
        frame = character_get_animation_frame(actor);
        if (frame < state->previousFrame) {
            apb_play_animation((Entity2 *)state, 0x14c0, 0);
            battle_clear_hit(actor);
            apb_queue_run_by_attack_negative((Object_28d370 *)actor);
            apb_play_sound(0x42d1,1.0f,&actor->position);
            ++state->stage;
        } else {
            state->previousFrame = frame;
        }
        break;
    case 6:
        turn_to_target(actor, state, &difference);
        apb_queue_run_by_attack_negative((Object_28d370 *)actor);
        if (character_is_animation_finished(actor)) {
            apb_play_animation((Entity2 *)state, 0x14b4, 0);
            ++state->stage;
        }
        break;
    case 7:
        turn_to_target(actor, state, &difference);
        if (sh3_distance3(actor->position.v, state->target.v) <= 500.0f)
            apb_start_wander((int)state);
        break;
    }

    actor->move_angle = actor->rotation.v[1];
    apb_apply_velocity((Object2 *)state);
    apb_sync_run_animation((int)actor);
    apb_play_run_footsteps((Obj_290b00 *)state);
    apb_update_height((Context *)state);
    apb_update_collision();
}

int apb_can_attack_from_floor(const Record *record)
{
    float distance = enemy_trace_to_player(record, record->position);
    if (distance <= 0.0f) {
        if (-distance <= 750.0f) {
            return 1;
        }
    }
    return 0;
}

void apb_queue_attack_face_up(Object_28d370 *object)
{
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0xa4, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0xa5, 1);
    battle_attack_clear(object, 2);
    battle_queue_attack(object, 0, 0xa6, 1);
    battle_attack_clear(object, 3);
    battle_queue_attack(object, 0, 0xa7, 3);
}

void apb_action_attack_face_up(Entity_28e7c0 *p)
{
    extern int apb_play_sound(int,float,void *);
    extern void apb_update_collision();
    float *a=p->anim;
    switch(p->phase) {
    case 0:
        a[0x104/4]=0.0f;
        apb_play_animation((Entity2 *)p,0x14bb,1);
        battle_clear_hit(a);
        apb_stop_loop_sound((Context *)p);
        ++p->phase;
    case 1:
        apb_queue_attack_face_up((Object_28d370 *)a);
        ++p->phase;
        break;
    case 2:
        apb_queue_attack_face_up((Object_28d370 *)a);
        if (!(character_get_animation_frame(a)<33)) {
            apb_play_sound(0x42d1,1.0f,a+8);
            ++p->phase;
        }
        break;
    case 3:
        apb_queue_attack_face_up((Object_28d370 *)a);
        if (!(character_get_animation_frame(a)<50)) {
            apb_play_sound(0x42d1,1.0f,a+8);
            ++p->phase;
        }
        break;
    case 4:
        apb_queue_attack_face_up((Object_28d370 *)a);
        if (character_is_animation_finished(a)) {
            apb_set_recovery_action((unsigned char *)p,0x11);
            player_get_position(p->pos);
        }
        break;
    }
    apb_update_height((Context *)p);
    apb_update_collision();
}

void apb_queue_attack_on_side(Object_28d370 *object)
{
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0xa8, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0xa9, 1);
    battle_attack_clear(object, 2);
    battle_queue_attack(object, 0, 0xaa, 2);
    battle_attack_clear(object, 3);
    battle_queue_attack(object, 0, 0xab, 3);
}

void apb_action_attack_on_side(Entity_28e7c0 *p)
{
    extern int apb_play_sound(int,float,void *);
    extern void apb_update_collision();
    float *a=p->anim;
    switch(p->phase) {
    case 0:
        a[0x104/4]=0.0f;
        apb_play_animation((Entity2 *)p,0x14bc,1);
        battle_clear_hit(a);
        apb_stop_loop_sound((Context *)p);
        ++p->phase;
    case 1:
        apb_queue_attack_on_side((Object_28d370 *)a);
        ++p->phase;
        break;
    case 2:
        apb_queue_attack_on_side((Object_28d370 *)a);
        if (!(character_get_animation_frame(a)<28)) {
            apb_play_sound(0x42d1,1.0f,a+8);
            ++p->phase;
        }
        break;
    case 3:
        apb_queue_attack_on_side((Object_28d370 *)a);
        if (!(character_get_animation_frame(a)<37)) {
            apb_play_sound(0x42d1,1.0f,a+8);
            ++p->phase;
        }
        break;
    case 4:
        apb_queue_attack_on_side((Object_28d370 *)a);
        if (character_is_animation_finished(a)) {
            apb_set_recovery_action((unsigned char *)p,0x11);
            player_get_position(p->pos);
        }
        break;
    }
    apb_update_height((Context *)p);
    apb_update_collision();
}

static inline int check_path_28eb40(float narrow, float broad, float radius,
                             Vector *hit, Ent *motion, const Vector *ground, const Vector *ahead)
{
    return enemy_find_detour_by_angle_solid(hit, motion, ground, ahead, broad, narrow, radius);
}
void apb_action_run_off(Context *actor)
{
    extern void apb_update_collision(void);
    Ent *motion = actor->character;
    Vector hit, ground, ahead, delta;
    float radius, broad, narrow;

    switch (actor->action_step) {
    case 0:
        if (actor->current_animation != 0x14b4)
            apb_play_animation((Entity2 *)actor, 0x14b4, 1);
        apb_stop_loop_sound((Context *)actor);
        ++actor->action_step;
    case 1:
        apb_approach_speed((float *)motion, 3000.0f);
        if (actor->attack_cooldown <= 0.0f)
            apb_start_wander((int)actor);

        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= 150.0f;
        math_heading_to_scaled_vector(&ahead, motion->yaw, 1500.0f);
        sh3_vu_add4(&ahead, &ground, &ahead);
        switch (check_path_28eb40(narrow = 0.3926991f, broad = 1.5707964f, radius = 1500.0f, &hit, motion, &ground, &ahead)) {
        case 0:
            if ((math_random_int() >> 10) & 1)
                actor->target_yaw = math_wrap_angle(3.1415927f + motion->yaw);
            else
                actor->target_yaw = math_wrap_angle(motion->yaw - 3.1415927f);
            enemy_turn_toward_angle(&motion->yaw, motion->yaw, actor->target_yaw, 4.0f * frame_get_seconds());
            ++actor->action_step;
            break;
        case 1:
            sh3_vec_direction(&ground, &hit, &delta);
            actor->target_yaw = math_vector_heading(&delta);
            enemy_turn_toward_angle(&motion->yaw, motion->yaw, actor->target_yaw, 4.0f * frame_get_seconds());
            ++actor->action_step;
            break;
        case 2:
            break;
        }
        break;
    case 2:
        apb_approach_speed((float *)motion, 3000.0f);
        if (actor->attack_cooldown <= 0.0f)
            apb_start_wander((int)actor);
        if (enemy_turn_toward_angle(&motion->yaw, motion->yaw, actor->target_yaw, 4.0f * frame_get_seconds()))
            actor->action_step = 1;
        break;
    }

    motion->move_angle = motion->yaw;
    apb_apply_velocity((Object2 *)actor);
    apb_sync_run_animation((int)motion);
    apb_play_run_footsteps((Obj_290b00 *)actor);
    apb_update_height((Context *)actor);
    apb_update_collision();
}

void apb_action_flinch(Context *object)
{
    extern void apb_update_collision(void);
    Ent *actor = object->character;
    switch (object->action_step) {
    case 0:
        apb_play_animation((Entity2 *)object, 0x14a2, 1);
        apb_stop_loop_sound((Context *)object);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x19);
            } else if (apb_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0x19);
            } else {
                enemy_set_action(object, 2);
                enemy_set_state(object, 0);
            }
        }
        break;
    }
    apb_apply_velocity((Object2 *)object);
    apb_update_height((Context *)object);
    apb_update_collision();
}

void apb_action_flinch_again(Context *p)
{
    extern void apb_update_collision(void);
    Ent *actor = p->character;
    switch (p->action_step) {
    case 0:
        apb_play_animation((Entity2 *)p, 0x14a2, 0);
        apb_stop_loop_sound((Context *)p);
        ++p->action_step;
        /* Fall through. */
    case 1:
        character_set_animation_speed(actor, 0x400);
        ++p->action_step;
        break;
    case 2:
        character_set_animation_speed(actor, 0x400);
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(p, 0x19);
                enemy_set_state(p, 1);
            } else if (apb_check_knockdown((Controller *)p)) {
                enemy_set_action(p, 0x19);
                enemy_set_state(p, 1);
            } else {
                enemy_set_action(p, 2);
                enemy_set_state(p, 0);
            }
        }
        break;
    }
    apb_apply_velocity((Object2 *)p);
    apb_update_height((Context *)p);
    apb_update_collision();
}

void apb_action_flinch_backward(Context *object)
{
    extern void apb_update_collision(void);
    Ent *actor = object->character;
    switch (object->action_step) {
    case 0:
        apb_play_animation((Entity2 *)object, 0x14a4, 1);
        apb_stop_loop_sound((Context *)object);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x1a);
            } else if (apb_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0x1a);
            } else {
                enemy_set_action(object, 2);
                enemy_set_state(object, 0);
            }
        }
        break;
    }
    apb_apply_velocity((Object2 *)object);
    apb_update_height((Context *)object);
    apb_update_collision();
}

void apb_action_flinch_forward(Context *object)
{
    extern void apb_update_collision(void);
    Ent *actor = object->character;
    switch (object->action_step) {
    case 0:
        apb_play_animation((Entity2 *)object, 0x14a5, 1);
        apb_stop_loop_sound((Context *)object);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x1b);
            } else if (apb_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0x1b);
            } else {
                enemy_set_action(object, 2);
                enemy_set_state(object, 0);
            }
        }
        break;
    }
    apb_apply_velocity((Object2 *)object);
    apb_update_height((Context *)object);
    apb_update_collision();
}

void apb_action_flinch_right(Context *object)
{
    extern void apb_update_collision(void);
    Ent *actor = object->character;
    switch (object->action_step) {
    case 0:
        apb_play_animation((Entity2 *)object, 0x14a6, 1);
        apb_stop_loop_sound((Context *)object);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x19);
            } else if (apb_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0x19);
            } else {
                enemy_set_action(object, 2);
                enemy_set_state(object, 0);
            }
        }
        break;
    }
    apb_apply_velocity((Object2 *)object);
    apb_update_height((Context *)object);
    apb_update_collision();
}

void apb_action_flinch_left(Context *object)
{
    extern void apb_update_collision(void);
    Ent *actor = object->character;
    switch (object->action_step) {
    case 0:
        apb_play_animation((Entity2 *)object, 0x14a7, 1);
        apb_stop_loop_sound((Context *)object);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x19);
            } else if (apb_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0x19);
            } else {
                enemy_set_action(object, 2);
                enemy_set_state(object, 0);
            }
        }
        break;
    }
    apb_apply_velocity((Object2 *)object);
    apb_update_height((Context *)object);
    apb_update_collision();
}

void apb_action_flinch_heavy(Context *object)
{
    extern void apb_update_collision(void);
    Ent *actor = object->character;
    switch (object->action_step) {
    case 0:
        apb_play_animation((Entity2 *)object, 0x14a8, 1);
        apb_stop_loop_sound((Context *)object);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x19);
            } else if (apb_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0x19);
            } else {
                enemy_set_action(object, 2);
                enemy_set_state(object, 0);
            }
        }
        break;
    }
    apb_apply_velocity((Object2 *)object);
    apb_update_height((Context *)object);
    apb_update_collision();
}

void apb_action_collapse(Entity_28f5c0 *p)
{
    extern void apb_update_collision(void);
    float *a=p->character;
    switch(p->action_step){
    case 0:
        apb_play_animation((Entity2 *)p,0x14ac,1);
        apb_stop_loop_sound((Context *)p);
        ++p->action_step;
    case 1:
        ++p->action_step;
        break;
    case 2:
        if(character_is_animation_finished(a)){
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p,0x24);
                enemy_set_state(p,0x10);
            } else {
                enemy_set_action(p,0x1d);
                enemy_set_state(p,0x8);
                apb_start_down_sound((unsigned short *)p);
            }
        }
        break;
    }
    apb_apply_velocity((Object2 *)p);
    apb_update_height((Context *)p);
    apb_update_collision();
}

void apb_action_fall_backward(Object2 *a0) {
    extern int apb_approach_speed(Character *, float);
    extern void apb_update_collision(void);
    Character *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        apb_play_animation((Entity2 *)a0, 0x14a9, 1);
        ent->speed *= 2.0f;
        apb_stop_loop_sound((Context *)a0);
        a0->action_step++;
    case 1:
        if (character_get_animation_frame(ent) >= 0x13) {
            apb_approach_speed(ent, 0.0f);
            a0->action_step++;
        }
        break;
    case 2:
        apb_approach_speed(ent, 0.0f);
        if (character_is_animation_finished(ent)) {
            if (ent->damage.health <= 0.0f) {
                enemy_set_action(a0, 0x24);
                enemy_set_state(a0, 0xf);
            } else {
                enemy_set_action(a0, 0x1c);
                enemy_set_state(a0, 6);
                apb_start_down_sound((unsigned short *)a0);
            }
        }
        break;
    }
    apb_apply_velocity((Object2 *)a0);
    apb_update_height((Context *)a0);
    apb_update_collision();
}

void apb_action_fall_forward(void *context)
{
    extern void apb_update_collision(void);
    extern int apb_approach_speed(float *,float);
    Entity_28f5c0 *p = context;
    float *a=p->character;
    switch(p->action_step){
    case 0:
        apb_play_animation((Entity2 *)p,0x14aa,1);
        apb_stop_loop_sound((Context *)p);
        ++p->action_step;
    case 1:
        if (!((unsigned short)character_get_animation_frame(a)<38)) {
            apb_approach_speed(a,0.0f);
            ++p->action_step;
        }
        break;
    case 2:
        apb_approach_speed(a,0.0f);
        if(character_is_animation_finished(a)){
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p,0x24);
                enemy_set_state(p,0x10);
            } else {
                enemy_set_action(p,0x1d);
                enemy_set_state(p,0x8);
                apb_start_down_sound((unsigned short *)p);
            }
        }
        break;
    }
    apb_apply_velocity((Object2 *)p);
    apb_update_height((Context *)p);
    apb_update_collision();
}

void apb_action_lie_face_up(Entity_28f960 *p,float time)
{
    extern void apb_update_collision(void);
    float *a=p->character;
    float delta,timer;
    switch(p->action_step){
    case 0:
        a[0x104/4]=0.0f;
        apb_play_animation((Entity2 *)p,5293,1);
        p->phase_timer=0.0f;
        enemy_set_flags(a,8);
        if(p->health_stage==1) p->action_step=1;
        else p->action_step=2;
    case 1:
        delta=frame_get_seconds();
        timer=p->phase_timer+delta;
        p->phase_timer=timer;
        if(!(timer<5.0f)){
            enemy_set_action(p,30);
            enemy_set_state(p,0xb);
            p->phase_timer=0.0f;
            enemy_clear_flags(a,8);
        }
        break;
    case 2:
        delta=frame_get_seconds();
        timer=p->phase_timer+delta;
        p->phase_timer=timer;
        if(!(timer<time)) ++p->action_step;
        break;
    case 3:
        delta=frame_get_seconds();
        timer=p->phase_timer+delta;
        p->phase_timer=timer;
        if(!(timer<5.0f)){
            enemy_set_action(p,30);
            enemy_set_state(p,0xb);
            p->phase_timer=0.0f;
            enemy_clear_flags(a,8);
        }
        if(apb_can_attack_from_floor((const Record *)a)){
            enemy_set_action(p,15);
            enemy_set_state(p,0xb);
            p->phase_timer=0.0f;
            enemy_clear_flags(a,8);
        }
        break;
    }
    apb_update_height((Context *)p);
    apb_update_collision();
}

void apb_action_lie_on_side(Entity_28f960 *p,float time)
{
    extern void apb_update_collision(void);
    float *a=p->character;
    float delta,timer;
    switch(p->action_step){
    case 0:
        a[0x104/4]=0.0f;
        apb_play_animation((Entity2 *)p,5296,1);
        p->phase_timer=0.0f;
        enemy_set_flags(a,8);
        if(p->health_stage==1) p->action_step=1;
        else p->action_step=2;
    case 1:
        delta=frame_get_seconds();
        timer=p->phase_timer+delta;
        p->phase_timer=timer;
        if(!(timer<5.0f)){
            enemy_set_action(p,31);
            enemy_set_state(p,0xb);
            p->phase_timer=0.0f;
            enemy_clear_flags(a,8);
        }
        break;
    case 2:
        delta=frame_get_seconds();
        timer=p->phase_timer+delta;
        p->phase_timer=timer;
        if(!(timer<time)) ++p->action_step;
        break;
    case 3:
        delta=frame_get_seconds();
        timer=p->phase_timer+delta;
        p->phase_timer=timer;
        if(!(timer<5.0f)){
            enemy_set_action(p,31);
            enemy_set_state(p,0xb);
            p->phase_timer=0.0f;
            enemy_clear_flags(a,8);
        }
        if(apb_can_attack_from_floor((const Record *)a)){
            enemy_set_action(p,16);
            enemy_set_state(p,0xb);
            p->phase_timer=0.0f;
            enemy_clear_flags(a,8);
        }
        break;
    }
    apb_update_height((Context *)p);
    apb_update_collision();
}

void apb_set_recovery_action(unsigned char *arg0,unsigned arg1)
{
    int lVar1;
    unsigned char *iVar2;
    float fVar3;

    fVar3 = math_random_float();
    iVar2 = arg0;
    if (fVar3 <= *(float *)(iVar2 + 0xd0)) {
        lVar1 = apb_is_player_melee_attack_near((Character *)(*(void **)(iVar2 + 4)));
        if (lVar1 != 0) {
            enemy_set_action(arg0,6);
        }
        else {
            lVar1 = apb_is_player_behind(*(void **)(iVar2 + 4));
            if (lVar1 != 0) {
                enemy_set_action(arg0,5);
            }
            else {
                enemy_set_action(arg0,arg1 & 0xffff);
            }
        }
    }
    else {
        enemy_set_action(arg0,arg1 & 0xffff);
    }
    enemy_set_state(arg0,0);
}

void apb_action_get_up_face_up(Context *a0) {
    extern void apb_update_collision(void);
    Ent *sub = a0->character;
    switch (a0->action_step) {
    case 0:
        sub->f104 = 0;
        apb_play_animation((Entity2 *)a0, 0x14af, 1);
        apb_stop_loop_sound((Context *)a0);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(sub) != 0) {
            apb_set_recovery_action((unsigned char *)a0, 2);
        }
        break;
    }
    apb_update_height((Context *)a0);
    apb_update_collision();
}

void apb_action_get_up_on_side(Context *a0) {
    extern void apb_update_collision(void);
    Ent *sub = a0->character;
    switch (a0->action_step) {
    case 0:
        sub->f104 = 0;
        apb_play_animation((Entity2 *)a0, 0x14b2, 1);
        apb_stop_loop_sound((Context *)a0);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(sub) != 0) {
            apb_set_recovery_action((unsigned char *)a0, 2);
        }
        break;
    }
    apb_update_height((Context *)a0);
    apb_update_collision();
}

void apb_action_down_hit_face_up(Context *object)
{
    extern void apb_update_collision(void);
    Ent *actor = object->character;
    switch (object->action_step) {
    case 0:
        apb_play_animation((Entity2 *)object, 0x14ae, 1);
        ++object->action_step;
        /* fall through */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x24);
                enemy_set_state(object, 0xf);
            } else {
                if (math_random_float() <= object->lying_attack_chance)
                    enemy_set_action(object, 0xf);
                else
                    enemy_set_action(object, 0x1e);
                enemy_set_state(object, 0xb);
                object->phase_timer = 0.0f;
                enemy_clear_flags(actor, 8);
            }
        }
        break;
    }
    apb_update_height((Context *)object);
    apb_update_collision();
}

void apb_action_down_hit_face_up_again(Context *object)
{
    extern void apb_update_collision(void);
    Ent *actor = object->character;
    switch (object->action_step) {
    case 0:
        apb_play_animation((Entity2 *)object, 0x14ae, 0);
        ++object->action_step;
        /* fall through */
    case 1:
        character_set_animation_speed(actor, 0x400);
        ++object->action_step;
        break;
    case 2:
        character_set_animation_speed(actor, 0x400);
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x24);
                enemy_set_state(object, 0xf);
            } else {
                if (math_random_float() <= object->lying_attack_chance)
                    enemy_set_action(object, 0xf);
                else
                    enemy_set_action(object, 0x1e);
                enemy_set_state(object, 0xb);
                object->phase_timer = 0.0f;
                enemy_clear_flags(actor, 8);
            }
        }
        break;
    }
    apb_update_height((Context *)object);
    apb_update_collision();
}

void apb_action_down_hit_on_side(Context *object)
{
    extern void apb_update_collision(void);
    Ent *actor = object->character;
    switch (object->action_step) {
    case 0:
        apb_play_animation((Entity2 *)object, 0x14b1, 1);
        ++object->action_step;
        /* fall through */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x24);
                enemy_set_state(object, 0x10);
            } else {
                if (math_random_float() <= object->lying_attack_chance)
                    enemy_set_action(object, 0x10);
                else
                    enemy_set_action(object, 0x1f);
                enemy_set_state(object, 0xb);
                object->phase_timer = 0.0f;
                enemy_clear_flags(actor, 8);
            }
        }
        break;
    }
    apb_update_height((Context *)object);
    apb_update_collision();
}

void apb_action_down_hit_on_side_again(Context *object)
{
    extern void apb_update_collision(void);
    Ent *actor = object->character;
    switch (object->action_step) {
    case 0:
        apb_play_animation((Entity2 *)object, 0x14b1, 0);
        ++object->action_step;
        /* fall through */
    case 1:
        character_set_animation_speed(actor, 0x400);
        ++object->action_step;
        break;
    case 2:
        character_set_animation_speed(actor, 0x400);
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x24);
                enemy_set_state(object, 0x10);
            } else {
                if (math_random_float() <= object->lying_attack_chance)
                    enemy_set_action(object, 0x10);
                else
                    enemy_set_action(object, 0x1f);
                enemy_set_state(object, 0xb);
                object->phase_timer = 0.0f;
                enemy_clear_flags(actor, 8);
            }
        }
        break;
    }
    apb_update_height((Context *)object);
    apb_update_collision();
}

void apb_action_lie_dying(Obj_2903f0 *o) {
    extern void apb_update_collision(void);
    Sub_2903f0 *s = o->sub;
    switch (o->f15C) {
    case 0:
        enemy_set_flags(s, 8);
        enemy_set_flags(s, 4);
        s->f104 = 0;
        s->f110 = 0;
        if (o->f92 == 0) {
            effect_request_blood_pool((char *)s + 0x20, s, 0);
            o->f92 = 1;
        }
        o->f15C++;
    case 1:
        break;
    }
    apb_update_height((Context *)o);
    apb_update_collision();
}

void apb_action_dying_hit_face_up(Entity2 *a0) {
    extern void apb_update_collision(void);
    void *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        apb_play_animation((Entity2 *)a0, 0x14c1, 1);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 0x27);
            enemy_clear_flags(ent, 8);
            enemy_clear_flags(ent, 4);
            enemy_set_flags(ent, 2);
            enemy_set_state(a0, 0x11);
        }
        break;
    }
    apb_update_height((Context *)a0);
    apb_update_collision();
}

void apb_action_dying_hit_on_side(Entity2 *a0) {
    extern void apb_update_collision(void);
    void *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        apb_play_animation((Entity2 *)a0, 0x14c2, 1);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 0x27);
            enemy_clear_flags(ent, 8);
            enemy_clear_flags(ent, 4);
            enemy_set_flags(ent, 2);
            enemy_set_state(a0, 0x11);
        }
        break;
    }
    apb_update_height((Context *)a0);
    apb_update_collision();
}

void apb_action_dead(Entity_28d070 *p)
{
    extern void apb_update_collision(void);
    float *a=p->character;
    float delta,timer;
    switch(p->action_step){
    case 0:
        enemy_set_flags(a,2);
        enemy_set_state(p,0x11);
        a[0x104/4]=0.0f;
        a[0x110/4]=0.0f;
        p->phase_timer=2.0f;
        ++p->action_step;
    case 1:
        delta=frame_get_seconds();
        timer=p->phase_timer-delta;
        p->phase_timer=timer;
        if(timer<=0.0f){
            p->phase_timer=0.0f;
            enemy_set_boss_defeated(2);
        }
        break;
    case 2:
        break;
    }
    apb_update_height((Context *)p);
    apb_update_collision();
}

int apb_approach_speed(float *p,float goal)
{
    if (!(p[0x104/4] <= goal)) {
        float change=9000.0f*frame_get_seconds();
        p[0x104/4] -= change;
        if (p[0x104/4] <= goal) {
            p[0x104/4] = goal;
            return 1;
        }
    } else {
        float change=6000.0f*frame_get_seconds();
        p[0x104/4] += change;
        if (!(p[0x104/4] < goal)) {
            p[0x104/4] = goal;
            return 1;
        }
    }
    return 0;
}

int apb_brake_to_stop(Obj_2907f0 *object)
{
    Sub_2907f0 *sub = object->character;
    if (!(sub->speed <= 0.0f)) {
        float damage = frame_get_seconds();
        damage = 9000.0f * damage;
        sub->speed -= damage;
        if (sub->speed <= 0.0f) {
            sub->speed = 0.0f;
            return 1;
        }
        if (object->current_animation == 0x14b4) {
            apb_sync_run_animation((int)sub);
        } else {
            apb_sync_walk_animation((int)sub);
        }
        return 0;
    }
    sub->speed = 0.0f;
    return 1;
}

void apb_apply_velocity(Object2 *object)
{
    Character *actor = object->character;
    float time = frame_get_seconds();
    float distance = actor->speed * time;
    ((float *)&actor->position)[0] += distance * sinf(actor->move_angle);
    ((float *)&actor->position)[2] += distance * cosf(actor->move_angle);
}

void apb_play_animation(Entity2 *p,int clip,int kind)
{
    AnimClip *info = enemy_animation_table + (clip-5000);
    void *old=character_get_animation_data(p->character);
    character_start_animation(p->character,0,kind?4:2,info,old);
    p->current_animation=clip;
    p->frame=0;
}

void apb_sync_walk_animation(int arg0)
{
    character_set_animation_speed((void *)arg0, (short)(int)((*(float *)(arg0 + 0x104) / 960.0f - 1.0f) * 2048.0f));
}

void apb_sync_run_animation(int arg0)
{
    character_set_animation_speed((void *)arg0, (short)(int)((*(float *)(arg0 + 0x104) / 3000.0f - 1.0f) * 2048.0f));
}

void apb_update_footsteps(Entity_290a40 *p)
{
    extern int apb_play_sound(int,float,float *);
    int frame=(unsigned short)character_get_animation_frame(p->character);
    if(p->phase){
        if (frame>=19 && frame<38) {
            apb_play_sound(0x42cc,0.3f,p->character+8);
            p->phase=0;
        }
    } else if(frame>=38 || frame<p->frame) {
        apb_play_sound(0x42cc,0.3f,p->character+8);
        p->phase=1;
    }
    p->frame=frame;
}

void apb_play_run_footsteps(Obj_290b00 *a0) {
    extern int apb_play_sound(int, float, char *);
    int v = character_get_animation_frame(a0->character);
    if (a0->fb6 != 0) {
        if (v >= 9) {
            apb_play_sound(0x42cc, 1.0f, a0->character + 0x20);
            a0->fb6 = 0;
        }
    } else if (v >= 0 && v < 9) {
        apb_play_sound(0x42cc, 1.0f, a0->character + 0x20);
        a0->fb6 = 1;
    }
    a0->fb4 = v;
}

int apb_play_sound(int arg0, float scale0, void *arg1)
{
    return sound_se_play_at(arg0, arg1, 0, 0, scale0, 10000.0f);
}

 void apb_start_loop_sound(unsigned short *p) { if (p[92] != 2) { apb_stop_loop_sound((Context *)p); p[92] = 1; } }

 void apb_start_down_sound(unsigned short *p) { if (p[92] != 4) { apb_stop_loop_sound((Context *)p); p[92] = 3; } }

void apb_update_loop_sound(Entity_290a40 *p)
{
    extern int apb_play_sound(int,float,float *);
    switch(p->loop_sound_state){
    case 1:
        p->loop_sound_handle=apb_play_sound(0x42cd,1.0f,p->character+8);
        if(p->loop_sound_handle!=-1) p->loop_sound_state=2;
        break;
    case 2:
    {
        float gain=1.0f;
        sound_se_update_at(0x42cd, gain, p->character+8, 0, 0, p->loop_sound_handle, 10000.0f);
        break;
    }
    case 3:
        p->loop_sound_handle=apb_play_sound(0x42cf,1.0f,p->character+8);
        if(p->loop_sound_handle!=-1) p->loop_sound_state=4;
        break;
    case 4:
    {
        float gain=1.0f;
        sound_se_update_at(0x42cf, gain, p->character+8, 0, 0, p->loop_sound_handle, 10000.0f);
        break;
    }
    case 5:
        break;
    }
}

void apb_stop_loop_sound(Context *p)
{
    switch(p->loop_sound_state){
    case 2: sound_se_stop(0x42cd,p->loop_sound_handle); break;
    case 4: sound_se_stop(0x42cf,p->loop_sound_handle); break;
    }
    p->loop_sound_state=5;
}
