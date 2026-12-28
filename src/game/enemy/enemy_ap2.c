/* enemy/enemy_ap2: 0x002ba120 to 0x002c21e0. The grouping is well supported. */

#include "character.h"
#include "hit.h"
#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-spatial-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/enemy/enemy_ap2.h"
#include "game/combat/battle_attack_queue.h"
#include "game/combat/battle_interface.h"
#include "game/effect/effect_requests.h"
#include "game/enemy/enemy_common.h"
#include "game/enemy/enemy_manager.h"
#include "game/event/event_main.h"
#include "game/inventory/inventory.h"
#include "game/main/frame_time.h"
#include "game/save/game_data.h"

typedef struct Controller Controller;

typedef struct Obj2 Obj2;
typedef struct Ent Ent;
typedef struct Context Context;
typedef struct Obj3 Obj3;

/* Object fields, handler signatures and settings provisional. */
#define FIELD(p, offset, type) (*(type *)((char *)(p) + (offset)))
#define F(p, offset) FIELD(p, offset, float)
#define H(p, offset) FIELD(p, offset, unsigned short)
typedef void (*Callback)(void *);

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
/* Layout and callee declarations are provisional. */
typedef struct Inner Inner;
typedef struct {
    int unknown;
    Inner *inner;
    char reserved[0x50];
    float factor;
} Object;
/* Inferred hit response state and field names. */

/* Callee declarations and the meanings of the actor fields are provisional. */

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
    float delay;
    int previous;
    int data80[8];
    float knockdown_damage;
    float knockdown_threshold;
    int z;
    char reservedac[0xa4];
    float probability;
    unsigned short data154;
    unsigned short state;
    unsigned short state_step;
    unsigned short action;
    unsigned short action_step;
    unsigned short alert_level;
};
/* The timer and flag meanings are inferred from use.
 * The sound wrapper's source parameter order is provisional. The original
 * call passes the sound ID in a0, position in a1 and gain in f12.
 */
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
} Entity_2bc450;
/* Field meanings and wider state layout are provisional. */
typedef struct { float fields[44]; } State;
typedef struct Obj {
    char pad0[0x10];
    char f10[0x14a];
    unsigned short action;
} Obj;
struct S_2bc5f0 { char a[52]; float f; char b[204]; int x; char c[8]; float g; };
typedef struct Input Input;
typedef struct {
    char hit_position[0x10];
    char hit_direction[0x10];
    unsigned short hit_attack;
} Sub150;
typedef struct {
    char pad0[0x34];
    float f34;
    char pad38[0x118];
    Sub150 f150;
} Sub;
typedef struct {
    int update_callback;
    Sub *character;
    char pad8[0xB8];
    float block_chance;
} Obj_2bc650;
/* The verified height update preserves the object argument for the next call. */

/* Layout and callee signatures are provisional. */
/* The final call uses the object still in a0. Its preceding leaf preserves
   the register. Reintroduce the object parameter with the full unit. */
struct Ent {
    char reserved00[0x20];
    Vector position;
    float other;
    float yaw;
    char beforeRoot[72];
    Joint *first_joint;
    char reserved84[0x80];
    float speed;
    char reserved108[0x8];
    float move_angle;
    char reserved114[0x88];
    float health;
};
struct Context {
    int update_callback;
    Ent *character;
    Vector target_position;
    Vector destination;
    char pad30[32];
    float phase_timer;
    float target_yaw;
    float body_height;
    char pad5c[4];
    int current_animation;
    char reserved64[0x4];
    short seekState;
    short seekResult;
    char reserved6c[0x8];
    float attack_cooldown;
    char reserved78[0x8];
    float sight_scale;
    float hearing_threshold_scale;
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
    float pursue_run_chance;
    char reservedc8[0x94];
    unsigned short action_step;
};
/* Both vector fields are 16-byte aligned. */

typedef struct {
    char beforePosition[0x20];
    Vec4 position;
    char beforeAdjusted[0x60];
    Vec4 body_center;
} State_2bc7b0;
typedef struct Sub_2bc7d0 {
    char pad0[0x20];
    char position[0x10];
} Sub_2bc7d0;
typedef struct Obj_2bc7d0 {
    int update_callback;
    Sub_2bc7d0 *character;
    char pad0[0x50];
    float body_height;
} Obj_2bc7d0;
typedef struct {
    char beforePosition[0x20];
    Vector position;
    char beforeSurface[0xf0];
    Vector surface;
    float ground;
} Actor_2bc810;

typedef struct { int update_callback; float *character; char pad[0x78]; float sight_scale; } Entity_2bd1e0;
typedef struct {
    int update_callback;
    void *character;
} Sub_2bd240;

struct Obj2 {
    int update_callback;
    Character *character;
    char pad0[340];
    unsigned short action_step;
};
/* The argument layout and callee purpose are provisional. */
typedef struct { float reserved[8]; float position[4]; } Object_2bf810;
typedef struct { int update_callback; Object_2bf810 *character; } Holder;
/* Object and callee declarations are provisional. */
typedef struct Object_2bf880 Object_2bf880;

typedef struct Obj_2bf8e0 {
    char update_callback[4];
    Character *character;
    char pad1[0x8];
    Vec4 target_position;
    char pad2[0x54];
    float attack_cooldown;
    char pad3[0xe4];
    unsigned short action_step;
} Obj_2bf8e0;
typedef struct {
    int update_callback;
    float *character;
    char beforePosition[8];
    float target_position[4];
    char beforeRange[0x54];
    float attack_cooldown;
    char beforeState[0xe4];
    unsigned short action_step;
} Entity_2bfb60;
typedef struct { int update_callback; float *character; char data[0x154]; unsigned short action_step; } Entity_2c0130;
typedef struct { int update_callback; float *character; float before[20],body_height,after[64]; unsigned short action_step; } Entity_2c0ab0;
typedef struct { int update_callback; float *character; char pad[0x48]; float phase_timer; char gap[0x108]; unsigned short action_step; } Entity_2c0f60;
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
} Entity_2c16e0;
struct Obj3 {
    int update_callback;
    void *character;
    char reserved08[0x58];
    int current_animation;
    char beforeFrame[80];
    unsigned short frame;
    char reservedb6[0xa6];
    unsigned short action_step;
};
typedef struct { int first; void *anim; char unknown[0x154]; unsigned short state; } Actor_2c1b20;
/* Names, field roles, and callee declarations are provisional. */
typedef struct {
    char reserved[0x20];
    float position[3];
    char unknown[0xd8];
    float speed;
    char padding[8];
    float move_angle;
} Actor_2c1d20;
typedef struct { int update_callback; Actor_2c1d20 *character; } Object_2c1d20;
typedef struct { char work[0xc]; } AnimClip;
typedef struct { int update_callback; float *character; char beforeSound[0xa8]; int loop_sound_handle; unsigned short frame, phase, loop_sound_state; } Entity_2c1eb0;
typedef struct {
    int update_callback;
    char *character;
    char pad08[0xac];
    unsigned short fb4;
    unsigned short fb6;
} Obj_2c1f70;

extern void sceVu0ApplyMatrix(Vector *, const Matrix *, const Vector *);
extern float cosf(float);
extern float sinf(float angle);
extern int sound_se_play_at(int, void *, int, int, float, float);
extern void sound_se_update_at(int,float,float *,int,int,int,float);
extern void sound_se_stop(int,int);
extern void player_get_position(void *);
extern void player_get_rotation(Vector *);
extern void game_data_count_enemy_kill(int, int);
extern float math_wrap_angle(float);
extern float math_vector_heading(const void *);
extern void math_heading_to_scaled_vector(Vector *, float, float);
extern int math_random_int(void);
extern float math_random_float(void);
extern void collision_ray_test_floor(Hit *, void *, const Vector *, const Vector *);
extern void *character_get_animation_data(void *);
extern void character_set_update_callback(void *, void (*)(void *));
extern void character_start_animation(void *, int, int, const void *, void *);
extern void character_set_animation_speed(void *, int);
extern int character_is_animation_finished(void *);
extern unsigned short character_get_animation_frame(void *);
extern void character_set_animation_frame(void *,int);
extern void battle_clear_hit(void *);
extern void battle_attack_clear(void *, int);
extern void battle_collect_hits(Character *);
extern void effect_request_bullet_impact(Damage *,Vector *,int);
extern void enemy_clear_hit_result(Damage *);
extern void enemy_set_flags(void *,int);
extern void enemy_clear_flags(void *, int);
extern int enemy_turn_toward_angle(float *, float, float, float);
extern void enemy_save_previous_transform(Inner *inner);
extern void enemy_submit_body_collision(Sub_2bc7d0 *, char *, int, char *, int, void *, float, float, float, float);
extern float enemy_get_angle_to_player(void *);
extern int enemy_can_see_player_unobstructed(unsigned char *, unsigned char *, float, float, float);
extern void enemy_set_state(void *, int);
extern void enemy_set_action(void *, int);
extern float enemy_trace_to_player(Object_2bf810 *object, const float *sample);
extern int enemy_find_detour_by_angle(Vector *, Ent *, const Vector *, const Vector *, float, float, float);
extern int enemy_find_detour_eight_way(Vector *, Ent *, const Vector *, const Vector *, float);
extern float enemy_get_sense_scale(void *);
extern int enemy_notices_flashlight(void *, float);
extern void enemy_set_update_callback(void *, void (*)(void *));
extern int enemy_get_heard_sound(Vector *, float *);
extern void effect_request_hit_impact(Damage *,Vector *,int);
extern void ap2_update_initial_animation(unsigned char *p);
extern void ap2_update_low(Object *object);
extern void ap2_update_mid(Object *object);
extern void ap2_update_high(Object *object);
extern void ap2_handle_damage(Controller *ctrl);
extern int ap2_check_death(Entity_2bc450 *entity, unsigned short id);
static int ap2_check_knockdown(Controller *p);
extern int ap2_check_stagger(State *state);
extern void ap2_pursue_after_hit(Obj *a0);
extern void ap2_stop_movement(struct S_2bc5f0 *p, void *unused2, float unused3);
extern void ap2_apply_knockback(Character *actor, Input *input, float scale);
extern int ap2_can_block_hit(Obj_2bc650 *o);
static void ap2_update_height(Context *actor);
extern void ap2_update_center_point(State_2bc7b0 *state, float offset);
extern void ap2_update_collision(Obj_2bc7d0 *a0);
extern int ap2_snap_to_ground_alt;
extern int ap2_notice_target(Vector *result, const Context *object, float angle, float range);
extern int ap2_can_see_player(float *result,Entity_2bd1e0 *p,float bearing,float ratio);
extern int ap2_notices_flashlight(void *a0, Sub_2bd240 *a1);
extern int ap2_can_hear_sound(Vector *result, const Context *object);
extern void ap2_action_start(Obj2 *a0);
extern void ap2_update_wander(Context *actor);
extern void ap2_action_wander_low(Context *object);
extern void ap2_action_wander_mid(Context *object);
extern void ap2_action_wander_high(Context *actor);
extern void ap2_update_run_around(Context *actor);
extern void ap2_action_run_around_low(Context *actor);
extern void ap2_action_run_around_mid(Context *actor);
extern void ap2_action_run_around_high(Context *a0);
extern void ap2_start_pursuit(Context *object, const Vector *position);
extern void ap2_update_walk_to_target(Context *actor);
extern void ap2_action_pursue_walk(Context *actor, float threshold);
extern void ap2_action_pursue_run(Context *actor, float heading);
extern void ap2_action_block(Obj2 *a0);
static int ap2_can_rest_never(Context *actor);
extern void ap2_action_unused_rest(Context *a0);
extern int ap2_try_attack(Context *a0, float f12);
extern int ap2_is_walk_attack_in_range(Holder *holder);
extern void ap2_queue_walk_attack_1(Object_2bf880 *object);
extern void ap2_action_walk_attack_1(Obj_2bf8e0 *a0);
extern void ap2_queue_walk_attack_2(Object_2bf880 *object);
extern void ap2_action_walk_attack_2(Entity_2bfb60 *p);
extern int ap2_is_run_attack_in_range(Holder *holder);
extern void ap2_action_run_attack_1(Entity_2bfb60 *p);
extern void ap2_queue_run_attack_2(Object_2bf880 *object);
extern void ap2_action_run_attack_2(Entity_2bfb60 *p);
extern void ap2_queue_far_attack(Object_2bf880 *object);
extern void ap2_action_far_attack(Entity_2c0130 *p);
extern void ap2_action_flinch(Context *object);
extern void ap2_action_flinch_repeat(Context *p);
extern void ap2_action_flinch_shotgun_front(Context *object);
extern void ap2_action_flinch_shotgun_back(Context *object);
extern void ap2_action_flinch_side_plus(Context *object);
extern void ap2_action_flinch_side_minus(Context *object);
extern void ap2_action_flinch_heavy(Context *object);
extern void ap2_action_fall(Entity_2c0ab0 *p);
extern void ap2_action_fall_shotgun_front(Context *a0);
extern void ap2_action_fall_heavy(Entity_2c0ab0 *p);
extern void ap2_action_lie_1(Entity_2c0f60 *p);
extern void ap2_action_lie_2(Entity_2c0f60 *p);
extern void ap2_action_get_up_1(Obj2 *a0);
extern void ap2_action_get_up_2(Obj2 *a0);
extern void ap2_action_lying_hit_1(Context *object);
extern void ap2_action_lying_hit_1_repeat(Context *object);
extern void ap2_action_lying_hit_2(Context *object);
extern void ap2_action_lying_hit_2_repeat(Context *object);
extern void ap2_action_die(Entity_2c16e0 *p);
extern void ap2_action_dying_hit_1(Obj3 *a0);
extern void ap2_action_dying_hit_1_repeat(Obj3 *a0);
extern void ap2_action_dying_hit_2(Obj3 *a0);
extern void ap2_action_dying_hit_2_repeat(Obj3 *a0);
extern void ap2_action_dead(Actor_2c1b20 *p);
extern int ap2_brake_to_stop(Context *o);
extern void ap2_apply_velocity(Object_2c1d20 *object);
extern void ap2_play_animation(Obj3 *p,int clip,int kind);
extern void ap2_update_walk_footsteps(Entity_2c1eb0 *p);
extern void ap2_update_run_footsteps(Obj_2c1f70 *a0);
extern void ap2_update_loop_sound(Entity_2c1eb0 *p);
extern void ap2_stop_loop_sound(Context *p);
extern void effect_request_blood_pool(void *,void *,int);
extern AnimClip enemy_animation_table[];
extern const unsigned char ap2_initial_animation_clip[];
extern const unsigned char ap2_first_pose_corpse_animation_clip[];
extern const unsigned char ap2_second_pose_corpse_animation_clip[];
extern const Vector ap2_attack_source_axis;

