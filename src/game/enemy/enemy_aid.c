/* enemy/enemy_aid: 0x00230010 to 0x002392c0. The grouping is well supported. */

#include "character.h"
#include "hit.h"
#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-spatial-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/enemy/enemy_aid.h"
#include "game/combat/battle_interface.h"
#include "game/effect/effect_requests.h"
#include "game/enemy/enemy_common.h"
#include "game/event/event_main.h"
#include "game/inventory/inventory.h"
#include "game/main/frame_time.h"
#include "game/save/game_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct JointView JointView;

typedef struct Controller Controller;

typedef struct Body Body;
typedef struct Context Context;

typedef struct Actor2 Actor2;
typedef struct Entity2 Entity2;

typedef struct Obj2 Obj2;
typedef struct Obj3 Obj3;

#ifndef NULL
#define NULL ((void *)0)
#endif

/* Object fields, handler signatures and settings provisional. */
#define FIELD(p, offset, type) (*(type *)((char *)(p) + (offset)))
#define F(p, offset) FIELD(p, offset, float)
#define H(p, offset) FIELD(p, offset, unsigned short)
typedef void (*Callback)(void *);
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: aid_resume_loop_sound @ 0x00230a00 (52 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): 8891107feb4649294aa3a8d832c6c5851b68143b7adb7c9fe7da9e6817580d5f
 */

typedef unsigned long ulong;

typedef int bool;

struct JointView {
    int index;
    JointView *next;
    unsigned char fields[8];
    Matrix transform;
};
typedef struct {
    unsigned char reserved[0x40];
    Matrix world_matrix;
    JointView *first_joint;
} Motion;
/* One-time initialization when flag 0x2000 becomes active. */
typedef struct { int unknown[2], update_step; char data[0x1b4]; unsigned status_flags; } Object;
/* Layout and callee declarations are provisional. */
typedef struct Inner Inner;
typedef struct {
    int unknown;
    Inner *inner;
    char reserved[0x50];
    float factor;
} Object_230e80;

/* Layout and callee signatures are provisional. */
/* Names, field roles, and callee declarations are provisional. */
struct Body {
    int pool_index;
    char reserved04[0x1c];
    float position[3];
    char reserved2c[0x8];
    float angle;
    char reserved38[0x48];
    Joint *first_joint;
    char reserved84[0x80];
    float speed;
    char padding[8];
    float move_angle;
    char reserved114[0x88];
    float health;
};
/* Inferred hit response state and field names. */

struct Context {
    int update_callback;
    Body *character;
    char reserved08[0x8];
    Vector target_position;
    char reserved20[0x38];
    float height;
    char reserved5c[0x14];
    int cooldown;
    float attack_cooldown;
    float down_timer;
    char reserved7c[0x24];
    float knockdown_damage;
    float knockdown_threshold;
    float stagger_damage;
    char gap[8];
    unsigned short nextPhase;
    char padding[166];
    unsigned short action_step;
    unsigned short alert_level;
};
typedef struct {
    char pad0[0x4C];
    float f4C;
    float f50;
} Sub_2316b0;
typedef struct {
    int f0;
    char *f4;
    char pad8[0x6C];
    float f74;
    char pad78[0x1C];
    float f94;
    char pad98[0x8];
    float fA0;
} Obj_2316b0;
/* Object layout and callee declarations are provisional. */
typedef struct {
    char reserved[0x70];
    float elapsed;
    char padding[0xea];
    unsigned short alert_level;
} Object_231790;
/* Layout provisional. */
struct Controller {
    int update_callback;
    Character *character;
    int data08[2];
    Vector target_position;
    int data20[17];
    unsigned short count;
    unsigned short data66;
    int data68[2];
    int counter;
    int data74;
    float down_timer;
    int previous;
    int data80[8];
    float knockdown_damage;
    float knockdown_threshold;
    int z;
    char stagger_threshold[0x4];
    float amount;
    int spare;
    short active;
    char reservedba[0x96];
    float probability;
    unsigned short data154;
    unsigned short state;
    unsigned short state_step;
    unsigned short action;
    unsigned short action_step;
    short alert_level;
};

/* Callee declarations and the meanings of the actor fields are provisional. */

typedef struct Sub_2333c0 {
    char pad0[0x28];
    float damage_amount;
    float hit_force;
    char pad1[0x1c];
    float health;
} Sub_2333c0;
typedef struct Ent {
    char pad0[0x150];
    Sub_2333c0 s;
} Ent;
typedef struct Obj_2333c0 {
    char update_callback[4];
    Ent *character;
    char pad1[0x8];
    float target_position[4];
    char pad2[0x80];
    float knockdown_damage;
    char knockdown_threshold[0x4];
    float stagger_damage;
} Obj_2333c0;
/* Timer and trigger semantics inferred from nearby actor updates. */
typedef struct { unsigned char prefix[0x4c]; float health; } Status;
typedef struct {
    unsigned char prefix[0x20];
    float position[4];
    unsigned char reserved[0x120];
    Status status;
} Animation;
typedef struct {
    int update_callback;
    Animation *character;
    unsigned char reserved[0x88];
    unsigned short kill_counted;
    float health_regen_rate;
} Entity_233430;
/* Field meanings and wider state layout are provisional. */
typedef struct { float fields[44]; } State;
struct S_2335f0 { char a[52]; float f; char b[204]; int x; char c[8]; float g; };
typedef struct Input Input;
/* Pose vectors are aligned to 16-byte boundaries. */

typedef struct { int update_callback; float *character; char pad[0x50]; float height; } Entity_233770;
typedef struct {
    unsigned char beforePosition[0x20];
    Vector position;
    unsigned char beforeContact[0xf0];
    Vector contact;
    float ground;
} Actor_2337c0;

typedef struct Vec_2363b0 {
    unsigned long long a;
    unsigned long long b;
} __attribute__((aligned(16))) Vec_2363b0;
struct Actor2 {
    int update_callback;
    Character *character;
    char pad1[8];
    Vec_2363b0 target_position;
    char pad2[84];
    float attack_cooldown;
    char reserved78[0x8];
    float sight_scale;
    float soundRange;
    char reserved88[0xd4];
    unsigned short action_step;
};

typedef struct Obj_234d60 {
    char update_callback[4];
    Character *character;
    char pad1[8];
    Vector target_position;
    char pad2[0x13c];
    unsigned short action_step;
} Obj_234d60;
typedef struct {
    char pad00[0x20];
    Vector position;
    float other, yaw;
} Motion_235790;
typedef struct {
    int update_callback;
    Motion_235790 *character;
    char pad08[8];
    Vector target_position, destination;
    char pad30[0x20];
    float phase_timer;
    char pad54[0xc];
    int current_animation;
    char pad64[4];
    short seekState, seekResult;
    char pad6c[0x14];
    float sight_scale;
    char pad84[0xd8];
    unsigned short action_step;
} Actor_235790;
typedef struct {
    int update_callback;
    Character *character;
    char reserved1[8];
    Vector target_position;
    char reserved2[0x46];
    unsigned short rate;
    char reserved3[12];
    float attack_cooldown;
    char reserved4[0xe4];
    unsigned short action_step, alert_level;
} Context_236540;
/* Object and callee declarations are provisional. */
typedef struct Object_236780 Object_236780;
typedef struct S236c40 {
    char update_callback[0x4];
    Character *character;
    char pad08[0x154];
    unsigned short action_step;
} S236c40;

typedef struct Obj_236e40 {
    char update_callback[4];
    Character *character;
    char pad1[0x8];
    Vector target_position;
    char pad2[0x54];
    float attack_cooldown;
    char pad3[0xe4];
    unsigned short action_step;
} Obj_236e40;
struct Entity2 {
    int update_callback;
    float *character;
    float before[28];
    float down_timer;
    float after[56];
    unsigned short action_step;
};
typedef struct {
    unsigned char reserved[0x20];
    Vector position;
    unsigned char rotation[0x10];
    Matrix world_matrix;
    JointView *first_joint;
} Pose_237e00;
typedef struct {
    unsigned char reserved[0x20];
    Vector position;
    unsigned char fields[0xe0];
    float move_angle;
} Pose_237ed0;

struct Obj2 {
    char update_callback[4];
    Character *character;
    char pad08[340];
    unsigned short action_step;
};
typedef struct {
    int update_callback;
    float *character;
    char beforeTrail[138];
    unsigned short blood_pool_spawned;
    char beforeTime[188];
    float timer;
    unsigned short unused2,direction;
    char beforeState[4];
    unsigned short action_step;
} Entity_238780;
struct Obj3 {
    char update_callback[4];
    void *character;
    char pad0_8[340];
    unsigned short action_step;
};
typedef struct { int first; void *anim; char unknown[0x154]; unsigned short state; } Actor_238c00;
typedef struct {
    int update_callback;
    void *character;
    unsigned char fields[0x154];
    unsigned short action_step;
} Object_238c70;
typedef struct { int words[3]; } Entry;
typedef struct Obj_238f10 {
    char update_callback[4];
    Character *character;
    char pad1[0x60];
    unsigned short f68;
    unsigned short f6a;
} Obj_238f10;

typedef struct {
    int update_callback;
    Character *character;
    char reserved1[8];
    Vector target_position;
    char reserved2[0x46];
    unsigned short rate;
    char reserved3[12];
    float attack_cooldown;
    char reserved4[0xe4];
    unsigned short action_step, alert_level;
} Context_236990;
typedef struct {
    unsigned char pad0[0x20];
    unsigned char f20[0xa4];
    int fc4;
} SubObj;
typedef struct {
    unsigned char pad0[0x4];
    SubObj *sub;
    unsigned char pad8[0x64];
    unsigned short f6c;
    unsigned char pad6e[0x1a];
    int f88;
} Obj;

typedef struct {
    char reserved00[0x20];
    Vector position;
    float reserved30, yaw;
} Motion_234e40;
typedef struct {
    int update_callback;
    Motion_234e40 *character;
    char reserved08[8];
    Vector target_position;
    char reserved20[0x30];
    float phase_timer, target_yaw;
    char reserved58[8];
    int current_animation, reserved64;
    short seekState, seekResult;
    char reserved6c[0x14];
    float sight_scale;
    char reserved84[0xd8];
    unsigned short action_step;
} Actor_234e40;
extern int math_random_int(void);
extern int enemy_offset_target_from_walls(Vector *, Motion_234e40 *, const Vector *, const Vector *, float);
extern int enemy_find_detour_along_wall(Vector *, Motion_234e40 *, const Vector *, const Vector *, float, float);
extern int sound_se_update_at(int, float, void *, int, int, int, float);

extern void sceVu0ApplyMatrix(Vector *, const Matrix *, const Vector *);
extern float cosf(float);
extern float sinf(float angle);
extern int sound_se_play_at(int, void *, int, int, float, float);
extern void player_get_position(Vector *);
extern void game_data_count_enemy_kill(int, int);
extern float math_wrap_angle(float);
extern float math_vector_heading(Vector *);
extern void math_heading_to_scaled_vector(Vector *, float, float);
extern float math_random_float(void);
extern void collision_ray_test_floor(Hit *, void *, const Vector *, const Vector *);
extern void *character_get_animation_data(void *);
extern void character_set_update_callback(void *, void (*)(void *));
extern void character_start_animation(void *,int,signed char,const void *,void *);
extern void character_set_animation_speed(Body *actor, short angle);
extern int character_is_animation_finished(Body *actor);
extern unsigned short character_get_animation_frame(Character *);
extern void character_set_animation_frame(void *,int);
extern void battle_clear_hit(Character *);
extern void battle_attack_clear(void *, int);
extern int battle_queue_attack(void *, int, int, int);
extern void battle_collect_hits(Character *);
extern void enemy_clear_hit_result(Damage *);
extern void enemy_set_flags(void *,int);
extern void enemy_clear_flags(void *,int);
extern int enemy_turn_toward_angle(float *, float, float, float);
extern void enemy_save_previous_transform(Inner *inner);
extern void enemy_submit_body_collision(float *,float *,int,float *,int,void (*)(float *),float,float,float,float);
extern float enemy_get_angle_to_player(float *);
extern int enemy_can_see_player_unobstructed(unsigned char *, unsigned char *, float, float, float);
extern void enemy_set_state(Context *object, int mode);
extern void enemy_set_action(Context *object, int phase);
extern void enemy_trace_line(Hit *, Pose_237ed0 *, const Vector *, const Vector *);
extern float enemy_trace_to_player(const Character *, const float *);
extern int enemy_find_detour_by_angle(Vector *, Motion_235790 *, const Vector *, const Vector *, float, float, float);
extern int enemy_find_detour_eight_way(Vector *, Motion_235790 *, const Vector *, const Vector *, float);
extern float enemy_get_sense_scale(void *);
extern int enemy_notices_flashlight(Character *, float);
extern void enemy_set_update_callback(void *, void (*)(void *));
extern int enemy_test_shared_flags(int);
extern void enemy_set_shared_flag_6(Context *);
extern void enemy_clear_shared_flag_6(void *);
extern float enemy_get_down_time(Body *actor, float value);
extern int enemy_get_heard_sound(Vector *, float *);
extern void aid_update_initial_animation(unsigned char *p);
extern void aid_update_corpse_animation(Object *p);
extern void aid_update_v0_low(Object_230e80 *object);
extern void aid_update_v0_mid(Object_230e80 *object);
extern void aid_update_v0_high(Object_230e80 *object);
extern void aid_update_v1_low(Object_230e80 *object);
extern void aid_update_v1_mid(Object_230e80 *object);
extern void aid_update_v1_high(Object_230e80 *object);
extern void aid_update_corpse(Context *a0);
extern void aid_update_v4_low(Object_230e80 *object);
extern void aid_update_v4_mid(Object_230e80 *object);
extern void aid_update_v4_high(Object_230e80 *object);
extern void aid_update_v2_low(char *p);
extern void aid_update_v2_mid(char *p);
extern void aid_update_v2_high(char *p);
extern void aid_update_hit_tint(void *);
extern void aid_update_timers(Obj_2316b0 *o);
extern void aid_update_alert(Object_231790 *object);
static void aid_set_alert(Context *context);
extern void aid_lower_alert(Controller *p);
static void aid_set_alert_hurt(Controller *p);
extern void aid_handle_damage(Controller *ctrl);
extern void aid_apply_damage(Obj_2333c0 *a0);
extern int aid_check_death(Entity_233430 *entity, unsigned short id);
static int aid_check_knockdown(Controller *p);
extern int aid_check_stagger(State *state);
extern void aid_release_shared_flags(Controller *p);
extern void aid_stop_movement(struct S_2335f0 *p, Vector *unused2, float unused3);
extern void aid_apply_knockback(Character *actor, Input *input, float scale);
extern void aid_set_variant_hit_flash(Controller *state, float amount);
extern void aid_add_variant_hit_flash(Controller *state, float amount);
static void aid_update_height(Context *state);
extern void aid_update_collision(Entity_233770 *p);
extern void aid_snap_to_ground_alt(float *);
extern int aid_notice_target(Vector *output, Actor2 *actor, float angle, float range);
extern void aid_action_idle(Obj_234d60 *a0);
extern void aid_update_wander(Actor_234e40 *actor);
extern void aid_action_wander(Context *context);
extern void aid_action_wander_v12(Context *context);
extern void aid_update_pursue(Actor_235790 *actor);
extern void aid_action_pursue(Context *context);
extern void aid_action_pursue_v12(Context *context);
extern void aid_action_attack_short(Actor2 *a0);
extern void aid_action_attack_short_v12(Context_236540 *context);
extern void aid_queue_long_attack(Object_236780 *object);
extern void aid_action_attack_long(Actor2 *a0);
extern void aid_action_attack_long_v12(Context_236990 *context);
extern void aid_action_attack(S236c40 *a0);
extern void aid_queue_double_attack(Object_236780 *object);
extern void aid_action_attack_double(Obj_236e40 *a0);
extern void aid_action_flinch(Context *object);
extern void aid_action_flinch_repeat(Context *object);
extern void aid_action_flinch_shotgun_front(Context *object);
extern void aid_action_flinch_shotgun_back(Context *object);
extern void aid_action_flinch_side_plus(Context *object);
extern void aid_action_flinch_side_minus(Context *object);
extern void aid_action_flinch_heavy(Context *object);
extern void aid_action_fall(Context *object);
extern void aid_action_fall_shotgun_front(Context *object);
extern void aid_action_fall_shotgun_back(Context *object);
extern void aid_action_lie_1(Entity2 *p);
extern void aid_action_lie_2(Entity2 *p);
extern float aid_get_lying_move_angle(const Pose_237e00 *pose);
extern int aid_is_path_ahead_blocked(Pose_237ed0 *pose);
extern void aid_action_get_up_1(Obj2 *a0);
extern void aid_action_get_up_2(Obj2 *a0);
extern void aid_action_lying_hit_1(Entity2 *p);
extern void aid_action_lying_hit_1_repeat(Context *object);
extern void aid_action_lying_hit_2(Entity2 *p);
extern void aid_action_lying_hit_2_repeat(Context *object);
extern void aid_action_die(Entity_238780 *p);
extern void aid_action_dying_hit_1(Context *object);
extern void aid_action_dying_hit_1_repeat(Obj3 *a0);
extern void aid_action_dying_hit_2(Obj3 *a0);
extern void aid_action_dying_hit_2_repeat(Obj3 *a0);
extern void aid_action_dead(Actor_238c00 *p);
extern void aid_action_start_v4(Object_238c70 *object);
extern int aid_approach_speed(float *p,float goal,float speed);
extern void aid_apply_velocity(Context *object);
extern void aid_play_animation(char *p,int id,int loop);
extern void aid_update_footstep_sound(Obj_238f10 *a0);
extern void aid_play_attack_sound(char *arg0, float *position, float volume);
extern void aid_update_loop_sound(Obj *obj);
extern void effect_request_hit_impact(Damage *,Vector *,int);
extern void effect_request_blood_pool(void *,void *,int);
extern Entry enemy_animation_table[];
extern const unsigned char aid_initial_animation_clip[];
extern const unsigned char aid_first_pose_corpse_animation_clip[];
extern const Vector aid_attack_source_axis;

static void aid_set_alert(Context *context)
{
    if (context->alert_level != 2) {
        context->alert_level = 1;
        context->cooldown = 0;
    }
}

static inline int sweep(float radius, const float *scale, float angle, float increment,
                        Vector *hit, Motion_234e40 *motion, const Vector *start, const Vector *end)
{
    return enemy_find_detour_by_angle((Vector *)hit, (Motion_235790 *)motion, (const Vector *)start, (const Vector *)end, angle, increment, radius * *scale);
}

void aid_update_wander(Actor_234e40 *actor)
{
    extern int aid_approach_speed(Motion_234e40 *, float, float);
    Motion_234e40 *motion = actor->character;
    Vector difference, hit, start, end;
    float yaw, side, angle;

    switch (actor->action_step) {
    case 0:
        if (actor->current_animation != 0x13d7) {
            aid_play_animation((char *)actor, 0x13d7, 1);
            actor->seekState = 0;
            actor->seekResult = 0;
        }
        actor->phase_timer = 0.0f;
        ++actor->action_step;
    case 1:
        aid_approach_speed(motion, 600.0f, 500.0f);
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 150.0f;
        if ((actor->phase_timer += frame_get_seconds()) >= 5.0f) {
            float radius;
            if ((math_random_int() >> 10) & 1)
                side = math_wrap_angle(1.5707964f + motion->yaw);
            else
                side = math_wrap_angle(motion->yaw - 1.5707964f);
            math_heading_to_scaled_vector((Vector *)&end, side, 3000.0f * actor->sight_scale);
            sh3_vu_add4(&end, &start, &end);
            if (sweep(radius = 3000.0f, &actor->sight_scale, 0.31415927f, 0.15707964f,
                      &hit, motion, &start, &end)) {
                sh3_copy_quad(&end, &hit);
                enemy_offset_target_from_walls(&hit, motion, &start, &end, 310.0f);
                sh3_vec_direction(&start, &hit, &difference);
                actor->target_yaw = yaw = math_vector_heading((Vector *)&difference);
                if (!enemy_turn_toward_angle(&yaw, motion->yaw, yaw, 3.0f * frame_get_seconds()))
                    actor->action_step = 2;
                motion->yaw = yaw;
            }
            actor->phase_timer = 0.0f;
        } else {
            math_heading_to_scaled_vector((Vector *)&end, motion->yaw, 3000.0f * actor->sight_scale);
            sh3_vu_add4(&end, &start, &end);
            switch (enemy_find_detour_along_wall(&hit, motion, &start, &end, 500.0f, 3000.0f * actor->sight_scale)) {
            case 0:
                actor->phase_timer = 0.0f;
                actor->target_yaw = math_wrap_angle(motion->yaw + 3.1415927f * (0.9f + 0.2f * math_random_float()));
                enemy_turn_toward_angle(&yaw, motion->yaw, actor->target_yaw, 3.0f * frame_get_seconds());
                motion->yaw = yaw;
                actor->action_step = 2;
                break;
            case 1:
                sh3_copy_quad(&actor->target_position, &hit);
                actor->target_position.v[1] = motion->position.v[1];
                actor->action_step = 3;
                break;
            case 2:
                sh3_vec_direction(&start, &hit, &difference);
                actor->target_yaw = yaw = math_vector_heading((Vector *)&difference);
                enemy_turn_toward_angle(&yaw, motion->yaw, yaw, 3.0f * frame_get_seconds());
                motion->yaw = yaw;
                break;
            }
        }
        break;
    case 2:
        aid_approach_speed(motion, 30.0f, 1000.0f);
        if (enemy_turn_toward_angle(&yaw, motion->yaw, actor->target_yaw, 3.0f * frame_get_seconds()))
            actor->action_step = 1;
        motion->yaw = yaw;
        break;
    case 3:
        aid_approach_speed(motion, 600.0f, 500.0f);
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 150.0f;
        sh3_copy_quad(&end, &actor->target_position);
        end.v[1] -= 150.0f;
        switch (sweep(3000.0f, &actor->sight_scale, angle = 0.31415927f, 0.15707964f, &hit, motion, &start, &end)) {
        case 0:
            actor->phase_timer = 0.0f;
            actor->target_yaw = math_wrap_angle(motion->yaw + 3.1415927f * (0.9f + 0.2f * math_random_float()));
            enemy_turn_toward_angle(&yaw, motion->yaw, actor->target_yaw, 3.0f * frame_get_seconds());
            motion->yaw = yaw;
            actor->action_step = 2;
            break;
        case 1:
            sh3_vec_direction(&start, &hit, &difference);
            side = math_vector_heading((Vector *)&difference);
            enemy_turn_toward_angle(&yaw, motion->yaw, side, 3.0f * frame_get_seconds());
            motion->yaw = yaw;
            break;
        case 2:
            sh3_vec_direction(&start, &hit, &difference);
            actor->target_yaw = math_vector_heading((Vector *)&difference);
            enemy_turn_toward_angle(&yaw, motion->yaw, actor->target_yaw, 3.0f * frame_get_seconds());
            motion->yaw = yaw;
            if (sh3_distance3(motion->position.v, actor->target_position.v) <= 500.0f)
                actor->action_step = 1;
            break;
        }
        break;
    }
}

static void aid_update_height(Context *state)
{
    Vector position;
    Joint *joint = state->character->first_joint;
    sh3_copy_quad(&position, joint->next->next->next->next->next->next->world.row[3].v);
    state->height = 25.0f - position.v[1];
}

void aid_action_wander(Context *context)
{
    extern void enemy_set_action(Context *, int);
    Body *body;
    Vector target;

    aid_update_alert((Object_231790 *)context);
    body = context->character;
    aid_update_wander((Actor_234e40 *)context);
    body->move_angle = body->angle;
    aid_apply_velocity((Context *)context);
    aid_sync_animation_to_speed((char *)body);
    aid_update_footstep_sound((Obj_238f10 *)context);
    if (context->attack_cooldown <= 0.0f && !enemy_test_shared_flags(214)) {
        if (enemy_test_shared_flags(8)) {
            if (aid_can_attack_player_far((unsigned char *)body)) {
                enemy_set_action(context, 5);
                enemy_set_shared_flag_6(context);
                aid_set_alert(context);
                aid_update_height((Context *)context);
                aid_update_collision((Entity_233770 *)context);
                return;
            }
        } else if (aid_can_attack_player((unsigned char *)body)) {
            enemy_set_action(context, 3);
            aid_set_alert(context);
            aid_update_height((Context *)context);
            aid_update_collision((Entity_233770 *)context);
            return;
        }
    }
    if (aid_notice_target((Vector *)&target, (Actor2 *)context, 1.2566371f, 5000.0f)) {
        enemy_set_action(context, 2);
        aid_set_alert(context);
        sh3_copy_quad(&context->target_position, &target);
    }
    aid_update_height((Context *)context);
    aid_update_collision((Entity_233770 *)context);
}

void aid_action_wander_v12(Context *context)
{
    extern void enemy_set_action(Context *, int);
    Body *body;
    Vector target;
    float angle;

    aid_update_alert((Object_231790 *)context);
    body = context->character;
    aid_update_wander((Actor_234e40 *)context);
    body->move_angle = body->angle;
    aid_apply_velocity((Context *)context);
    aid_sync_animation_to_speed((char *)body);
    aid_update_footstep_sound((Obj_238f10 *)context);
    if (context->attack_cooldown <= 0.0f && !enemy_test_shared_flags(214)) {
        if (enemy_test_shared_flags(8)) {
            if (aid_can_attack_player_far((unsigned char *)body)) {
                enemy_set_action(context, 5);
                enemy_set_shared_flag_6(context);
                aid_set_alert(context);
                aid_update_height((Context *)context);
                aid_update_collision((Entity_233770 *)context);
                return;
            }
        } else if (aid_can_attack_player_close((const Character *)body)) {
            enemy_set_action(context, 6);
            aid_set_alert(context);
            aid_update_height((Context *)context);
            aid_update_collision((Entity_233770 *)context);
            return;
        } else if (aid_can_attack_player((unsigned char *)body)) {
            enemy_set_action(context, 3);
            aid_set_alert(context);
            aid_update_height((Context *)context);
            aid_update_collision((Entity_233770 *)context);
            return;
        }
    }
    if (aid_notice_target((Vector *)&target, (Actor2 *)context, angle = 1.2566371f, 5000.0f)) {
        enemy_set_action(context, 2);
        aid_set_alert(context);
        sh3_copy_quad(&context->target_position, &target);
    }
    aid_update_height((Context *)context);
    aid_update_collision((Entity_233770 *)context);
}

void aid_action_pursue_v12(Context *context)
{
    extern void enemy_set_action(Context *, int);
    Body *body = context->character;
    Vector target;

    aid_update_pursue((Actor_235790 *)context);
    body->move_angle = body->angle;
    aid_apply_velocity((Context *)context);
    aid_sync_animation_to_speed((char *)body);
    aid_update_footstep_sound((Obj_238f10 *)context);

    if (context->attack_cooldown <= 0.0f) {
        if (!enemy_test_shared_flags(214)) {
            if (enemy_test_shared_flags(8)) {
                if (aid_can_attack_player_far((unsigned char *)body)) {
                    enemy_set_action(context, 5);
                    enemy_set_shared_flag_6(context);
                    aid_set_alert(context);
                    aid_update_height((Context *)context);
                    aid_update_collision((Entity_233770 *)context);
                    return;
                }
            } else if (aid_can_attack_player_close((const Character *)body)) {
                enemy_set_action(context, 6);
                aid_set_alert(context);
                aid_update_height((Context *)context);
                aid_update_collision((Entity_233770 *)context);
                return;
            } else if (aid_can_attack_player((unsigned char *)body)) {
                if (math_random_float() > 0.3f)
                    enemy_set_action(context, 3);
                else
                    enemy_set_action(context, 4);
                aid_set_alert(context);
                aid_update_height((Context *)context);
                aid_update_collision((Entity_233770 *)context);
                return;
            }
        } else if (aid_can_see_player_near((unsigned char *)body)) {
            enemy_set_action(context, 0);
            aid_set_alert(context);
            player_get_position(&context->target_position);
            aid_update_height((Context *)context);
            aid_update_collision((Entity_233770 *)context);
            return;
        }
    }

    if (aid_notice_target((Vector *)&target, (Actor2 *)context, 1.2566371f, 5000.0f)) {
        if (!(sh3_distance3(target.v, context->target_position.v) < 500.0f)) {
            enemy_set_action(context, 2);
            sh3_copy_quad(&context->target_position, &target);
        }
    }
    aid_update_height((Context *)context);
    aid_update_collision((Entity_233770 *)context);
}

static inline void update_motion(float speed, float maximum, Motion_235790 *motion)
{
    extern int aid_approach_speed(Motion_235790 *, float, float);
    aid_approach_speed(motion, speed, maximum);
}
static inline int check_path(float radius, const float *scale, float broad, float narrow,
    Vector *result, Motion_235790 *motion, const Vector *ground, const Vector *end)
{
    return enemy_find_detour_by_angle(result, motion, ground, end, broad, narrow, radius * *scale);
}
void aid_update_pursue(Actor_235790 *actor)
{
    extern int aid_approach_speed(Motion_235790 *, float, float);
    extern void enemy_set_action(Actor_235790 *, int);
    extern float math_vector_heading(const Vector *);
    Motion_235790 *motion = actor->character;
    Vector delta, result, ground, end;

    switch (actor->action_step) {
    case 0:
        if (actor->current_animation != 0x13d7) {
            aid_play_animation((char *)actor, 0x13d7, 1);
            actor->seekState = 0;
            actor->seekResult = 0;
        }
        actor->phase_timer = 0.0f;
        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= 150.0f;
        ground.v[3] = 1.0f;
        sh3_copy_quad(&end, &actor->target_position);
        end.v[1] -= 150.0f;
        end.v[3] = 1.0f;
        if (enemy_find_detour_eight_way(&result, motion, &ground, &end, 3000.0f * actor->sight_scale)) {
            result.v[1] += 150.0f;
            sh3_copy_quad(&actor->destination, &result);
            ++actor->action_step;
        } else {
            enemy_set_action(actor, 1);
            return;
        }
        /* fall through */
    case 1: {
        float target, speed, limit;
        update_motion(speed = 800.0f, limit = 700.0f, motion);
        actor->phase_timer += frame_get_seconds();
        if (!(actor->phase_timer < 3.0f)) {
            actor->phase_timer = 0.0f;
            actor->action_step = 2;
        }
        sh3_vec_direction(&motion->position, &actor->destination, &delta);
        target = math_vector_heading(&delta);
        if (enemy_turn_toward_angle(&motion->yaw, motion->yaw, target, 4.5f * frame_get_seconds()))
            actor->phase_timer = 0.0f;

        if (sh3_spatial_distance(actor->target_position.v, motion->position.v) <= 500.0f) {
            enemy_set_action(actor, 1);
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
            if (enemy_find_detour_eight_way(&result, motion, &ground, &end, 3000.0f * actor->sight_scale)) {
                result.v[1] += 150.0f;
                sh3_vec_direction(&motion->position, &result, &delta);
                angle = math_wrap_angle(motion->yaw - math_vector_heading(&delta));
                if (!(angle < -0.7853982f) && angle <= 0.7853982f) {
                    enemy_set_action(actor, 1);
                    break;
                }
                sh3_copy_quad(&actor->destination, &result);
            } else {
                enemy_set_action(actor, 1);
            }
        } else {
            register float broad, narrow, radius;
            sh3_copy_quad(&end, &actor->destination);
            broad = 0.7853982f;
            end.v[1] -= 150.0f;
            end.v[3] = 1.0f;
            narrow = 0.3926991f;
            radius = 3000.0f;
            if (enemy_find_detour_by_angle(&result, motion, &ground, &end, broad, narrow, radius * actor->sight_scale)) {
                result.v[1] += 150.0f;
                sh3_copy_quad(&actor->destination, &result);
            } else {
                enemy_set_action(actor, 1);
            }
        }
        break;
    }
    case 2: {
        float target;
        register float cap;
        register float speed;
        cap = 700.0f;
        update_motion(speed = 400.0f, cap, motion);
        sh3_vec_direction(&motion->position, &actor->destination, &delta);
        target = math_vector_heading(&delta);
        if (enemy_turn_toward_angle(&motion->yaw, motion->yaw, target, 4.5f * frame_get_seconds()))
            actor->action_step = 1;

        if (sh3_spatial_distance(actor->target_position.v, motion->position.v) <= 500.0f) {
            enemy_set_action(actor, 1);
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
            if (enemy_find_detour_eight_way(&result, motion, &ground, &end, 3000.0f * actor->sight_scale)) {
                result.v[1] += 150.0f;
                sh3_vec_direction(&motion->position, &result, &delta);
                angle = math_wrap_angle(motion->yaw - math_vector_heading(&delta));
                if (!(angle < -0.7853982f) && angle <= 0.7853982f) {
                    enemy_set_action(actor, 1);
                    break;
                }
                sh3_copy_quad(&actor->destination, &result);
                actor->action_step = 1;
            } else {
                enemy_set_action(actor, 1);
            }
        } else {
            register float narrow;
            register float radius;
            register float broad;
            sh3_copy_quad(&end, &actor->destination);
            broad = 0.7853982f;
            end.v[1] -= 150.0f;
            end.v[3] = 1.0f;
            if (check_path(radius = 3000.0f, &actor->sight_scale, broad, narrow = 0.3926991f, &result, motion, &ground, &end)) {
                result.v[1] += 150.0f;
                sh3_copy_quad(&actor->destination, &result);
                actor->action_step = 1;
            } else {
                enemy_set_action(actor, 1);
            }
        }
        break;
    }
    }
}

void aid_action_lie_1(Entity2 *p)
{
    extern int aid_approach_speed(void *,float,float);
    extern void enemy_set_action(Entity2 *,int);
    extern void enemy_set_state(Entity2 *,int);
    float *a=p->character;
    float delta,timer;
    switch(p->action_step){
    case 0:
        aid_play_animation((char *)p,5076,1);
        enemy_set_flags(a,8);
        ++p->action_step;
    case 1:
        aid_approach_speed(a,50.0f,30.0f);
        a[0x110/4]=aid_get_lying_move_angle((const Pose_237e00 *)a);
        delta=frame_get_seconds();
        timer=p->down_timer-delta;
        p->down_timer=timer;
        if(timer<=0.0f){
            enemy_set_action(p,19);
            enemy_set_state(p,0xc);
            p->down_timer=0.0f;
            enemy_clear_flags(a,8);
            aid_start_loop_sound((unsigned short *)p);
        }
        break;
    }
    if(aid_is_path_ahead_blocked((Pose_237ed0 *)a)) a[0x104/4]=0.0f;
    else aid_apply_velocity((Context *)p);
    aid_update_height((Context *)p);
    aid_update_collision((Entity_233770 *)p);
}

void aid_action_lie_2(Entity2 *p)
{
    extern int aid_approach_speed(void *,float,float);
    extern void enemy_set_action(Entity2 *,int);
    extern void enemy_set_state(Entity2 *,int);
    float *a=p->character;
    float delta,timer;
    switch(p->action_step){
    case 0:
        aid_play_animation((char *)p,5075,1);
        enemy_set_flags(a,8);
        ++p->action_step;
    case 1:
        aid_approach_speed(a,50.0f,30.0f);
        a[0x110/4]=aid_get_lying_move_angle((const Pose_237e00 *)a);
        delta=frame_get_seconds();
        timer=p->down_timer-delta;
        p->down_timer=timer;
        if(timer<=0.0f){
            enemy_set_action(p,20);
            enemy_set_state(p,0xc);
            p->down_timer=0.0f;
            enemy_clear_flags(a,8);
            aid_start_loop_sound((unsigned short *)p);
        }
        break;
    }
    if(aid_is_path_ahead_blocked((Pose_237ed0 *)a)) a[0x104/4]=0.0f;
    else aid_apply_velocity((Context *)p);
    aid_update_height((Context *)p);
    aid_update_collision((Entity_233770 *)p);
}