static void ap2_update_height(Context *actor)
{
    Joint *node=actor->character->first_joint;
    Vector position;
    int i;
    for (i=0;i<9;++i)
        node=node->next;
    sh3_copy_quad(&position,&node->world.row[3]);
    actor->body_height=25.0f-position.v[1];
}

void ap2_action_run_around_high(Context *a0) {
    extern void ap2_update_collision(Obj_2bc7d0 *);
    Ent *ent = a0->character;
    float pos[4];
    ap2_update_run_around(a0);
    ent->move_angle = ent->yaw;
    ap2_apply_velocity((Object_2c1d20 *)a0);
    ap2_sync_run_animation((int)ent);
    ap2_update_run_footsteps((Obj_2c1f70 *)a0);
    if (enemy_test_shared_flags(0x1e))
        goto transition;
    if (ap2_try_attack(a0, 1.0f)) {
        ap2_update_height(a0);
        ap2_update_collision((Obj_2bc7d0 *)a0);
        return;
    }
    goto checkPosition;
transition:
    enemy_set_action(a0, 1);
    ap2_update_height(a0);
    ap2_update_collision((Obj_2bc7d0 *)a0);
    goto done;
checkPosition:
    if (ap2_notice_target((Vector *)pos, a0, 1.2566371f, 5000.0f)) {
        ap2_start_pursuit(a0, (const Vector *)pos);
        ap2_update_height(a0);
        ap2_update_collision((Obj_2bc7d0 *)a0);
    } else if (ap2_can_rest_never(a0)) {
        enemy_set_action(a0, 6);
        ap2_update_height(a0);
        ap2_update_collision((Obj_2bc7d0 *)a0);
    } else {
        ap2_update_height(a0);
        ap2_update_collision((Obj_2bc7d0 *)a0);
    }
done:
    return;
}

void ap2_action_run_around_low(Context *actor)
{
    Ent *anim = actor->character;
    Vector target;

    ap2_update_run_around(actor);
    anim->move_angle = anim->yaw;
    ap2_apply_velocity((Object_2c1d20 *)actor);
    ap2_sync_run_animation((int)anim);
    ap2_update_run_footsteps((Obj_2c1f70 *)actor);
    if (!enemy_test_shared_flags(0x1e)) {
        if (ap2_try_attack(actor, -1.0f)) {
            ap2_update_height(actor);
            ap2_update_collision((Obj_2bc7d0 *)actor);
            return;
        }
    } else {
        enemy_set_action(actor, 1);
        ap2_update_height(actor);
        ap2_update_collision((Obj_2bc7d0 *)actor);
        return;
    }

    if (ap2_notice_target(&target, actor, 1.2566371f, 5000.0f)) {
        enemy_set_action(actor, 3);
        sh3_transfer_quad(&target, &actor->target_position);
        ap2_update_height(actor);
        ap2_update_collision((Obj_2bc7d0 *)actor);
        return;
    }
    if (ap2_can_rest_never(actor)) {
        enemy_set_action(actor, 6);
        ap2_update_height(actor);
        ap2_update_collision((Obj_2bc7d0 *)actor);
        return;
    }
    ap2_update_height(actor);
    ap2_update_collision((Obj_2bc7d0 *)actor);
}

void ap2_action_run_around_mid(Context *actor)
{
    Ent *anim = actor->character;
    Vector target;

    ap2_update_run_around(actor);
    anim->move_angle = anim->yaw;
    ap2_apply_velocity((Object_2c1d20 *)actor);
    ap2_sync_run_animation((int)anim);
    ap2_update_run_footsteps((Obj_2c1f70 *)actor);
    if (!enemy_test_shared_flags(0x1e)) {
        if (ap2_try_attack(actor, 0.5f)) {
            ap2_update_height(actor);
            ap2_update_collision((Obj_2bc7d0 *)actor);
            return;
        }
    } else {
        enemy_set_action(actor, 1);
        ap2_update_height(actor);
        ap2_update_collision((Obj_2bc7d0 *)actor);
        return;
    }

    if (ap2_can_see_player((float *)&target, (Entity_2bd1e0 *)actor, 1.2566371f, 5000.0f)) {
        ap2_start_pursuit(actor, &target);
        ap2_update_height(actor);
        ap2_update_collision((Obj_2bc7d0 *)actor);
        return;
    }
    if (ap2_notices_flashlight((void *)&target, (Sub_2bd240 *)actor)) {
        enemy_set_action(actor, 3);
        sh3_transfer_quad(&target, &actor->target_position);
        ap2_update_height(actor);
        ap2_update_collision((Obj_2bc7d0 *)actor);
        return;
    }
    if (ap2_can_hear_sound(&target, actor)) {
        enemy_set_action(actor, 3);
        sh3_transfer_quad(&target, &actor->target_position);
        ap2_update_height(actor);
        ap2_update_collision((Obj_2bc7d0 *)actor);
        return;
    }
    if (ap2_can_rest_never(actor)) {
        enemy_set_action(actor, 6);
        ap2_update_height(actor);
        ap2_update_collision((Obj_2bc7d0 *)actor);
        return;
    }
    ap2_update_height(actor);
    ap2_update_collision((Obj_2bc7d0 *)actor);
}

void ap2_update_run_around(Context *actor)
{
    Ent *skeleton = actor->character;
    switch (actor->action_step) {
    case 0:
        if (actor->current_animation != 0x14b4)
            ap2_play_animation((Obj3 *)actor, 0x14b4, 1);
        ap2_pick_run_attack((int)actor);
        ap2_stop_loop_sound(actor);
        ++actor->action_step;
    case 1:
        actor->phase_timer = 2.0f + 4.0f * math_random_float();
        actor->target_yaw = math_wrap_angle((2.0f * math_random_float()) * 3.1415927f - 3.1415927f);
        ++actor->action_step;
    case 2:
        ap2_approach_speed((float *)skeleton, 2500.0f);
        if (enemy_turn_toward_angle(&skeleton->yaw, skeleton->yaw,
                         actor->target_yaw, 3.0f * frame_get_seconds()))
            ++actor->action_step;
        actor->phase_timer -= frame_get_seconds();
        if (actor->phase_timer <= 0)
            actor->action_step = 1;
        break;
    case 3: {
        Vector base, ahead, hit, delta;
        float speed;
        ap2_approach_speed((float *)skeleton, 2500.0f);
        actor->phase_timer -= frame_get_seconds();
        if (actor->phase_timer <= 0)
            actor->action_step = 1;

        sh3_copy_quad(&base, &skeleton->position);
        base.v[1] -= 150.0f;
        speed = 2000.0f * actor->sight_scale;
        math_heading_to_scaled_vector(&ahead, skeleton->yaw, speed);
        sh3_vu_add4(&ahead, &base, &ahead);
        switch (enemy_find_detour_by_angle(&hit, skeleton, &base, &ahead,
                            0.7853982f, 0.3926991f, speed)) {
        case 0:
            actor->phase_timer = 2.0f + 4.0f * math_random_float();
            if ((math_random_int() >> 10) & 1)
                actor->target_yaw = math_wrap_angle(3.1415927f + skeleton->yaw);
            else
                actor->target_yaw = math_wrap_angle(skeleton->yaw - 3.1415927f);
            actor->action_step = 2;
            break;
        case 1:
            actor->phase_timer = 2.0f + 4.0f * math_random_float();
            sh3_vec_direction(&base, &hit, &delta);
            actor->target_yaw = math_vector_heading(&delta);
            actor->action_step = 2;
            break;
        case 2:
            break;
        }
        break;
    }
    }
}

void ap2_action_pursue_walk(Context *actor, float threshold)
{
    extern void enemy_set_action(Context *, int);
    Ent *anim = actor->character;
    Vector target;

    ap2_update_walk_to_target(actor);
    anim->move_angle = anim->yaw;
    ap2_apply_velocity((Object_2c1d20 *)actor);
    ap2_sync_walk_animation((int)anim);
    ap2_update_walk_footsteps((Entity_2c1eb0 *)actor);
    if (!enemy_test_shared_flags(0x1e)) {
        if (ap2_try_attack(actor, threshold)) {
            ap2_update_height(actor);
            ap2_update_collision((Obj_2bc7d0 *)actor);
            return;
        }
    } else {
        enemy_set_action(actor, 1);
        ap2_update_height(actor);
        ap2_update_collision((Obj_2bc7d0 *)actor);
        return;
    }

    if (ap2_notice_target(&target, actor, 1.2566371f, 5000.0f)
        && !(sh3_distance3(target.v, actor->target_position.v) < 500.0f)) {
        enemy_set_action(actor, 3);
        sh3_transfer_quad(&target, &actor->target_position);
        ap2_update_height(actor);
        ap2_update_collision((Obj_2bc7d0 *)actor);
        return;
    }
    if (ap2_can_rest_never(actor)) {
        enemy_set_action(actor, 6);
        ap2_update_height(actor);
        ap2_update_collision((Obj_2bc7d0 *)actor);
        return;
    }
    ap2_update_height(actor);
    ap2_update_collision((Obj_2bc7d0 *)actor);
}

void ap2_action_pursue_run(Context *actor, float heading)
{
    extern void enemy_set_action(Context *, int);
    Ent *motion = actor->character;
    Vector result, direction, ground, end;

    switch (actor->action_step) {
    case 0:
        if (actor->current_animation != 0x14b4)
            ap2_play_animation((Obj3 *)actor, 0x14b4, 1);
        ap2_pick_run_attack((int)actor);
        ap2_stop_loop_sound(actor);
        actor->phase_timer = 0.0f;
        sh3_copy_quad(&ground, &motion->position);
        ground.v[3] = 1.0f;
        ground.v[1] -= 150.0f;
        sh3_copy_quad(&end, &actor->target_position);
        end.v[3] = 1.0f;
        end.v[1] -= 150.0f;
        if (enemy_find_detour_eight_way(&result, motion, &ground, &end, 2000.0f * actor->sight_scale)) {
            result.v[1] += 150.0f;
            sh3_copy_quad(&actor->destination, &result);
            ++actor->action_step;
        } else {
            enemy_set_action(actor, 2);
            break;
        }
    case 1: {
        float target, range, height, homogeneous;
        ap2_approach_speed((float *)motion, 2500.0f);
        actor->phase_timer += frame_get_seconds();
        if (!(actor->phase_timer < 3.0f)) {
            actor->phase_timer = 0.0f;
            actor->action_step = 2;
        }
        sh3_vec_direction(&motion->position, &actor->destination, &direction);
        target = math_vector_heading(&direction);
        if (enemy_turn_toward_angle(&motion->yaw, motion->yaw, target, 3.0f * frame_get_seconds()))
            actor->phase_timer = 0.0f;
        if (sh3_spatial_distance(actor->target_position.v, motion->position.v) <= 500.0f) {
            enemy_set_action(actor, 2);
            break;
        }
        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= (height = 150.0f);
        ground.v[3] = (homogeneous = 1.0f);
        range = 2000.0f * actor->sight_scale;
        if (sh3_distance3(motion->position.v, actor->destination.v) <= 500.0f) {
            float angle;
            sh3_copy_quad(&end, &actor->target_position);
            end.v[1] -= height;
            end.v[3] = homogeneous;
            if (enemy_find_detour_eight_way(&result, motion, &ground, &end, range)) {
                result.v[1] += 150.0f;
                sh3_vec_direction(&motion->position, &result, &direction);
                angle = math_wrap_angle(motion->yaw - math_vector_heading(&direction));
                if (!(angle < -0.7853982f) && angle <= 0.7853982f) {
                    enemy_set_action(actor, 2);
                    break;
                }
                sh3_copy_quad(&actor->destination, &result);
            } else {
                enemy_set_action(actor, 2);
            }
        } else {
            sh3_copy_quad(&end, &actor->destination);
            end.v[1] -= height;
            end.v[3] = homogeneous;
            if (enemy_find_detour_by_angle(&result, motion, &ground, &end, 0.7853982f, 0.3926991f, range)) {
                result.v[1] += 150.0f;
                sh3_copy_quad(&actor->destination, &result);
            } else {
                enemy_set_action(actor, 2);
            }
        }
        break;
    }
    case 2: {
        float target, range, height, homogeneous;
        ap2_approach_speed((float *)motion, 1250.0f);
        sh3_vec_direction(&motion->position, &actor->destination, &direction);
        target = math_vector_heading(&direction);
        if (enemy_turn_toward_angle(&motion->yaw, motion->yaw, target, 3.0f * frame_get_seconds()))
            actor->action_step = 1;
        if (sh3_spatial_distance(actor->target_position.v, motion->position.v) <= 500.0f) {
            enemy_set_action(actor, 2);
            break;
        }
        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= (height = 150.0f);
        ground.v[3] = (homogeneous = 1.0f);
        range = 2000.0f * actor->sight_scale;
        if (sh3_distance3(motion->position.v, actor->destination.v) <= 500.0f) {
            float angle;
            sh3_copy_quad(&end, &actor->target_position);
            end.v[1] -= height;
            end.v[3] = homogeneous;
            if (enemy_find_detour_eight_way(&result, motion, &ground, &end, range)) {
                result.v[1] += 150.0f;
                sh3_vec_direction(&motion->position, &result, &direction);
                angle = math_wrap_angle(motion->yaw - math_vector_heading(&direction));
                if (!(angle < -0.7853982f) && angle <= 0.7853982f) {
                    enemy_set_action(actor, 2);
                    break;
                }
                sh3_copy_quad(&actor->destination, &result);
                actor->action_step = 1;
            } else {
                enemy_set_action(actor, 2);
            }
        } else {
            sh3_copy_quad(&end, &actor->destination);
            end.v[1] -= height;
            end.v[3] = homogeneous;
            if (enemy_find_detour_by_angle(&result, motion, &ground, &end, 0.7853982f, 0.3926991f, range)) {
                result.v[1] += 150.0f;
                sh3_copy_quad(&actor->destination, &result);
                actor->action_step = 1;
            } else {
                enemy_set_action(actor, 2);
            }
        }
        break;
    }
    }

    motion->move_angle = motion->yaw;
    ap2_apply_velocity((Object_2c1d20 *)actor);
    ap2_sync_run_animation((int)motion);
    ap2_update_run_footsteps((Obj_2c1f70 *)actor);

    if (!enemy_test_shared_flags(30)) {
        if (ap2_try_attack(actor, heading)) {
            ap2_update_height(actor);
            ap2_update_collision((Obj_2bc7d0 *)actor);
            return;
        }
    } else {
        enemy_set_action(actor, 1);
        ap2_update_height(actor);
        ap2_update_collision((Obj_2bc7d0 *)actor);
        return;
    }
    if (ap2_notice_target(&result, actor, 1.2566371f, 5000.0f)) {
        if (!(sh3_distance3(result.v, actor->target_position.v) < 500.0f)) {
            enemy_set_action(actor, 4);
            sh3_copy_quad(&actor->target_position, &result);
            ap2_update_height(actor);
            ap2_update_collision((Obj_2bc7d0 *)actor);
            return;
        }
    }
    if (ap2_can_rest_never(actor)) {
        enemy_set_action(actor, 6);
        ap2_update_height(actor);
        ap2_update_collision((Obj_2bc7d0 *)actor);
        return;
    }
    ap2_update_height(actor);
    ap2_update_collision((Obj_2bc7d0 *)actor);
}

static int ap2_can_rest_never(Context *actor) { return 0; }

/* SH3_RODATA 0x003c75a0 */
void ap2_action_unused_rest(Context *a0) {
    Ent *ent = a0->character;
    Vector buf;
    unsigned phase=a0->action_step;
    switch (phase) {
    case 0:
        a0->action_step=phase+1;
    case 1:
        if (ap2_brake_to_stop(a0)) {
            ap2_play_animation((Obj3 *)a0, 0x14b9, 1);
            a0->action_step++;
        }
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            ap2_play_animation((Obj3 *)a0, 0x14b8, 0);
            a0->phase_timer = 0.0f;
            ap2_start_loop_sound((unsigned short *)a0);
            a0->action_step++;
        }
        break;
    case 3:
        a0->phase_timer += frame_get_seconds();
        if (!ap2_can_rest_never(a0)) {
            ap2_play_animation((Obj3 *)a0, 0x14ba, 1);
            a0->phase_timer = 0.0f;
            ap2_stop_loop_sound(a0);
            a0->action_step = 4;
        } else if (!(a0->phase_timer < 5.0f)) {
            ap2_play_animation((Obj3 *)a0, 0x14ba, 1);
            a0->phase_timer = 0.0f;
            ap2_stop_loop_sound(a0);
            a0->action_step = 5;
        }
        break;
    case 4:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 2);
            goto update;
        }
        break;
    case 5:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 1);
        }
        break;
    }
update:
    ent->move_angle = ent->yaw;
    ap2_apply_velocity((Object_2c1d20 *)a0);
    if (ap2_notice_target(&buf, a0, 1.2566371f, 5000.0f)) {
        enemy_set_action(a0, 3);
        sh3_transfer_quad(&buf,&a0->target_position);
        ap2_update_height(a0);
        ap2_update_collision((Obj_2bc7d0 *)a0);
    } else {
        ap2_update_height(a0);
        ap2_update_collision((Obj_2bc7d0 *)a0);
    }
}

void ap2_init(void *object)
{
    extern void ap2_update_low(void *);
    extern void ap2_update_mid(void *);
    extern void ap2_update_high(void *);
    extern void ap2_update_initial_animation(void *);
    void *actor = FIELD(object, 4, void *);
    switch (game_data_get_action_level()) {
    case 0:
    case 1:
        enemy_set_update_callback(object, ap2_update_low);
        F(actor, 0x19c) = F(actor, 0x1a0) = 400.0f + 50.0f * (frame_get_seconds() - 0.5f);
        F(object, 0xa4) = 50.0f;
        F(object, 0xac) = 15.0f;
        F(object, 0xc0) = -1.0f;
        F(object, 0xc4) = -1.0f;
        break;
    case 2:
        enemy_set_update_callback(object, ap2_update_mid);
        F(actor, 0x19c) = F(actor, 0x1a0) = 500.0f + 50.0f * (frame_get_seconds() - 0.5f);
        F(object, 0xa4) = 80.0f;
        F(object, 0xac) = 20.0f;
        F(object, 0xc0) = 0.2f;
        F(object, 0xc4) = 0.5f;
        break;
    case 3:
        enemy_set_update_callback(object, ap2_update_high);
        F(actor, 0x19c) = F(actor, 0x1a0) = 600.0f + 50.0f * (frame_get_seconds() - 0.5f);
        F(object, 0xa4) = 100.0f;
        F(object, 0xac) = 25.0f;
        F(object, 0xc0) = 0.5f;
        F(object, 0xc4) = 1.0f;
        break;
    default:
        enemy_set_update_callback(object, ap2_update_high);
        F(actor, 0x19c) = F(actor, 0x1a0) = 600.0f + 50.0f * (frame_get_seconds() - 0.5f);
        F(object, 0xa4) = 100.0f;
        F(object, 0xac) = 25.0f;
        F(object, 0xc0) = 0.5f;
        F(object, 0xc4) = 1.0f;
        break;
    }
    F(object, 0x150) = 10.0f;
    F(object, 0xa0) = 0;
    F(object, 0xa8) = 0;
    character_set_update_callback(actor, ap2_update_initial_animation);
    H(object, 0x15e) = 0;
    enemy_set_state(object, 0);
    enemy_set_action(object, 1);
    H(object, 0xb8) = 5;
    H(object, 0x92) = 0;
    F(actor, 0x104) = 0;
    F(actor, 0x110) = F(actor, 0x34);
}

void ap2_restore_dead(char *p)
{
    char *a=*(char **)(p+4);
    /* The comparison form is inferred from ordered branch and register use. */
    float threshold;
    if(*(float *)(a+0x19c)<=(threshold=0.0f)){
        if(!ap2_get_animation_lie_side(*(unsigned short *)(a+0x10))){
            enemy_set_action(p,0x25);
            *(int *)(p+0x150)=0;
            enemy_set_flags(a,2);
            enemy_set_state(p,0x13);
            *(short *)(p+0xb8)=5;
            *(short *)(p+0x90)=1;
        } else {
            enemy_set_action(p,0x25);
            *(int *)(p+0x150)=0;
            enemy_set_flags(a,2);
            enemy_set_state(p,0x14);
            *(short *)(p+0xb8)=5;
            *(short *)(p+0x90)=1;
        }
    }
}

/* Case labels inferred from a comparison chain. Types and field names provisional. */

int ap2_get_animation_lie_side(int arg0)
{
    switch (arg0) {
    case 0x14a2:
    case 0x14a5:
    case 0x14a6:
    case 0x14a7:
    case 0x14a8:
    case 0x14aa:
    case 0x14ab:
    case 0x14ac:
    case 0x14b2:
    case 0x14b0:
    case 0x14b1:
    case 0x14c2:
        return 1;
    case 0x14a4:
    case 0x14a9:
    case 0x14af:
    case 0x14ad:
    case 0x14ae:
    case 0x14c1:
        return 0;
    default:
        return 1;
    }
}

void ap2_resume_loop_sound(unsigned short *p) { if (p[92]==2) p[92]=1; else if (p[92]==4) p[92]=3; }

void ap2_suspend_loop_sound(char *p)
{
    char *t=p+0;

    if (*(unsigned short *)(p+184)==2) sound_se_stop(0x42f5,*(int *)(t+176));
    else if (*(unsigned short *)(p+184)==4) sound_se_stop(0x42f7,*(int *)(t+176));
}