void aid_init(void *object)
{
    extern void enemy_set_action(void *, int);
    extern void aid_update_v0_low(void *);
    extern void aid_update_v0_mid(void *);
    extern void aid_update_v0_high(void *);
    extern void aid_update_v1_low(void *);
    extern void aid_update_v1_mid(void *);
    extern void aid_update_v1_high(void *);
    extern void aid_update_v2_low(void *);
    extern void aid_update_v2_mid(void *);
    extern void aid_update_v2_high(void *);
    extern void aid_update_v4_low(void *);
    extern void aid_update_v4_mid(void *);
    extern void aid_update_v4_high(void *);
    extern void aid_update_corpse(void *);
    extern void aid_update_corpse_animation(void *);
    extern void aid_update_initial_animation(void *);
    void *actor = FIELD(object, 4, void *);
    switch (FIELD(actor, 0xc4, int)) {
    case 0:
        switch (game_data_get_action_level()) {
        case 0:
        case 1:
            enemy_set_update_callback(object, aid_update_v0_low);
            F(actor, 0x19c) = F(actor, 0x1a0) = 1200.0f + 100.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 100.0f;
            F(object, 0xac) = 25.0f;
            F(object, 0x94) = 0.0f;
            break;
        case 2:
            enemy_set_update_callback(object, aid_update_v0_mid);
            F(actor, 0x19c) = F(actor, 0x1a0) = 1400.0f + 100.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 130.0f;
            F(object, 0xac) = 30.0f;
            F(object, 0x94) = 0.0f;
            break;
        case 3:
            enemy_set_update_callback(object, aid_update_v0_high);
            F(actor, 0x19c) = F(actor, 0x1a0) = 1600.0f + 100.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 150.0f;
            F(object, 0xac) = 35.0f;
            F(object, 0x94) = 0.0f;
            break;
        default:
            enemy_set_update_callback(object, aid_update_v0_high);
            F(actor, 0x19c) = F(actor, 0x1a0) = 1600.0f + 100.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 150.0f;
            F(object, 0xac) = 35.0f;
            F(object, 0x94) = 0.0f;
            break;
        }
        F(actor, 0x1a8) = 1.0f;
        enemy_set_action(object, 0);
        F(object, 0x150) = 10.0f;
        F(object, 0xa0) = 0;
        F(object, 0xa8) = 0;
        H(object, 0x92) = 0;
        character_set_update_callback(actor, aid_update_initial_animation);
        aid_clear_alert((unsigned char *)object);
        aid_start_loop_sound((unsigned short *)object);
        break;
    case 1:
        switch (game_data_get_action_level()) {
        case 0:
        case 1:
            enemy_set_update_callback(object, aid_update_v1_low);
            F(actor, 0x19c) = F(actor, 0x1a0) = 1400.0f + 120.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 100.0f;
            F(object, 0xac) = 25.0f;
            F(object, 0x94) = 0.0f;
            break;
        case 2:
            enemy_set_update_callback(object, aid_update_v1_mid);
            F(actor, 0x19c) = F(actor, 0x1a0) = 1700.0f + 120.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 130.0f;
            F(object, 0xac) = 30.0f;
            F(object, 0x94) = 0.0f;
            break;
        case 3:
            enemy_set_update_callback(object, aid_update_v1_high);
            F(actor, 0x19c) = F(actor, 0x1a0) = 2000.0f + 120.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 150.0f;
            F(object, 0xac) = 35.0f;
            F(object, 0x94) = 0.0f;
            break;
        default:
            enemy_set_update_callback(object, aid_update_v1_high);
            F(actor, 0x19c) = F(actor, 0x1a0) = 2000.0f + 120.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 150.0f;
            F(object, 0xac) = 35.0f;
            F(object, 0x94) = 0.0f;
            break;
        }
        F(actor, 0x1a8) = 1.2f;
        enemy_set_action(object, 0);
        F(object, 0x150) = 10.0f;
        F(object, 0xa0) = 0;
        F(object, 0xa8) = 0;
        H(object, 0x92) = 0;
        character_set_update_callback(actor, aid_update_initial_animation);
        aid_clear_alert((unsigned char *)object);
        aid_start_loop_sound((unsigned short *)object);
        break;
    case 2:
        switch (game_data_get_action_level()) {
        case 0:
        case 1:
            enemy_set_update_callback(object, aid_update_v2_low);
            F(actor, 0x19c) = F(actor, 0x1a0) = 1800.0f + 200.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 100.0f;
            F(object, 0xac) = 25.0f;
            F(object, 0x94) = 0.5f;
            break;
        case 2:
            enemy_set_update_callback(object, aid_update_v2_mid);
            F(actor, 0x19c) = F(actor, 0x1a0) = 2200.0f + 200.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 130.0f;
            F(object, 0xac) = 30.0f;
            F(object, 0x94) = 1.0f;
            break;
        case 3:
            enemy_set_update_callback(object, aid_update_v2_high);
            F(actor, 0x19c) = F(actor, 0x1a0) = 2600.0f + 200.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 150.0f;
            F(object, 0xac) = 35.0f;
            F(object, 0x94) = 2.0f;
            break;
        default:
            enemy_set_update_callback(object, aid_update_v2_high);
            F(actor, 0x19c) = F(actor, 0x1a0) = 2600.0f + 200.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 150.0f;
            F(object, 0xac) = 35.0f;
            F(object, 0x94) = 2.0f;
            break;
        }
        F(actor, 0x1a8) = 1.5f;
        enemy_set_action(object, 0);
        F(object, 0x150) = 10.0f;
        F(object, 0xa0) = 0;
        F(object, 0xa8) = 0;
        F(object, 0xb0) = 0;
        F(object, 0xb4) = 0;
        H(object, 0xb8) = 0;
        H(object, 0x92) = 0;
        character_set_update_callback(actor, aid_update_initial_animation);
        aid_clear_alert((unsigned char *)object);
        aid_start_loop_sound((unsigned short *)object);
        break;
    case 3:
        enemy_set_update_callback(object, aid_update_corpse);
        enemy_set_action(object, 30);
        F(actor, 0x19c) = 0;
        F(actor, 0x1a0) = 1400.0f;
        F(object, 0x150) = 0;
        character_set_update_callback(actor, aid_update_corpse_animation);
        break;
    case 4:
        switch (game_data_get_action_level()) {
        case 0:
        case 1:
            enemy_set_update_callback(object, aid_update_v4_low);
            F(actor, 0x19c) = F(actor, 0x1a0) = 1200.0f;
            F(object, 0xa4) = 100.0f;
            F(object, 0xac) = 25.0f;
            F(object, 0x94) = 0.0f;
            break;
        case 2:
            enemy_set_update_callback(object, aid_update_v4_mid);
            F(actor, 0x19c) = F(actor, 0x1a0) = 1400.0f;
            F(object, 0xa4) = 130.0f;
            F(object, 0xac) = 30.0f;
            F(object, 0x94) = 0.0f;
            break;
        case 3:
            enemy_set_update_callback(object, aid_update_v4_high);
            F(actor, 0x19c) = F(actor, 0x1a0) = 1600.0f;
            F(object, 0xa4) = 150.0f;
            F(object, 0xac) = 35.0f;
            F(object, 0x94) = 0.0f;
            break;
        default:
            enemy_set_update_callback(object, aid_update_v4_high);
            F(actor, 0x19c) = F(actor, 0x1a0) = 1600.0f;
            F(object, 0xa4) = 150.0f;
            F(object, 0xac) = 35.0f;
            F(object, 0x94) = 0.0f;
            break;
        }
        F(actor, 0x1a8) = 1.0f;
        enemy_set_action(object, 31);
        F(object, 0x150) = 10.0f;
        F(object, 0xa0) = 0;
        F(object, 0xa8) = 0;
        character_set_update_callback(actor, aid_update_initial_animation);
        aid_clear_alert((unsigned char *)object);
        aid_start_loop_sound((unsigned short *)object);
        break;
    default:
        enemy_set_update_callback(object, aid_update_v0_mid);
        F(actor, 0x19c) = F(actor, 0x1a0) = 1400.0f + 100.0f * (frame_get_seconds() - 0.5f);
        F(actor, 0x1a8) = 1.0f;
        F(object, 0x150) = 10.0f;
        F(object, 0xa4) = 130.0f;
        F(object, 0xac) = 30.0f;
        F(object, 0xa0) = 0;
        F(object, 0xa8) = 0;
        F(object, 0x94) = 0;
        H(object, 0x92) = 0;
        enemy_set_action(object, 0);
        character_set_update_callback(actor, aid_update_initial_animation);
        aid_clear_alert((unsigned char *)object);
        aid_start_loop_sound((unsigned short *)object);
        break;
    }
    F(actor, 0x104) = 0;
    F(actor, 0x110) = F(actor, 0x34);
}

void aid_restore_dead(char *p)
{
    extern void enemy_set_action(void *,int);
    extern void enemy_set_state(void *,int);
    char *a=*(char **)(p+4);
    /* The comparison form is inferred from ordered branch and register use. */
    float threshold;
    if(*(float *)(a+0x19c)<=(threshold=0.0f)){
        if(!aid_get_animation_lie_side(*(unsigned short *)(a+0x10))){
            enemy_set_action(p,0x1e);
            *(int *)(p+0x150)=0;
            enemy_set_flags(a,2);
            enemy_set_state(p,0x14);
            *(short *)(p+0x6c)=5;
            *(short *)(p+0x90)=1;
        } else {
            enemy_set_action(p,0x1e);
            *(int *)(p+0x150)=0;
            enemy_set_flags(a,2);
            enemy_set_state(p,0x15);
            *(short *)(p+0x6c)=5;
            *(short *)(p+0x90)=1;
        }
    }
}

/* SH3_RODATA 0x003c4b90 */
/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */

int aid_get_animation_lie_side(int arg0)
{
    int iVar1;

    switch(arg0) {
    case 0x13ce:
    case 0x13cf:
    case 0x13d0:
    case 0x13d1:
    case 0x13d2:
    case 0x13d3:
    case 0x13d5:
    case 0x13d9:
    case 0x13da:
    case 0x13dd:
    case 0x13e1:
        iVar1 = 1;
        break;
    case 0x13cd:
    case 0x13d4:
    case 0x13d6:
    case 0x13d8:
    case 0x13dc:
    case 0x13e0:
        iVar1 = 0;
        break;
    default:
        iVar1 = 1;
    }
    return iVar1;
}

#define true 1
#define false 0
void aid_resume_loop_sound(u8 *a0) {
    u16 v = *(u16 *)(a0 + 0x6c);
    if (v == 2) {
        *(u16 *)(a0 + 0x6c) = 1;
    } else if (v == 4) {
        *(u16 *)(a0 + 0x6c) = 3;
    }
}
#undef true
#undef false

void aid_suspend_loop_sound(char *p)
{
    char *t=p+0;
    int first, second;
    if (*(int *)(*(char **)(p+4)+0xc4)==2) { first=0x42f0; second=0x42ec; }
    else { first=0x426e; second=0x426a; }
    if (*(unsigned short *)(p+108)==2) sound_se_stop(first,*(int *)(t+136));
    else if (*(unsigned short *)(p+108)==4) sound_se_stop(second,*(int *)(t+136));
}

/* SH3_RODATA 0x003c4bf0 */
void aid_get_attack_source(Vector *origin, Vector *direction, const Motion *motion, int attachment)
{
    Vector point, tip, delta;
    Matrix world, jointMatrix;
    Vector reference;
    int depth;
    int i;
    JointView *joint;

    reference = aid_attack_source_axis;
    sh3_copy_matrix4(&world, &motion->world_matrix);
    joint = motion->first_joint;
    /* Depth is defined for the attachment IDs used by the original dispatch. */
    switch (attachment) {
    case 83:
    case 84:
    case 88:
        depth = 15;
        break;
    case 87:
        depth = 17;
        break;
    case 85:
    case 89:
        depth = 14;
        break;
    case 86:
        depth = 16;
        break;
    }
    for (i = 0; i < depth; ++i)
        joint = joint->next;

    sh3_copy_matrix4(&jointMatrix, &joint->transform);
    sh3_copy_quad(&point, &joint->transform.row[3]);
    jointMatrix.row[3].v[3] = 1.0f;
    jointMatrix.row[3].v[2] = 0.0f;
    jointMatrix.row[3].v[1] = 0.0f;
    jointMatrix.row[3].v[0] = 0.0f;
    sceVu0ApplyMatrix(&point, &world, &point);
    sh3_copy_quad(origin, &point);
    sceVu0ApplyMatrix(&tip, &jointMatrix, &reference);
    tip.v[0] += joint->transform.row[3].v[0];
    tip.v[1] += joint->transform.row[3].v[1];
    tip.v[2] += joint->transform.row[3].v[2];
    tip.v[3] = joint->transform.row[3].v[3];
    sceVu0ApplyMatrix(&tip, &world, &tip);
    sh3_vec_direction(&point, &tip, &delta);
    sh3_vu_normalize3(direction, &delta);
}

void aid_update_initial_animation(unsigned char *p)
{
    extern const unsigned char aid_second_pose_corpse_animation_clip[];
    const void *animation;
    switch (*(int *)(p+8)) {
    case 0:
        if (*(unsigned *)(p+0x1c0) & 0x2000) {
            if (*(float *)(p+0x19c) <= 0.0f) {
                if (aid_get_animation_lie_side(*(unsigned short *)(p+0x10)) == 0) {
                    animation = aid_first_pose_corpse_animation_clip;
                    character_start_animation(p,0,0,animation,character_get_animation_data(p));
                    character_set_animation_frame(p,0x13);
                } else {
                    animation = aid_second_pose_corpse_animation_clip;
                    character_start_animation(p,0,0,animation,character_get_animation_data(p));
                    character_set_animation_frame(p,0x13);
                }
            } else {
                animation = aid_initial_animation_clip;
                character_start_animation(p,0,0,animation,character_get_animation_data(p));
            }
            ++*(int *)(p+8);
        }
        break;
    case 1:
        break;
    }
}

void aid_update_corpse_animation(Object *p)
{
    extern const char aid_second_pose_corpse_animation_clip[];
    extern void character_start_animation(Object *, int, int, const char *, void *);
    extern void character_set_animation_frame(Object *, int);
    switch (p->update_step) {
    case 0:
        if (p->status_flags & 0x2000) {
            character_start_animation(p, 0, 0, aid_second_pose_corpse_animation_clip, character_get_animation_data(p));
            character_set_animation_frame(p, 19);
            ++p->update_step;
        }
        break;
    case 1:
        break;
    }
}

void aid_update_v0_low(Object_230e80 *object)
{
    enemy_save_previous_transform(object->inner);
    aid_update_sense_scale((char *)object);
    aid_update_timers((Obj_2316b0 *)object);
    aid_handle_damage((Controller *)object);
    aid_run_action_v0_low((void *)object);
    aid_update_center_point((Character *)object->inner, 0.75f * object->factor);
    aid_update_loop_sound((Obj *)object);
}

void aid_update_v0_mid(Object_230e80 *object)
{
    enemy_save_previous_transform(object->inner);
    aid_update_sense_scale((char *)object);
    aid_update_timers((Obj_2316b0 *)object);
    aid_handle_damage((Controller *)object);
    aid_run_action_v0_mid((void *)object);
    aid_update_center_point((Character *)object->inner, 0.75f * object->factor);
    aid_update_loop_sound((Obj *)object);
}

void aid_update_v0_high(Object_230e80 *object)
{
    enemy_save_previous_transform(object->inner);
    aid_update_sense_scale((char *)object);
    aid_update_timers((Obj_2316b0 *)object);
    aid_handle_damage((Controller *)object);
    aid_run_action_v0_high((void *)object);
    aid_update_center_point((Character *)object->inner, 0.75f * object->factor);
    aid_update_loop_sound((Obj *)object);
}

void aid_update_v1_low(Object_230e80 *object)
{
    enemy_save_previous_transform(object->inner);
    aid_update_sense_scale((char *)object);
    aid_update_timers((Obj_2316b0 *)object);
    aid_handle_damage((Controller *)object);
    aid_run_action_v12_low((void *)object);
    aid_update_center_point((Character *)object->inner, 0.75f * object->factor);
    aid_update_loop_sound((Obj *)object);
}

void aid_update_v1_mid(Object_230e80 *object)
{
    enemy_save_previous_transform(object->inner);
    aid_update_sense_scale((char *)object);
    aid_update_timers((Obj_2316b0 *)object);
    aid_handle_damage((Controller *)object);
    aid_run_action_v12_mid((void *)object);
    aid_update_center_point((Character *)object->inner, 0.75f * object->factor);
    aid_update_loop_sound((Obj *)object);
}

void aid_update_v1_high(Object_230e80 *object)
{
    enemy_save_previous_transform(object->inner);
    aid_update_sense_scale((char *)object);
    aid_update_timers((Obj_2316b0 *)object);
    aid_handle_damage((Controller *)object);
    aid_run_action_v12_high((void *)object);
    aid_update_center_point((Character *)object->inner, 0.75f * object->factor);
    aid_update_loop_sound((Obj *)object);
}

void aid_update_corpse(Context *a0) {
    extern void enemy_save_previous_transform(Body *);
    extern void enemy_set_flags(Body *, int);
    extern void enemy_set_state(Context *, int);
    Body *sub = a0->character;
    switch (a0->action_step) {
    case 0:
        enemy_save_previous_transform(sub);
        enemy_set_flags(sub, 2);
        enemy_set_state(a0, 0x15);
        a0->action_step++;
        break;
    case 1:
        break;
    }
    aid_update_center_point((Character *)sub, 0.0f);
}

void aid_update_v4_low(Object_230e80 *object)
{
    enemy_save_previous_transform(object->inner);
    aid_update_sense_scale((char *)object);
    aid_update_timers((Obj_2316b0 *)object);
    aid_handle_damage((Controller *)object);
    aid_run_action_v4_low((void *)object);
    aid_update_center_point((Character *)object->inner, 0.75f * object->factor);
    aid_update_loop_sound((Obj *)object);
}