/* SH3_RODATA 0x003c7200 */
void ap2_get_attack_source(Vector *origin, Vector *direction, const Motion *motion, int attachment)
{
    Vector point, tip, delta;
    Matrix world, jointMatrix;
    Vector reference;
    int depth;
    int i;
    JointView *joint;

    reference = ap2_attack_source_axis;
    sh3_copy_matrix4(&world, &motion->world_matrix);
    joint = motion->first_joint;
    /* Depth is defined for the attachment IDs used by the original dispatch. */
    switch (attachment) {
    case 176:
    case 178:
    case 182:
    case 183:
    case 185:
        depth = 25;
        break;
    case 177:
    case 179:
    case 186:
        depth = 27;
        break;
    case 180:
    case 184:
        depth = 24;
        break;
    case 181:
        depth = 26;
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

void ap2_update_initial_animation(unsigned char *p)
{
    const void *animation;
    switch (*(int *)(p+8)) {
    case 0:
        if (*(unsigned *)(p+0x1c0) & 0x2000) {
            if (*(float *)(p+0x19c) <= 0.0f) {
                if (ap2_get_animation_lie_side(*(unsigned short *)(p+0x10)) == 0) {
                    animation = ap2_first_pose_corpse_animation_clip;
                    character_start_animation(p,0,0,animation,character_get_animation_data(p));
                    character_set_animation_frame(p,0x1b);
                } else {
                    animation = ap2_second_pose_corpse_animation_clip;
                    character_start_animation(p,0,0,animation,character_get_animation_data(p));
                    character_set_animation_frame(p,0x15);
                }
            } else {
                animation = ap2_initial_animation_clip;
                character_start_animation(p,0,0,animation,character_get_animation_data(p));
            }
            ++*(int *)(p+8);
        }
        break;
    case 1:
        break;
    }
}

void ap2_update_low(Object *object)
{
    enemy_save_previous_transform(object->inner);
    ap2_update_sense_scale((char *)object);
    ap2_update_timers((char *)object);
    ap2_handle_damage((Controller *)object);
    ap2_run_action_low((void *)object);
    ap2_update_center_point((State_2bc7b0 *)object->inner, 0.75f * object->factor);
    ap2_update_loop_sound((Entity_2c1eb0 *)object);
}

void ap2_update_mid(Object *object)
{
    enemy_save_previous_transform(object->inner);
    ap2_update_sense_scale((char *)object);
    ap2_update_timers((char *)object);
    ap2_handle_damage((Controller *)object);
    ap2_run_action_mid((void *)object);
    ap2_update_center_point((State_2bc7b0 *)object->inner, 0.75f * object->factor);
    ap2_update_loop_sound((Entity_2c1eb0 *)object);
}

void ap2_update_high(Object *object)
{
    enemy_save_previous_transform(object->inner);
    ap2_update_sense_scale((char *)object);
    ap2_update_timers((char *)object);
    ap2_handle_damage((Controller *)object);
    ap2_run_action_high((void *)object);
    ap2_update_center_point((State_2bc7b0 *)object->inner, 0.75f * object->factor);
    ap2_update_loop_sound((Entity_2c1eb0 *)object);
}

void ap2_update_sense_scale(char *p)
{
    float speed=enemy_get_sense_scale(*(void **)(p+4));
    *(float *)(p+0x80)=*(float *)(p+0x84)=speed;
    if(room_is_lit_or_flashlight_on()!=1){
        if(inventory_has_light()==1) *(float *)(p+0x80)*=0.5f;
        else *(float *)(p+0x80)*=0.25f;
    }
}

void ap2_update_timers(char *p)
{
    float *a=*(float **)(p+4);
    if (!(a[0x19c/4] <= 0.0f)) {
        float dt=frame_get_seconds();
        if (!(*(float *)(p+0xa0) <= dt)) *(float *)(p+0xa0) -= dt;
        else *(float *)(p+0xa0)=0.0f;
        if (!(*(float *)(p+0x74) <= 0.0f)) *(float *)(p+0x74) -= frame_get_seconds();
    }
}

/* SH3_RODATA 0x003c7230 */
/* SH3_RODATA 0x003c7260 */
/* SH3_RODATA 0x003c7290 */
/* SH3_RODATA 0x003c72c0 */
/* SH3_RODATA 0x003c72f0 */
/* SH3_RODATA 0x003c7320 */
/* SH3_RODATA 0x003c7350 */
void ap2_handle_damage(Controller *ctrl)
{
    extern void ap2_stop_movement(Character *,Vector *,float);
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
            result = ap2_can_block_hit((Obj_2bc650 *)ctrl);
            if (result != 0) {
                enemy_set_action(ctrl,5);
                effect_request_bullet_impact(hit,&hit->direction,0);
                ap2_play_sound(0x42fb, 1.0f, &actor->position);
                ap2_stop_movement(actor,&hit->direction,hit->force);
            }
            else {
                ap2_apply_damage((unsigned char *)ctrl);
                result = ap2_check_death((Entity_2bc450 *)ctrl,hit->attack);
                if (result != 0) {
                    enemy_set_action(ctrl,0xd);
                    enemy_set_state(ctrl,0xd);
                    ap2_stop_movement(actor,&hit->direction,hit->force);
                }
                else {
                    result = ap2_check_stagger((State *)ctrl);
                    if (result != 0) {
                        enemy_set_action(ctrl,0xd);
                        enemy_set_state(ctrl,1);
                        ap2_stop_movement(actor,&hit->direction,hit->force);
                        ap2_play_sound(0x42fc, 1.0f, &actor->position);
                    }
                    else {
                        ap2_pursue_after_hit((Obj *)ctrl);
                        ap2_play_sound(0x42fc, 1.0f, &actor->position);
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
            ap2_apply_damage((unsigned char *)ctrl);
            result = ap2_check_death((Entity_2bc450 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0xd);
                enemy_set_state(ctrl,0xd);
                ap2_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = ap2_check_stagger((State *)ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0xd);
                    enemy_set_state(ctrl,2);
                    ap2_stop_movement(actor,&hit->direction,hit->force);
                    ap2_play_sound(0x42fc, 1.0f, &actor->position);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    ap2_pursue_after_hit((Obj *)ctrl);
                    if (ctrl->previous != type) {
                        ap2_play_sound(0x42fc, 1.0f, &actor->position);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                }
            }
            break;
        case 3:
            result = ap2_can_block_hit((Obj_2bc650 *)ctrl);
            if (result != 0) {
                enemy_set_action(ctrl,5);
                effect_request_bullet_impact(hit,&hit->direction,0);
                ap2_play_sound(0x42fb, 1.0f, &actor->position);
                if (hit->attack == 4) {
                    ap2_apply_knockback(actor,(Input *)&hit->direction,hit->force);
                }
                else {
                    ap2_stop_movement(actor,&hit->direction,hit->force);
                }
            }
            else {
                ap2_apply_damage((unsigned char *)ctrl);
                value = math_vector_heading(&hit->direction);
                value = math_wrap_angle(value - actor->rotation.v[1]);
                result = ap2_check_death((Entity_2bc450 *)ctrl,hit->attack);
                if (result != 0) {
                    value = cosf(value);
                    if (value <= 0.0f) {
                        enemy_set_action(ctrl,0x15);
                        enemy_set_state(ctrl,0xc);
                    }
                    else {
                        enemy_set_action(ctrl,0x16);
                        enemy_set_state(ctrl,0xd);
                    }
                    if (hit->attack == 4) {
                        ap2_apply_knockback(actor,(Input *)&hit->direction,hit->force);
                    }
                    else {
                        ap2_stop_movement(actor,&hit->direction,hit->force);
                    }
                }
                else {
                    result = ap2_check_knockdown(ctrl);
                    if (result != 0) {
                        value = cosf(value);
                        if (value <= 0.0f) {
                            enemy_set_action(ctrl,0x15);
                        }
                        else {
                            enemy_set_action(ctrl,0x16);
                        }
                        if (hit->attack == 4) {
                            enemy_set_state(ctrl,5);
                            ap2_apply_knockback(actor,(Input *)&hit->direction,hit->force);
                        }
                        else {
                            enemy_set_state(ctrl,1);
                            ap2_stop_movement(actor,&hit->direction,hit->force);
                        }
                        ap2_play_sound(0x42fa, 1.0f, &actor->position);
                    }
                    else {
                        result = ap2_check_stagger((State *)ctrl);
                        if (result != 0) {
                            value = cosf(value);
                            if (value <= 0.0f) {
                                enemy_set_action(ctrl,0xf);
                            }
                            else {
                                enemy_set_action(ctrl,0x10);
                            }
                            if (hit->attack == 4) {
                                enemy_set_state(ctrl,3);
                                ap2_apply_knockback(actor,(Input *)&hit->direction,hit->force);
                            }
                            else {
                                enemy_set_state(ctrl,1);
                                ap2_stop_movement(actor,&hit->direction,hit->force);
                            }
                            ap2_play_sound(0x42fa, 1.0f, &actor->position);
                        }
                        else {
                            ap2_pursue_after_hit((Obj *)ctrl);
                            ap2_play_sound(0x42fa, 1.0f, &actor->position);
                        }
                    }
                }
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            break;
        case 4:
            ap2_apply_damage((unsigned char *)ctrl);
            value = math_vector_heading(&hit->direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            result = ap2_check_death((Entity_2bc450 *)ctrl,hit->attack);
            if (result != 0) {
                if (value >= 0.0f) {
                    enemy_set_action(ctrl,0x11);
                }
                else {
                    enemy_set_action(ctrl,0x12);
                }
                enemy_set_state(ctrl,0xd);
                ap2_stop_movement(actor,&hit->direction,hit->force);
            }
            else {
                result = ap2_check_stagger((State *)ctrl);
                if (result != 0) {
                    if (value >= 0.0f) {
                        enemy_set_action(ctrl,0x11);
                    }
                    else {
                        enemy_set_action(ctrl,0x12);
                    }
                    enemy_set_state(ctrl,1);
                    ap2_stop_movement(actor,&hit->direction,hit->force);
                    ap2_play_sound(0x42fa, 1.0f, &actor->position);
                }
                else {
                    ap2_pursue_after_hit((Obj *)ctrl);
                    ap2_play_sound(0x42fa, 1.0f, &actor->position);
                }
            }
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 5:
            ap2_apply_damage((unsigned char *)ctrl);
            value = math_vector_heading(&hit->direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            result = ap2_check_death((Entity_2bc450 *)ctrl,hit->attack);
            if (result != 0) {
                if (value >= 0.0f) {
                    enemy_set_action(ctrl,0x11);
                }
                else {
                    enemy_set_action(ctrl,0x12);
                }
                enemy_set_state(ctrl,0xd);
                ap2_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = ap2_check_stagger((State *)ctrl);
                if (result != 0) {
                    if (value >= 0.0f) {
                        enemy_set_action(ctrl,0x11);
                    }
                    else {
                        enemy_set_action(ctrl,0x12);
                    }
                    enemy_set_state(ctrl,2);
                    ap2_stop_movement(actor,&hit->direction,hit->force);
                    ap2_play_sound(0x42fa, 1.0f, &actor->position);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    ap2_pursue_after_hit((Obj *)ctrl);
                    if (ctrl->previous != type) {
                        ap2_play_sound(0x42fa, 1.0f, &actor->position);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                }
            }
            break;
        case 6:
            ap2_apply_damage((unsigned char *)ctrl);
            result = ap2_check_death((Entity_2bc450 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x13);
                enemy_set_state(ctrl,0xd);
                ap2_stop_movement(actor,&hit->direction,hit->force);
            }
            else {
                result = ap2_check_stagger((State *)ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0x13);
                    enemy_set_state(ctrl,1);
                    ap2_stop_movement(actor,&hit->direction,hit->force);
                    ap2_play_sound(0x42fa, 1.0f, &actor->position);
                }
                else {
                    ap2_pursue_after_hit((Obj *)ctrl);
                    ap2_play_sound(0x42fa, 1.0f, &actor->position);
                }
            }
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 7:
            ap2_apply_damage((unsigned char *)ctrl);
            result = ap2_check_death((Entity_2bc450 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x13);
                enemy_set_state(ctrl,0xd);
                ap2_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = ap2_check_stagger((State *)ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0x13);
                    enemy_set_state(ctrl,2);
                    ap2_stop_movement(actor,&hit->direction,hit->force);
                    ap2_play_sound(0x42fa, 1.0f, &actor->position);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    ap2_pursue_after_hit((Obj *)ctrl);
                    if (ctrl->previous != type) {
                        ap2_play_sound(0x42fa, 1.0f, &actor->position);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                }
            }
            break;
        case 8:
            ap2_apply_damage((unsigned char *)ctrl);
            result = ap2_check_death((Entity_2bc450 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0xd);
                enemy_set_state(ctrl,0xe);
                ctrl->count++;
                if (0x1e < ctrl->count) {
                    ctrl->count = 0x1e;
                }
                ap2_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = ap2_check_stagger((State *)ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0xd);
                    enemy_set_state(ctrl,4);
                    ctrl->count++;
                    if (0x1e < ctrl->count) {
                        ctrl->count = 0x1e;
                    }
                    ap2_stop_movement(actor,&hit->direction,hit->force);
                    ap2_play_sound(0x42fc, 1.0f, &actor->position);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    ap2_pursue_after_hit((Obj *)ctrl);
                    if (ctrl->previous != type) {
                        ap2_play_sound(0x42fc, 1.0f, &actor->position);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                }
            }
        }
        break;
    case 2:
        switch (type) {
        case 2:
        case 5:
        case 7:
            hit->health -= hit->amount;
            result = ap2_check_death((Entity_2bc450 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xd);
            }
            break;
        }
        break;
    case 3:
        if (hit->attack == 4) {
            ap2_apply_damage((unsigned char *)ctrl);
            value = math_vector_heading(&hit->direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            result = ap2_check_death((Entity_2bc450 *)ctrl,hit->attack);
            if (result != 0) {
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_action(ctrl,0x15);
                    enemy_set_state(ctrl,0xc);
                }
                else {
                    enemy_set_action(ctrl,0x16);
                    enemy_set_state(ctrl,0xd);
                }
            }
            else {
                result = ap2_check_knockdown(ctrl);
                if (result != 0) {
                    value = cosf(value);
                    if (value <= 0.0f) {
                        enemy_set_action(ctrl,0x15);
                    }
                    else {
                        enemy_set_action(ctrl,0x16);
                    }
                    enemy_set_state(ctrl,5);
                }
            }
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 4:
        if (type == 8) {
            ap2_apply_damage((unsigned char *)ctrl);
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            result = ap2_check_death((Entity_2bc450 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xe);
            }
            else {
                if (ctrl->count >= 3) {
                    ctrl->count = 0;
                    enemy_set_action(ctrl,0xe);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                    ap2_play_sound(0x42fc, 1.0f, &actor->position);
                }
            }
            ap2_stop_movement(actor,&hit->direction,hit->force);
        }
        break;
    case 5:
        if (hit->attack == 4) {
            hit->health -= hit->amount;
            result = ap2_check_death((Entity_2bc450 *)ctrl,hit->attack);
            if (result != 0) {
                if (ctrl->action == 0x15) {
                    enemy_set_state(ctrl,0xc);
                }
                else {
                    enemy_set_state(ctrl,0xd);
                }
            }
            player_get_position(&ctrl->target_position);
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
            result = ap2_check_death((Entity_2bc450 *)ctrl,hit->attack);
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
                ap2_play_sound(0x42fa, 1.0f, &actor->position);
            }
            enemy_set_action(ctrl,0x1c);
            player_get_position(&ctrl->target_position);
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
            result = ap2_check_death((Entity_2bc450 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xc);
            }
            else {
                enemy_set_state(ctrl,2);
                ap2_play_sound(0x42fa, 1.0f, &actor->position);
            }
            enemy_set_action(ctrl,0x1c);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 8:
            hit->health -= hit->amount;
            result = ap2_check_death((Entity_2bc450 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x10);
            }
            else {
                enemy_set_state(ctrl,7);
                ap2_play_sound(0x42fa, 1.0f, &actor->position);
            }
            enemy_set_action(ctrl,0x1c);
            player_get_position(&ctrl->target_position);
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
            result = ap2_check_death((Entity_2bc450 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x10);
            }
            else {
                if (ctrl->count >= 3) {
                    ctrl->count = 0;
                    enemy_set_action(ctrl,0x1d);
                    player_get_position(&ctrl->target_position);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                    ap2_play_sound(0x42fa, 1.0f, &actor->position);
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
            result = ap2_check_death((Entity_2bc450 *)ctrl,hit->attack);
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
                ap2_play_sound(0x42fa, 1.0f, &actor->position);
            }
            enemy_set_action(ctrl,0x1e);
            player_get_position(&ctrl->target_position);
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
            result = ap2_check_death((Entity_2bc450 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xd);
            }
            else {
                enemy_set_state(ctrl,2);
                ap2_play_sound(0x42fa, 1.0f, &actor->position);
            }
            enemy_set_action(ctrl,0x1e);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 8:
            hit->health -= hit->amount;
            result = ap2_check_death((Entity_2bc450 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x12);
            }
            else {
                enemy_set_state(ctrl,9);
                ap2_play_sound(0x42fa, 1.0f, &actor->position);
            }
            enemy_set_action(ctrl,0x1e);
            player_get_position(&ctrl->target_position);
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
            result = ap2_check_death((Entity_2bc450 *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x12);
            }
            else {
                if (ctrl->count >= 3) {
                    ctrl->count = 0;
                    enemy_set_action(ctrl,0x1f);
                    player_get_position(&ctrl->target_position);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                    ap2_play_sound(0x42fa, 1.0f, &actor->position);
                }
            }
        }
        break;
    case 0xa:
        if (hit->attack == 4) {
            hit->health -= hit->amount;
            result = ap2_check_death((Entity_2bc450 *)ctrl,hit->attack);
            if (result != 0) {
                if (ctrl->action == 0x1c) {
                    enemy_set_state(ctrl,0xc);
                }
                else {
                    enemy_set_state(ctrl,0xd);
                }
            }
            player_get_position(&ctrl->target_position);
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
            player_get_position(&ctrl->target_position);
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
                player_get_position(&ctrl->target_position);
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
        case 9:
            value = frame_get_seconds();
            if (ctrl->probability > value) {
                enemy_set_action(ctrl,0x21);
                enemy_set_state(ctrl,0xc);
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
                ctrl->count++;
                if (0x1e < ctrl->count) {
                    ctrl->count = 0x1e;
                }
                enemy_set_action(ctrl,0x21);
                enemy_set_state(ctrl,0x10);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
                ctrl->probability *= 0.5f;
            }
        }
        break;
    case 0x10:
        if (((type == 8) && (value = frame_get_seconds(), ctrl->probability > value)) &&
              (ctrl->count++, ctrl->count >= 3)) {
            ctrl->count = 0;
            enemy_set_action(ctrl,0x22);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            ctrl->probability *= 0.5f;
        }
        break;
    case 0x11:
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
                enemy_set_action(ctrl,0x23);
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
                ctrl->count++;
                if (0x1e < ctrl->count) {
                    ctrl->count = 0x1e;
                }
                enemy_set_action(ctrl,0x23);
                enemy_set_state(ctrl,0x12);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
                ctrl->probability *= 0.5f;
            }
        }
        break;
    case 0x12:
        if (((type == 8) && (value = frame_get_seconds(), ctrl->probability > value)) &&
              (ctrl->count++, ctrl->count >= 3)) {
            ctrl->count = 0;
            enemy_set_action(ctrl,0x24);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            ctrl->probability *= 0.5f;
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

void ap2_apply_damage(unsigned char *object0) {
    unsigned char *value0 = *(unsigned char **)(object0 + 4);
    *(float *)(value0 + 0x19c) -= *(float *)(value0 + 0x178);
    *(float *)(object0 + 0xa0) += *(float *)(value0 + 0x17c);
    *(float *)(object0 + 0xa8) += *(float *)(value0 + 0x17c);
    player_get_position(object0 + 16);
}

int ap2_check_death(Entity_2bc450 *entity, unsigned short id)
{
    int result;
    Animation *animation = entity->character;
    Status *status = &animation->status;

    if (status->health <= 0.0f) {
        status->health = -1.0f;
        if (entity->kill_counted == 0) {
            game_data_count_enemy_kill(0x206, id);
            entity->kill_counted = 1;
        }
        ap2_stop_loop_sound((Context *)entity);
        ap2_play_sound(0x42f6, 1.0f, entity->character->position);
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

 static int ap2_check_knockdown(Controller *p) { int result = 0; if (p->knockdown_damage >= p->knockdown_threshold) { p->knockdown_damage -= p->knockdown_threshold; p->z = 0; result = 1; } return result; }

int ap2_check_stagger(State *state)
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

/* SH3_RODATA 0x003c73a0 */
void ap2_pursue_after_hit(Obj *a0) {
    switch (a0->action) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 6:
    case 7:
        ap2_start_pursuit((Context *)a0, (const Vector *)a0->f10);
        break;
    case 4:
        enemy_set_action(a0, 4);
        break;
    case 5:
        break;
    }
}

 void ap2_stop_movement(struct S_2bc5f0 *p, void *unused2, float unused3) { p->x = 0; p->g = p->f; }

void ap2_apply_knockback(Character *actor, Input *input, float scale)
{
    actor->speed = 30.000000f * scale;
    actor->move_angle = math_wrap_angle(math_vector_heading(input));
}

int ap2_can_block_hit(Obj_2bc650 *o) {
    Sub *s = o->character;
    Sub150 *p = &s->f150;

    if (p->hit_attack == 2 || p->hit_attack == 1 || p->hit_attack == 4) {
        if (math_random_float() <= o->block_chance) {
            if (cosf(math_wrap_angle(math_vector_heading(p->hit_direction) - s->f34)) <= -0.5f) {
                return 1;
            }
        }
    }
    return 0;
}

void ap2_update_center_point(State_2bc7b0 *state, float offset)
{
    sh3_copy_quad(&state->body_center, &state->position);
    state->body_center.y -= offset;
}

void ap2_update_collision(Obj_2bc7d0 *a0) {
    enemy_submit_body_collision(a0->character, a0->character->position, 2, a0->character->position, 2, &ap2_snap_to_ground_alt, a0->body_height, 150.0f, a0->body_height, 150.0f);
}

void ap2_snap_to_ground(Actor_2bc810 *actor)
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

/* SH3_RODATA 0x003c73c0 */
void ap2_run_action_low(void *object)
{
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: ap2_action_start((Obj2 *)object); break;
    case 1: ap2_action_wander_low((Context *)object); break;
    case 2: ap2_action_run_around_low((Context *)object); break;
    case 3: ap2_action_pursue_walk((Context *)object, -1.0f); break;
    case 4: ap2_action_pursue_run((Context *)object, -1.0f); break;
    case 5: ap2_action_block((Obj2 *)object); break;
    case 6: ap2_action_unused_rest((Context *)object); break;
    case 8: ap2_action_walk_attack_1((Obj_2bf8e0 *)object); break;
    case 9: ap2_action_walk_attack_2((Entity_2bfb60 *)object); break;
    case 10: ap2_action_run_attack_1((Entity_2bfb60 *)object); break;
    case 11: ap2_action_run_attack_2((Entity_2bfb60 *)object); break;
    case 12: ap2_action_far_attack((Entity_2c0130 *)object); break;
    case 13: ap2_action_flinch((Context *)object); break;
    case 14: ap2_action_flinch_repeat((Context *)object); break;
    case 15: ap2_action_flinch_shotgun_front((Context *)object); break;
    case 16: ap2_action_flinch_shotgun_back((Context *)object); break;
    case 17: ap2_action_flinch_side_plus((Context *)object); break;
    case 18: ap2_action_flinch_side_minus((Context *)object); break;
    case 19: ap2_action_flinch_heavy((Context *)object); break;
    case 20: ap2_action_fall((Entity_2c0ab0 *)object); break;
    case 21: ap2_action_fall_shotgun_front((Context *)object); break;
    case 22: ap2_action_fall_shotgun_back(object); break;
    case 23: ap2_action_fall_heavy((Entity_2c0ab0 *)object); break;
    case 24: ap2_action_lie_1((Entity_2c0f60 *)object); break;
    case 25: ap2_action_lie_2((Entity_2c0f60 *)object); break;
    case 26: ap2_action_get_up_1((Obj2 *)object); break;
    case 27: ap2_action_get_up_2((Obj2 *)object); break;
    case 28: ap2_action_lying_hit_1((Context *)object); break;
    case 29: ap2_action_lying_hit_1_repeat((Context *)object); break;
    case 30: ap2_action_lying_hit_2((Context *)object); break;
    case 31: ap2_action_lying_hit_2_repeat((Context *)object); break;
    case 32: ap2_action_die((Entity_2c16e0 *)object); break;
    case 33: ap2_action_dying_hit_1((Obj3 *)object); break;
    case 34: ap2_action_dying_hit_1_repeat((Obj3 *)object); break;
    case 35: ap2_action_dying_hit_2((Obj3 *)object); break;
    case 36: ap2_action_dying_hit_2_repeat((Obj3 *)object); break;
    case 37: ap2_action_dead((Actor_2c1b20 *)object); break;
    }
}

/* SH3_RODATA 0x003c7460 */
void ap2_run_action_mid(void *object)
{
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: ap2_action_start((Obj2 *)object); break;
    case 1: ap2_action_wander_mid((Context *)object); break;
    case 2: ap2_action_run_around_mid((Context *)object); break;
    case 3: ap2_action_pursue_walk((Context *)object, 0.5f); break;
    case 4: ap2_action_pursue_run((Context *)object, 0.5f); break;
    case 5: ap2_action_block((Obj2 *)object); break;
    case 6: ap2_action_unused_rest((Context *)object); break;
    case 8: ap2_action_walk_attack_1((Obj_2bf8e0 *)object); break;
    case 9: ap2_action_walk_attack_2((Entity_2bfb60 *)object); break;
    case 10: ap2_action_run_attack_1((Entity_2bfb60 *)object); break;
    case 11: ap2_action_run_attack_2((Entity_2bfb60 *)object); break;
    case 12: ap2_action_far_attack((Entity_2c0130 *)object); break;
    case 13: ap2_action_flinch((Context *)object); break;
    case 14: ap2_action_flinch_repeat((Context *)object); break;
    case 15: ap2_action_flinch_shotgun_front((Context *)object); break;
    case 16: ap2_action_flinch_shotgun_back((Context *)object); break;
    case 17: ap2_action_flinch_side_plus((Context *)object); break;
    case 18: ap2_action_flinch_side_minus((Context *)object); break;
    case 19: ap2_action_flinch_heavy((Context *)object); break;
    case 20: ap2_action_fall((Entity_2c0ab0 *)object); break;
    case 21: ap2_action_fall_shotgun_front((Context *)object); break;
    case 22: ap2_action_fall_shotgun_back(object); break;
    case 23: ap2_action_fall_heavy((Entity_2c0ab0 *)object); break;
    case 24: ap2_action_lie_1((Entity_2c0f60 *)object); break;
    case 25: ap2_action_lie_2((Entity_2c0f60 *)object); break;
    case 26: ap2_action_get_up_1((Obj2 *)object); break;
    case 27: ap2_action_get_up_2((Obj2 *)object); break;
    case 28: ap2_action_lying_hit_1((Context *)object); break;
    case 29: ap2_action_lying_hit_1_repeat((Context *)object); break;
    case 30: ap2_action_lying_hit_2((Context *)object); break;
    case 31: ap2_action_lying_hit_2_repeat((Context *)object); break;
    case 32: ap2_action_die((Entity_2c16e0 *)object); break;
    case 33: ap2_action_dying_hit_1((Obj3 *)object); break;
    case 34: ap2_action_dying_hit_1_repeat((Obj3 *)object); break;
    case 35: ap2_action_dying_hit_2((Obj3 *)object); break;
    case 36: ap2_action_dying_hit_2_repeat((Obj3 *)object); break;
    case 37: ap2_action_dead((Actor_2c1b20 *)object); break;
    }
}

/* SH3_RODATA 0x003c7500 */
void ap2_run_action_high(void *object)
{
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: ap2_action_start((Obj2 *)object); break;
    case 1: ap2_action_wander_high((Context *)object); break;
    case 2: ap2_action_run_around_high((Context *)object); break;
    case 3: ap2_action_pursue_walk((Context *)object, 1.0f); break;
    case 4: ap2_action_pursue_run((Context *)object, 1.0f); break;
    case 5: ap2_action_block((Obj2 *)object); break;
    case 6: ap2_action_unused_rest((Context *)object); break;
    case 8: ap2_action_walk_attack_1((Obj_2bf8e0 *)object); break;
    case 9: ap2_action_walk_attack_2((Entity_2bfb60 *)object); break;
    case 10: ap2_action_run_attack_1((Entity_2bfb60 *)object); break;
    case 11: ap2_action_run_attack_2((Entity_2bfb60 *)object); break;
    case 12: ap2_action_far_attack((Entity_2c0130 *)object); break;
    case 13: ap2_action_flinch((Context *)object); break;
    case 14: ap2_action_flinch_repeat((Context *)object); break;
    case 15: ap2_action_flinch_shotgun_front((Context *)object); break;
    case 16: ap2_action_flinch_shotgun_back((Context *)object); break;
    case 17: ap2_action_flinch_side_plus((Context *)object); break;
    case 18: ap2_action_flinch_side_minus((Context *)object); break;
    case 19: ap2_action_flinch_heavy((Context *)object); break;
    case 20: ap2_action_fall((Entity_2c0ab0 *)object); break;
    case 21: ap2_action_fall_shotgun_front((Context *)object); break;
    case 22: ap2_action_fall_shotgun_back(object); break;
    case 23: ap2_action_fall_heavy((Entity_2c0ab0 *)object); break;
    case 24: ap2_action_lie_1((Entity_2c0f60 *)object); break;
    case 25: ap2_action_lie_2((Entity_2c0f60 *)object); break;
    case 26: ap2_action_get_up_1((Obj2 *)object); break;
    case 27: ap2_action_get_up_2((Obj2 *)object); break;
    case 28: ap2_action_lying_hit_1((Context *)object); break;
    case 29: ap2_action_lying_hit_1_repeat((Context *)object); break;
    case 30: ap2_action_lying_hit_2((Context *)object); break;
    case 31: ap2_action_lying_hit_2_repeat((Context *)object); break;
    case 32: ap2_action_die((Entity_2c16e0 *)object); break;
    case 33: ap2_action_dying_hit_1((Obj3 *)object); break;
    case 34: ap2_action_dying_hit_1_repeat((Obj3 *)object); break;
    case 35: ap2_action_dying_hit_2((Obj3 *)object); break;
    case 36: ap2_action_dying_hit_2_repeat((Obj3 *)object); break;
    case 37: ap2_action_dead((Actor_2c1b20 *)object); break;
    }
}

int ap2_notice_target(Vector *result, const Context *object, float angle, float range)
{
    Ent *actor = object->character;
    Vector point;
    float amount;
    if (enemy_can_see_player(actor, &actor->position, actor->yaw, angle, range * object->sight_scale)) {
        player_get_position(result);
        return 1;
    }
    if (enemy_notices_flashlight(actor, 5000.0f)) {
        player_get_position(result);
        return 1;
    }
    if (enemy_get_heard_sound(&point, &amount)) {
        float distance = sh3_distance3(actor->position.v, point.v);
        float scaled = amount * 50000.0f / distance;
        if (!(scaled < object->hearing_threshold_scale * 20.0f)) {
            sh3_copy_quad(result, &point);
            return 1;
        }
    }
    return 0;
}

int ap2_can_see_player(float *result,Entity_2bd1e0 *p,float bearing,float ratio)
{
    float *a=p->character;
    if(enemy_can_see_player(a,a+8,a[13],bearing,ratio*p->sight_scale)){
        player_get_position(result);
        return 1;
    }
    return 0;
}

int ap2_notices_flashlight(void *a0, Sub_2bd240 *a1) {
    if (enemy_notices_flashlight(a1->character, 5000.0f) != 0) {
        player_get_position(a0);
        return 1;
    }
    return 0;
}

int ap2_can_hear_sound(Vector *result, const Context *object)
{
    Vector point;
    float amount;
    if (enemy_get_heard_sound(&point, &amount)) {
        float distance = sh3_distance3(object->character->position.v, point.v);
        float scaled = amount * 50000.0f / distance;
        if (!(scaled < object->hearing_threshold_scale * 20.0f)) {
            sh3_copy_quad(result, &point);
            return 1;
        }
    }
    return 0;
}

void ap2_action_start(Obj2 *a0) {
    Character *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        (*(int *)&ent->speed) = 0;
        ap2_play_animation((Obj3 *)a0, 0x149b, 1);
        ap2_stop_loop_sound((Context *)a0);
        a0->action_step++;
    case 1:
        break;
    }
    enemy_set_action(a0, 1);
    ap2_apply_velocity((Object_2c1d20 *)a0);
    ap2_update_height((Context *)a0);
    ap2_update_collision((Obj_2bc7d0 *)a0);
}

void ap2_update_wander(Context *actor)
{
    Ent *skeleton = actor->character;
    switch (actor->action_step) {
    case 0:
        if (actor->current_animation != 0x149c)
            ap2_play_animation((Obj3 *)actor, 0x149c, 1);
        ap2_stop_loop_sound(actor);
        ++actor->action_step;
    case 1:
        actor->phase_timer = 2.0f + 4.0f * math_random_float();
        actor->target_yaw = math_wrap_angle((2.0f * math_random_float()) * 3.1415927f - 3.1415927f);
        ++actor->action_step;
    case 2:
        ap2_approach_speed((float *)skeleton, 800.0f);
        if (enemy_turn_toward_angle(&skeleton->yaw, skeleton->yaw,
                         actor->target_yaw, 2.0f * frame_get_seconds()))
            ++actor->action_step;
        actor->phase_timer -= frame_get_seconds();
        if (actor->phase_timer <= 0)
            actor->action_step = 1;
        break;
    case 3: {
        Vector base, ahead, hit, delta;
        float speed;
        ap2_approach_speed((float *)skeleton, 800.0f);
        actor->phase_timer -= frame_get_seconds();
        if (actor->phase_timer <= 0)
            actor->action_step = 1;

        sh3_copy_quad(&base, &skeleton->position);
        base.v[1] -= 150.0f;
        speed = 1500.0f * actor->sight_scale;
        math_heading_to_scaled_vector(&ahead, skeleton->yaw, speed);
        sh3_vu_add4(&ahead, &base, &ahead);
        switch (enemy_find_detour_by_angle(&hit, skeleton, &base, &ahead,
                            0.31415927f, 0.15707964f, speed)) {
        case 0:
            actor->phase_timer = 2.0f + 4.0f * math_random_float();
            if ((math_random_int() >> 10) & 1)
                actor->target_yaw = math_wrap_angle(3.1415927f + skeleton->yaw);
            else
                actor->target_yaw = math_wrap_angle(skeleton->yaw - 3.1415927f);
            actor->action_step = 2;
            break;
        case 1:
            actor->phase_timer = 2.0f + 4.0f * math_random_float();
            sh3_vec_direction(&base, &hit, &delta);
            actor->target_yaw = math_vector_heading(&delta);
            actor->action_step = 2;
            break;
        case 2:
            break;
        }
        break;
    }
    }
}

void ap2_action_wander_low(Context *object)
{
    Ent *actor = object->character;
    Vector target;
    ap2_update_wander(object);
    actor->move_angle = actor->yaw;
    ap2_apply_velocity((Object_2c1d20 *)object);
    ap2_sync_walk_animation((int)actor);
    ap2_update_walk_footsteps((Entity_2c1eb0 *)object);
    if (!enemy_test_shared_flags(30)) {
        if (ap2_notice_target(&target, object, 1.2566371f, 5000.0f)) {
            enemy_set_action(object, 3);
            sh3_copy_quad(&object->target_position, &target);
            ap2_update_height(object);
            ap2_update_collision((Obj_2bc7d0 *)object);
            return;
        }
    }
    ap2_update_height(object);
    ap2_update_collision((Obj_2bc7d0 *)object);
}

void ap2_action_wander_mid(Context *object)
{
    Ent *actor = object->character;
    Vector target;
    ap2_update_wander(object);
    actor->move_angle = actor->yaw;
    ap2_apply_velocity((Object_2c1d20 *)object);
    ap2_sync_walk_animation((int)actor);
    ap2_update_walk_footsteps((Entity_2c1eb0 *)object);
    if (!enemy_test_shared_flags(30)) {
        if (ap2_can_see_player((float *)&target, (Entity_2bd1e0 *)object, 1.2566371f, 5000.0f)) {
            ap2_start_pursuit(object, &target);
            ap2_update_height(object);
            ap2_update_collision((Obj_2bc7d0 *)object);
            return;
        }
        if (ap2_notices_flashlight((void *)&target, (Sub_2bd240 *)object)) {
            enemy_set_action(object, 3);
            sh3_copy_quad(&object->target_position, &target);
            ap2_update_height(object);
            ap2_update_collision((Obj_2bc7d0 *)object);
            return;
        }
        if (ap2_can_hear_sound(&target, object)) {
            enemy_set_action(object, 3);
            sh3_copy_quad(&object->target_position, &target);
            ap2_update_height(object);
            ap2_update_collision((Obj_2bc7d0 *)object);
            return;
        }
    }
    ap2_update_height(object);
    ap2_update_collision((Obj_2bc7d0 *)object);
}

void ap2_action_wander_high(Context *actor)
{
    Ent *anim = actor->character;
    Vector target;

    ap2_update_wander(actor);
    anim->move_angle = anim->yaw;
    ap2_apply_velocity((Object_2c1d20 *)actor);
    ap2_sync_walk_animation((int)anim);
    ap2_update_walk_footsteps((Entity_2c1eb0 *)actor);
    if (!enemy_test_shared_flags(0x1e) && ap2_notice_target(&target, actor, 1.2566371f, 5000.0f)) {
        ap2_start_pursuit(actor, &target);
        ap2_update_height(actor);
        ap2_update_collision((Obj_2bc7d0 *)actor);
        return;
    }
    ap2_update_height(actor);
    ap2_update_collision((Obj_2bc7d0 *)actor);
}

void ap2_start_pursuit(Context *object, const Vector *position)
{
    Vector base;
    player_get_rotation(&base);
    if (cosf(math_wrap_angle(object->character->yaw - base.f.y)) >= 0.0f &&
        math_random_float() <= object->pursue_run_chance)
        enemy_set_action(object, 4);
    else
        enemy_set_action(object, 3);
    sh3_copy_quad(&object->target_position, position);
}

void ap2_update_walk_to_target(Context *actor)
{
    extern void enemy_set_action(Context *, int);
    Ent *motion = actor->character;
    Vector result, delta, ground, end;

    switch (actor->action_step) {
    case 0:
        if (actor->current_animation != 0x149c)
            ap2_play_animation((Obj3 *)actor, 0x149c, 1);
        ap2_pick_walk_attack((int)actor);
        ap2_stop_loop_sound((Context *)actor);
        actor->phase_timer = 0.0f;
        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= 150.0f;
        ground.v[3] = 1.0f;
        sh3_copy_quad(&end, &actor->target_position);
        end.v[1] -= 150.0f;
        end.v[3] = 1.0f;
        if (enemy_find_detour_eight_way(&result, motion, &ground, &end, 1500.0f * actor->sight_scale)) {
            result.v[1] += 150.0f;
            sh3_copy_quad(&actor->destination, &result);
            ++actor->action_step;
        } else {
            enemy_set_action(actor, 1);
            return;
        }
        /* fall through */
    case 1: {
        float target, radius;
        ap2_approach_speed((float *)motion, 800.0f);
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
            enemy_set_action(actor, 1);
            break;
        }

        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= 150.0f;
        ground.v[3] = 1.0f;
        radius = 1500.0f * actor->sight_scale;
        if (sh3_spatial_distance(actor->destination.v, motion->position.v) <= 500.0f) {
            float angle;
            sh3_copy_quad(&end, &actor->target_position);
            end.v[1] -= 150.0f;
            end.v[3] = 1.0f;
            if (enemy_find_detour_eight_way(&result, motion, &ground, &end, radius)) {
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
            sh3_copy_quad(&end, &actor->destination);
            end.v[1] -= 150.0f;
            end.v[3] = 1.0f;
            if (enemy_find_detour_by_angle(&result, motion, &ground, &end, 0.31415927f, 0.15707964f, radius)) {
                result.v[1] += 150.0f;
                sh3_copy_quad(&actor->destination, &result);
            } else {
                enemy_set_action(actor, 1);
            }
        }
        break;
    }
    case 2: {
        float target, radius;
        ap2_approach_speed((float *)motion, 400.0f);
        sh3_vec_direction(&motion->position, &actor->destination, &delta);
        target = math_vector_heading(&delta);
        if (enemy_turn_toward_angle(&motion->yaw, motion->yaw, target, 2.0f * frame_get_seconds()))
            actor->action_step = 1;

        if (sh3_spatial_distance(actor->target_position.v, motion->position.v) <= 500.0f) {
            enemy_set_action(actor, 1);
            break;
        }

        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= 150.0f;
        ground.v[3] = 1.0f;
        radius = 1500.0f * actor->sight_scale;
        if (sh3_spatial_distance(actor->destination.v, motion->position.v) <= 500.0f) {
            float angle;
            sh3_copy_quad(&end, &actor->target_position);
            end.v[1] -= 150.0f;
            end.v[3] = 1.0f;
            if (enemy_find_detour_eight_way(&result, motion, &ground, &end, radius)) {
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
            sh3_copy_quad(&end, &actor->destination);
            end.v[1] -= 150.0f;
            end.v[3] = 1.0f;
            if (enemy_find_detour_by_angle(&result, motion, &ground, &end, 0.31415927f, 0.15707964f, radius)) {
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

void ap2_action_block(Obj2 *a0) {
    Character *s = a0->character;
    switch (a0->action_step) {
    case 0:
        s->rotation.v[1] = enemy_get_angle_to_player(((char *)&s->position));
        ap2_play_animation((Obj3 *)a0, 0x14b7, 0);
        ap2_stop_loop_sound((Context *)a0);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(s) != 0) {
            enemy_set_action(a0, 1);
        }
        break;
    }
    ap2_apply_velocity((Object_2c1d20 *)a0);
    ap2_update_height((Context *)a0);
    ap2_update_collision((Obj_2bc7d0 *)a0);
}

void ap2_pick_walk_attack(int arg0)
{
    float fVar1;

    fVar1 = (float)math_random_float();
    if (fVar1 <= 0.7f) {
        *(int *)(arg0 + 0x94) = 8;
    }
    else {
        *(int *)(arg0 + 0x94) = 0xc;
    }
}

void ap2_pick_run_attack(int arg0)
{
    float fVar1;

    fVar1 = (float)math_random_float();
    if (fVar1 <= 0.7f) {
        *(int *)(arg0 + 0x94) = 10;
    }
    else {
        *(int *)(arg0 + 0x94) = 0xc;
    }
}

int ap2_try_attack(Context *a0, float f12) {
    int ret = 0;
    if (a0->attack_cooldown <= 0.0f) {
        switch (a0->chosen_attack) {
        case 8:
            if (ap2_is_walk_attack_in_range((Holder *)a0) != 0) {
                if (math_random_float() <= f12) {
                    enemy_set_action(a0, 9);
                } else {
                    enemy_set_action(a0, 8);
                }
                ret = 1;
            }
            break;
        case 0xa:
            if (ap2_is_run_attack_in_range((Holder *)a0) != 0) {
                if (math_random_float() <= f12) {
                    enemy_set_action(a0, 0xb);
                } else {
                    enemy_set_action(a0, 0xa);
                }
                ret = 1;
            }
            break;
        case 0xc:
            if (ap2_is_far_attack_in_range((unsigned char *)a0) != 0) {
                enemy_set_action(a0, 0xc);
                ret = 1;
            }
            break;
        }
    }
    return ret;
}

int ap2_is_walk_attack_in_range(Holder *holder)
{
    Object_2bf810 *object = holder->character;
    float value = enemy_trace_to_player(object, object->position);
    if (value <= 0.0f) {
        if (-value <= 900.0f)
            return 1;
    }
    return 0;
}

void ap2_queue_walk_attack_1(Object_2bf880 *object)
{
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0xb0, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0xb1, 1);
}

void ap2_action_walk_attack_1(Obj_2bf8e0 *a0) {
    Character *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        battle_clear_hit(ent);
        ap2_stop_loop_sound((Context *)a0);
        a0->action_step++;
    case 1: {
        float ang = enemy_get_angle_to_player(ent->position.v);
        enemy_turn_toward_angle(&ent->rotation.v[1], ent->rotation.v[1], ang, 3.0f * frame_get_seconds());
        if (ap2_brake_to_stop((Context *)a0)) {
            ap2_play_animation((Obj3 *)a0, 0x149d, 1);
            ap2_queue_walk_attack_1((Object_2bf880 *)ent);
            a0->action_step++;
        }
        break;
    }
    case 2: {
        float ang = enemy_get_angle_to_player(ent->position.v);
        enemy_turn_toward_angle(&ent->rotation.v[1], ent->rotation.v[1], ang, 3.0f * frame_get_seconds());
        ap2_queue_walk_attack_1((Object_2bf880 *)ent);
        if ((unsigned short)character_get_animation_frame(ent) >= 6) {
            ap2_play_sound(0x42f9, 1.0f, ent->position.v);
            a0->action_step++;
        }
        break;
    }
    case 3: {
        float ang = enemy_get_angle_to_player(ent->position.v);
        enemy_turn_toward_angle(&ent->rotation.v[1], ent->rotation.v[1], ang, 3.0f * frame_get_seconds());
        ap2_queue_walk_attack_1((Object_2bf880 *)ent);
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 1);
            player_get_position(&a0->target_position);
            a0->attack_cooldown = 2.0f;
        }
        break;
    }
    }
    ent->move_angle = ent->rotation.v[1];
    ap2_apply_velocity((Object_2c1d20 *)a0);
    ap2_update_height((Context *)a0);
    ap2_update_collision((Obj_2bc7d0 *)a0);
}

void ap2_queue_walk_attack_2(Object_2bf880 *object)
{
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0xb2, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0xb3, 1);
    battle_attack_clear(object, 2);
    battle_queue_attack(object, 0, 0xb4, 2);
    battle_attack_clear(object, 3);
    battle_queue_attack(object, 0, 0xb5, 3);
}

void ap2_action_walk_attack_2(Entity_2bfb60 *p)
{
    float *anim=p->character;
    switch(p->action_step){
    case 0:
        battle_clear_hit(anim);
        ap2_stop_loop_sound((Context *)p);
        ++p->action_step;
    case 1: {
        float bearing=enemy_get_angle_to_player(anim+8);
        float elapsed=frame_get_seconds();
        enemy_turn_toward_angle(anim+13,anim[13],bearing,elapsed*3.0f);
        if(ap2_brake_to_stop((Context *)p)){
            ap2_play_animation((Obj3 *)p,0x149e,1);
            ap2_queue_walk_attack_2((Object_2bf880 *)anim);
            ++p->action_step;
        }
        break;
    }
    case 2:
        ap2_queue_walk_attack_2((Object_2bf880 *)anim);
        if(!(character_get_animation_frame(anim)<5)){
            ap2_play_sound(17145, 1.0f, anim+8);
            ++p->action_step;
        }
        break;
    case 3:
        ap2_queue_walk_attack_2((Object_2bf880 *)anim);
        if(!(character_get_animation_frame(anim)<19)){
            ap2_play_sound(17145, 1.0f, anim+8);
            ++p->action_step;
        }
        break;
    case 4:
        ap2_queue_walk_attack_2((Object_2bf880 *)anim);
        if(character_is_animation_finished(anim)){
            enemy_set_action(p,1);
            player_get_position(p->target_position);
            p->attack_cooldown=2.0f;
        }
        break;
    }
    anim[0x110/4]=anim[13];
    ap2_apply_velocity((Object_2c1d20 *)p);
    ap2_update_height((Context *)p);
    ap2_update_collision((Obj_2bc7d0 *)p);
}

int ap2_is_run_attack_in_range(Holder *holder)
{
    Object_2bf810 *object = holder->character;
    float value = enemy_trace_to_player(object, object->position);
    if (value <= 0.0f) {
        if (-value <= 600.0f)
            return 1;
    }
    return 0;
}

void ap2_queue_run_attack_1(int arg0)
{
    battle_attack_clear((void *)arg0, 0);
    battle_queue_attack((void *)arg0, 0, 0xb6, 0);
}

void ap2_action_run_attack_1(Entity_2bfb60 *p)
{
    float *anim=p->character;
    switch(p->action_step){
    case 0:
        battle_clear_hit(anim);
        ap2_stop_loop_sound((Context *)p);
        ++p->action_step;
    case 1: {
        float bearing=enemy_get_angle_to_player(anim+8);
        float elapsed=frame_get_seconds();
        enemy_turn_toward_angle(anim+13,anim[13],bearing,elapsed*3.0f);
        if(ap2_brake_to_stop((Context *)p)){
            ap2_play_animation((Obj3 *)p,0x14a0,1);
            ap2_queue_run_attack_1((int)anim);
            ++p->action_step;
        }
        break;
    }
    case 2:
        ap2_queue_run_attack_1((int)anim);
        if(character_is_animation_finished(anim)){
            enemy_set_action(p,1);
            player_get_position(p->target_position);
            p->attack_cooldown=1.0f;
        }
        break;
    }
    anim[0x110/4]=anim[13];
    ap2_apply_velocity((Object_2c1d20 *)p);
    ap2_update_height((Context *)p);
    ap2_update_collision((Obj_2bc7d0 *)p);
}

void ap2_queue_run_attack_2(Object_2bf880 *object)
{
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0xb7, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0xb8, 1);
}

void ap2_action_run_attack_2(Entity_2bfb60 *p)
{
    extern void enemy_set_action(Entity_2bfb60 *,int);
    float *anim=p->character;
    switch(p->action_step){
    case 0:
        battle_clear_hit(anim);
        ap2_stop_loop_sound((Context *)p);
        ++p->action_step;
    case 1: {
        float bearing=enemy_get_angle_to_player(anim+8);
        float elapsed=frame_get_seconds();
        enemy_turn_toward_angle(anim+13,anim[13],bearing,elapsed*3.0f);
        if(ap2_brake_to_stop((Context *)p)){
            ap2_play_animation((Obj3 *)p,0x14a1,1);
            ap2_queue_run_attack_2((Object_2bf880 *)anim);
            ++p->action_step;
        }
        break;
    }
    case 2:
        ap2_queue_run_attack_2((Object_2bf880 *)anim);
        if(character_is_animation_finished(anim)){
            enemy_set_action(p,1);
            player_get_position(p->target_position);
            p->attack_cooldown=1.0f;
        }
        break;
    }
    anim[0x110/4]=anim[13];
    ap2_apply_velocity((Object_2c1d20 *)p);
    ap2_update_height((Context *)p);
    ap2_update_collision((Obj_2bc7d0 *)p);
}

int ap2_is_far_attack_in_range(unsigned char * object0)
{
    unsigned char * value0;
    float value1;

    value0 = *(unsigned char * *)(object0 + 4);
    value1 = *(float *)(value0 + 0x34);
    return enemy_can_see_player_unobstructed(value0, (value0 + 0x20), value1, 0.7853982f, 1000.0f);
}

void ap2_queue_far_attack(Object_2bf880 *object)
{
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0xb9, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0xba, 1);
}

void ap2_action_far_attack(Entity_2c0130 *p)
{
    float *a=p->character;
    switch(p->action_step){
    case 0:
        battle_clear_hit(a);
        ap2_stop_loop_sound((Context *)p);
        ++p->action_step;
    case 1: {
        float angle=enemy_get_angle_to_player(a+8);
        float delta=frame_get_seconds();
        enemy_turn_toward_angle(a+0x34/4,a[0x34/4],angle,delta*3.0f);
        if(ap2_brake_to_stop((Context *)p)){
            ap2_play_animation((Obj3 *)p,0x149f,1);
            ap2_queue_far_attack((Object_2bf880 *)a);
            ++p->action_step;
        }
        break;
    }
    case 2:
        ap2_queue_far_attack((Object_2bf880 *)a);
        if(!(character_get_animation_frame(a)<12)){
            ap2_play_sound(0x42f9, 1.0f, a+8);
            ++p->action_step;
        }
        break;
    case 3:
        ap2_queue_far_attack((Object_2bf880 *)a);
        if(character_is_animation_finished(a)){
            enemy_set_action(p,0x1);
            player_get_position((char *)p+16);
            *(float *)((char *)p+0x74)=2.0f;
        }
        break;
    }
    a[0x110/4]=a[0x34/4];
    ap2_apply_velocity((Object_2c1d20 *)p);
    ap2_update_height((Context *)p);
    ap2_update_collision((Obj_2bc7d0 *)p);
}

void ap2_action_flinch(Context *object)
{
    Ent *actor = object->character;
    switch (object->action_step) {
    case 0:
        ap2_play_animation((Obj3 *)object, 0x14a2, 1);
        ap2_stop_loop_sound(object);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x14);
                enemy_set_state(object, 0xd);
            } else if (ap2_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0x14);
            } else {
                enemy_set_action(object, 1);
                enemy_set_state(object, 0);
            }
        }
        break;
    }
    ap2_apply_velocity((Object_2c1d20 *)object);
    ap2_update_height(object);
    ap2_update_collision((Obj_2bc7d0 *)object);
}