void aid_update_v4_mid(Object_230e80 *object)
{
    enemy_save_previous_transform(object->inner);
    aid_update_sense_scale((char *)object);
    aid_update_timers((Obj_2316b0 *)object);
    aid_handle_damage((Controller *)object);
    aid_run_action_v4_mid((void *)object);
    aid_update_center_point((Character *)object->inner, 0.75f * object->factor);
    aid_update_loop_sound((Obj *)object);
}

void aid_update_v4_high(Object_230e80 *object)
{
    enemy_save_previous_transform(object->inner);
    aid_update_sense_scale((char *)object);
    aid_update_timers((Obj_2316b0 *)object);
    aid_handle_damage((Controller *)object);
    aid_run_action_v4_high((void *)object);
    aid_update_center_point((Character *)object->inner, 0.75f * object->factor);
    aid_update_loop_sound((Obj *)object);
}

void aid_update_v2_low(char *p)
{
    extern void enemy_save_previous_transform(void *);
    extern void aid_update_loop_sound(void *);
    enemy_save_previous_transform(*(void **)(p+4));
    aid_update_sense_scale((char *)p);
    aid_update_timers((Obj_2316b0 *)p);
    aid_handle_damage((Controller *)p);
    aid_run_action_v12_low(p);
    aid_update_center_point((Character *)(*(void **)(p+4)),0.75f*(*(float *)(p+0x58)));
    aid_update_hit_tint(p);
    aid_update_loop_sound(p);
}

void aid_update_v2_mid(char *p)
{
    extern void enemy_save_previous_transform(void *);
    extern void aid_update_loop_sound(void *);
    enemy_save_previous_transform(*(void **)(p+4));
    aid_update_sense_scale((char *)p);
    aid_update_timers((Obj_2316b0 *)p);
    aid_handle_damage((Controller *)p);
    aid_run_action_v12_mid(p);
    aid_update_center_point((Character *)(*(void **)(p+4)),0.75f*(*(float *)(p+0x58)));
    aid_update_hit_tint(p);
    aid_update_loop_sound(p);
}

void aid_update_v2_high(char *p)
{
    extern void enemy_save_previous_transform(void *);
    extern void aid_update_loop_sound(void *);
    enemy_save_previous_transform(*(void **)(p+4));
    aid_update_sense_scale((char *)p);
    aid_update_timers((Obj_2316b0 *)p);
    aid_handle_damage((Controller *)p);
    aid_run_action_v12_high(p);
    aid_update_center_point((Character *)(*(void **)(p+4)),0.75f*(*(float *)(p+0x58)));
    aid_update_hit_tint(p);
    aid_update_loop_sound(p);
}

void aid_update_sense_scale(char *p)
{
    float speed=enemy_get_sense_scale(*(void **)(p+4));
    *(float *)(p+0x80)=*(float *)(p+0x84)=speed;
    if(room_is_lit_or_flashlight_on()!=1){
        if(inventory_has_light()==1) *(float *)(p+0x80)*=0.5f;
        else *(float *)(p+0x80)*=0.25f;
    }
}

void aid_update_timers(Obj_2316b0 *o) {
    Sub_2316b0 *s = (Sub_2316b0 *)(o->f4 + 0x150);

    if (s->f4C <= 0.0f) {
        return;
    }
    s->f4C += o->f94 * frame_get_seconds();
    if (s->f4C > s->f50) {
        s->f4C = s->f50;
    }
    {
        float dt = frame_get_seconds();
        if (o->fA0 > dt) {
            o->fA0 -= dt;
        } else {
            o->fA0 = 0.0f;
        }
    }
    if (o->f74 > 0.0f) {
        o->f74 -= frame_get_seconds();
    }
}

void aid_update_alert(Object_231790 *object)
{
    if (object->alert_level == 2) {
        object->elapsed += frame_get_seconds();
        if (!(object->elapsed < 20.000000f))
            aid_lower_alert((Controller *)object);
    } else if (object->alert_level == 1) {
        object->elapsed += frame_get_seconds();
        if (!(object->elapsed < 20.000000f))
            aid_clear_alert((unsigned char *)object);
    }
}

/* Field types and callback signatures are inferred from register use. */

void aid_clear_alert(unsigned char * object0)
{
    *(short *)(object0 + 0x15e) = 0;
    *(int *)(object0 + 0x70) = 0;
}

 void aid_lower_alert(Controller *p) { p->alert_level = 1; p->counter = 0; }

 static void aid_set_alert_hurt(Controller *p) { p->alert_level = 2; p->counter = 0; }

/* SH3_RODATA 0x003c4c10 */
/* SH3_RODATA 0x003c4c40 */
/* SH3_RODATA 0x003c4c70 */
/* SH3_RODATA 0x003c4ca0 */
/* SH3_RODATA 0x003c4cd0 */
/* SH3_RODATA 0x003c4d00 */
/* SH3_RODATA 0x003c4d30 */
void aid_handle_damage(Controller *ctrl)
{
    extern void player_get_position(Vector *);
    extern void enemy_set_state(Controller *,int);
    extern void enemy_set_action(Controller *,int);
    extern float enemy_get_down_time(Character *,float);
    extern void aid_stop_movement(Character *,Vector *,float);
    Character *actor;
    Damage *hit;
    int type, result;
    float value;
    actor = ctrl->character;
    battle_collect_hits(actor);
    hit = &actor->damage;
    type = battle_attack_get_hit_type(hit->attack);
    switch (ctrl->state) {
    case 0:
        switch (type) {
        case 1:
            aid_apply_damage((Obj_2333c0 *)ctrl);
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,7);
                enemy_set_state(ctrl,0xe);
                aid_stop_movement(actor,&hit->direction,hit->force);
            }
            else {
                if (ctrl->knockdown_damage >= ctrl->knockdown_threshold) {
                    enemy_set_action(ctrl,7);
                    enemy_set_state(ctrl,1);
                    aid_stop_movement(actor,&hit->direction,hit->force);
                    aid_play_hurt_sound_alt((void *)actor, &actor->position, 1.0f);
                }
                else {
                    aid_pursue_after_hit((unsigned char *)ctrl);
                    aid_play_hurt_sound_alt((void *)actor, &actor->position, 1.0f);
                }
            }
            aid_set_alert_hurt((Controller *)ctrl);
            if (hit->attack == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else {
                if (hit->attack != 0x26) {
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
            }
            aid_set_variant_hit_flash((Controller *)ctrl,hit->force);
            break;
        case 2:
            aid_apply_damage((Obj_2333c0 *)ctrl);
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,7);
                enemy_set_state(ctrl,0xe);
                aid_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                switch (ctrl->action) {
                case 3:
                case 5:
                case 6:
                    result = aid_check_stagger((State *)ctrl);
                    if (result != 0) {
                        enemy_set_action(ctrl,7);
                        enemy_set_state(ctrl,2);
                        aid_stop_movement(actor,&hit->direction,hit->force);
                    }
                    else {
                        aid_pursue_after_hit((unsigned char *)ctrl);
                    }
                    break;
                default:
                    aid_pursue_after_hit((unsigned char *)ctrl);
                    break;
                }
                if (ctrl->previous != type) {
                    aid_play_hurt_sound_alt((void *)actor, &actor->position, 1.0f);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
            }
            aid_set_alert_hurt((Controller *)ctrl);
            aid_add_variant_hit_flash((Controller *)ctrl,hit->force);
            break;
        case 3:
            aid_apply_damage((Obj_2333c0 *)ctrl);
            value = math_vector_heading(&hit->direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
            if (result != 0) {
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_action(ctrl,0xf);
                    enemy_set_state(ctrl,0xd);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                }
                else {
                    enemy_set_action(ctrl,0x10);
                    enemy_set_state(ctrl,0xe);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                }
                if (hit->attack == 4) {
                    aid_apply_knockback((Character *)actor,(Input *)&hit->direction,hit->force);
                    aid_add_variant_hit_flash((Controller *)ctrl,hit->force);
                }
                else {
                    aid_stop_movement(actor,&hit->direction,hit->force);
                    aid_set_variant_hit_flash((Controller *)ctrl,hit->force);
                }
            }
            else {
                result = aid_check_knockdown((Controller *)ctrl);
                if (result != 0) {
                    value = cosf(value);
                    if (value <= 0.0f) {
                        enemy_set_action(ctrl,0xf);
                        value = enemy_get_down_time(actor,30.0f);
                        ctrl->down_timer = value;
                    }
                    else {
                        enemy_set_action(ctrl,0x10);
                        value = enemy_get_down_time(actor,30.0f);
                        ctrl->down_timer = value;
                    }
                    if (hit->attack == 4) {
                        enemy_set_state(ctrl,5);
                        aid_apply_knockback((Character *)actor,(Input *)&hit->direction,hit->force);
                        aid_add_variant_hit_flash((Controller *)ctrl,hit->force);
                    }
                    else {
                        enemy_set_state(ctrl,1);
                        aid_stop_movement(actor,&hit->direction,hit->force);
                        aid_set_variant_hit_flash((Controller *)ctrl,hit->force);
                    }
                    aid_play_hurt_sound((void *)actor, &actor->position, 1.0f);
                }
                else {
                    result = aid_check_stagger((State *)ctrl);
                    if (result != 0) {
                        value = cosf(value);
                        if (value <= 0.0f) {
                            enemy_set_action(ctrl,9);
                        }
                        else {
                            enemy_set_action(ctrl,10);
                        }
                        if (hit->attack == 4) {
                            enemy_set_state(ctrl,3);
                            aid_apply_knockback((Character *)actor,(Input *)&hit->direction,hit->force);
                            aid_add_variant_hit_flash((Controller *)ctrl,hit->force);
                        }
                        else {
                            enemy_set_state(ctrl,1);
                            aid_stop_movement(actor,&hit->direction,hit->force);
                            aid_set_variant_hit_flash((Controller *)ctrl,hit->force);
                        }
                        aid_play_hurt_sound((void *)actor, &actor->position, 1.0f);
                    }
                    else {
                        aid_pursue_after_hit((unsigned char *)ctrl);
                        aid_play_hurt_sound((void *)actor, &actor->position, 1.0f);
                        if (hit->attack == 4) {
                            aid_add_variant_hit_flash((Controller *)ctrl,hit->force);
                        }
                        else {
                            aid_set_variant_hit_flash((Controller *)ctrl,hit->force);
                        }
                    }
                }
            }
            aid_set_alert_hurt((Controller *)ctrl);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 4:
            aid_apply_damage((Obj_2333c0 *)ctrl);
            value = math_vector_heading(&hit->direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
            if (result != 0) {
                if (value >= 0.0f) {
                    enemy_set_action(ctrl,0xb);
                }
                else {
                    enemy_set_action(ctrl,0xc);
                }
                enemy_set_state(ctrl,0xe);
                aid_stop_movement(actor,&hit->direction,hit->force);
            }
            else {
                result = aid_check_stagger((State *)ctrl);
                if (result != 0) {
                    if (value >= 0.0f) {
                        enemy_set_action(ctrl,0xb);
                    }
                    else {
                        enemy_set_action(ctrl,0xc);
                    }
                    enemy_set_state(ctrl,1);
                    aid_stop_movement(actor,&hit->direction,hit->force);
                    aid_play_hurt_sound_alt((void *)actor, &actor->position, 1.0f);
                }
                else {
                    aid_pursue_after_hit((unsigned char *)ctrl);
                    aid_play_hurt_sound_alt((void *)actor, &actor->position, 1.0f);
                }
            }
            aid_set_alert_hurt((Controller *)ctrl);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            aid_set_variant_hit_flash((Controller *)ctrl,hit->force);
            break;
        case 5:
            aid_apply_damage((Obj_2333c0 *)ctrl);
            value = math_vector_heading(&hit->direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
            if (result != 0) {
                if (value >= 0.0f) {
                    enemy_set_action(ctrl,0xb);
                }
                else {
                    enemy_set_action(ctrl,0xc);
                }
                enemy_set_state(ctrl,0xe);
                aid_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = aid_check_stagger((State *)ctrl);
                if (result != 0) {
                    if (value >= 0.0f) {
                        enemy_set_action(ctrl,0xb);
                    }
                    else {
                        enemy_set_action(ctrl,0xc);
                    }
                    enemy_set_state(ctrl,2);
                    aid_stop_movement(actor,&hit->direction,hit->force);
                    aid_play_hurt_sound_alt((void *)actor, &actor->position, 1.0f);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    aid_pursue_after_hit((unsigned char *)ctrl);
                    if (ctrl->previous != type) {
                        aid_play_hurt_sound_alt((void *)actor, &actor->position, 1.0f);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                }
            }
            aid_set_alert_hurt((Controller *)ctrl);
            aid_add_variant_hit_flash((Controller *)ctrl,hit->force);
            break;
        case 6:
            aid_apply_damage((Obj_2333c0 *)ctrl);
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0xd);
                enemy_set_state(ctrl,0xe);
                aid_stop_movement(actor,&hit->direction,hit->force);
            }
            else {
                result = aid_check_stagger((State *)ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0xd);
                    enemy_set_state(ctrl,1);
                    aid_stop_movement(actor,&hit->direction,hit->force);
                    aid_play_hurt_sound((void *)actor, &actor->position, 1.0f);
                }
                else {
                    aid_pursue_after_hit((unsigned char *)ctrl);
                    aid_play_hurt_sound((void *)actor, &actor->position, 1.0f);
                }
            }
            aid_set_alert_hurt((Controller *)ctrl);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            aid_set_variant_hit_flash((Controller *)ctrl,hit->force);
            break;
        case 7:
            aid_apply_damage((Obj_2333c0 *)ctrl);
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0xd);
                enemy_set_state(ctrl,0xe);
                aid_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = aid_check_stagger((State *)ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0xd);
                    enemy_set_state(ctrl,2);
                    aid_stop_movement(actor,&hit->direction,hit->force);
                    aid_play_hurt_sound((void *)actor, &actor->position, 1.0f);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    aid_pursue_after_hit((unsigned char *)ctrl);
                    if (ctrl->previous != type) {
                        aid_play_hurt_sound_alt((void *)actor, &actor->position, 1.0f);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                }
            }
            aid_set_alert_hurt((Controller *)ctrl);
            aid_add_variant_hit_flash((Controller *)ctrl,hit->force);
            break;
        case 8:
            aid_apply_damage((Obj_2333c0 *)ctrl);
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,7);
                enemy_set_state(ctrl,0xe);
                aid_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                if (ctrl->knockdown_damage >= ctrl->knockdown_threshold) {
                    enemy_set_action(ctrl,7);
                    enemy_set_state(ctrl,4);
                    aid_stop_movement(actor,&hit->direction,hit->force);
                    aid_play_hurt_sound_alt((void *)actor, &actor->position, 1.0f);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    aid_pursue_after_hit((unsigned char *)ctrl);
                    if (ctrl->previous != type) {
                        aid_play_hurt_sound_alt((void *)actor, &actor->position, 1.0f);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                }
            }
            aid_set_alert_hurt((Controller *)ctrl);
            aid_set_variant_hit_flash((Controller *)ctrl,hit->force);
        }
        break;
    case 2:
        switch (type) {
        case 2:
        case 5:
        case 7:
            hit->health -= hit->amount;
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xe);
            }
            aid_add_variant_hit_flash((Controller *)ctrl,hit->force);
            break;
        }
        break;
    case 3:
        if (hit->attack == 4) {
            aid_apply_damage((Obj_2333c0 *)ctrl);
            value = math_vector_heading(&hit->direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
            if (result != 0) {
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_action(ctrl,0xf);
                    enemy_set_state(ctrl,0xd);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                }
                else {
                    enemy_set_action(ctrl,0x10);
                    enemy_set_state(ctrl,0xe);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                }
            }
            else {
                result = aid_check_knockdown((Controller *)ctrl);
                if (result != 0) {
                    value = cosf(value);
                    if (value <= 0.0f) {
                        enemy_set_action(ctrl,0xf);
                        value = enemy_get_down_time(actor,30.0f);
                        ctrl->down_timer = value;
                    }
                    else {
                        enemy_set_action(ctrl,0x10);
                        value = enemy_get_down_time(actor,30.0f);
                        ctrl->down_timer = value;
                    }
                    enemy_set_state(ctrl,5);
                }
            }
            aid_set_alert_hurt((Controller *)ctrl);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            aid_add_variant_hit_flash((Controller *)ctrl,hit->force);
        }
        break;
    case 4:
        if (type == 8) {
            aid_apply_damage((Obj_2333c0 *)ctrl);
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xe);
            }
            else {
                ctrl->count++;
                if (ctrl->count >= 3) {
                    ctrl->count = 0;
                    enemy_set_action(ctrl,8);
                    aid_set_alert_hurt((Controller *)ctrl);
                    aid_play_hurt_sound_alt((void *)actor, &actor->position, 1.0f);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
            }
            aid_stop_movement(actor,&hit->direction,hit->force);
            aid_set_variant_hit_flash((Controller *)ctrl,hit->force);
        }
        break;
    case 5:
        if (hit->attack == 4) {
            hit->health -= hit->amount;
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
            if (result != 0) {
                value = math_vector_heading(&hit->direction);
                value = math_wrap_angle(value - actor->rotation.v[1]);
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_state(ctrl,0xd);
                }
                else {
                    enemy_set_state(ctrl,0xe);
                }
            }
            aid_set_alert_hurt((Controller *)ctrl);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            aid_add_variant_hit_flash((Controller *)ctrl,hit->force);
        }
        break;
    case 6:
        switch (type) {
        case 1:
        case 3:
        case 4:
        case 6:
        case 9:
            aid_release_shared_flags((Controller *)ctrl);
            hit->health -= hit->amount;
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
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
                aid_play_hurt_sound((void *)actor, &actor->position, 1.0f);
            }
            enemy_set_action(ctrl,0x15);
            player_get_position(&ctrl->target_position);
            if (hit->attack == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else {
                if (hit->attack != 0x26) {
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
            }
            aid_set_variant_hit_flash((Controller *)ctrl,hit->force);
            break;
        case 2:
        case 5:
        case 7:
            aid_release_shared_flags((Controller *)ctrl);
            hit->health -= hit->amount;
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xd);
            }
            else {
                enemy_set_state(ctrl,2);
                aid_play_hurt_sound((void *)actor, &actor->position, 1.0f);
            }
            enemy_set_action(ctrl,0x15);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            aid_add_variant_hit_flash((Controller *)ctrl,hit->force);
            break;
        case 8:
            aid_release_shared_flags((Controller *)ctrl);
            hit->health -= hit->amount;
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x11);
            }
            else {
                enemy_set_state(ctrl,7);
                aid_play_hurt_sound((void *)actor, &actor->position, 1.0f);
            }
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x15);
                aid_set_alert_hurt((Controller *)ctrl);
                player_get_position(&ctrl->target_position);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            aid_set_variant_hit_flash((Controller *)ctrl,hit->force);
        }
        break;
    case 7:
        if (type == 8) {
            aid_release_shared_flags((Controller *)ctrl);
            hit->health -= hit->amount;
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x11);
            }
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x16);
                aid_set_alert_hurt((Controller *)ctrl);
                player_get_position(&ctrl->target_position);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            aid_set_variant_hit_flash((Controller *)ctrl,hit->force);
        }
        break;
    case 8:
        switch (type) {
        case 1:
        case 3:
        case 4:
        case 6:
        case 9:
            aid_release_shared_flags((Controller *)ctrl);
            hit->health -= hit->amount;
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xe);
            }
            else {
                if (hit->attack == 4) {
                    enemy_set_state(ctrl,0xb);
                }
                else {
                    enemy_set_state(ctrl,1);
                }
                aid_play_hurt_sound((void *)actor, &actor->position, 1.0f);
            }
            enemy_set_action(ctrl,0x17);
            player_get_position(&ctrl->target_position);
            if (hit->attack == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else {
                if (hit->attack != 0x26) {
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
            }
            aid_set_variant_hit_flash((Controller *)ctrl,hit->force);
            break;
        case 2:
        case 5:
        case 7:
            aid_release_shared_flags((Controller *)ctrl);
            hit->health -= hit->amount;
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xe);
            }
            else {
                enemy_set_state(ctrl,2);
                aid_play_hurt_sound((void *)actor, &actor->position, 1.0f);
            }
            enemy_set_action(ctrl,0x17);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            aid_add_variant_hit_flash((Controller *)ctrl,hit->force);
            break;
        case 8:
            aid_release_shared_flags((Controller *)ctrl);
            hit->health -= hit->amount;
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x13);
            }
            else {
                enemy_set_state(ctrl,9);
                aid_play_hurt_sound((void *)actor, &actor->position, 1.0f);
            }
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x17);
                aid_set_alert_hurt((Controller *)ctrl);
                player_get_position(&ctrl->target_position);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            aid_set_variant_hit_flash((Controller *)ctrl,hit->force);
        }
        break;
    case 9:
        if (type == 8) {
            aid_release_shared_flags((Controller *)ctrl);
            hit->health -= hit->amount;
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x13);
            }
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x18);
                aid_set_alert_hurt((Controller *)ctrl);
                player_get_position(&ctrl->target_position);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            aid_set_variant_hit_flash((Controller *)ctrl,hit->force);
        }
        break;
    case 0xa:
        if (hit->attack == 4) {
            hit->health -= hit->amount;
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xd);
            }
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            aid_add_variant_hit_flash((Controller *)ctrl,hit->force);
        }
        break;
    case 0xb:
        if (hit->attack == 4) {
            hit->health -= hit->amount;
            result = aid_check_death((Entity_233430 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xe);
            }
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            aid_add_variant_hit_flash((Controller *)ctrl,hit->force);
        }
        break;
    case 0xc:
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
            aid_play_hurt_sound((void *)actor, &actor->position, 1.0f);
            player_get_position(&ctrl->target_position);
            if (hit->attack == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else {
                if (hit->attack != 0x26) {
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
            }
            aid_set_variant_hit_flash((Controller *)ctrl,hit->force);
            break;
        case 2:
        case 5:
        case 7:
            if (hit->health <= 1.0f) {
                hit->health = 1.0f;
            }
            if (ctrl->previous != type) {
                aid_play_hurt_sound_alt((void *)actor, &actor->position, 1.0f);
                player_get_position(&ctrl->target_position);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            aid_add_variant_hit_flash((Controller *)ctrl,hit->force);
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
        case 9:
            value = frame_get_seconds();
            if (ctrl->probability > value) {
                aid_release_shared_flags((Controller *)ctrl);
                enemy_set_action(ctrl,0x1a);
                enemy_set_state(ctrl,0xd);
                if (hit->attack == 0x25) {
                    effect_request_hit_impact(hit,&hit->direction,0);
                }
                else {
                    if (hit->attack != 0x26) {
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                }
                ctrl->probability *= 0.5f;
            }
            break;
        case 8:
            value = frame_get_seconds();
            if (ctrl->probability > value) {
                aid_release_shared_flags((Controller *)ctrl);
                enemy_set_state(ctrl,0x11);
                ctrl->count++;
                if (0x1e < ctrl->count) {
                    ctrl->count = 0x1e;
                }
                enemy_set_action(ctrl,0x1b);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
                ctrl->probability *= 0.5f;
            }
        }
        break;
    case 0x11:
        if ((type == 8) && (value = frame_get_seconds(), ctrl->probability > value)) {
            aid_release_shared_flags((Controller *)ctrl);
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x1b);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
                ctrl->probability *= 0.5f;
            }
        }
        break;
    case 0x12:
        switch (type) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 9:
            value = frame_get_seconds();
            if (ctrl->probability > value) {
                aid_release_shared_flags((Controller *)ctrl);
                enemy_set_action(ctrl,0x1c);
                enemy_set_state(ctrl,0xe);
                if (hit->attack == 0x25) {
                    effect_request_hit_impact(hit,&hit->direction,0);
                }
                else {
                    if (hit->attack != 0x26) {
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                }
                ctrl->probability *= 0.5f;
            }
            break;
        case 8:
            value = frame_get_seconds();
            if (ctrl->probability > value) {
                aid_release_shared_flags((Controller *)ctrl);
                enemy_set_state(ctrl,0x13);
                ctrl->count++;
                if (0x1e < ctrl->count) {
                    ctrl->count = 0x1e;
                }
                enemy_set_action(ctrl,0x1c);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
                ctrl->probability *= 0.5f;
            }
        }
        break;
    case 0x13:
        if ((type == 8) && (value = frame_get_seconds(), ctrl->probability > value)) {
            aid_release_shared_flags((Controller *)ctrl);
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x1d);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
                ctrl->probability *= 0.5f;
            }
        }
        break;
    case 1:
    case 0xd:
    case 0xe:
    case 0xf:
        break;
    }
    ctrl->previous = type;
    enemy_clear_hit_result(hit);
}

void aid_apply_damage(Obj_2333c0 *a0) {
    extern void player_get_position(float *);
    Sub_2333c0 *s = &a0->character->s;
    aid_release_shared_flags((Controller *)a0);
    s->health -= s->damage_amount;
    a0->knockdown_damage += s->hit_force;
    a0->stagger_damage += s->hit_force;
    player_get_position(a0->target_position);
}

int aid_check_death(Entity_233430 *entity, unsigned short id)
{
    int result;
    Animation *animation = entity->character;
    Status *status = &animation->status;

    if (status->health <= 0.0f) {
        status->health = -1.0f;
        if (entity->kill_counted == 0) {
            game_data_count_enemy_kill(0x202, id);
            entity->kill_counted = 1;
        }
        aid_stop_loop_sound((char *)entity);
        aid_play_death_sound((void *)(entity->character), 1.0f, entity->character->position);
        entity->health_regen_rate = 0.0f;
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

 static int aid_check_knockdown(Controller *p) { int result = 0; if (p->knockdown_damage >= p->knockdown_threshold) { p->knockdown_damage -= p->knockdown_threshold; p->z = 0; result = 1; } return result; }

int aid_check_stagger(State *state)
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

void aid_pursue_after_hit(unsigned char * object0)
{
    extern void enemy_set_action(unsigned char *, int);
    unsigned short value0;

    value0 = *(unsigned short *)(object0 + 0x15a);
    switch (value0) {
    case 0:
    case 1:
    case 2:
        enemy_set_action(object0, 2);
        break;
    }
}

void aid_release_shared_flags(Controller *p) { if (p->action==5) enemy_clear_shared_flag_6(p); }

 void aid_stop_movement(struct S_2335f0 *p, Vector *unused2, float unused3) { p->x = 0; p->g = p->f; }

void aid_apply_knockback(Character *actor, Input *input, float scale)
{
    extern float math_vector_heading(Input *input);
    actor->speed = 3.0000000f * scale;
    actor->move_angle = math_wrap_angle(math_vector_heading(input));
}

void aid_set_variant_hit_flash(Controller *state, float amount)
{
    if (state->character->type_variant == 2) {
        state->active = 1;
        state->amount = 0.25f * amount;
        if (!(state->amount <= 45.0f))
            state->amount = 45.0f;
    }
}

void aid_add_variant_hit_flash(Controller *state, float amount)
{
    if (state->character->type_variant == 2) {
        state->active = 1;
        state->amount += 0.25f * amount;
        if (!(state->amount <= 45.0f))
            state->amount = 45.0f;
    }
}

void aid_update_center_point(Character *pose, float height)
{
    sh3_copy_quad(pose->body_center.v, pose->position.v);
    pose->body_center.v[1] -= height;
}

void aid_update_collision(Entity_233770 *p)
{
    float clamped=p->height;
    float minimum = 250.0f;
    float *a;
    clamped = clamped < minimum ? minimum : clamped;
    a=p->character;
    enemy_submit_body_collision(a,a+8,2,a+8,2,aid_snap_to_ground_alt,clamped,310.0f,p->height,310.0f);
}

void aid_snap_to_ground(Actor_2337c0 *actor)
{
    Vector start, end;
    Hit hit;
    start.f.x = actor->position.f.x;
    start.f.y = -500.0f + actor->position.f.y;
    start.f.z = actor->position.f.z;
    start.f.w = 1.0f;
    end.f.x = actor->position.f.x;
    end.f.y = 1500.0f + actor->position.f.y;
    end.f.z = actor->position.f.z;
    end.f.w = 1.0f;
    collision_ray_test_floor(&hit, 0, &start, &end);
    if (hit.kind == 1) {
        actor->position.f.y = hit.point.v[1];
        sh3_copy_quad(&actor->contact, &hit.normal);
        actor->ground = hit.point.v[1];
    }
}

/* SH3_RODATA 0x003c4d80 */
void aid_run_action_v0_low(void *object)
{
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: aid_action_idle((Obj_234d60 *)object); break;
    case 1: aid_action_wander((Context *)object); break;
    case 2: aid_action_pursue((Context *)object); break;
    case 3: aid_action_attack_short((Actor2 *)object); break;
    case 4: aid_action_attack_long((Actor2 *)object); break;
    case 5: aid_action_attack((S236c40 *)object); break;
    case 7: aid_action_flinch((Context *)object); break;
    case 8: aid_action_flinch_repeat((Context *)object); break;
    case 9: aid_action_flinch_shotgun_front((Context *)object); break;
    case 10: aid_action_flinch_shotgun_back((Context *)object); break;
    case 11: aid_action_flinch_side_plus((Context *)object); break;
    case 12: aid_action_flinch_side_minus((Context *)object); break;
    case 13: aid_action_flinch_heavy((Context *)object); break;
    case 14: aid_action_fall((Context *)object); break;
    case 15: aid_action_fall_shotgun_front((Context *)object); break;
    case 16: aid_action_fall_shotgun_back((Context *)object); break;
    case 17: aid_action_lie_1((Entity2 *)object); break;
    case 18: aid_action_lie_2((Entity2 *)object); break;
    case 19: aid_action_get_up_1((Obj2 *)object); break;
    case 20: aid_action_get_up_2((Obj2 *)object); break;
    case 21: aid_action_lying_hit_1((Entity2 *)object); break;
    case 22: aid_action_lying_hit_1_repeat((Context *)object); break;
    case 23: aid_action_lying_hit_2((Entity2 *)object); break;
    case 24: aid_action_lying_hit_2_repeat((Context *)object); break;
    case 25: aid_action_die((Entity_238780 *)object); break;
    case 26: aid_action_dying_hit_1((Context *)object); break;
    case 27: aid_action_dying_hit_1_repeat((Obj3 *)object); break;
    case 28: aid_action_dying_hit_2((Obj3 *)object); break;
    case 29: aid_action_dying_hit_2_repeat((Obj3 *)object); break;
    case 30: aid_action_dead((Actor_238c00 *)object); break;
    }
}

/* SH3_RODATA 0x003c4e00 */
void aid_run_action_v0_mid(void *object)
{
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: aid_action_idle((Obj_234d60 *)object); break;
    case 1: aid_action_wander((Context *)object); break;
    case 2: aid_action_pursue((Context *)object); break;
    case 3: aid_action_attack_short((Actor2 *)object); break;
    case 4: aid_action_attack_long((Actor2 *)object); break;
    case 5: aid_action_attack((S236c40 *)object); break;
    case 7: aid_action_flinch((Context *)object); break;
    case 8: aid_action_flinch_repeat((Context *)object); break;
    case 9: aid_action_flinch_shotgun_front((Context *)object); break;
    case 10: aid_action_flinch_shotgun_back((Context *)object); break;
    case 11: aid_action_flinch_side_plus((Context *)object); break;
    case 12: aid_action_flinch_side_minus((Context *)object); break;
    case 13: aid_action_flinch_heavy((Context *)object); break;
    case 14: aid_action_fall((Context *)object); break;
    case 15: aid_action_fall_shotgun_front((Context *)object); break;
    case 16: aid_action_fall_shotgun_back((Context *)object); break;
    case 17: aid_action_lie_1((Entity2 *)object); break;
    case 18: aid_action_lie_2((Entity2 *)object); break;
    case 19: aid_action_get_up_1((Obj2 *)object); break;
    case 20: aid_action_get_up_2((Obj2 *)object); break;
    case 21: aid_action_lying_hit_1((Entity2 *)object); break;
    case 22: aid_action_lying_hit_1_repeat((Context *)object); break;
    case 23: aid_action_lying_hit_2((Entity2 *)object); break;
    case 24: aid_action_lying_hit_2_repeat((Context *)object); break;
    case 25: aid_action_die((Entity_238780 *)object); break;
    case 26: aid_action_dying_hit_1((Context *)object); break;
    case 27: aid_action_dying_hit_1_repeat((Obj3 *)object); break;
    case 28: aid_action_dying_hit_2((Obj3 *)object); break;
    case 29: aid_action_dying_hit_2_repeat((Obj3 *)object); break;
    case 30: aid_action_dead((Actor_238c00 *)object); break;
    }
}

/* SH3_RODATA 0x003c4e80 */
void aid_run_action_v0_high(void *object)
{
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: aid_action_idle((Obj_234d60 *)object); break;
    case 1: aid_action_wander((Context *)object); break;
    case 2: aid_action_pursue((Context *)object); break;
    case 3: aid_action_attack_short((Actor2 *)object); break;
    case 4: aid_action_attack_long((Actor2 *)object); break;
    case 5: aid_action_attack((S236c40 *)object); break;
    case 7: aid_action_flinch((Context *)object); break;
    case 8: aid_action_flinch_repeat((Context *)object); break;
    case 9: aid_action_flinch_shotgun_front((Context *)object); break;
    case 10: aid_action_flinch_shotgun_back((Context *)object); break;
    case 11: aid_action_flinch_side_plus((Context *)object); break;
    case 12: aid_action_flinch_side_minus((Context *)object); break;
    case 13: aid_action_flinch_heavy((Context *)object); break;
    case 14: aid_action_fall((Context *)object); break;
    case 15: aid_action_fall_shotgun_front((Context *)object); break;
    case 16: aid_action_fall_shotgun_back((Context *)object); break;
    case 17: aid_action_lie_1((Entity2 *)object); break;
    case 18: aid_action_lie_2((Entity2 *)object); break;
    case 19: aid_action_get_up_1((Obj2 *)object); break;
    case 20: aid_action_get_up_2((Obj2 *)object); break;
    case 21: aid_action_lying_hit_1((Entity2 *)object); break;
    case 22: aid_action_lying_hit_1_repeat((Context *)object); break;
    case 23: aid_action_lying_hit_2((Entity2 *)object); break;
    case 24: aid_action_lying_hit_2_repeat((Context *)object); break;
    case 25: aid_action_die((Entity_238780 *)object); break;
    case 26: aid_action_dying_hit_1((Context *)object); break;
    case 27: aid_action_dying_hit_1_repeat((Obj3 *)object); break;
    case 28: aid_action_dying_hit_2((Obj3 *)object); break;
    case 29: aid_action_dying_hit_2_repeat((Obj3 *)object); break;
    case 30: aid_action_dead((Actor_238c00 *)object); break;
    }
}