void ap2_action_flinch_repeat(Context *p)
{
    Ent *actor = p->character;
    switch (p->action_step) {
    case 0:
        ap2_play_animation((Obj3 *)p, 0x14a2, 0);
        ap2_stop_loop_sound(p);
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
                enemy_set_action(p, 0x14);
                enemy_set_state(p, 13);
            } else if (ap2_check_knockdown((Controller *)p)) {
                enemy_set_action(p, 0x14);
                enemy_set_state(p, 1);
            } else {
                enemy_set_action(p, 1);
                enemy_set_state(p, 0);
            }
        }
        break;
    }
    ap2_apply_velocity((Object_2c1d20 *)p);
    ap2_update_height(p);
    ap2_update_collision((Obj_2bc7d0 *)p);
}

void ap2_action_flinch_shotgun_front(Context *object)
{
    Ent *actor = object->character;
    switch (object->action_step) {
    case 0:
        ap2_play_animation((Obj3 *)object, 0x14a4, 1);
        ap2_stop_loop_sound(object);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x15);
                enemy_set_state(object, 0xc);
            } else if (ap2_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0x15);
            } else {
                enemy_set_action(object, 1);
                enemy_set_state(object, 0);
            }
        }
        break;
    }
    ap2_apply_velocity((Object_2c1d20 *)object);
    ap2_update_height(object);
    ap2_update_collision((Obj_2bc7d0 *)object);
}

void ap2_action_flinch_shotgun_back(Context *object)
{
    Ent *actor = object->character;
    switch (object->action_step) {
    case 0:
        ap2_play_animation((Obj3 *)object, 0x14a5, 1);
        ap2_stop_loop_sound(object);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x16);
                enemy_set_state(object, 0xd);
            } else if (ap2_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0x16);
            } else {
                enemy_set_action(object, 1);
                enemy_set_state(object, 0);
            }
        }
        break;
    }
    ap2_apply_velocity((Object_2c1d20 *)object);
    ap2_update_height(object);
    ap2_update_collision((Obj_2bc7d0 *)object);
}

void ap2_action_flinch_side_plus(Context *object)
{
    Ent *actor = object->character;
    switch (object->action_step) {
    case 0:
        ap2_play_animation((Obj3 *)object, 0x14a6, 1);
        ap2_stop_loop_sound(object);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x14);
                enemy_set_state(object, 0xd);
            } else if (ap2_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0x14);
            } else {
                enemy_set_action(object, 1);
                enemy_set_state(object, 0);
            }
        }
        break;
    }
    ap2_apply_velocity((Object_2c1d20 *)object);
    ap2_update_height(object);
    ap2_update_collision((Obj_2bc7d0 *)object);
}

void ap2_action_flinch_side_minus(Context *object)
{
    Ent *actor = object->character;
    switch (object->action_step) {
    case 0:
        ap2_play_animation((Obj3 *)object, 0x14a7, 1);
        ap2_stop_loop_sound(object);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x14);
                enemy_set_state(object, 0xd);
            } else if (ap2_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0x14);
            } else {
                enemy_set_action(object, 1);
                enemy_set_state(object, 0);
            }
        }
        break;
    }
    ap2_apply_velocity((Object_2c1d20 *)object);
    ap2_update_height(object);
    ap2_update_collision((Obj_2bc7d0 *)object);
}