/* SH3_RODATA 0x003c4f00 */
void aid_run_action_v12_low(void *object)
{
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: aid_action_idle((Obj_234d60 *)object); break;
    case 1: aid_action_wander_v12((Context *)object); break;
    case 2: aid_action_pursue_v12((Context *)object); break;
    case 3: aid_action_attack_short_v12((Context_236540 *)object); break;
    case 4: aid_action_attack_long_v12((Context_236990 *)object); break;
    case 5: aid_action_attack((S236c40 *)object); break;
    case 6: aid_action_attack_double((Obj_236e40 *)object); break;
    case 7: aid_action_flinch((Context *)object); break;
    case 8: aid_action_flinch_repeat((Context *)object); break;
    case 9: aid_action_flinch_shotgun_front((Context *)object); break;
    case 10: aid_action_flinch_shotgun_back((Context *)object); break;
    case 11: aid_action_flinch_side_plus((Context *)object); break;
    case 12: aid_action_flinch_side_minus((Context *)object); break;
    case 13: aid_action_flinch_heavy((Context *)object); break;
    case 14: aid_action_fall((Context *)object); break;
    case 15: aid_action_fall_shotgun_front((Context *)object); break;
    case 16: aid_action_fall_shotgun_back((Context *)object); break;
    case 17: aid_action_lie_1((Entity2 *)object); break;
    case 18: aid_action_lie_2((Entity2 *)object); break;
    case 19: aid_action_get_up_1((Obj2 *)object); break;
    case 20: aid_action_get_up_2((Obj2 *)object); break;
    case 21: aid_action_lying_hit_1((Entity2 *)object); break;
    case 22: aid_action_lying_hit_1_repeat((Context *)object); break;
    case 23: aid_action_lying_hit_2((Entity2 *)object); break;
    case 24: aid_action_lying_hit_2_repeat((Context *)object); break;
    case 25: aid_action_die((Entity_238780 *)object); break;
    case 26: aid_action_dying_hit_1((Context *)object); break;
    case 27: aid_action_dying_hit_1_repeat((Obj3 *)object); break;
    case 28: aid_action_dying_hit_2((Obj3 *)object); break;
    case 29: aid_action_dying_hit_2_repeat((Obj3 *)object); break;
    case 30: aid_action_dead((Actor_238c00 *)object); break;
    }
}

/* SH3_RODATA 0x003c4f80 */
void aid_run_action_v12_mid(void *object)
{
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: aid_action_idle((Obj_234d60 *)object); break;
    case 1: aid_action_wander_v12((Context *)object); break;
    case 2: aid_action_pursue_v12((Context *)object); break;
    case 3: aid_action_attack_short_v12((Context_236540 *)object); break;
    case 4: aid_action_attack_long_v12((Context_236990 *)object); break;
    case 5: aid_action_attack((S236c40 *)object); break;
    case 6: aid_action_attack_double((Obj_236e40 *)object); break;
    case 7: aid_action_flinch((Context *)object); break;
    case 8: aid_action_flinch_repeat((Context *)object); break;
    case 9: aid_action_flinch_shotgun_front((Context *)object); break;
    case 10: aid_action_flinch_shotgun_back((Context *)object); break;
    case 11: aid_action_flinch_side_plus((Context *)object); break;
    case 12: aid_action_flinch_side_minus((Context *)object); break;
    case 13: aid_action_flinch_heavy((Context *)object); break;
    case 14: aid_action_fall((Context *)object); break;
    case 15: aid_action_fall_shotgun_front((Context *)object); break;
    case 16: aid_action_fall_shotgun_back((Context *)object); break;
    case 17: aid_action_lie_1((Entity2 *)object); break;
    case 18: aid_action_lie_2((Entity2 *)object); break;
    case 19: aid_action_get_up_1((Obj2 *)object); break;
    case 20: aid_action_get_up_2((Obj2 *)object); break;
    case 21: aid_action_lying_hit_1((Entity2 *)object); break;
    case 22: aid_action_lying_hit_1_repeat((Context *)object); break;
    case 23: aid_action_lying_hit_2((Entity2 *)object); break;
    case 24: aid_action_lying_hit_2_repeat((Context *)object); break;
    case 25: aid_action_die((Entity_238780 *)object); break;
    case 26: aid_action_dying_hit_1((Context *)object); break;
    case 27: aid_action_dying_hit_1_repeat((Obj3 *)object); break;
    case 28: aid_action_dying_hit_2((Obj3 *)object); break;
    case 29: aid_action_dying_hit_2_repeat((Obj3 *)object); break;
    case 30: aid_action_dead((Actor_238c00 *)object); break;
    }
}

/* SH3_RODATA 0x003c5000 */
void aid_run_action_v12_high(void *object)
{
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: aid_action_idle((Obj_234d60 *)object); break;
    case 1: aid_action_wander_v12((Context *)object); break;
    case 2: aid_action_pursue_v12((Context *)object); break;
    case 3: aid_action_attack_short_v12((Context_236540 *)object); break;
    case 4: aid_action_attack_long_v12((Context_236990 *)object); break;
    case 5: aid_action_attack((S236c40 *)object); break;
    case 6: aid_action_attack_double((Obj_236e40 *)object); break;
    case 7: aid_action_flinch((Context *)object); break;
    case 8: aid_action_flinch_repeat((Context *)object); break;
    case 9: aid_action_flinch_shotgun_front((Context *)object); break;
    case 10: aid_action_flinch_shotgun_back((Context *)object); break;
    case 11: aid_action_flinch_side_plus((Context *)object); break;
    case 12: aid_action_flinch_side_minus((Context *)object); break;
    case 13: aid_action_flinch_heavy((Context *)object); break;
    case 14: aid_action_fall((Context *)object); break;
    case 15: aid_action_fall_shotgun_front((Context *)object); break;
    case 16: aid_action_fall_shotgun_back((Context *)object); break;
    case 17: aid_action_lie_1((Entity2 *)object); break;
    case 18: aid_action_lie_2((Entity2 *)object); break;
    case 19: aid_action_get_up_1((Obj2 *)object); break;
    case 20: aid_action_get_up_2((Obj2 *)object); break;
    case 21: aid_action_lying_hit_1((Entity2 *)object); break;
    case 22: aid_action_lying_hit_1_repeat((Context *)object); break;
    case 23: aid_action_lying_hit_2((Entity2 *)object); break;
    case 24: aid_action_lying_hit_2_repeat((Context *)object); break;
    case 25: aid_action_die((Entity_238780 *)object); break;
    case 26: aid_action_dying_hit_1((Context *)object); break;
    case 27: aid_action_dying_hit_1_repeat((Obj3 *)object); break;
    case 28: aid_action_dying_hit_2((Obj3 *)object); break;
    case 29: aid_action_dying_hit_2_repeat((Obj3 *)object); break;
    case 30: aid_action_dead((Actor_238c00 *)object); break;
    }
}

/* SH3_RODATA 0x003c5080 */
void aid_run_action_v4_low(void *object)
{
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: aid_action_idle((Obj_234d60 *)object); break;
    case 1: aid_action_wander((Context *)object); break;
    case 2: aid_action_pursue((Context *)object); break;
    case 3: aid_action_attack_short((Actor2 *)object); break;
    case 4: aid_action_attack_long((Actor2 *)object); break;
    case 5: aid_action_attack((S236c40 *)object); break;
    case 7: aid_action_flinch((Context *)object); break;
    case 8: aid_action_flinch_repeat((Context *)object); break;
    case 9: aid_action_flinch_shotgun_front((Context *)object); break;
    case 10: aid_action_flinch_shotgun_back((Context *)object); break;
    case 11: aid_action_flinch_side_plus((Context *)object); break;
    case 12: aid_action_flinch_side_minus((Context *)object); break;
    case 13: aid_action_flinch_heavy((Context *)object); break;
    case 14: aid_action_fall((Context *)object); break;
    case 15: aid_action_fall_shotgun_front((Context *)object); break;
    case 16: aid_action_fall_shotgun_back((Context *)object); break;
    case 17: aid_action_lie_1((Entity2 *)object); break;
    case 18: aid_action_lie_2((Entity2 *)object); break;
    case 19: aid_action_get_up_1((Obj2 *)object); break;
    case 20: aid_action_get_up_2((Obj2 *)object); break;
    case 21: aid_action_lying_hit_1((Entity2 *)object); break;
    case 22: aid_action_lying_hit_1_repeat((Context *)object); break;
    case 23: aid_action_lying_hit_2((Entity2 *)object); break;
    case 24: aid_action_lying_hit_2_repeat((Context *)object); break;
    case 25: aid_action_die((Entity_238780 *)object); break;
    case 26: aid_action_dying_hit_1((Context *)object); break;
    case 27: aid_action_dying_hit_1_repeat((Obj3 *)object); break;
    case 28: aid_action_dying_hit_2((Obj3 *)object); break;
    case 29: aid_action_dying_hit_2_repeat((Obj3 *)object); break;
    case 30: aid_action_dead((Actor_238c00 *)object); break;
    case 31: aid_action_start_v4((Object_238c70 *)object); break;
    }
}

/* SH3_RODATA 0x003c5100 */
void aid_run_action_v4_mid(void *object)
{
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: aid_action_idle((Obj_234d60 *)object); break;
    case 1: aid_action_wander((Context *)object); break;
    case 2: aid_action_pursue((Context *)object); break;
    case 3: aid_action_attack_short((Actor2 *)object); break;
    case 4: aid_action_attack_long((Actor2 *)object); break;
    case 5: aid_action_attack((S236c40 *)object); break;
    case 7: aid_action_flinch((Context *)object); break;
    case 8: aid_action_flinch_repeat((Context *)object); break;
    case 9: aid_action_flinch_shotgun_front((Context *)object); break;
    case 10: aid_action_flinch_shotgun_back((Context *)object); break;
    case 11: aid_action_flinch_side_plus((Context *)object); break;
    case 12: aid_action_flinch_side_minus((Context *)object); break;
    case 13: aid_action_flinch_heavy((Context *)object); break;
    case 14: aid_action_fall((Context *)object); break;
    case 15: aid_action_fall_shotgun_front((Context *)object); break;
    case 16: aid_action_fall_shotgun_back((Context *)object); break;
    case 17: aid_action_lie_1((Entity2 *)object); break;
    case 18: aid_action_lie_2((Entity2 *)object); break;
    case 19: aid_action_get_up_1((Obj2 *)object); break;
    case 20: aid_action_get_up_2((Obj2 *)object); break;
    case 21: aid_action_lying_hit_1((Entity2 *)object); break;
    case 22: aid_action_lying_hit_1_repeat((Context *)object); break;
    case 23: aid_action_lying_hit_2((Entity2 *)object); break;
    case 24: aid_action_lying_hit_2_repeat((Context *)object); break;
    case 25: aid_action_die((Entity_238780 *)object); break;
    case 26: aid_action_dying_hit_1((Context *)object); break;
    case 27: aid_action_dying_hit_1_repeat((Obj3 *)object); break;
    case 28: aid_action_dying_hit_2((Obj3 *)object); break;
    case 29: aid_action_dying_hit_2_repeat((Obj3 *)object); break;
    case 30: aid_action_dead((Actor_238c00 *)object); break;
    case 31: aid_action_start_v4((Object_238c70 *)object); break;
    }
}

/* SH3_RODATA 0x003c5180 */
void aid_run_action_v4_high(void *object)
{
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: aid_action_idle((Obj_234d60 *)object); break;
    case 1: aid_action_wander((Context *)object); break;
    case 2: aid_action_pursue((Context *)object); break;
    case 3: aid_action_attack_short((Actor2 *)object); break;
    case 4: aid_action_attack_long((Actor2 *)object); break;
    case 5: aid_action_attack((S236c40 *)object); break;
    case 7: aid_action_flinch((Context *)object); break;
    case 8: aid_action_flinch_repeat((Context *)object); break;
    case 9: aid_action_flinch_shotgun_front((Context *)object); break;
    case 10: aid_action_flinch_shotgun_back((Context *)object); break;
    case 11: aid_action_flinch_side_plus((Context *)object); break;
    case 12: aid_action_flinch_side_minus((Context *)object); break;
    case 13: aid_action_flinch_heavy((Context *)object); break;
    case 14: aid_action_fall((Context *)object); break;
    case 15: aid_action_fall_shotgun_front((Context *)object); break;
    case 16: aid_action_fall_shotgun_back((Context *)object); break;
    case 17: aid_action_lie_1((Entity2 *)object); break;
    case 18: aid_action_lie_2((Entity2 *)object); break;
    case 19: aid_action_get_up_1((Obj2 *)object); break;
    case 20: aid_action_get_up_2((Obj2 *)object); break;
    case 21: aid_action_lying_hit_1((Entity2 *)object); break;
    case 22: aid_action_lying_hit_1_repeat((Context *)object); break;
    case 23: aid_action_lying_hit_2((Entity2 *)object); break;
    case 24: aid_action_lying_hit_2_repeat((Context *)object); break;
    case 25: aid_action_die((Entity_238780 *)object); break;
    case 26: aid_action_dying_hit_1((Context *)object); break;
    case 27: aid_action_dying_hit_1_repeat((Obj3 *)object); break;
    case 28: aid_action_dying_hit_2((Obj3 *)object); break;
    case 29: aid_action_dying_hit_2_repeat((Obj3 *)object); break;
    case 30: aid_action_dead((Actor_238c00 *)object); break;
    case 31: aid_action_start_v4((Object_238c70 *)object); break;
    }
}

int aid_notice_target(Vector *output, Actor2 *actor, float angle, float range)
{
    extern void player_get_position(Vector *);
    Character *pose = actor->character;
    Vector source;
    float amount;
    if (enemy_can_see_player(pose, pose->position.v, pose->rotation.v[1], angle, range * actor->sight_scale)) {
        player_get_position(output);
        return 1;
    }
    if (enemy_notices_flashlight(pose, 5000.0f)) {
        player_get_position(output);
        return 1;
    }
    if (enemy_get_heard_sound(&source, &amount)) {
        const float *point = source.v;
        float length = sh3_distance3(pose->position.v, point);
        float scaled = 50000.0f * amount / length;
        if (!(scaled < 20.0f * actor->soundRange)) {
            sh3_copy_quad(output, point);
            return 1;
        }
    }
    return 0;
}

int aid_can_see_player_near(unsigned char * object0)
{
    float value0;

    value0 = *(float *)(object0 + 0x34);
    return enemy_can_see_player_unobstructed(object0, (object0 + 0x20), value0, 0.7853982f, 1100.0f);
}

static inline int probe_contact(float angle, float distance, Vector *out, Obj_234d60 *actor)
{
    return aid_notice_target((Vector *)out, (Actor2 *)actor, angle, distance);
}
void aid_action_idle(Obj_234d60 *a0) {
    extern void enemy_set_action(Obj_234d60 *, int);
    Character *ent = a0->character;
    Vector buf;
    float angle, distance;
    switch (a0->action_step) {
    case 0:
        (*(int *)&ent->speed) = 0;
        aid_play_animation((char *)a0, 0x13ca, 1);
        a0->action_step++;
    case 1:
        break;
    }
    if (!enemy_test_shared_flags(0xd6)) {
        if (probe_contact(angle = 1.2566371f, distance = 5000.0f, &buf, a0)) {
            enemy_set_action(a0, 2);
            aid_set_alert((Context *)a0);
            sh3_copy_quad(&a0->target_position, &buf);
        } else {
            enemy_set_action(a0, 1);
        }
    }
    aid_apply_velocity((Context *)a0);
    aid_update_height((Context *)a0);
    aid_update_collision((Entity_233770 *)a0);
}

static inline int search(float range, float angle, Vector *target, Context *context)
{
    return aid_notice_target((Vector *)target, (Actor2 *)context, angle, range);
}

void aid_action_attack_short(Actor2 *a0) {
    extern int aid_approach_speed(Character *, float, float);
    extern void aid_play_attack_sound(Character *, float *, float);
    extern int character_is_animation_finished(Character *);
    extern void enemy_set_action(Actor2 *, int);
    Character *ent = a0->character;
    Vec_2363b0 v;
    switch (a0->action_step) {
    case 0: {
        float ang, heading;
        aid_play_animation((char *)a0, 0x13cb, 1);
        battle_clear_hit(ent);
        ang = enemy_get_angle_to_player(ent->position.v);
        heading = frame_get_seconds();
        enemy_turn_toward_angle(&ent->rotation.v[1], ent->rotation.v[1], ang, 4.5f * heading);
        a0->action_step++;
    }
    case 1:
        aid_approach_speed(ent, 0.0f, 1000.0f);
        aid_queue_short_attack(ent);
        if (character_get_animation_frame(ent) >= 0xd) {
            aid_play_attack_sound(ent, ent->position.v, 1.0f);
            a0->action_step++;
        }
        break;
    case 2:
        aid_approach_speed(ent, 0.0f, 1000.0f);
        aid_queue_short_attack(ent);
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 2);
            a0->attack_cooldown = 1.0f;
        }
        break;
    }
    ent->move_angle = ent->rotation.v[1];
    aid_apply_velocity((Context *)a0);
    if (aid_notice_target((Vector *)&v, (Actor2 *)a0, 1.2566371f, 5000.0f)) {
        sh3_copy_quad(&a0->target_position, &v);
    }
    aid_update_height((Context *)a0);
    aid_update_collision((Entity_233770 *)a0);
}