void ap2_action_flinch_heavy(Context *object)
{
    Ent *actor = object->character;
    switch (object->action_step) {
    case 0:
        ap2_play_animation((Obj3 *)object, 0x14a8, 1);
        ap2_stop_loop_sound(object);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x17);
                enemy_set_state(object, 0xd);
            } else if (ap2_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0x17);
            } else {
                enemy_set_action(object, 1);
                enemy_set_state(object, 0);
            }
        }
        break;
    }
    ap2_apply_velocity((Object_2c1d20 *)object);
    ap2_update_height(object);
    ap2_update_collision((Obj_2bc7d0 *)object);
}

void ap2_action_fall(Entity_2c0ab0 *p)
{
    float *a=p->character;
    switch(p->action_step){
    case 0:
        ap2_play_animation((Obj3 *)p,0x14ac,1);
        ap2_stop_loop_sound((Context *)p);
        ++p->action_step;
    case 1:
        ++p->action_step;
        break;
    case 2:
        if(character_is_animation_finished(a)){
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p,0x20);
                enemy_set_state(p,0x11);
            } else {
                enemy_set_action(p,0x19);
                enemy_set_state(p,0x8);
                ap2_start_down_sound((unsigned short *)p);
            }
        }
        break;
    }
    ap2_apply_velocity((Object_2c1d20 *)p);
    ap2_update_height((Context *)p);
    ap2_update_collision((Obj_2bc7d0 *)p);
}

void ap2_action_fall_shotgun_front(Context *a0) {
    Ent *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        ap2_play_animation((Obj3 *)a0, 0x14a9, 1);
        ent->speed *= 2.0f;
        ap2_stop_loop_sound(a0);
        a0->action_step++;
    case 1:
        if (character_get_animation_frame(ent) >= 0x13) {
            ap2_approach_speed((float *)ent, 0.0f);
            a0->action_step++;
        }
        break;
    case 2:
        ap2_approach_speed((float *)ent, 0.0f);
        if (character_is_animation_finished(ent)) {
            if (ent->health <= 0.0f) {
                enemy_set_action(a0, 0x20);
                enemy_set_state(a0, 0xf);
            } else {
                enemy_set_action(a0, 0x18);
                enemy_set_state(a0, 6);
                ap2_start_down_sound((unsigned short *)a0);
            }
        }
        break;
    }
    ap2_apply_velocity((Object_2c1d20 *)a0);
    ap2_update_height(a0);
    ap2_update_collision((Obj_2bc7d0 *)a0);
}