void aid_action_attack_long(Actor2 *a0) {
    extern int aid_approach_speed(Character *, float, float);
    extern void aid_play_attack_sound(Character *, float *, float);
    extern int character_is_animation_finished(Character *);
    extern void enemy_set_action(Actor2 *, int);
    Character *ent = a0->character;
    Vec_2363b0 v;
    switch (a0->action_step) {
    case 0: {
        float ang, heading;
        aid_play_animation((char *)a0, 0x13cc, 1);
        battle_clear_hit(ent);
        ang = enemy_get_angle_to_player(ent->position.v);
        heading = frame_get_seconds();
        enemy_turn_toward_angle(&ent->rotation.v[1], ent->rotation.v[1], ang, 4.5f * heading);
        a0->action_step++;
    }
    case 1:
        aid_approach_speed(ent, 0.0f, 1000.0f);
        aid_queue_long_attack((Object_236780 *)ent);
        if (character_get_animation_frame(ent) >= 0x1b) {
            aid_play_attack_sound(ent, ent->position.v, 1.0f);
            a0->action_step++;
        }
        break;
    case 2:
        aid_approach_speed(ent, 0.0f, 1000.0f);
        aid_queue_long_attack((Object_236780 *)ent);
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 2);
            a0->attack_cooldown = 1.0f;
        }
        break;
    }
    ent->move_angle = ent->rotation.v[1];
    aid_apply_velocity((Context *)a0);
    if (aid_notice_target((Vector *)&v, (Actor2 *)a0, 1.2566371f, 5000.0f)) {
        sh3_copy_quad(&a0->target_position, &v);
    }
    aid_update_height((Context *)a0);
    aid_update_collision((Entity_233770 *)a0);
}
void aid_action_pursue(Context *context)
{
    extern void enemy_set_action(Context *, int);
    Body *body = context->character;
    Vector target;
    float range;

    aid_update_pursue((Actor_235790 *)context);
    body->move_angle = body->angle;
    aid_apply_velocity((Context *)context);
    aid_sync_animation_to_speed((char *)body);
    aid_update_footstep_sound((Obj_238f10 *)context);

    if (context->attack_cooldown <= 0.0f) {
        if (!enemy_test_shared_flags(214)) {
            if (enemy_test_shared_flags(8)) {
                if (aid_can_attack_player_far((unsigned char *)body)) {
                    enemy_set_action(context, 5);
                    enemy_set_shared_flag_6(context);
                    aid_set_alert(context);
                    aid_update_height((Context *)context);
                    aid_update_collision((Entity_233770 *)context);
                    return;
                }
            } else if (aid_can_attack_player((unsigned char *)body)) {
                if (math_random_float() > 0.3f)
                    enemy_set_action(context, 3);
                else
                    enemy_set_action(context, 4);
                aid_set_alert(context);
                aid_update_height((Context *)context);
                aid_update_collision((Entity_233770 *)context);
                return;
            }
        } else if (aid_can_see_player_near((unsigned char *)body)) {
            enemy_set_action(context, 0);
            aid_set_alert(context);
            player_get_position(&context->target_position);
            aid_update_height((Context *)context);
            aid_update_collision((Entity_233770 *)context);
            return;
        }
    }

    if (search(range = 5000.0f, 1.2566371f, &target, context)) {
        if (!(sh3_distance3(target.v, context->target_position.v) < 500.0f)) {
            enemy_set_action(context, 2);
            sh3_copy_quad(&context->target_position, &target);
        }
    }
    aid_update_height((Context *)context);
    aid_update_collision((Entity_233770 *)context);
}

int aid_can_attack_player(unsigned char * object0)
{
    float value0;

    value0 = *(float *)(object0 + 0x34);
    return enemy_can_see_player_unobstructed(object0, (object0 + 0x20), value0, 0.7853982f, 1100.0f);
}

void aid_queue_short_attack(Character *arg0)
{
    battle_attack_clear(arg0, 0);
    battle_queue_attack(arg0, 0, 0x53, 0);
}

void aid_action_attack_short_v12(Context_236540 *context)
{
    float approach, limit;
    extern void battle_clear_hit(Character *);
    extern float enemy_get_angle_to_player(const float *);
    extern int aid_approach_speed(Character *, float, float);
    extern unsigned short character_get_animation_frame(Character *);
    extern void aid_play_attack_sound(Character *, float *, float);
    extern void character_set_animation_speed(Character *, short);
    extern int character_is_animation_finished(Character *);
    extern void enemy_set_action(Context_236540 *, int);
    extern void aid_update_collision(Entity_233770 *);
    Character *body = context->character;
    Vector contact;
    switch (context->action_step) {
    case 0:
        {
            float distance, heading;
            aid_play_animation((char *)context, 5067, 1);
            battle_clear_hit(body);
            if (context->alert_level == 2)
                context->rate = 1024;
            else
                context->rate = 0;
            distance = enemy_get_angle_to_player(body->position.v);
            heading = frame_get_seconds();
            enemy_turn_toward_angle(&body->rotation.v[1], body->rotation.v[1], distance, 4.5f * heading);
            ++context->action_step;
        }
        /* Fall through to the initial movement update. */
    case 1:
        aid_approach_speed(body, approach = 0.0f, limit = 1000.0f);
        aid_queue_short_attack(body);
        if (character_get_animation_frame(body) >= 13) {
            aid_play_attack_sound(body, body->position.v, 1.0f);
            ++context->action_step;
        }
        break;
    case 2:
        aid_approach_speed(body, 0.0f, 1000.0f);
        aid_queue_short_attack(body);
        if (character_get_animation_frame(body) >= 18) {
            character_set_animation_speed(body, (short)((context->rate * 60) / 60));
            ++context->action_step;
        }
        break;
    case 3:
        aid_approach_speed(body, 0.0f, 1000.0f);
        aid_queue_short_attack(body);
        if (character_is_animation_finished(body)) {
            enemy_set_action(context, 2);
            context->attack_cooldown = 1.0f;
        }
        break;
    }
    body->move_angle = body->rotation.v[1];
    aid_apply_velocity((Context *)context);
    if (aid_notice_target((Vector *)&contact, (Actor2 *)context, 1.2566370964050293f, 5000.0f))
        sh3_copy_quad(&context->target_position, &contact);
    aid_update_height((Context *)context);
    aid_update_collision((Entity_233770 *)context);
}

void aid_queue_long_attack(Object_236780 *object)
{
    extern int battle_queue_attack(void *, int, int, int);
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0x54, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0x55, 1);
    battle_attack_clear(object, 2);
    battle_queue_attack(object, 0, 0x56, 2);
}

void aid_action_attack_long_v12(Context_236990 *context)
{
    extern void aid_play_animation(Context_236990 *, int, int);
    extern void battle_clear_hit(Character *);
    extern float enemy_get_angle_to_player(const float *);
    extern int aid_approach_speed(Character *, float, float);
    extern void aid_queue_long_attack(Character *);
    extern unsigned short character_get_animation_frame(Character *);
    extern void aid_play_attack_sound(Character *, float *, float);
    extern void character_set_animation_speed(Character *, short);
    extern int character_is_animation_finished(Character *);
    extern void enemy_set_action(Context_236990 *, int);
    extern void aid_apply_velocity(Context_236990 *);
    extern int aid_notice_target(Vector *, Context_236990 *, float, float);
    extern void aid_update_collision(Entity_233770 *);
    Character *body = context->character;
    Vector contact;
    switch (context->action_step) {
    case 0:
        {
            float distance, heading;
            aid_play_animation(context, 5068, 1);
            battle_clear_hit(body);
            if (context->alert_level == 2)
                context->rate = 1024;
            else
                context->rate = 0;
            distance = enemy_get_angle_to_player(body->position.v);
            heading = frame_get_seconds();
            enemy_turn_toward_angle(&body->rotation.v[1], body->rotation.v[1], distance, 4.5f * heading);
            ++context->action_step;
        }
        /* Fall through to the initial movement update. */
    case 1:
        aid_approach_speed(body, 0.0f, 1000.0f);
        aid_queue_long_attack(body);
        if (character_get_animation_frame(body) >= 18) {
            character_set_animation_speed(body, (short)((context->rate * 60) / 60));
            ++context->action_step;
        }
        break;
    case 2:
        aid_approach_speed(body, 0.0f, 1000.0f);
        aid_queue_long_attack(body);
        if (character_get_animation_frame(body) >= 27) {
            aid_play_attack_sound(body, body->position.v, 1.0f);
            ++context->action_step;
        }
        break;
    case 3:
        aid_approach_speed(body, 0.0f, 1000.0f);
        aid_queue_long_attack(body);
        if (character_is_animation_finished(body)) {
            enemy_set_action(context, 2);
            context->attack_cooldown = 1.0f;
        }
        break;
    }
    body->move_angle = body->rotation.v[1];
    aid_apply_velocity(context);
    if (aid_notice_target(&contact, context, 1.2566370964050293f, 5000.0f))
        sh3_copy_quad(&context->target_position, &contact);
    aid_update_height((Context *)context);
    aid_update_collision((Entity_233770 *)context);
}

int aid_can_attack_player_far(unsigned char * object0)
{
    float value0;

    value0 = *(float *)(object0 + 0x34);
    return enemy_can_see_player_unobstructed(object0, (object0 + 0x20), value0, 0.7853982f, 1300.0f);
}

void aid_queue_attack(Character *arg0)
{
    battle_attack_clear(arg0, 0);
    battle_queue_attack(arg0, 0, 0x57, 0);
}

void aid_action_attack(S236c40 *a0) {
    float approach, limit;
    extern void battle_clear_hit(Character *);
    extern int aid_approach_speed(Character *, float, float);
    extern int character_get_animation_frame(Character *);
    extern void aid_play_attack_sound(Character *, void *, float);
    extern int character_is_animation_finished(Character *);
    extern void enemy_set_action(S236c40 *, int);
    extern void player_get_position(void *);
    extern void enemy_clear_shared_flag_6(S236c40 *);
    Character *s0 = a0->character;

    switch (a0->action_step) {
    case 0:
        aid_play_animation((char *)a0, 0x13db, 1);
        battle_clear_hit(s0);
        a0->action_step++;
    case 1:
        aid_approach_speed(s0, approach = 0.0f, 1000.0f);
        aid_queue_attack(s0);
        if ((unsigned short)character_get_animation_frame(s0) >= 6) {
            aid_play_attack_sound(s0, (char *)s0 + 0x20, 1.0f);
            a0->action_step++;
        }
        break;
    case 2:
        aid_approach_speed(s0, 0.0f, limit = 1000.0f);
        aid_queue_attack(s0);
        if (character_is_animation_finished(s0) != 0) {
            enemy_set_action(a0, 2);
            player_get_position((char *)a0 + 0x10);
            enemy_clear_shared_flag_6(a0);
        }
        break;
    }
    s0->move_angle = s0->rotation.v[1];
    aid_apply_velocity((Context *)a0);
    aid_update_height((Context *)a0);
    aid_update_collision((Entity_233770 *)a0);
}

int aid_can_attack_player_close(const Character *record)
{
    float distance = enemy_trace_to_player(record, record->position.v);
    if (distance <= 0.0f) {
        if (-distance <= 750.0f) {
            return 1;
        }
    }
    return 0;
}

void aid_queue_double_attack(Object_236780 *object)
{
    extern void battle_attack_clear(void *, int);
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0x58, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0x59, 1);
}

static inline int probe_contact_236e40(float angle, float distance, Vector *out, Obj_236e40 *actor)
{
    return aid_notice_target((Vector *)out, (Actor2 *)actor, angle, distance);
}
void aid_action_attack_double(Obj_236e40 *a0) {
    extern int aid_approach_speed(Character *, float, float);
    extern int character_get_animation_frame(Character *);
    extern void aid_play_attack_sound(Character *, float *, float);
    extern int character_is_animation_finished(Character *);
    extern void enemy_set_action(Obj_236e40 *, int);
    extern void aid_update_collision(Entity_233770 *);
    Character *ent = a0->character;
    Vector v;
    float angle, distance;
    switch (a0->action_step) {
    case 0:
        aid_play_animation((char *)a0, 0x13de, 1);
        battle_clear_hit(ent);
        a0->action_step++;
    case 1:
        aid_approach_speed(ent, 0.0f, 1000.0f);
        aid_queue_double_attack((Object_236780 *)ent);
        if ((unsigned short)character_get_animation_frame(ent) >= 0) {
            aid_play_attack_sound(ent, ent->position.v, 1.0f);
            a0->action_step++;
        }
        break;
    case 2:
        aid_approach_speed(ent, 0.0f, 1000.0f);
        aid_queue_double_attack((Object_236780 *)ent);
        if ((unsigned short)character_get_animation_frame(ent) >= 0x14) {
            aid_play_attack_sound(ent, ent->position.v, 1.0f);
            a0->action_step++;
        }
        break;
    case 3:
        aid_approach_speed(ent, 0.0f, 1000.0f);
        aid_queue_double_attack((Object_236780 *)ent);
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 2);
            a0->attack_cooldown = 1.0f;
        }
        break;
    }
    ent->move_angle = ent->rotation.v[1];
    aid_apply_velocity((Context *)a0);
    if (probe_contact_236e40(angle = 1.2566371f, distance = 5000.0f, &v, a0)) {
        sh3_copy_quad(&a0->target_position, &v);
    }
    aid_update_height((Context *)a0);
    aid_update_collision((Entity_233770 *)a0);
}

void aid_action_flinch(Context *object)
{
    Body *actor = object->character;
    switch (object->action_step) {
    case 0:
        aid_play_animation((char *)object, 0x13d1, 1);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0xe);
                enemy_set_state(object, 0xe);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else if (aid_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0xe);
                enemy_set_state(object, 1);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else {
                enemy_set_action(object, 2);
                enemy_set_state(object, 0);
            }
        }
        break;
    }
    aid_apply_velocity((Context *)object);
    aid_update_height((Context *)object);
    aid_update_collision((Entity_233770 *)object);
}

void aid_action_flinch_repeat(Context *object)
{
    extern void character_set_animation_speed(Body *actor, int angle);
    Body *actor = object->character;
    switch (object->action_step) {
    case 0:
        aid_play_animation((char *)object, 0x13d1, 0);
        ++object->action_step;
        /* Fall through. */
    case 1:
        character_set_animation_speed(actor, 0x400);
        ++object->action_step;
        break;
    case 2:
        character_set_animation_speed(actor, 0x400);
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0xe);
                enemy_set_state(object, 0xe);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else if (aid_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0xe);
                enemy_set_state(object, 1);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else {
                enemy_set_action(object, 2);
                enemy_set_state(object, 0);
            }
        }
        break;
    }
    aid_apply_velocity((Context *)object);
    aid_update_height((Context *)object);
    aid_update_collision((Entity_233770 *)object);
}

void aid_action_flinch_shotgun_front(Context *object)
{
    Body *actor = object->character;
    switch (object->action_step) {
    case 0:
        aid_play_animation((char *)object, 0x13cd, 1);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0xf);
                enemy_set_state(object, 0xd);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else if (aid_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0xf);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else {
                enemy_set_action(object, 2);
                enemy_set_state(object, 0);
            }
        }
        break;
    }
    aid_apply_velocity((Context *)object);
    aid_update_height((Context *)object);
    aid_update_collision((Entity_233770 *)object);
}

void aid_action_flinch_shotgun_back(Context *object)
{
    Body *actor = object->character;
    switch (object->action_step) {
    case 0:
        aid_play_animation((char *)object, 0x13ce, 1);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x10);
                enemy_set_state(object, 0xe);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else if (aid_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0x10);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else {
                enemy_set_action(object, 2);
                enemy_set_state(object, 0);
            }
        }
        break;
    }
    aid_apply_velocity((Context *)object);
    aid_update_height((Context *)object);
    aid_update_collision((Entity_233770 *)object);
}

void aid_action_flinch_side_plus(Context *object)
{
    Body *actor = object->character;
    switch (object->action_step) {
    case 0:
        aid_play_animation((char *)object, 0x13d0, 1);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0xe);
                enemy_set_state(object, 0xe);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else if (aid_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0xe);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else {
                enemy_set_action(object, 2);
                enemy_set_state(object, 0);
            }
        }
        break;
    }
    aid_apply_velocity((Context *)object);
    aid_update_height((Context *)object);
    aid_update_collision((Entity_233770 *)object);
}

void aid_action_flinch_side_minus(Context *object)
{
    Body *actor = object->character;
    switch (object->action_step) {
    case 0:
        aid_play_animation((char *)object, 0x13cf, 1);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0xe);
                enemy_set_state(object, 0xe);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else if (aid_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0xe);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else {
                enemy_set_action(object, 2);
                enemy_set_state(object, 0);
            }
        }
        break;
    }
    aid_apply_velocity((Context *)object);
    aid_update_height((Context *)object);
    aid_update_collision((Entity_233770 *)object);
}

void aid_action_flinch_heavy(Context *object)
{
    Body *actor = object->character;
    switch (object->action_step) {
    case 0:
        aid_play_animation((char *)object, 0x13d2, 1);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0xe);
                enemy_set_state(object, 0xe);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else if (aid_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0xe);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else {
                enemy_set_action(object, 2);
                enemy_set_state(object, 0);
            }
        }
        break;
    }
    aid_apply_velocity((Context *)object);
    aid_update_height((Context *)object);
    aid_update_collision((Entity_233770 *)object);
}

void aid_action_fall(Context *object)
{
    extern void enemy_set_action(Context *object, int phase);
    extern void enemy_set_state(Context *object, int phase);
    Body *actor = object->character;
    switch (object->action_step) {
    case 0:
        aid_play_animation((char *)object, 0x13da, 1);
        ++object->action_step;
        /* fall through */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x19);
                enemy_set_state(object, 0x12);
            } else {
                enemy_set_action(object, 0x12);
                enemy_set_state(object, 0x8);
                aid_start_down_sound((unsigned short *)object);
            }
        }
        break;
    }
    aid_apply_velocity((Context *)object);
    aid_update_height((Context *)object);
    aid_update_collision((Entity_233770 *)object);
}

void aid_action_fall_shotgun_front(Context *object)
{
    extern void enemy_set_action(Context *object, int phase);
    extern void enemy_set_state(Context *object, int phase);
    Body *actor = object->character;
    switch (object->action_step) {
    case 0:
        aid_play_animation((char *)object, 0x13d8, 1);
        ++object->action_step;
        /* fall through */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x19);
                enemy_set_state(object, 0x10);
            } else {
                enemy_set_action(object, 0x11);
                enemy_set_state(object, 0x6);
                aid_start_down_sound((unsigned short *)object);
            }
        }
        break;
    }
    aid_apply_velocity((Context *)object);
    aid_update_height((Context *)object);
    aid_update_collision((Entity_233770 *)object);
}

void aid_action_fall_shotgun_back(Context *object)
{
    extern void enemy_set_action(Context *object, int phase);
    extern void enemy_set_state(Context *object, int phase);
    Body *actor = object->character;
    switch (object->action_step) {
    case 0:
        aid_play_animation((char *)object, 0x13d9, 1);
        ++object->action_step;
        /* fall through */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x19);
                enemy_set_state(object, 0x12);
            } else {
                enemy_set_action(object, 0x12);
                enemy_set_state(object, 0x8);
                aid_start_down_sound((unsigned short *)object);
            }
        }
        break;
    }
    aid_apply_velocity((Context *)object);
    aid_update_height((Context *)object);
    aid_update_collision((Entity_233770 *)object);
}