void ap2_action_fall_shotgun_back(void *context)
{
    Entity_2c0ab0 *p = context;
    float *a=p->character;
    switch(p->action_step){
    case 0:
        ap2_play_animation((Obj3 *)p,0x14aa,1);
        ap2_stop_loop_sound((Context *)p);
        ++p->action_step;
    case 1:
        if (!((unsigned short)character_get_animation_frame(a)<38)) {
            ap2_approach_speed(a,0.0f);
            ++p->action_step;
        }
        break;
    case 2:
        ap2_approach_speed(a,0.0f);
        if(character_is_animation_finished(a)){
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p,0x20);
                enemy_set_state(p,0x11);
            } else {
                enemy_set_action(p,0x19);
                enemy_set_state(p,0x8);
                ap2_start_down_sound((unsigned short *)p);
            }
        }
        break;
    }
    ap2_apply_velocity((Object_2c1d20 *)p);
    ap2_update_height((Context *)p);
    ap2_update_collision((Obj_2bc7d0 *)p);
}

void ap2_action_fall_heavy(Entity_2c0ab0 *p)
{
    float *a=p->character;
    switch(p->action_step){
    case 0:
        ap2_play_animation((Obj3 *)p,0x14ab,1);
        ap2_stop_loop_sound((Context *)p);
        ++p->action_step;
    case 1:
        ++p->action_step;
        break;
    case 2:
        if(character_is_animation_finished(a)){
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p,0x20);
                enemy_set_state(p,0x11);
            } else {
                enemy_set_action(p,0x19);
                enemy_set_state(p,0x8);
                ap2_start_down_sound((unsigned short *)p);
            }
        }
        break;
    }
    ap2_apply_velocity((Object_2c1d20 *)p);
    ap2_update_height((Context *)p);
    ap2_update_collision((Obj_2bc7d0 *)p);
}

void ap2_action_lie_1(Entity_2c0f60 *p)
{
    float *a=p->character;
    float delta, timer;
    switch(p->action_step){
    case 0:
        a[0x104/4]=0.0f;
        ap2_play_animation((Obj3 *)p,5293,1);
        p->phase_timer=0.0f;
        enemy_set_flags(a,8);
        ++p->action_step;
    case 1:
        delta=frame_get_seconds();
        timer=p->phase_timer+delta;
        p->phase_timer=timer;
        if(!(timer<5.0f)) {
            enemy_set_action(p,26);
            enemy_set_state(p,11);
            p->phase_timer=0.0f;
            enemy_clear_flags(a,8);

        }
        break;
    }
    ap2_update_height((Context *)p);
    ap2_update_collision((Obj_2bc7d0 *)p);
}

void ap2_action_lie_2(Entity_2c0f60 *p)
{
    float *a=p->character;
    float delta, timer;
    switch(p->action_step){
    case 0:
        a[0x104/4]=0.0f;
        ap2_play_animation((Obj3 *)p,5296,1);
        p->phase_timer=0.0f;
        enemy_set_flags(a,8);
        ++p->action_step;
    case 1:
        delta=frame_get_seconds();
        timer=p->phase_timer+delta;
        p->phase_timer=timer;
        if(!(timer<5.0f)) {
            enemy_set_action(p,27);
            enemy_set_state(p,11);
            p->phase_timer=0.0f;
            enemy_clear_flags(a,8);

        }
        break;
    }
    ap2_update_height((Context *)p);
    ap2_update_collision((Obj_2bc7d0 *)p);
}

void ap2_action_get_up_1(Obj2 *a0) {
    Character *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        (*(int *)&ent->speed) = 0;
        ap2_play_animation((Obj3 *)a0, 0x14af, 1);
        ap2_stop_loop_sound((Context *)a0);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 1);
            enemy_set_state(a0, 0);
        }
        break;
    }
    ap2_update_height((Context *)a0);
    ap2_update_collision((Obj_2bc7d0 *)a0);
}

void ap2_action_get_up_2(Obj2 *a0) {
    Character *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        (*(int *)&ent->speed) = 0;
        ap2_play_animation((Obj3 *)a0, 0x14b2, 1);
        ap2_stop_loop_sound((Context *)a0);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 1);
            enemy_set_state(a0, 0);
        }
        break;
    }
    ap2_update_height((Context *)a0);
    ap2_update_collision((Obj_2bc7d0 *)a0);
}

void ap2_action_lying_hit_1(Context *object)
{
    Ent *actor = object->character;
    switch (object->action_step) {
    case 0:
        ap2_play_animation((Obj3 *)object, 0x14ae, 1);
        ++object->action_step;
        /* fall through */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x20);
                enemy_set_state(object, 0xf);
            } else {
                enemy_set_action(object, 0x1a);
                enemy_set_state(object, 0xb);
                object->phase_timer = 0.0f;
                enemy_clear_flags(actor, 8);
            }
        }
        break;
    }
    ap2_update_height(object);
    ap2_update_collision((Obj_2bc7d0 *)object);
}

void ap2_action_lying_hit_1_repeat(Context *object)
{
    Ent *actor = object->character;
    switch (object->action_step) {
    case 0:
        ap2_play_animation((Obj3 *)object, 0x14ae, 0);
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
                enemy_set_action(object, 0x20);
                enemy_set_state(object, 0xf);
            } else {
                enemy_set_action(object, 0x1a);
                enemy_set_state(object, 0xb);
                object->phase_timer = 0.0f;
                enemy_clear_flags(actor, 8);
            }
        }
        break;
    }
    ap2_update_height(object);
    ap2_update_collision((Obj_2bc7d0 *)object);
}

void ap2_action_lying_hit_2(Context *object)
{
    Ent *actor = object->character;
    switch (object->action_step) {
    case 0:
        ap2_play_animation((Obj3 *)object, 0x14b1, 1);
        ++object->action_step;
        /* fall through */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x20);
                enemy_set_state(object, 0x11);
            } else {
                enemy_set_action(object, 0x1b);
                enemy_set_state(object, 0xb);
                object->phase_timer = 0.0f;
                enemy_clear_flags(actor, 8);
            }
        }
        break;
    }
    ap2_update_height(object);
    ap2_update_collision((Obj_2bc7d0 *)object);
}

void ap2_action_lying_hit_2_repeat(Context *object)
{
    Ent *actor = object->character;
    switch (object->action_step) {
    case 0:
        ap2_play_animation((Obj3 *)object, 0x14b1, 0);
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
                enemy_set_action(object, 0x20);
                enemy_set_state(object, 0x11);
            } else {
                enemy_set_action(object, 0x1b);
                enemy_set_state(object, 0xb);
                object->phase_timer = 0.0f;
                enemy_clear_flags(actor, 8);
            }
        }
        break;
    }
    ap2_update_height(object);
    ap2_update_collision((Obj_2bc7d0 *)object);
}

void ap2_action_die(Entity_2c16e0 *p)
{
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
            enemy_set_action(p,37);
            enemy_clear_flags(x,8);
            enemy_clear_flags(x,4);
            enemy_set_flags(x,2);
            if(p->direction==15) enemy_set_state(p,19);
            else enemy_set_state(p,20);
            ++p->action_step;
        }
        ap2_update_height((Context *)p);
        ap2_update_collision((Obj_2bc7d0 *)p);
        break;
    }
}

void ap2_action_dying_hit_1(Obj3 *a0) {
    void *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        ap2_play_animation(a0, 0x14c1, 1);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 0x20);
            enemy_set_state(a0, 0xf);
        }
        break;
    }
    ap2_update_height((Context *)a0);
    ap2_update_collision((Obj_2bc7d0 *)a0);
}

void ap2_action_dying_hit_1_repeat(Obj3 *a0) {
    void *s = a0->character;
    switch (a0->action_step) {
    case 0:
        ap2_play_animation(a0, 0x14c1, 0);
        a0->action_step++;
    case 1:
        character_set_animation_speed(s, 0x400);
        a0->action_step++;
        break;
    case 2:
        character_set_animation_speed(s, 0x400);
        if (character_is_animation_finished(s) != 0) {
            enemy_set_action(a0, 0x20);
            enemy_set_state(a0, 0xf);
        }
        break;
    }
    ap2_update_height((Context *)a0);
    ap2_update_collision((Obj_2bc7d0 *)a0);
}

void ap2_action_dying_hit_2(Obj3 *a0) {
    void *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        ap2_play_animation(a0, 0x14c2, 1);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 0x20);
            enemy_set_state(a0, 0x11);
        }
        break;
    }
    ap2_update_height((Context *)a0);
    ap2_update_collision((Obj_2bc7d0 *)a0);
}

void ap2_action_dying_hit_2_repeat(Obj3 *a0) {
    void *s = a0->character;
    switch (a0->action_step) {
    case 0:
        ap2_play_animation(a0, 0x14c2, 0);
        a0->action_step++;
    case 1:
        character_set_animation_speed(s, 0x400);
        a0->action_step++;
        break;
    case 2:
        character_set_animation_speed(s, 0x400);
        if (character_is_animation_finished(s) != 0) {
            enemy_set_action(a0, 0x20);
            enemy_set_state(a0, 0x11);
        }
        break;
    }
    ap2_update_height((Context *)a0);
    ap2_update_collision((Obj_2bc7d0 *)a0);
}

void ap2_action_dead(Actor_2c1b20 *p)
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

int ap2_approach_speed(float *p,float goal)
{
    if (!(p[0x104/4] <= goal)) {
        float change=7500.0f*frame_get_seconds();
        p[0x104/4] -= change;
        if (p[0x104/4] <= goal) {
            p[0x104/4] = goal;
            return 1;
        }
    } else {
        float change=5000.0f*frame_get_seconds();
        p[0x104/4] += change;
        if (!(p[0x104/4] < goal)) {
            p[0x104/4] = goal;
            return 1;
        }
    }
    return 0;
}

int ap2_brake_to_stop(Context *o) {
    Ent *s;
    float v;

    s = o->character;
    if (s->speed > 0.0f) {
        v = s->speed - 7500.0f * frame_get_seconds();
        s->speed = v;
        if (v <= 0.0f) {
            s->speed = 0.0f;
            return 1;
        }
        if (o->current_animation == 0x14b4) {
            ap2_sync_run_animation((int)s);
            ap2_update_run_footsteps((Obj_2c1f70 *)o);
        } else {
            ap2_sync_walk_animation((int)s);
            ap2_update_walk_footsteps((Entity_2c1eb0 *)o);
        }
        return 0;
    }
    s->speed = 0.0f;
    return 1;
}

void ap2_apply_velocity(Object_2c1d20 *object)
{
    Actor_2c1d20 *actor = object->character;
    float time = frame_get_seconds();
    float distance = actor->speed * time;
    actor->position[0] += distance * sinf(actor->move_angle);
    actor->position[2] += distance * cosf(actor->move_angle);
}

void ap2_play_animation(Obj3 *p,int clip,int kind)
{
    AnimClip *info = enemy_animation_table + (clip-5000);
    void *old=character_get_animation_data(p->character);
    character_start_animation(p->character,0,kind?4:2,info,old);
    p->current_animation=clip;
    p->frame=0;
}

void ap2_sync_walk_animation(int arg0)
{
    character_set_animation_speed((void *)arg0, (short)(int)((*(float *)(arg0 + 0x104) / 800.0f - 1.0f) * 2048.0f));
}

void ap2_sync_run_animation(int arg0)
{
    character_set_animation_speed((void *)arg0, (short)(int)((*(float *)(arg0 + 0x104) / 2500.0f - 1.0f) * 2048.0f));
}

void ap2_update_walk_footsteps(Entity_2c1eb0 *p)
{
    int frame=(unsigned short)character_get_animation_frame(p->character);
    if(p->phase){
        if (frame>=19 && frame<38) {
            ap2_play_sound(0x42f4,0.3f,p->character+8);
            p->phase=0;
        }
    } else if(frame>=38 || frame<p->frame) {
        ap2_play_sound(0x42f4,0.3f,p->character+8);
        p->phase=1;
    }
    p->frame=frame;
}

void ap2_update_run_footsteps(Obj_2c1f70 *a0) {
    int v = character_get_animation_frame(a0->character);
    if (a0->fb6 != 0) {
        if (v >= 9) {
            ap2_play_sound(0x42f4, 1.0f, a0->character + 0x20);
            a0->fb6 = 0;
        }
    } else if (v >= 0 && v < 9) {
        ap2_play_sound(0x42f4, 1.0f, a0->character + 0x20);
        a0->fb6 = 1;
    }
    a0->fb4 = v;
}

int ap2_play_sound(int sound, float volume, const void *position)
{
    return sound_se_play_at(sound, (void *)position, 0, 0, volume, 10000.0f);
}

 void ap2_start_loop_sound(unsigned short *p) { if (p[92] != 2) { ap2_stop_loop_sound((Context *)p); p[92] = 1; } }

 void ap2_start_down_sound(unsigned short *p) { if (p[92] != 4) { ap2_stop_loop_sound((Context *)p); p[92] = 3; } }

void ap2_update_loop_sound(Entity_2c1eb0 *p)
{
    switch(p->loop_sound_state){
    case 1:
        p->loop_sound_handle=ap2_play_sound(0x42f5,1.0f,p->character+8);
        if(p->loop_sound_handle!=-1) p->loop_sound_state=2;
        break;
    case 2:
        sound_se_update_at(0x42f5,1.0f,p->character+8,0,0,p->loop_sound_handle,10000.0f);
        break;
    case 3:
        p->loop_sound_handle=ap2_play_sound(0x42f7,1.0f,p->character+8);
        if(p->loop_sound_handle!=-1) p->loop_sound_state=4;
        break;
    case 4:
        sound_se_update_at(0x42f7,1.0f,p->character+8,0,0,p->loop_sound_handle,10000.0f);
        break;
    case 5:
        break;
    }
}

void ap2_stop_loop_sound(Context *p)
{
    switch(p->loop_sound_state){
    case 2: sound_se_stop(0x42f5,p->loop_sound_handle); break;
    case 4: sound_se_stop(0x42f7,p->loop_sound_handle); break;
    }
    p->loop_sound_state=5;
}