float aid_get_lying_move_angle(const Pose_237e00 *pose)
{
    extern void sceVu0ApplyMatrix(Vector *, const Matrix *, const Vector *);
    extern float math_vector_heading(const Vector *);
    Vector point, direction;
    Matrix poseTransform, jointTransform;
    const JointView *joint;
    sh3_copy_matrix4(&poseTransform, &pose->world_matrix);
    joint = pose->first_joint->next->next->next->next->next->next;
    sh3_copy_matrix4(&jointTransform, &joint->transform);
    sh3_copy_quad(&point, &joint->transform.row[3]);
    jointTransform.row[3].v[3] = 1.0f;
    jointTransform.row[3].v[2] = 0.0f;
    jointTransform.row[3].v[1] = 0.0f;
    jointTransform.row[3].v[0] = 0.0f;
    sceVu0ApplyMatrix(&point, &poseTransform, &point);
    sh3_vec_direction(&pose->position, &point, &direction);
    return math_vector_heading(&direction);
}

int aid_is_path_ahead_blocked(Pose_237ed0 *pose)
{
    extern void collision_ray_test_floor(Hit *, void *, const Vector *, const Vector *);
    Hit hit;
    Vector start, end, high;
    sh3_copy_quad(&start, &pose->position);
    start.v[1] -= 150.0f;
    math_heading_to_scaled_vector(&end, pose->move_angle, 750.0f);
    sh3_vu_add4(&end, &start, &end);
    enemy_trace_line(&hit, pose, &start, &end);
    if (hit.kind == 0) {
        sh3_copy_quad(&high, &end);
        high.v[1] += 200.0f;
        collision_ray_test_floor(&hit, (void *)pose, &end, &high);
        return hit.kind == 0;
    }
    return 1;
}

void aid_action_get_up_1(Obj2 *a0) {
    extern int character_is_animation_finished(Character *);
    extern void enemy_set_action(Obj2 *, int);
    extern void enemy_set_state(Obj2 *, int);
    Character *sub = a0->character;
    switch (a0->action_step) {
    case 0:
        (*(int *)&sub->speed) = 0;
        aid_play_animation((char *)a0, 0x13d6, 1);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(sub) != 0) {
            enemy_set_action(a0, 2);
            enemy_set_state(a0, 0);
        }
        break;
    }
    aid_update_height((Context *)a0);
    aid_update_collision((Entity_233770 *)a0);
}

void aid_action_get_up_2(Obj2 *a0) {
    extern int character_is_animation_finished(Character *);
    extern void enemy_set_action(Obj2 *, int);
    extern void enemy_set_state(Obj2 *, int);
    Character *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        (*(int *)&ent->speed) = 0;
        aid_play_animation((char *)a0, 0x13d5, 1);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 2);
            enemy_set_state(a0, 0);
        }
        break;
    }
    aid_update_height((Context *)a0);
    aid_update_collision((Entity_233770 *)a0);
}

void aid_action_lying_hit_1(Entity2 *p)
{
    extern void enemy_set_action(Entity2 *,int);
    extern void enemy_set_state(Entity2 *,int);
    extern int character_is_animation_finished(void *);
    float *a=p->character;
    switch(p->action_step){
    case 0:
        aid_play_animation((char *)p,0x13dc,1);
        enemy_clear_flags(a,0x8);
        ++p->action_step;
    case 1:
        p->down_timer=p->down_timer-frame_get_seconds();
        ++p->action_step;
        break;
    case 2:
        p->down_timer=p->down_timer-frame_get_seconds();
        if(character_is_animation_finished(a)) {
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p,0x19);
                enemy_set_state(p,0x10);
            } else if(p->down_timer<=0.0f){
                enemy_set_action(p,0x13);
                enemy_set_state(p,0xc);
                p->down_timer=0.0f;
                enemy_clear_flags(a,0x8);
                aid_start_loop_sound((unsigned short *)p);
            } else {
                enemy_set_action(p,0x11);
                enemy_set_state(p,0x6);
                enemy_set_flags(a,0x8);
                p->down_timer+=0.1f;
            }
        }
        break;
    }
    aid_update_height((Context *)p);
    aid_update_collision((Entity_233770 *)p);
}

void aid_action_lying_hit_1_repeat(Context *object)
{
    extern void enemy_clear_flags(Body *actor, int flag);
    extern void enemy_set_flags(Body *actor, int flag);
    extern void enemy_set_action(Context *object, int phase);
    extern void enemy_set_state(Context *object, int mode);
    Body *actor = object->character;
    switch (object->action_step) {
    case 0:
        aid_play_animation((char *)object, 0x13dc, 0);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        character_set_animation_speed(actor, 0x400);
        object->down_timer -= frame_get_seconds();
        ++object->action_step;
        break;
    case 2:
        character_set_animation_speed(actor, 0x400);
        object->down_timer -= frame_get_seconds();
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x19);
                enemy_set_state(object, 0x10);
            } else if (object->down_timer <= 0.0f) {
                enemy_set_action(object, 0x13);
                enemy_set_state(object, 0xc);
                object->down_timer = 0.0f;
                enemy_clear_flags(actor, 8);
                aid_start_loop_sound((unsigned short *)object);
            } else {
                enemy_set_action(object, 0x11);
                enemy_set_state(object, 6);
                enemy_set_flags(actor, 8);
                object->down_timer += 0.1f;
            }
        }
        break;
    }
    aid_update_height((Context *)object);
    aid_update_collision((Entity_233770 *)object);
}

void aid_action_lying_hit_2(Entity2 *p)
{
    extern void enemy_set_action(Entity2 *,int);
    extern void enemy_set_state(Entity2 *,int);
    extern int character_is_animation_finished(void *);
    float *a=p->character;
    switch(p->action_step){
    case 0:
        aid_play_animation((char *)p,0x13dd,1);
        enemy_clear_flags(a,0x8);
        ++p->action_step;
    case 1:
        p->down_timer=p->down_timer-frame_get_seconds();
        ++p->action_step;
        break;
    case 2:
        p->down_timer=p->down_timer-frame_get_seconds();
        if(character_is_animation_finished(a)) {
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p,0x19);
                enemy_set_state(p,0x12);
            } else if(p->down_timer<=0.0f){
                enemy_set_action(p,0x14);
                enemy_set_state(p,0xc);
                p->down_timer=0.0f;
                enemy_clear_flags(a,0x8);
                aid_start_loop_sound((unsigned short *)p);
            } else {
                enemy_set_action(p,0x12);
                enemy_set_state(p,0x8);
                enemy_set_flags(a,0x8);
                p->down_timer+=0.1f;
            }
        }
        break;
    }
    aid_update_height((Context *)p);
    aid_update_collision((Entity_233770 *)p);
}

void aid_action_lying_hit_2_repeat(Context *object)
{
    extern void enemy_clear_flags(Body *actor, int flag);
    extern void enemy_set_flags(Body *actor, int flag);
    extern void enemy_set_action(Context *object, int phase);
    extern void enemy_set_state(Context *object, int mode);
    Body *actor = object->character;
    switch (object->action_step) {
    case 0:
        aid_play_animation((char *)object, 0x13dd, 0);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        character_set_animation_speed(actor, 0x400);
        object->down_timer -= frame_get_seconds();
        ++object->action_step;
        break;
    case 2:
        character_set_animation_speed(actor, 0x400);
        object->down_timer -= frame_get_seconds();
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x19);
                enemy_set_state(object, 0x12);
            } else if (object->down_timer <= 0.0f) {
                enemy_set_action(object, 0x14);
                enemy_set_state(object, 0xc);
                object->down_timer = 0.0f;
                enemy_clear_flags(actor, 8);
                aid_start_loop_sound((unsigned short *)object);
            } else {
                enemy_set_action(object, 0x12);
                enemy_set_state(object, 0x8);
                enemy_set_flags(actor, 8);
                object->down_timer += 0.1f;
            }
        }
        break;
    }
    aid_update_height((Context *)object);
    aid_update_collision((Entity_233770 *)object);
}

void aid_action_die(Entity_238780 *p)
{
    extern void enemy_set_action(Entity_238780 *,int);
    extern void enemy_set_state(Entity_238780 *,int);
    float *x=p->character;
    float elapsed, timer;
    switch(p->action_step){
    case 0:
        enemy_set_flags(x,8);
        enemy_set_flags(x,4);
        x[0x104/4]=0.0f;
        x[0x110/4]=0.0f;
        if(!p->blood_pool_spawned){
            effect_request_blood_pool(x+8,x,0);
            p->blood_pool_spawned=1;
        }
        ++p->action_step;
    case 1:
        elapsed=frame_get_seconds();
        timer=p->timer-elapsed;
        p->timer=timer;
        if(timer<=0.0f){
            enemy_set_action(p,30);
            enemy_clear_flags(x,8);
            enemy_clear_flags(x,4);
            enemy_set_flags(x,2);
            if(p->direction==16) enemy_set_state(p,20);
            else enemy_set_state(p,21);

        }
        aid_update_height((Context *)p);
        aid_update_collision((Entity_233770 *)p);
        break;
    }
}

void aid_action_dying_hit_1(Context *object)
{
    extern void enemy_clear_flags(Body *actor, int flag);
    extern void enemy_set_action(Context *object, int phase);
    extern void enemy_set_state(Context *object, int mode);
    Body *actor = object->character;
    switch (object->action_step) {
    case 0:
        aid_play_animation((char *)object, 0x13e0, 1);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            enemy_set_action(object, 0x19);
            enemy_set_state(object, 0x10);
        }
        break;
    }
    aid_update_height((Context *)object);
    aid_update_collision((Entity_233770 *)object);
}

void aid_action_dying_hit_1_repeat(Obj3 *a0) {
    extern void character_set_animation_speed(void *, int);
    extern int character_is_animation_finished(void *);
    extern void enemy_set_action(Obj3 *, int);
    extern void enemy_set_state(Obj3 *, int);
    void *s = a0->character;
    switch (a0->action_step) {
    case 0:
        aid_play_animation((char *)a0, 0x13e0, 0);
        enemy_clear_flags(s, 8);
        aid_stop_loop_sound((char *)a0);
        a0->action_step++;
    case 1:
        character_set_animation_speed(s, 0x400);
        a0->action_step++;
        break;
    case 2:
        character_set_animation_speed(s, 0x400);
        if (character_is_animation_finished(s) != 0) {
            enemy_set_action(a0, 0x19);
            enemy_set_state(a0, 0x10);
        }
        break;
    }
    aid_update_height((Context *)a0);
    aid_update_collision((Entity_233770 *)a0);
}

void aid_action_dying_hit_2(Obj3 *a0) {
    extern int character_is_animation_finished(void *);
    extern void enemy_set_action(Obj3 *, int);
    extern void enemy_set_state(Obj3 *, int);
    void *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        aid_play_animation((char *)a0, 0x13e1, 1);
        enemy_clear_flags(ent, 8);
        aid_stop_loop_sound((char *)a0);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 0x19);
            enemy_set_state(a0, 0x12);
        }
        break;
    }
    aid_update_height((Context *)a0);
    aid_update_collision((Entity_233770 *)a0);
}

void aid_action_dying_hit_2_repeat(Obj3 *a0) {
    extern void character_set_animation_speed(void *, int);
    extern int character_is_animation_finished(void *);
    extern void enemy_set_action(Obj3 *, int);
    extern void enemy_set_state(Obj3 *, int);
    void *s = a0->character;
    switch (a0->action_step) {
    case 0:
        aid_play_animation((char *)a0, 0x13e1, 0);
        enemy_clear_flags(s, 8);
        aid_stop_loop_sound((char *)a0);
        a0->action_step++;
    case 1:
        character_set_animation_speed(s, 0x400);
        a0->action_step++;
        break;
    case 2:
        character_set_animation_speed(s, 0x400);
        if (character_is_animation_finished(s) != 0) {
            enemy_set_action(a0, 0x19);
            enemy_set_state(a0, 0x12);
        }
        break;
    }
    aid_update_height((Context *)a0);
    aid_update_collision((Entity_233770 *)a0);
}

void aid_action_dead(Actor_238c00 *p)
{
    int *anim=p->anim;
    switch(p->state){
    case 0:
        enemy_set_flags(anim,2);
        anim[0x104/4]=0;
        anim[0x110/4]=0;
        ++p->state;
    case 1:
        break;
    }
}

void aid_action_start_v4(Object_238c70 *object)
{
    extern int character_is_animation_finished(void *model);
    extern void enemy_set_action(Object_238c70 *object, int phase);
    void *model = object->character;

    switch (object->action_step) {
    case 0:
        aid_play_animation((char *)object, 0x13df, 0);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(model)) {
            enemy_set_action(object, 1);
        }
        break;
    }
    aid_update_height((Context *)object);
}

int aid_approach_speed(float *p,float goal,float speed)
{
    if (!(p[0x104/4] <= goal)) {
        float change=speed*frame_get_seconds();
        p[0x104/4] -= change;
        if (p[0x104/4] <= goal) {
            p[0x104/4] = goal;
            return 1;
        }
    } else {
        float change=speed*frame_get_seconds();
        p[0x104/4] += change;
        if (!(p[0x104/4] < goal)) {
            p[0x104/4] = goal;
            return 1;
        }
    }
    return 0;
}

void aid_apply_velocity(Context *object)
{
    Body *actor = object->character;
    float time = frame_get_seconds();
    float distance = actor->speed * time;
    actor->position[0] += distance * sinf(actor->move_angle);
    actor->position[2] += distance * cosf(actor->move_angle);
}

void aid_play_animation(char *p,int id,int loop)
{
    extern void character_start_animation(void *,int,int,Entry *,void *);
    void *result;
    Entry *entry;
    entry=&enemy_animation_table[id-5000];
    result=character_get_animation_data(*(void **)(p+4));
    character_start_animation(*(void **)(p+4),0,loop?4:2,entry,result);
    *(int *)(p+0x60)=id;
}

void aid_sync_animation_to_speed(char *arg0)
{
    extern void character_set_animation_speed(void *, int);
    int iVar1;

    iVar1 = (int)((*(float *)(arg0 + 0x104) / 600.0f) * 2048.0f) + -0x400;
    if (iVar1 < -0x3ff) {
        iVar1 = -0x3ff;
    }
    character_set_animation_speed(arg0,(short)iVar1);
}

void aid_update_footstep_sound(Obj_238f10 *a0) {
    extern int character_get_animation_frame(Character *);
    Character *ent = a0->character;
    float vol = ent->speed / 800.0f;
    int frame = (unsigned short)character_get_animation_frame(ent);
    int se = (ent->type_variant == 2) ? 0x42eb : 0x4269;
    if (a0->f6a != 0) {
        if (frame >= 0x3e || frame < a0->f68) {
            aid_play_sound(se, vol, ent->position.v);
            a0->f6a = 0;
        }
    } else if (frame >= 0x1f) {
        aid_play_sound(se, vol, ent->position.v);
        a0->f6a = 1;
    }
    a0->f68 = (unsigned short)frame;
}

int aid_play_sound(int id, float volume, float *position)
{
    return sound_se_play_at(id, (void *)position, 0, 0, volume, 10000.0f);
}

void aid_play_hurt_sound(char *arg0, void *position, float volume)
{
    if (*(int *)(arg0 + 0xc4) == 2) {
        aid_play_sound(0x42ed, volume, position);
    }
    else {
        aid_play_sound(0x426b, volume, position);
    }
}

void aid_play_hurt_sound_alt(char *arg0, void *position, float volume)
{
    if (*(int *)(arg0 + 0xc4) == 2) {
        aid_play_sound(0x42ee, volume, position);
    }
    else {
        aid_play_sound(0x426c, volume, position);
    }
}

void aid_play_death_sound(char *arg0, float volume, void *position)
{
    if (*(int *)(arg0 + 0xc4) == 2) {
        aid_play_sound(0x42ef, volume, position);
    }
    else {
        aid_play_sound(0x426d, volume, position);
    }
}

void aid_play_attack_sound(char *arg0, float *position, float volume)
{
    if (*(int *)(arg0 + 0xc4) == 2) {
        aid_play_sound(0x42ea, volume, position);
    }
    else {
        aid_play_sound(17000, volume, position);
    }
}

 void aid_start_loop_sound(unsigned short *p) { if (p[54] != 2) { aid_stop_loop_sound((char *)p); p[54] = 1; } }

 void aid_start_down_sound(unsigned short *p) { if (p[54] != 4) { aid_stop_loop_sound((char *)p); p[54] = 3; } }

void aid_update_loop_sound(Obj *obj) {
    SubObj *sub = obj->sub;
    int s0, s1;
    if (sub->fc4 == 2) {
        s0 = 0x42f0;
        s1 = 0x42ec;
    } else {
        s0 = 0x426e;
        s1 = 0x426a;
    }
    switch (obj->f6c) {
    case 1:
        obj->f88 = aid_play_sound(s0, 1.0f, (float *)sub->f20);
        if (obj->f88 != -1) {
            obj->f6c = 2;
        }
        break;
    case 2:
        sound_se_update_at(s0, 1.0f, sub->f20, 0, 0, obj->f88, 10000.0f);
        break;
    case 3:
        obj->f88 = aid_play_sound(s1, 1.0f, (float *)sub->f20);
        if (obj->f88 != -1) {
            obj->f6c = 4;
        }
        break;
    case 4:
        sound_se_update_at(s1, 1.0f, sub->f20, 0, 0, obj->f88, 10000.0f);
        break;
    case 5:
        break;
    }
}

void aid_stop_loop_sound(char *p)
{
    char *t=p+0;
    int first, second;
    if (*(int *)(*(char **)(p+4)+0xc4)==2) { first=0x42f0; second=0x42ec; }
    else { first=0x426e; second=0x426a; }
    switch (*(unsigned short *)(p+108)) {
    case 2: sound_se_stop(first,*(int *)(t+136)); break;
    case 4: sound_se_stop(second,*(int *)(t+136)); break;
    }
    *(unsigned short *)(t+108)=5;
}
