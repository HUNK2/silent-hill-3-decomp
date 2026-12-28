/* enemy/enemy_lie_lix: 0x00304360 to 0x00310170. The grouping is well supported. */

#include "character.h"
#include "hit.h"
#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-fpr-v1.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-spatial-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/enemy/enemy_lie_lix.h"
#include "game/combat/battle_attack_queue.h"
#include "game/combat/battle_interface.h"
#include "game/effect/effect_requests.h"
#include "game/enemy/enemy_manager.h"
#include "game/event/event_main.h"
#include "game/inventory/inventory.h"
#include "game/main/frame_time.h"
#include "game/save/game_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct Obj Obj;
typedef struct Entity3 Entity3;

typedef struct Entity2 Entity2;

typedef struct Controller Controller;
typedef struct Actor2 Actor2;
typedef struct Parent Parent;
/* Object fields, handler signatures and settings provisional. */
#define FIELD(p, offset, type) (*(type *)((char *)(p) + (offset)))
#define F(p, offset) FIELD(p, offset, float)
#define H(p, offset) FIELD(p, offset, unsigned short)
typedef void (*Callback)(void *);
/* The timer and flag meanings are inferred from use.
 * The sound wrapper's source parameter order is provisional. The original
 * call passes the sound ID in a0, position in a1 and gain in f12.
 */

/* The argument layout and callee purpose are provisional. */

struct Obj {
    char update_callback[4];
    Character *character;
    char pad1[8];
    float target_position[4];
    char pad2[88];
    float down_timer;
    char reserved7c[0x10];
    int f8c;
    unsigned short loop_sound_state;
    unsigned short kill_counted;
    char reserved94[0xc8];
    unsigned short action_step;
};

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
/* One-time initialization when flag 0x2000 becomes active. */
typedef struct { int unknown[2], update_step; char data[0x1b4]; unsigned status_flags; } Object;
/* Layout and callee declarations are provisional. */
typedef struct Inner Inner;
typedef struct {
    int unknown;
    Inner *inner;
    char reserved[0x50];
    float factor;
} Object_305110;
/* Inferred actor and parent layouts. The trailing update preserves the actor in a0. */

/* Layout and callee signatures are provisional. */
struct Parent {
    char reserved00[0x20];
    Vector position;
    unsigned char reserved30[4];
    float angle;
    char reserved38[0xcc];
    float speed;
    unsigned char reserved108[8];
    float move_angle;
    unsigned char reserved114[112];
    unsigned char statusA;
    unsigned char statusB;
    char reserved186[0x16];
    float health;
    float max_health;
};
struct Actor2 {
    int update_callback;
    Parent *character;
    Vector target_position;
    Vector destination;
    char pad30[32];
    float phase_timer;
    float target_yaw;
    float body_height;
    char pad5c[4];
    int current_animation;
    void *sensor;
    short pad68;
    unsigned short variant;
    char reserved6c[0x8];
    float attack_cooldown;
    float down_timer;
    char reserved7c[0x4];
    float sight_scale;
    float hearing_threshold_scale;
    float hearing_threshold;
    char reserved8c[0x14];
    float knockdown_damage;
    float knockdown_threshold;
    float stagger_damage;
    char gap[8];
    unsigned short nextPhase;
    char padding[166];
    unsigned short action_step;
};
typedef struct Sub_305370 {
    char pad0[0x19c];
    float f19c;
} Sub_305370;
typedef struct Obj_305370 {
    char pad0[0x4];
    Sub_305370 *f04;
    char pad1[0x6c];
    float f74;
    char pad2[0x28];
    float fa0;
    char pad3[0x1c];
    float fc0;
} Obj_305370;
/* Inferred hit response state and field names. */

/* Callee declarations and the meanings of the actor fields are provisional. */

struct Controller {
    int update_callback;
    Character *character;
    int data08[2];
    Vector target_position;
    int data20[18];
    unsigned short count;
    unsigned short data6a;
    int data6c[3];
    float down_timer;
    int previous;
    char reserved80[0x20];
    float knockdown_damage;
    float knockdown_threshold;
    float stagger_damage;
    float stagger_threshold;
    int datab0[40];
    float probability;
    unsigned short data154;
    unsigned short state;
    unsigned short state_step;
    unsigned short action;
    unsigned short action_step;
};
typedef struct Sub2 {
    char pad0[0x28];
    float damage_amount;
    float hit_force;
    char pad1[0x1c];
    float health;
} Sub2;
typedef struct Sub_3073f0 {
    char pad0[0x150];
    Sub2 f150;
} Sub_3073f0;
typedef struct Obj_3073f0 {
    int update_callback;
    Sub_3073f0 *character;
    char pad0[0x8];
    char f10[0x90];
    float knockdown_damage;
    int fa4;
    float stagger_damage;
    char pad1[0x14];
    float bait_ignore_timer;
    float bait_ignore_time;
} Obj_3073f0;
typedef struct Input Input;
/* Both vector fields are 16-byte aligned. */

struct Entity2 {
    int update_callback;
    float *character;
    char reserved08[0x50];
    float body_height;
    char reserved5c[0x1c];
    float down_timer;
    char beforeTimer[36];
    float knockdown_damage;
    float knockdown_threshold;
    int state;
    char beforePhase[176];
    unsigned short action_step;
};
typedef struct {
    char beforePosition[0x20];
    Vector position;
    char beforeSurface[0xf0];
    Vector surface;
    float ground;
} Actor_307730;

typedef struct Obj_308150 {
    char update_callback[4];
    Character *character;
    char pad1[0x154];
    unsigned short action_step;
} Obj_308150;
typedef struct { int prefix[3]; unsigned short flags; } Surface;

typedef struct {
    unsigned char prefix[0x20];
    float position[4];
    float unknown;
    float angle;
} Animation_3098b0;
typedef struct {
    int update_callback;
    Animation_3098b0 *character;
    unsigned char prefix[0x5c];
    unsigned hit;
    unsigned short reserved;
    unsigned short result;
    unsigned char tail[0x54];
    float bait_ignore_timer;
} Controller_3098b0;
typedef struct {
    unsigned char update_callback[0x4];
    void *character;
    unsigned char pad8[0x8];
    unsigned char f10[0x84];
    int chosen_attack;
} Obj_309ce0;

typedef struct {
    int update_callback;
    Character *character;
    char reserved[8];
    Vector target_position;
    char work[0x34];
    float target_yaw;
    float body_height;
    char other[4];
    int current_animation;
    char framePad[8];
    unsigned short lastFrame;
    char delayPad[6];
    float attack_cooldown;
    char statePad[0xe4];
    unsigned short action_step;
} Actor_309e50;
/* Object and callee declarations are provisional. */
typedef struct Object_30a100 Object_30a100;
typedef struct {
    int kind;
    unsigned char reserved[0x3c];
} Contact;
typedef struct {
    int update_callback;
    Character *character;
    char reserved[8];
    Vector target_position;
    char work[0x34];
    float target_yaw;
    float body_height;
    char other[0x18];
    float attack_cooldown;
    char statePad[0xe4];
    unsigned short action_step;
} Actor_30a860;

typedef struct {
    int update_callback;
    Character *character;
    char reserved[8];
    Vector target_position;
    char work[0x34];
    float target_yaw;
    float body_height;
    char other[0x100];
    unsigned short action_step;
} Actor_30aad0;

typedef struct Obj_30acc0 {
    int update_callback;
    Character *character;
    char pad0[0x6c];
    float attack_cooldown;
    int f78;
    char pad1[0xe0];
    unsigned short action_step;
} Obj_30acc0;
struct Entity3 {
    int update_callback;
    float *character;
    float before[28];
    float down_timer;
    float after[56];
    unsigned short action_step;
};
typedef struct {
    int update_callback;
    float *character;
    char beforeTrail[144];
    unsigned short blood_pool_spawned;
    char beforeTime[182];
    float timer;
    unsigned short unused2,direction;
    char beforeState[4];
    unsigned short action_step;
} Entity_30d030;
typedef struct { int first; void *anim; char unknown[0x154]; unsigned short state; } Actor_30d4a0;
/* Names, field roles, and callee declarations are provisional. */
typedef struct {
    char reserved[0x20];
    float position[3];
    char unknown[0xd8];
    float speed;
    char padding[8];
    float move_angle;
} Actor_30d510;
typedef struct { int update_callback; Actor_30d510 *character; } Object_30d510;
typedef struct { int words[3]; } Entry;
typedef struct Ent_30d6d0 {
    char pad0[0x34];
    volatile float f34;
} Ent_30d6d0;
typedef struct Obj_30d6d0 {
    char update_callback[4];
    Ent_30d6d0 *character;
    char pad1[0x4c];
    volatile float target_yaw;
    char pad2[0x14];
    volatile unsigned short f6c;
} Obj_30d6d0;
typedef struct Obj_30d8b0 {
    char pad0[0x4];
    char *f04;
    char pad1[0x84];
    int f8c;
    unsigned short f90;
} Obj_30d8b0;

extern void sceVu0ApplyMatrix(Vector *, const Matrix *, const Vector *);
extern float cosf(float);
extern float sinf(float angle);
extern int sound_se_play_at(int, void *, int, int, float, float);
extern void sound_se_update_at(int, float, char *, int, int, int, float);
extern void player_get_position(void *);
extern void game_data_count_enemy_kill(int, int);
extern float math_wrap_angle(float);
extern float math_vector_heading(const void *);
extern void math_heading_to_scaled_vector(Vector *, float, float);
extern int math_random_int(void);
extern float math_random_float(void);
extern void collision_ray_test(Hit *, Parent *, const Vector *, const Vector *, int);
extern void collision_ray_test_floor(Hit *, void *, const Vector *, const Vector *);
extern void *character_get_animation_data(void *);
extern void character_set_update_callback(void *, void (*)(void *));
extern void character_start_animation(void *, int, int, const void *, void *);
extern void character_set_animation_speed(void *, int);
extern void character_pause_animation(Parent *);
extern int character_is_animation_finished(void *);
extern int character_get_animation_length(Ent_30d6d0 *);
extern int character_get_animation_frame(void *);
extern void character_set_animation_frame(void *, int);
extern void battle_clear_hit(void *);
extern void battle_attack_clear(void *, int);
extern void battle_collect_hits(Character *);
extern int battle_is_player_attacking_downed(Character *);
extern void enemy_clear_hit_result(Damage *);
extern void enemy_set_flags(void *, int);
extern void enemy_clear_flags(void *, int);
extern int enemy_turn_toward_angle(volatile float *, float, float, float);
extern void enemy_save_previous_transform(void *);
extern void enemy_submit_body_collision(float *,float *,int,float *,int,void (*)(float *),float,float,float,float);
extern void enemy_set_state(void *, int);
extern void enemy_set_action(void *, int);
extern void enemy_trace_line_no_bodies(Contact *, Parent *, const Vector *, const Vector *);
extern float enemy_trace_to_player(void *, const void *);
extern int enemy_find_detour_by_angle(Vector *, Parent *, const Vector *, const Vector *, float, float, float);
extern int enemy_find_detour_eight_way(Vector *,Parent *,Vector *,Vector *,float);
extern float enemy_get_sense_scale(void *);
extern void enemy_set_update_callback(void *, void (*)(void *));
extern float enemy_get_down_time(void *, float);
extern int enemy_get_heard_sound(Vector *, float *);
extern int enemy_find_nearest_lure(unsigned *, float *, void *, const float *, float, float, float, float);
extern void effect_request_hit_impact(Damage *,Vector *,int);
extern void effect_request_blood_pool(void *,void *,int);
extern void lie_start_animation_callback(unsigned char *p);
extern void lie_start_corpse_animation_callback(Object *p);
extern void lie_update_easy(Object_305110 *object);
extern void lie_update_normal(Object_305110 *object);
extern void lie_update_hard(Object_305110 *object);
extern void lie_update_corpse(Actor2 *a0);
extern void lie_tick_timers(Obj_305370 *a0);
extern void lie_update_damage(Controller *ctrl);
extern void lie_apply_damage(Obj_3073f0 *a0);
extern int lie_check_death(Obj *entity, unsigned short id);
static int lie_check_knockdown(Controller *p);
static int lie_check_stagger(Controller *state);
static void lie_stop_movement(Character *actor, Vector *direction, float force);
extern void lie_apply_knockback(Character *actor, Input *input, float scale);
static void lie_set_body_height(float *p);
extern void lie_update_collision(Entity2 *p);
extern void lie_snap_to_floor_alt(float *);
extern int lie_can_hear_sound(Vector *result, const Actor2 *object);
extern void lie_action_start(Obj_308150 *a0);
extern int lie_can_see_player_near(Actor2 *actor);
extern void lie_action_dormant(Actor2 *actor);
extern void lie_update_wander(Actor2 *actor);
extern void lie_action_wander_easy(Actor2 *actor);
extern void lie_action_wander_normal(Actor2 *actor);
extern void lie_action_wander_hard(Actor2 *actor);
extern void lie_update_walk_to_target(Actor2 *actor);
extern void lie_action_pursue_easy(Actor2 *actor);
extern void lie_action_pursue_normal(Actor2 *actor);
extern void lie_action_pursue_hard(Actor2 *actor);
extern int lie_find_bait(float *output, Controller_3098b0 *controller);
extern int lie_find_bait_dormant(float *output, Controller_3098b0 *controller);
extern void lie_action_go_to_bait(Actor2 *actor);
extern int lie_try_attack(Obj_309ce0 *obj);
extern void lie_action_attack_downed(Actor_309e50 *actor);
extern int lie_can_charge(Actor2 *actor);
extern void lie_submit_charge_attack(Object_30a100 *object);
extern int lie_run_charge(Actor2 *state);
extern void lie_action_charge_normal(Actor2 *actor);
extern void lie_action_charge_hard(Actor2 *actor);
extern void lie_submit_grab_attack(Object_30a100 *object);
extern void lie_submit_hold_attack(Object_30a100 *object);
extern void lie_action_grab(Actor_30a860 *actor);
extern void lie_submit_strike_attack(Object_30a100 *object);
extern void lie_action_strike(Actor_30aad0 *actor);
extern void lie_submit_floor_attack(Object_30a100 *object);
extern void lie_action_attack_from_floor(Obj_30acc0 *a0);
extern void lie_submit_floor_grab_attack(Object_30a100 *object);
extern void lie_action_grab_from_floor(Actor_30a860 *actor);
extern void lie_action_rise_and_charge(Actor_30aad0 *actor);
extern void lie_action_flinch_front(Actor2 *object);
extern void lie_action_flinch_back(Actor2 *object);
extern void lie_action_flinch_front_again(Entity2 *p);
extern void lie_action_flinch_back_again(Entity2 *p);
extern void lie_action_stagger_shotgun(Actor2 *object);
extern void lie_action_stagger_right(Actor2 *object);
extern void lie_action_stagger_left(Actor2 *object);
extern void lie_action_stagger_heavy(Actor2 *object);
extern void lie_action_fall_forward(Actor2 *object);
extern void lie_action_fall_forward_fast(Actor2 *a0);
extern void lie_action_fall_forward_shotgun(Actor2 *object);
extern void lie_action_fall_backward(Actor2 *object);
extern void lie_action_fall_from_grab(Actor2 *object);
extern void lie_action_fall_forward_heavy(Actor2 *object);
extern void lie_action_down_face_up(Entity3 *p);
extern void lie_action_down_face_down(Entity3 *p);
extern void lie_action_lurk_face_up(Obj *a0);
extern void lie_action_lurk_face_down(Obj *a0);
extern void lie_action_get_up_face_up(Obj_308150 *a0);
extern void lie_action_get_up_face_down(Obj_308150 *a0);
extern void lie_action_down_hit_face_up(Entity3 *p);
extern void lie_action_down_hit_face_up_again(Actor2 *object);
extern void lie_action_down_hit_face_down(Entity3 *p);
extern void lie_action_down_hit_face_down_again(Actor2 *object);
extern void lie_action_die(Entity_30d030 *p);
extern void lie_action_dying_hit_face_up(Actor2 *object);
extern void lie_action_dying_hit_face_up_again(Actor2 *object);
extern void lie_action_dying_hit_face_down(Actor2 *object);
extern void lie_action_dying_hit_face_down_again(Actor2 *object);
extern void lie_action_dead(Actor_30d4a0 *p);
extern void lie_apply_velocity(Object_30d510 *object);
extern int lie_update_turn(Obj_30d6d0 *a0, int unused2);
extern void lie_update_loop_sound(Obj_30d8b0 *a0);
extern void lie_stop_loop_sound(Obj *a0);
extern void lix_update_easy(Object_305110 *object);
extern void lix_update_normal(Object_305110 *object);
extern void lix_update_hard(Object_305110 *object);
extern void lix_update_damage(Controller *ctrl);
extern int lix_check_death(Obj *entity, unsigned short id);
extern Entry enemy_animation_table[];
extern const unsigned char lie_initial_animation_clip[];
extern const unsigned char lie_face_up_corpse_animation_clip[];
extern const Vector lie_attack_source_axis;
extern const Vector lix_attack_source_axis;

/* SH3_RODATA 0x003c7d90 */
/* SH3_RODATA 0x003c7dc0 */
/* SH3_RODATA 0x003c7df0 */
/* SH3_RODATA 0x003c7e20 */
/* SH3_RODATA 0x003c7e50 */
/* SH3_RODATA 0x003c7e80 */
/* SH3_RODATA 0x003c7eb0 */
void lie_update_damage(Controller *ctrl)
{
    Character *actor;
    Damage *hit;
    int type, result;
    float value;
    actor = ctrl->character;
    battle_collect_hits(actor);
    hit = &actor->damage;
    type = battle_attack_get_hit_type(hit->attack);
    if (lie_is_holding_player((int)ctrl) && type != 0) type = 0;
    switch (ctrl->state) {
    case 0:
        switch (type) {
        case 1:
            lie_apply_damage((Obj_3073f0 *)ctrl);
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x14);
                enemy_set_state(ctrl,0x10);
                lie_stop_movement(actor,&hit->direction,hit->force);
            }
            else {
                result = lie_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0x14);
                    enemy_set_state(ctrl,5);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    lie_stop_movement(actor,&hit->direction,hit->force);
                    lie_play_sound(0x42a8,1.0f,&actor->position);
                    lie_start_loop_sound_normal((unsigned short *)ctrl);
                }
                else {
                    result = lie_check_stagger(ctrl);
                    if (result != 0) {
                        value = math_vector_heading(&hit->direction);
                        value = math_wrap_angle(value - actor->rotation.v[1]);
                        value = cosf(value);
                        if (value <= 0.0f) {
                            enemy_set_action(ctrl,0xc);
                        }
                        else {
                            enemy_set_action(ctrl,0xd);
                        }
                        enemy_set_state(ctrl,1);
                        lie_stop_movement(actor,&hit->direction,hit->force);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                    else {
                        lie_pursue_after_hit((unsigned char *)ctrl);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                }
            }
            if (hit->attack == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else if (hit->attack != 0x26) {
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            break;
        case 2:
            lie_apply_damage((Obj_3073f0 *)ctrl);
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x14);
                enemy_set_state(ctrl,0x10);
                lie_stop_movement(actor,&hit->direction,hit->force);
            }
            else {
                result = lie_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0x14);
                    enemy_set_state(ctrl,6);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    lie_stop_movement(actor,&hit->direction,hit->force);
                    lie_play_sound(0x42a8,1.0f,&actor->position);
                    lie_start_loop_sound_normal((unsigned short *)ctrl);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    result = lie_check_stagger(ctrl);
                    if (result != 0) {
                        value = math_vector_heading(&hit->direction);
                        value = math_wrap_angle(value - actor->rotation.v[1]);
                        value = cosf(value);
                        if (value <= 0.0f) {
                            enemy_set_action(ctrl,0xc);
                        }
                        else {
                            enemy_set_action(ctrl,0xd);
                        }
                        enemy_set_state(ctrl,2);
                        lie_stop_movement(actor,&hit->direction,hit->force);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                    else {
                        lie_pursue_after_hit((unsigned char *)ctrl);
                        if (ctrl->previous != type) {
                            lie_play_sound(0x42a8,1.0f,&actor->position);
                            effect_request_blood_hit(hit,&hit->direction,actor,0);
                        }
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                }
            }
            break;
        case 3:
            lie_apply_damage((Obj_3073f0 *)ctrl);
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                if (ctrl->action == 7) {
                    value = math_vector_heading(&hit->direction);
                    value = math_wrap_angle(value - actor->rotation.v[1]);
                    value = cosf(value);
                    if (value <= 0.0f) {
                        enemy_set_action(ctrl,0x17);
                        enemy_set_state(ctrl,0xf);
                    }
                    else {
                        enemy_set_action(ctrl,0x18);
                        enemy_set_state(ctrl,0x10);
                    }
                }
                else {
                    enemy_set_action(ctrl,0x16);
                    enemy_set_state(ctrl,0x10);
                }
                if (hit->attack == 4) {
                    lie_apply_knockback(actor,(Input *)&hit->direction,hit->force);
                }
                else {
                    lie_stop_movement(actor,&hit->direction,hit->force);
                }
            }
            else {
                result = lie_check_knockdown(ctrl);
                if (result != 0) {
                    if (ctrl->action == 7) {
                        value = math_vector_heading(&hit->direction);
                        value = math_wrap_angle(value - actor->rotation.v[1]);
                        value = cosf(value);
                        if (value <= 0.0f) {
                            enemy_set_action(ctrl,0x17);
                        }
                        else {
                            enemy_set_action(ctrl,0x18);
                        }
                    }
                    else {
                        enemy_set_action(ctrl,0x16);
                    }
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    if (hit->attack == 4) {
                        enemy_set_state(ctrl,7);
                        lie_apply_knockback(actor,(Input *)&hit->direction,hit->force);
                    }
                    else {
                        enemy_set_state(ctrl,5);
                        lie_stop_movement(actor,&hit->direction,hit->force);
                    }
                    lie_play_sound(0x42a8,1.0f,&actor->position);
                    lie_start_loop_sound_normal((unsigned short *)ctrl);
                }
                else {
                    result = lie_check_stagger(ctrl);
                    if (result != 0) {
                        enemy_set_action(ctrl,0x10);
                        if (hit->attack == 4) {
                            enemy_set_state(ctrl,3);
                            lie_apply_knockback(actor,(Input *)&hit->direction,hit->force);
                        }
                        else {
                            enemy_set_state(ctrl,1);
                            lie_stop_movement(actor,&hit->direction,hit->force);
                        }
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                    else {
                        lie_pursue_after_hit((unsigned char *)ctrl);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                }
            }
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 4:
            lie_apply_damage((Obj_3073f0 *)ctrl);
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x14);
                enemy_set_state(ctrl,0x10);
                lie_stop_movement(actor,&hit->direction,hit->force);
            }
            else {
                result = lie_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0x14);
                    enemy_set_state(ctrl,5);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    lie_stop_movement(actor,&hit->direction,hit->force);
                    lie_play_sound(0x42a8,1.0f,&actor->position);
                    lie_start_loop_sound_normal((unsigned short *)ctrl);
                }
                else {
                    result = lie_check_stagger(ctrl);
                    if (result != 0) {
                        value = math_vector_heading(&hit->direction);
                        value = math_wrap_angle(value - actor->rotation.v[1]);
                        if (value >= 0.0f) {
                            enemy_set_action(ctrl,0x11);
                        }
                        else {
                            enemy_set_action(ctrl,0x12);
                        }
                        enemy_set_state(ctrl,1);
                        lie_stop_movement(actor,&hit->direction,hit->force);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                    else {
                        lie_pursue_after_hit((unsigned char *)ctrl);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                }
            }
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 5:
            lie_apply_damage((Obj_3073f0 *)ctrl);
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x14);
                enemy_set_state(ctrl,0x10);
                lie_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = lie_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0x14);
                    enemy_set_state(ctrl,6);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    lie_stop_movement(actor,&hit->direction,hit->force);
                    lie_play_sound(0x42a8,1.0f,&actor->position);
                    lie_start_loop_sound_normal((unsigned short *)ctrl);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    result = lie_check_stagger(ctrl);
                    if (result != 0) {
                        value = math_vector_heading(&hit->direction);
                        value = math_wrap_angle(value - actor->rotation.v[1]);
                        if (value >= 0.0f) {
                            enemy_set_action(ctrl,0x11);
                        }
                        else {
                            enemy_set_action(ctrl,0x12);
                        }
                        enemy_set_state(ctrl,2);
                        lie_stop_movement(actor,&hit->direction,hit->force);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                    else {
                        lie_pursue_after_hit((unsigned char *)ctrl);
                        if (ctrl->previous != type) {
                            lie_play_sound(0x42a8,1.0f,&actor->position);
                            effect_request_blood_hit(hit,&hit->direction,actor,0);
                        }
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                }
            }
            break;
        case 6:
        case 9:
            lie_apply_damage((Obj_3073f0 *)ctrl);
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x19);
                enemy_set_state(ctrl,0x10);
                lie_stop_movement(actor,&hit->direction,hit->force);
            }
            else {
                result = lie_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0x19);
                    enemy_set_state(ctrl,5);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    lie_stop_movement(actor,&hit->direction,hit->force);
                    lie_play_sound(0x42a8,1.0f,&actor->position);
                    lie_start_loop_sound_normal((unsigned short *)ctrl);
                }
                else {
                    result = lie_check_stagger(ctrl);
                    if (result != 0) {
                        enemy_set_action(ctrl,0x13);
                        enemy_set_state(ctrl,1);
                        lie_stop_movement(actor,&hit->direction,hit->force);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                    else {
                        lie_pursue_after_hit((unsigned char *)ctrl);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                }
            }
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 7:
            lie_apply_damage((Obj_3073f0 *)ctrl);
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x19);
                enemy_set_state(ctrl,0x10);
                lie_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = lie_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0x19);
                    enemy_set_state(ctrl,6);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    lie_stop_movement(actor,&hit->direction,hit->force);
                    lie_play_sound(0x42a8,1.0f,&actor->position);
                    lie_start_loop_sound_normal((unsigned short *)ctrl);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    result = lie_check_stagger(ctrl);
                    if (result != 0) {
                        enemy_set_action(ctrl,0x13);
                        enemy_set_state(ctrl,2);
                        lie_stop_movement(actor,&hit->direction,hit->force);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                    else {
                        lie_pursue_after_hit((unsigned char *)ctrl);
                        if (ctrl->previous != type) {
                            lie_play_sound(0x42a8,1.0f,&actor->position);
                            effect_request_blood_hit(hit,&hit->direction,actor,0);
                        }
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                }
            }
            break;
        case 8:
            lie_apply_damage((Obj_3073f0 *)ctrl);
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x14);
                enemy_set_state(ctrl,0x11);
                lie_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = lie_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0x14);
                    enemy_set_state(ctrl,8);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    lie_stop_movement(actor,&hit->direction,hit->force);
                    lie_play_sound(0x42a8,1.0f,&actor->position);
                    lie_start_loop_sound_normal((unsigned short *)ctrl);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    result = lie_check_stagger(ctrl);
                    if (result != 0) {
                        value = math_vector_heading(&hit->direction);
                        value = math_wrap_angle(value - actor->rotation.v[1]);
                        value = cosf(value);
                        if (value <= 0.0f) {
                            enemy_set_action(ctrl,0xc);
                        }
                        else {
                            enemy_set_action(ctrl,0xd);
                        }
                        enemy_set_state(ctrl,4);
                        lie_stop_movement(actor,&hit->direction,hit->force);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                    else {
                        lie_pursue_after_hit((unsigned char *)ctrl);
                        if (ctrl->previous != type) {
                            lie_play_sound(0x42a8,1.0f,&actor->position);
                            effect_request_blood_hit(hit,&hit->direction,actor,0);
                        }
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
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
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x10);
            }
            break;
        }
        break;
    case 3:
        if (hit->attack == 4) {
            lie_apply_damage((Obj_3073f0 *)ctrl);
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                if (ctrl->action == 7) {
                    value = math_vector_heading(&hit->direction);
                    value = math_wrap_angle(value - actor->rotation.v[1]);
                    value = cosf(value);
                    if (value <= 0.0f) {
                        enemy_set_action(ctrl,0x17);
                        enemy_set_state(ctrl,0xf);
                    }
                    else {
                        enemy_set_action(ctrl,0x18);
                        enemy_set_state(ctrl,0x10);
                    }
                }
                else {
                    enemy_set_action(ctrl,0x16);
                    enemy_set_state(ctrl,0x10);
                }
            }
            else {
                result = lie_check_knockdown(ctrl);
                if (result != 0) {
                    if (ctrl->action == 7) {
                        value = math_vector_heading(&hit->direction);
                        value = math_wrap_angle(value - actor->rotation.v[1]);
                        value = cosf(value);
                        if (value <= 0.0f) {
                            enemy_set_action(ctrl,0x17);
                        }
                        else {
                            enemy_set_action(ctrl,0x18);
                        }
                    }
                    else {
                        enemy_set_action(ctrl,0x16);
                    }
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    enemy_set_state(ctrl,7);
                }
            }
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 4:
        if (type == 8) {
            lie_apply_damage((Obj_3073f0 *)ctrl);
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x15);
                enemy_set_state(ctrl,0x11);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = lie_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0x15);
                    enemy_set_state(ctrl,8);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                    lie_play_sound(0x42a8,1.0f,&actor->position);
                }
                else {
                    if (ctrl->count >= 3) {
                        ctrl->count = 0;
                        value = math_vector_heading(&hit->direction);
                        value = math_wrap_angle(value - actor->rotation.v[1]);
                        value = cosf(value);
                        if (value <= 0.0f) {
                            enemy_set_action(ctrl,0xe);
                        }
                        else {
                            enemy_set_action(ctrl,0xf);
                        }
                        player_get_position(&ctrl->target_position);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                    }
                }
            }
            lie_stop_movement(actor,&hit->direction,hit->force);
        }
        break;
    case 6:
        switch (type) {
        case 2:
        case 5:
        case 7:
            hit->health -= hit->amount;
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x10);
            }
            break;
        }
        break;
    case 7:
        if (hit->attack == 4) {
            hit->health -= hit->amount;
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                if (ctrl->action == 0x17) {
                    enemy_set_state(ctrl,0xf);
                }
                else {
                    enemy_set_state(ctrl,0x10);
                }
            }
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 8:
        if (type == 8) {
            lie_release_shared_flags((int)ctrl);
            hit->health -= hit->amount;
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x11);
            }
            lie_stop_movement(actor,&hit->direction,hit->force);
        }
        break;
    case 9:
        switch (type) {
        case 1:
        case 3:
        case 4:
        case 6:
        case 9:
            lie_release_shared_flags((int)ctrl);
            hit->health -= hit->amount;
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xf);
            }
            else {
                if (hit->attack == 4) {
                    enemy_set_state(ctrl,0xd);
                }
                else {
                    enemy_set_state(ctrl,1);
                }
                lie_play_sound(0x42a8,1.0f,&actor->position);
            }
            enemy_set_action(ctrl,0x20);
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
            lie_release_shared_flags((int)ctrl);
            hit->health -= hit->amount;
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xf);
            }
            else {
                enemy_set_state(ctrl,2);
                lie_play_sound(0x42a8,1.0f,&actor->position);
            }
            enemy_set_action(ctrl,0x20);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 8:
            lie_release_shared_flags((int)ctrl);
            hit->health -= hit->amount;
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x13);
            }
            else {
                enemy_set_state(ctrl,10);
                lie_play_sound(0x42a8,1.0f,&actor->position);
            }
            enemy_set_action(ctrl,0x20);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 0xa:
        if (type == 8) {
            lie_release_shared_flags((int)ctrl);
            hit->health -= hit->amount;
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x13);
            }
            else {
                if (ctrl->count >= 3) {
                    ctrl->count = 0;
                    enemy_set_action(ctrl,0x21);
                    player_get_position(&ctrl->target_position);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                    lie_play_sound(0x42a8,1.0f,&actor->position);
                }
            }
        }
        break;
    case 0xb:
        switch (type) {
        case 1:
        case 3:
        case 4:
        case 6:
        case 9:
            lie_release_shared_flags((int)ctrl);
            hit->health -= hit->amount;
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x10);
            }
            else {
                if (hit->attack == 4) {
                    enemy_set_state(ctrl,0xd);
                }
                else {
                    enemy_set_state(ctrl,1);
                }
                lie_play_sound(0x42a8,1.0f,&actor->position);
            }
            enemy_set_action(ctrl,0x22);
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
            lie_release_shared_flags((int)ctrl);
            hit->health -= hit->amount;
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x10);
            }
            else {
                enemy_set_state(ctrl,2);
                lie_play_sound(0x42a8,1.0f,&actor->position);
            }
            enemy_set_action(ctrl,0x22);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 8:
            lie_release_shared_flags((int)ctrl);
            hit->health -= hit->amount;
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x15);
            }
            else {
                enemy_set_state(ctrl,0xc);
                lie_play_sound(0x42a8,1.0f,&actor->position);
            }
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            enemy_set_action(ctrl,0x22);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 0xc:
        if (type == 8) {
            lie_release_shared_flags((int)ctrl);
            hit->health -= hit->amount;
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x15);
            }
            else {
                if (ctrl->count >= 3) {
                    ctrl->count = 0;
                    enemy_set_action(ctrl,0x23);
                    player_get_position(&ctrl->target_position);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                    lie_play_sound(0x42a8,1.0f,&actor->position);
                }
            }
        }
        break;
    case 0xd:
        if (hit->attack == 4) {
            hit->health -= hit->amount;
            result = lie_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                if (ctrl->action == 0x20) {
                    enemy_set_state(ctrl,0xf);
                }
                else {
                    enemy_set_state(ctrl,0x10);
                }
            }
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 0xe:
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
            else {
                if (hit->attack != 0x26) {
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
            }
            lie_play_sound(0x42a8,1.0f,&actor->position);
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
                lie_play_sound(0x42a8,1.0f,&actor->position);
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
                lie_release_shared_flags((int)ctrl);
                enemy_set_action(ctrl,0x25);
                enemy_set_state(ctrl,0xf);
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
                lie_release_shared_flags((int)ctrl);
                ctrl->count++;
                if (0x1e < ctrl->count) {
                    ctrl->count = 0x1e;
                }
                enemy_set_action(ctrl,0x25);
                enemy_set_state(ctrl,0x13);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
                ctrl->probability *= 0.5f;
            }
        }
        break;
    case 0x13:
        if ((type == 8) && (value = frame_get_seconds(), ctrl->probability > value)) {
            lie_release_shared_flags((int)ctrl);
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x26);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
                ctrl->probability *= 0.5f;
            }
        }
        break;
    case 0x14:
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
                lie_release_shared_flags((int)ctrl);
                enemy_set_action(ctrl,0x27);
                enemy_set_state(ctrl,0x10);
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
                lie_release_shared_flags((int)ctrl);
                ctrl->count++;
                if (0x1e < ctrl->count) {
                    ctrl->count = 0x1e;
                }
                enemy_set_action(ctrl,0x27);
                enemy_set_state(ctrl,0x15);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
                ctrl->probability *= 0.5f;
            }
        }
        break;
    case 0x15:
        if ((type == 8) && (value = frame_get_seconds(), ctrl->probability > value)) {
            lie_release_shared_flags((int)ctrl);
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x28);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
                ctrl->probability *= 0.5f;
            }
        }
        break;
    case 1:
    case 5:
    case 0xf:
    case 0x10:
    case 0x11:
        break;
    }
    ctrl->previous = type;
    enemy_clear_hit_result(hit);
}

/* SH3_RODATA 0x003c8140 */
static inline float heading(const Vector *from,const Vector *to,Vector *diff)
{
    sh3_vec_direction(from,to,diff);
    return math_vector_heading(diff);
}
void lie_update_walk_to_target(Actor2 *actor)
{
    extern int lie_update_turn(Actor2 *,int);
    extern int enemy_find_detour_by_angle(Vector *,Parent *,Vector *,Vector *,float,float,float);
    Vector diff, result, start, end;
    Parent *parent=actor->character;
    float angle, dt, range;
    int mode;
    switch (actor->action_step) {
    case 0:
        actor->phase_timer=0.0f;
        lie_choose_attack((int)actor);
        actor->target_yaw=heading(&parent->position,&actor->target_position,&diff);
        mode=lie_start_turn((int)actor,actor->target_yaw);
        if (mode) {
            actor->action_step=mode+1;
            break;
        }
        if (actor->current_animation!=0x144e)
            lie_play_animation((char *)actor,0x144e,1);
        parent->speed=0.0f;
        ++actor->action_step;
    case 1:
        dt=frame_get_seconds();
        if (enemy_turn_toward_angle(&parent->angle, parent->angle, actor->target_yaw, dt)) {
            parent->speed=450.0f;
            actor->action_step=4;
        }
        break;
    case 2:
        if (lie_update_turn(actor,0)) {
            lie_play_animation((char *)actor,0x144e,1);
            parent->speed=450.0f;
            actor->action_step=4;
        }
        break;
    case 3:
        if (lie_update_turn(actor,1)) {
            lie_play_animation((char *)actor,0x144e,1);
            parent->speed=450.0f;
            actor->action_step=4;
        }
        break;
    case 4:
        sh3_transfer_quad(&parent->position,&start);
        start.v[1]-=150.0f;
        start.v[3]=1.0f;
        sh3_transfer_quad(&actor->target_position,&end);
        end.v[1]-=150.0f;
        end.v[3]=1.0f;
        if (enemy_find_detour_eight_way(&result,parent,&start,&end,800.0f*actor->sight_scale)) {
            result.v[1]+=150.0f;
            sh3_transfer_quad(&result,&actor->destination);
            ++actor->action_step;
        } else {
            enemy_set_action(actor,2);
            return;
        }
    case 5:
        actor->phase_timer+=frame_get_seconds();
        if (actor->phase_timer>=3.0f) {
            actor->phase_timer=0.0f;
            parent->speed=225.0f;
            actor->action_step=6;
        }
        angle=heading(&parent->position,&actor->destination,&diff);
        dt=frame_get_seconds();
        if (enemy_turn_toward_angle(&parent->angle, parent->angle, angle, dt))
            actor->phase_timer=0.0f;
        if (sh3_spatial_distance(actor->target_position.v,parent->position.v)<=500.0f) {
            enemy_set_action(actor,2);
            break;
        }
        sh3_transfer_quad(&parent->position,&start);
        start.v[1]-=150.0f;
        start.v[3]=1.0f;
        range=800.0f*actor->sight_scale;
        if (sh3_spatial_distance(actor->destination.v,parent->position.v)<=500.0f) {
            sh3_transfer_quad(&actor->target_position,&end);
            end.v[1]-=150.0f;
            end.v[3]=1.0f;
            if (enemy_find_detour_eight_way(&result,parent,&start,&end,range)) {
                result.v[1]+=150.0f;
                angle=heading(&parent->position,&result,&diff);
                angle=math_wrap_angle(parent->angle-angle);
                if (!(angle<-0.7853981633974483f) && angle<=0.7853981633974483f)
                    enemy_set_action(actor,2);
                else
                    sh3_transfer_quad(&result,&actor->destination);
            } else {
                enemy_set_action(actor,2);
            }
        } else {
            sh3_transfer_quad(&actor->destination,&end);
            end.v[1]-=150.0f;
            end.v[3]=1.0f;
            if (enemy_find_detour_by_angle(&result,parent,&start,&end,0.7853981633974483f,0.3926990816987242f,range)) {
                result.v[1]+=150.0f;
                sh3_transfer_quad(&result,&actor->destination);
            } else {
                enemy_set_action(actor,2);
            }
        }
        break;
    case 6:
        angle=heading(&parent->position,&actor->destination,&diff);
        dt=frame_get_seconds();
        if (enemy_turn_toward_angle(&parent->angle, parent->angle, angle, dt)) {
            parent->speed=450.0f;
            actor->action_step=5;
        }
        if (sh3_spatial_distance(actor->target_position.v,parent->position.v)<=500.0f) {
            enemy_set_action(actor,2);
            break;
        }
        sh3_transfer_quad(&parent->position,&start);
        start.v[1]-=150.0f;
        start.v[3]=1.0f;
        range=800.0f*actor->sight_scale;
        if (sh3_spatial_distance(actor->destination.v,parent->position.v)<=500.0f) {
            sh3_transfer_quad(&actor->target_position,&end);
            end.v[1]-=150.0f;
            end.v[3]=1.0f;
            if (enemy_find_detour_eight_way(&result,parent,&start,&end,range)) {
                result.v[1]+=150.0f;
                angle=heading(&parent->position,&result,&diff);
                angle=math_wrap_angle(parent->angle-angle);
                if (!(angle<-0.7853981633974483f) && angle<=0.7853981633974483f) {
                    enemy_set_action(actor,2);
                } else {
                    sh3_transfer_quad(&result,&actor->destination);
                    parent->speed=450.0f;
                    actor->action_step=5;
                }
            } else {
                enemy_set_action(actor,2);
            }
        } else {
            sh3_transfer_quad(&actor->destination,&end);
            end.v[1]-=150.0f;
            end.v[3]=1.0f;
            if (enemy_find_detour_by_angle(&result,parent,&start,&end,0.7853981633974483f,0.3926990816987242f,range)) {
                result.v[1]+=150.0f;
                sh3_transfer_quad(&result,&actor->destination);
                parent->speed=450.0f;
                actor->action_step=5;
            } else {
                enemy_set_action(actor,2);
            }
        }
        break;
    }
}

static int lie_check_knockdown(Controller *p)
{
    int result = 0;
    if (p->knockdown_damage >= p->knockdown_threshold) {
        p->knockdown_damage -= p->knockdown_threshold;
        p->stagger_damage = 0.0f;
        result = 1;
    }
    return result;
}

static int lie_check_stagger(Controller *state)
{
    int result;
    if (!(state->knockdown_damage < state->knockdown_threshold &&
          state->stagger_damage < state->stagger_threshold)) {
        float limit;
        state->stagger_damage -= state->stagger_threshold;
        limit = 2.0f * state->stagger_threshold;
        if (!(state->stagger_damage <= limit))
            state->stagger_damage = limit;
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

static void lie_stop_movement(Character *actor, Vector *direction, float force)
{
    actor->speed = 0;
    actor->move_angle = actor->rotation.v[1];
}

/* SH3_RODATA 0x003c8210 */
/* SH3_RODATA 0x003c8240 */
/* SH3_RODATA 0x003c8270 */
/* SH3_RODATA 0x003c82a0 */
/* SH3_RODATA 0x003c82d0 */
/* SH3_RODATA 0x003c8300 */
/* SH3_RODATA 0x003c8330 */
void lix_update_damage(Controller *ctrl)
{
    Character *actor;
    Damage *hit;
    int type, result;
    float value;
    actor = ctrl->character;
    battle_collect_hits(actor);
    hit = &actor->damage;
    type = battle_attack_get_hit_type(hit->attack);
    if (lie_is_holding_player((int)ctrl) && type != 0) type = 0;
    switch (ctrl->state) {
    case 0:
        switch (type) {
        case 1:
            lie_apply_damage((Obj_3073f0 *)ctrl);
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x14);
                enemy_set_state(ctrl,0x10);
                lie_stop_movement(actor,&hit->direction,hit->force);
            }
            else {
                result = lie_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0x14);
                    enemy_set_state(ctrl,5);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    lie_stop_movement(actor,&hit->direction,hit->force);
                    lie_play_sound(0x42a8,1.0f,&actor->position);
                    lie_start_loop_sound_normal((unsigned short *)ctrl);
                }
                else {
                    result = lie_check_stagger(ctrl);
                    if (result != 0) {
                        value = math_vector_heading(&hit->direction);
                        value = math_wrap_angle(value - actor->rotation.v[1]);
                        value = cosf(value);
                        if (value <= 0.0f) {
                            enemy_set_action(ctrl,0xc);
                        }
                        else {
                            enemy_set_action(ctrl,0xd);
                        }
                        enemy_set_state(ctrl,1);
                        lie_stop_movement(actor,&hit->direction,hit->force);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                    else {
                        lie_pursue_after_hit((unsigned char *)ctrl);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                }
            }
            if (hit->attack == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else if (hit->attack != 0x26) {
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            break;
        case 2:
            lie_apply_damage((Obj_3073f0 *)ctrl);
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x14);
                enemy_set_state(ctrl,0x10);
                lie_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = lie_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0x14);
                    enemy_set_state(ctrl,6);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    lie_stop_movement(actor,&hit->direction,hit->force);
                    lie_play_sound(0x42a8,1.0f,&actor->position);
                    lie_start_loop_sound_normal((unsigned short *)ctrl);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    result = lie_check_stagger(ctrl);
                    if (result != 0) {
                        value = math_vector_heading(&hit->direction);
                        value = math_wrap_angle(value - actor->rotation.v[1]);
                        value = cosf(value);
                        if (value <= 0.0f) {
                            enemy_set_action(ctrl,0xc);
                        }
                        else {
                            enemy_set_action(ctrl,0xd);
                        }
                        enemy_set_state(ctrl,2);
                        lie_stop_movement(actor,&hit->direction,hit->force);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                    else {
                        lie_pursue_after_hit((unsigned char *)ctrl);
                        if (ctrl->previous != type) {
                            lie_play_sound(0x42a8,1.0f,&actor->position);
                            effect_request_blood_hit(hit,&hit->direction,actor,0);
                        }
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                }
            }
            break;
        case 3:
            lie_apply_damage((Obj_3073f0 *)ctrl);
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                if (ctrl->action == 7) {
                    value = math_vector_heading(&hit->direction);
                    value = math_wrap_angle(value - actor->rotation.v[1]);
                    value = cosf(value);
                    if (value <= 0.0f) {
                        enemy_set_action(ctrl,0x17);
                        enemy_set_state(ctrl,0xf);
                    }
                    else {
                        enemy_set_action(ctrl,0x18);
                        enemy_set_state(ctrl,0x10);
                    }
                }
                else {
                    enemy_set_action(ctrl,0x16);
                    enemy_set_state(ctrl,0x10);
                }
                if (hit->attack == 4) {
                    lie_apply_knockback(actor,(Input *)&hit->direction,hit->force);
                }
                else {
                    lie_stop_movement(actor,&hit->direction,hit->force);
                }
            }
            else {
                result = lie_check_knockdown(ctrl);
                if (result != 0) {
                    if (ctrl->action == 7) {
                        value = math_vector_heading(&hit->direction);
                        value = math_wrap_angle(value - actor->rotation.v[1]);
                        value = cosf(value);
                        if (value <= 0.0f) {
                            enemy_set_action(ctrl,0x17);
                        }
                        else {
                            enemy_set_action(ctrl,0x18);
                        }
                    }
                    else {
                        enemy_set_action(ctrl,0x16);
                    }
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    if (hit->attack == 4) {
                        enemy_set_state(ctrl,7);
                        lie_apply_knockback(actor,(Input *)&hit->direction,hit->force);
                    }
                    else {
                        enemy_set_state(ctrl,5);
                        lie_stop_movement(actor,&hit->direction,hit->force);
                    }
                    lie_play_sound(0x42a8,1.0f,&actor->position);
                    lie_start_loop_sound_normal((unsigned short *)ctrl);
                }
                else {
                    result = lie_check_stagger(ctrl);
                    if (result != 0) {
                        enemy_set_action(ctrl,0x10);
                        if (hit->attack == 4) {
                            enemy_set_state(ctrl,3);
                            lie_apply_knockback(actor,(Input *)&hit->direction,hit->force);
                        }
                        else {
                            enemy_set_state(ctrl,1);
                            lie_stop_movement(actor,&hit->direction,hit->force);
                        }
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                    else {
                        lie_pursue_after_hit((unsigned char *)ctrl);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                }
            }
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 4:
            lie_apply_damage((Obj_3073f0 *)ctrl);
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x14);
                enemy_set_state(ctrl,0x10);
                lie_stop_movement(actor,&hit->direction,hit->force);
            }
            else {
                result = lie_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0x14);
                    enemy_set_state(ctrl,5);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    lie_stop_movement(actor,&hit->direction,hit->force);
                    lie_play_sound(0x42a8,1.0f,&actor->position);
                    lie_start_loop_sound_normal((unsigned short *)ctrl);
                }
                else {
                    result = lie_check_stagger(ctrl);
                    if (result != 0) {
                        value = math_vector_heading(&hit->direction);
                        value = math_wrap_angle(value - actor->rotation.v[1]);
                        if (value >= 0.0f) {
                            enemy_set_action(ctrl,0x11);
                        }
                        else {
                            enemy_set_action(ctrl,0x12);
                        }
                        enemy_set_state(ctrl,1);
                        lie_stop_movement(actor,&hit->direction,hit->force);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                    else {
                        lie_pursue_after_hit((unsigned char *)ctrl);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                }
            }
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 5:
            lie_apply_damage((Obj_3073f0 *)ctrl);
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x14);
                enemy_set_state(ctrl,0x10);
                lie_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = lie_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0x14);
                    enemy_set_state(ctrl,6);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    lie_stop_movement(actor,&hit->direction,hit->force);
                    lie_play_sound(0x42a8,1.0f,&actor->position);
                    lie_start_loop_sound_normal((unsigned short *)ctrl);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    result = lie_check_stagger(ctrl);
                    if (result != 0) {
                        value = math_vector_heading(&hit->direction);
                        value = math_wrap_angle(value - actor->rotation.v[1]);
                        if (value >= 0.0f) {
                            enemy_set_action(ctrl,0x11);
                        }
                        else {
                            enemy_set_action(ctrl,0x12);
                        }
                        enemy_set_state(ctrl,2);
                        lie_stop_movement(actor,&hit->direction,hit->force);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                    else {
                        lie_pursue_after_hit((unsigned char *)ctrl);
                        if (ctrl->previous != type) {
                            lie_play_sound(0x42a8,1.0f,&actor->position);
                            effect_request_blood_hit(hit,&hit->direction,actor,0);
                        }
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                }
            }
            break;
        case 6:
        case 9:
            lie_apply_damage((Obj_3073f0 *)ctrl);
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x19);
                enemy_set_state(ctrl,0x10);
                lie_stop_movement(actor,&hit->direction,hit->force);
            }
            else {
                result = lie_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0x19);
                    enemy_set_state(ctrl,5);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    lie_stop_movement(actor,&hit->direction,hit->force);
                    lie_play_sound(0x42a8,1.0f,&actor->position);
                    lie_start_loop_sound_normal((unsigned short *)ctrl);
                }
                else {
                    result = lie_check_stagger(ctrl);
                    if (result != 0) {
                        enemy_set_action(ctrl,0x13);
                        enemy_set_state(ctrl,1);
                        lie_stop_movement(actor,&hit->direction,hit->force);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                    else {
                        lie_pursue_after_hit((unsigned char *)ctrl);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                }
            }
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 7:
            lie_apply_damage((Obj_3073f0 *)ctrl);
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x19);
                enemy_set_state(ctrl,0x10);
                lie_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = lie_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0x19);
                    enemy_set_state(ctrl,6);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    lie_stop_movement(actor,&hit->direction,hit->force);
                    lie_play_sound(0x42a8,1.0f,&actor->position);
                    lie_start_loop_sound_normal((unsigned short *)ctrl);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    result = lie_check_stagger(ctrl);
                    if (result != 0) {
                        enemy_set_action(ctrl,0x13);
                        enemy_set_state(ctrl,2);
                        lie_stop_movement(actor,&hit->direction,hit->force);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                    else {
                        lie_pursue_after_hit((unsigned char *)ctrl);
                        if (ctrl->previous != type) {
                            lie_play_sound(0x42a8,1.0f,&actor->position);
                            effect_request_blood_hit(hit,&hit->direction,actor,0);
                        }
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                    }
                }
            }
            break;
        case 8:
            lie_apply_damage((Obj_3073f0 *)ctrl);
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x14);
                enemy_set_state(ctrl,0x11);
                lie_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = lie_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0x14);
                    enemy_set_state(ctrl,8);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    lie_stop_movement(actor,&hit->direction,hit->force);
                    lie_play_sound(0x42a8,1.0f,&actor->position);
                    lie_start_loop_sound_normal((unsigned short *)ctrl);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    result = lie_check_stagger(ctrl);
                    if (result != 0) {
                        value = math_vector_heading(&hit->direction);
                        value = math_wrap_angle(value - actor->rotation.v[1]);
                        value = cosf(value);
                        if (value <= 0.0f) {
                            enemy_set_action(ctrl,0xc);
                        }
                        else {
                            enemy_set_action(ctrl,0xd);
                        }
                        enemy_set_state(ctrl,4);
                        lie_stop_movement(actor,&hit->direction,hit->force);
                        lie_play_sound(0x42a8,1.0f,&actor->position);
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                    else {
                        lie_pursue_after_hit((unsigned char *)ctrl);
                        if (ctrl->previous != type) {
                            lie_play_sound(0x42a8,1.0f,&actor->position);
                            effect_request_blood_hit(hit,&hit->direction,actor,0);
                        }
                        lie_start_loop_sound_normal((unsigned short *)ctrl);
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
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x10);
            }
            break;
        }
        break;
    case 3:
        if (hit->attack == 4) {
            lie_apply_damage((Obj_3073f0 *)ctrl);
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                if (ctrl->action == 7) {
                    value = math_vector_heading(&hit->direction);
                    value = math_wrap_angle(value - actor->rotation.v[1]);
                    value = cosf(value);
                    if (value <= 0.0f) {
                        enemy_set_action(ctrl,0x17);
                        enemy_set_state(ctrl,0xf);
                    }
                    else {
                        enemy_set_action(ctrl,0x18);
                        enemy_set_state(ctrl,0x10);
                    }
                }
                else {
                    enemy_set_action(ctrl,0x16);
                    enemy_set_state(ctrl,0x10);
                }
            }
            else {
                result = lie_check_knockdown(ctrl);
                if (result != 0) {
                    if (ctrl->action == 7) {
                        value = math_vector_heading(&hit->direction);
                        value = math_wrap_angle(value - actor->rotation.v[1]);
                        value = cosf(value);
                        if (value <= 0.0f) {
                            enemy_set_action(ctrl,0x17);
                        }
                        else {
                            enemy_set_action(ctrl,0x18);
                        }
                    }
                    else {
                        enemy_set_action(ctrl,0x16);
                    }
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    enemy_set_state(ctrl,7);
                }
            }
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 4:
        if (type == 8) {
            lie_release_shared_flags((int)ctrl);
            hit->health -= hit->amount;
            ctrl->knockdown_damage += hit->force;
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl,0x15);
                enemy_set_state(ctrl,0x11);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = lie_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl,0x15);
                    enemy_set_state(ctrl,8);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    if (ctrl->count >= 3) {
                        ctrl->count = 0;
                        value = math_vector_heading(&hit->direction);
                        value = math_wrap_angle(value - actor->rotation.v[1]);
                        value = cosf(value);
                        if (value <= 0.0f) {
                            enemy_set_action(ctrl,0xe);
                        }
                        else {
                            enemy_set_action(ctrl,0xf);
                        }
                        player_get_position(&ctrl->target_position);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                }
            }
            lie_stop_movement(actor,&hit->direction,hit->force);
        }
        break;
    case 6:
        switch (type) {
        case 2:
        case 5:
        case 7:
            hit->health -= hit->amount;
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x10);
            }
            break;
        }
        break;
    case 7:
        if (hit->attack == 4) {
            hit->health -= hit->amount;
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                if (ctrl->action == 0x17) {
                    enemy_set_state(ctrl,0xf);
                }
                else {
                    enemy_set_state(ctrl,0x10);
                }
            }
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 8:
        if (type == 8) {
            lie_release_shared_flags((int)ctrl);
            hit->health -= hit->amount;
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x11);
            }
            lie_stop_movement(actor,&hit->direction,hit->force);
        }
        break;
    case 9:
        switch (type) {
        case 1:
        case 3:
        case 4:
        case 6:
        case 9:
            lie_release_shared_flags((int)ctrl);
            hit->health -= hit->amount;
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xf);
            }
            else {
                if (hit->attack == 4) {
                    enemy_set_state(ctrl,0xd);
                }
                else {
                    enemy_set_state(ctrl,1);
                }
            }
            enemy_set_action(ctrl,0x20);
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
            lie_release_shared_flags((int)ctrl);
            hit->health -= hit->amount;
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0xf);
            }
            else {
                enemy_set_state(ctrl,2);
            }
            enemy_set_action(ctrl,0x20);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 8:
            lie_release_shared_flags((int)ctrl);
            hit->health -= hit->amount;
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x13);
            }
            else {
                enemy_set_state(ctrl,10);
            }
            enemy_set_action(ctrl,0x20);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 0xa:
        if (type == 8) {
            lie_release_shared_flags((int)ctrl);
            hit->health -= hit->amount;
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x13);
            }
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x21);
                player_get_position(&ctrl->target_position);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
        }
        break;
    case 0xb:
        switch (type) {
        case 1:
        case 3:
        case 4:
        case 6:
        case 9:
            lie_release_shared_flags((int)ctrl);
            hit->health -= hit->amount;
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x10);
            }
            else {
                if (hit->attack == 4) {
                    enemy_set_state(ctrl,0xd);
                }
                else {
                    enemy_set_state(ctrl,1);
                }
            }
            enemy_set_action(ctrl,0x22);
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
            lie_release_shared_flags((int)ctrl);
            hit->health -= hit->amount;
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x10);
            }
            else {
                enemy_set_state(ctrl,2);
            }
            enemy_set_action(ctrl,0x22);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 8:
            lie_release_shared_flags((int)ctrl);
            hit->health -= hit->amount;
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x15);
            }
            else {
                enemy_set_state(ctrl,0xc);
            }
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            enemy_set_action(ctrl,0x22);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 0xc:
        if (type == 8) {
            lie_release_shared_flags((int)ctrl);
            hit->health -= hit->amount;
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl,0x15);
            }
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x23);
                player_get_position(&ctrl->target_position);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
        }
        break;
    case 0xd:
        if (hit->attack == 4) {
            hit->health -= hit->amount;
            result = lix_check_death((Obj *)ctrl,hit->attack);
            if (result != 0) {
                if (ctrl->action == 0x20) {
                    enemy_set_state(ctrl,0xf);
                }
                else {
                    enemy_set_state(ctrl,0x10);
                }
            }
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 0xe:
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
            else {
                if (hit->attack != 0x26) {
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
            }
            lie_play_sound(0x42a8,1.0f,&actor->position);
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
                lie_play_sound(0x42a8,1.0f,&actor->position);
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
                lie_release_shared_flags((int)ctrl);
                enemy_set_action(ctrl,0x25);
                enemy_set_state(ctrl,0xf);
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
                lie_release_shared_flags((int)ctrl);
                ctrl->count++;
                if (0x1e < ctrl->count) {
                    ctrl->count = 0x1e;
                }
                enemy_set_action(ctrl,0x25);
                enemy_set_state(ctrl,0x13);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
                ctrl->probability *= 0.5f;
            }
        }
        break;
    case 0x13:
        if ((type == 8) && (value = frame_get_seconds(), ctrl->probability > value)) {
            lie_release_shared_flags((int)ctrl);
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x26);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
                ctrl->probability *= 0.5f;
            }
        }
        break;
    case 0x14:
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
                lie_release_shared_flags((int)ctrl);
                enemy_set_action(ctrl,0x27);
                enemy_set_state(ctrl,0x10);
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
                lie_release_shared_flags((int)ctrl);
                ctrl->count++;
                if (0x1e < ctrl->count) {
                    ctrl->count = 0x1e;
                }
                enemy_set_action(ctrl,0x27);
                enemy_set_state(ctrl,0x15);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
                ctrl->probability *= 0.5f;
            }
        }
        break;
    case 0x15:
        if ((type == 8) && (value = frame_get_seconds(), ctrl->probability > value)) {
            lie_release_shared_flags((int)ctrl);
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x28);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
                ctrl->probability *= 0.5f;
            }
        }
        break;
    case 1:
    case 5:
    case 0xf:
    case 0x10:
    case 0x11:
        break;
    }
    ctrl->previous = type;
    enemy_clear_hit_result(hit);
}

void lie_init(void *object)
{
    extern void lie_update_easy(void *);
    extern void lie_update_normal(void *);
    extern void lie_update_hard(void *);
    extern void lie_start_animation_callback(void *);
    extern void lie_update_corpse(void *);
    extern void lie_start_corpse_animation_callback(void *);
    void *actor = FIELD(object, 4, void *);
    switch (FIELD(actor, 0xc4, int)) {
    case 22:
        switch (game_data_get_action_level()) {
        case 0:
        case 1:
            enemy_set_update_callback(object, lie_update_easy);
            F(actor, 0x19c) = F(actor, 0x1a0) = 600.0f + 80.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 10.0f;
            F(object, 0xac) = 5.0f;
            F(object, 0xb0) = 0.1f;
            F(object, 0xb4) = 0.45f;
            F(object, 0xb8) = 1.0f - 0.45f - 0.1f;
            F(object, 0xc4) = 0.0f;
            break;
        case 2:
            enemy_set_update_callback(object, lie_update_normal);
            F(actor, 0x19c) = F(actor, 0x1a0) = 800.0f + 80.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 15.0f;
            F(object, 0xac) = 10.0f;
            F(object, 0xb0) = 0.2f;
            F(object, 0xb4) = 0.4f;
            F(object, 0xb8) = 1.0f - 0.4f - 0.2f;
            F(object, 0xc4) = 1.0f;
            break;
        case 3:
            enemy_set_update_callback(object, lie_update_hard);
            F(actor, 0x19c) = F(actor, 0x1a0) = 1000.0f + 80.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 20.0f;
            F(object, 0xac) = 15.0f;
            F(object, 0xb0) = 0.4f;
            F(object, 0xb4) = 0.3f;
            F(object, 0xb8) = 1.0f - 0.3f - 0.4f;
            F(object, 0xc4) = 5.0f;
            break;
        default:
            enemy_set_update_callback(object, lie_update_hard);
            F(actor, 0x19c) = F(actor, 0x1a0) = 1000.0f + 80.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 20.0f;
            F(object, 0xac) = 15.0f;
            F(object, 0xb0) = 0.4f;
            F(object, 0xb4) = 0.3f;
            F(object, 0xb8) = 1.0f - 0.3f - 0.4f;
            F(object, 0xc4) = 5.0f;
            break;
        }
        character_set_update_callback(actor, lie_start_animation_callback);
        enemy_set_action(object, 2);
        F(object, 0x150) = 10.0f;
        F(object, 0xa0) = 0;
        F(object, 0xa8) = 0;
        F(object, 0x88) = 10.0f;
        F(object, 0xc0) = 0;
        H(object, 0x98) = 0;
        enemy_set_flags(actor, 8);
        lie_start_loop_sound_normal((unsigned short *)object);
        break;
    case 23:
        enemy_set_update_callback(object, lie_update_corpse);
        F(actor, 0x19c) = 0;
        F(actor, 0x1a0) = 800.0f;
        character_set_update_callback(actor, lie_start_corpse_animation_callback);
        F(object, 0x150) = 0;
        H(object, 0x98) = 1;
        enemy_set_action(object, 41);
        break;
    case 24:
        switch (game_data_get_action_level()) {
        case 0:
        case 1:
            enemy_set_update_callback(object, lie_update_easy);
            F(actor, 0x19c) = F(actor, 0x1a0) = 600.0f + 80.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 10.0f;
            F(object, 0xac) = 5.0f;
            F(object, 0xc4) = 0.0f;
            break;
        case 2:
            enemy_set_update_callback(object, lie_update_normal);
            F(actor, 0x19c) = F(actor, 0x1a0) = 800.0f + 80.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 15.0f;
            F(object, 0xac) = 10.0f;
            F(object, 0xc4) = 1.0f;
            break;
        case 3:
            enemy_set_update_callback(object, lie_update_hard);
            F(actor, 0x19c) = F(actor, 0x1a0) = 1000.0f + 80.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 20.0f;
            F(object, 0xac) = 15.0f;
            F(object, 0xc4) = 5.0f;
            break;
        default:
            enemy_set_update_callback(object, lie_update_hard);
            F(actor, 0x19c) = F(actor, 0x1a0) = 1000.0f + 80.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 20.0f;
            F(object, 0xac) = 15.0f;
            F(object, 0xc4) = 5.0f;
            break;
        }
        character_set_update_callback(actor, lie_start_animation_callback);
        F(object, 0x150) = 10.0f;
        F(object, 0xa0) = 0;
        F(object, 0xa8) = 0;
        F(object, 0x88) = 10.0f;
        F(object, 0xc0) = 0;
        F(object, 0xb0) = 1.0f;
        F(object, 0xb4) = -1.0f;
        F(object, 0xb8) = -1.0f;
        H(object, 0x98) = 0;
        enemy_set_action(object, 1);
        F(actor, 0x19c) = 0;
        enemy_set_flags(actor, 2);
        break;
    default:
        switch (game_data_get_action_level()) {
        case 0:
        case 1:
            enemy_set_update_callback(object, lie_update_easy);
            F(actor, 0x19c) = F(actor, 0x1a0) = 600.0f + 80.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 10.0f;
            F(object, 0xac) = 5.0f;
            F(object, 0xb0) = 0.1f;
            F(object, 0xb4) = 0.45f;
            F(object, 0xb8) = 1.0f - 0.45f - 0.1f;
            F(object, 0xc4) = 0.0f;
            break;
        case 2:
            enemy_set_update_callback(object, lie_update_normal);
            F(actor, 0x19c) = F(actor, 0x1a0) = 800.0f + 80.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 15.0f;
            F(object, 0xac) = 10.0f;
            F(object, 0xb0) = 0.2f;
            F(object, 0xb4) = 0.4f;
            F(object, 0xb8) = 1.0f - 0.4f - 0.2f;
            F(object, 0xc4) = 1.0f;
            break;
        case 3:
            enemy_set_update_callback(object, lie_update_hard);
            F(actor, 0x19c) = F(actor, 0x1a0) = 1000.0f + 80.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 20.0f;
            F(object, 0xac) = 15.0f;
            F(object, 0xb0) = 0.4f;
            F(object, 0xb4) = 0.3f;
            F(object, 0xb8) = 1.0f - 0.3f - 0.4f;
            F(object, 0xc4) = 5.0f;
            break;
        default:
            enemy_set_update_callback(object, lie_update_hard);
            F(actor, 0x19c) = F(actor, 0x1a0) = 1000.0f + 80.0f * (frame_get_seconds() - 0.5f);
            F(object, 0xa4) = 20.0f;
            F(object, 0xac) = 15.0f;
            F(object, 0xb0) = 0.4f;
            F(object, 0xb4) = 0.3f;
            F(object, 0xb8) = 1.0f - 0.3f - 0.4f;
            F(object, 0xc4) = 5.0f;
            break;
        }
        character_set_update_callback(actor, lie_start_animation_callback);
        enemy_set_action(object, 2);
        F(object, 0x150) = 10.0f;
        F(object, 0xa0) = 0;
        F(object, 0xa8) = 0;
        F(object, 0x88) = 10.0f;
        F(object, 0xc0) = 0;
        H(object, 0x98) = 0;
        enemy_set_flags(actor, 8);
        lie_start_loop_sound_normal((unsigned short *)object);
        break;
    }
    F(actor, 0x104) = 0;
    F(actor, 0x110) = F(actor, 0x34);
}

void lie_restore_state(char *p)
{
    char *a=*(char **)(p+4);
    /* The comparison form is inferred from ordered branch and register use. */
    float threshold;
    if(*(float *)(a+0x19c)<=(threshold=0.0f)){
        if(!lie_is_face_down_animation(*(unsigned short *)(a+0x10))){
            enemy_set_action(p,0x29);
            *(int *)(p+0x150)=0;
            enemy_set_flags(a,2);
            enemy_set_state(p,0x16);
            *(short *)(p+0x90)=9;
            *(short *)(p+0x92)=1;
        } else {
            enemy_set_action(p,0x29);
            *(int *)(p+0x150)=0;
            enemy_set_flags(a,2);
            enemy_set_state(p,0x17);
            *(short *)(p+0x90)=9;
            *(short *)(p+0x92)=1;
        }
    }
}

/* SH3_RODATA 0x003c7cf0 */
/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */

int lie_is_face_down_animation(int arg0)
{
    int iVar1;

    switch(arg0) {
    case 0x1458:
    case 0x1459:
    case 0x145a:
    case 0x145b:
    case 0x145c:
    case 0x145d:
    case 0x145e:
    case 0x1460:
    case 0x1461:
    case 0x1462:
    case 0x1464:
    case 0x1466:
    case 0x146c:
    case 0x146e:
        iVar1 = 1;
        break;
    case 0x145f:
    case 0x1463:
    case 0x1465:
    case 0x146b:
    case 0x146d:
        iVar1 = 0;
        break;
    default:
        iVar1 = 1;
    }
    return iVar1;
}

/* Case labels inferred from a comparison chain. Types and field names provisional. */

void lie_resume_loop_sound(unsigned char * object0)
{
    unsigned short value0;

    value0 = *(unsigned short *)(object0 + 0x90);
    switch (value0) {
    case 2:
        *(short *)(object0 + 0x90) = 1;
        break;
    case 4:
        *(short *)(object0 + 0x90) = 3;
        break;
    case 6:
        *(short *)(object0 + 0x90) = 5;
        break;
    case 8:
        *(short *)(object0 + 0x90) = 7;
        break;
    }
}

void lie_suspend_loop_sound(Obj *a0) {
    switch (a0->loop_sound_state) {
    case 2: sound_se_stop(0x42a4, a0->f8c); break;
    case 4: sound_se_stop(0x42a5, a0->f8c); break;
    case 6: sound_se_stop(0x42a9, a0->f8c); break;
    case 8: sound_se_stop(0x42a9, a0->f8c); break;
    }
}

/* SH3_RODATA 0x003c7d50 */
void lie_get_attack_origin(Vector *origin, Vector *direction, const Motion *motion, int attachment)
{
    Vector point, tip, delta;
    Matrix world, jointMatrix;
    Vector reference;
    int depth;
    int i;
    JointView *joint;

    reference = lie_attack_source_axis;
    sh3_copy_matrix4(&world, &motion->world_matrix);
    joint = motion->first_joint;
    /* Depth is defined for the attachment IDs used by the original dispatch. */
    switch (attachment) {
    case 202:
        depth = 6;
        break;
    case 203:
    case 205:
    case 207:
    case 209:
    case 211:
    case 215:
        depth = 16;
        break;
    case 204:
    case 206:
    case 208:
    case 210:
    case 212:
    case 216:
        depth = 15;
        break;
    case 213:
        depth = 9;
        break;
    case 214:
        depth = 7;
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

void lie_start_animation_callback(unsigned char *p)
{
    extern const unsigned char lie_face_down_corpse_animation_clip[];
    const void *animation;
    switch (*(int *)(p+8)) {
    case 0:
        if (*(unsigned *)(p+0x1c0) & 0x2000) {
            if (*(float *)(p+0x19c) <= 0.0f) {
                if (lie_is_face_down_animation(*(unsigned short *)(p+0x10)) == 0) {
                    animation = lie_face_up_corpse_animation_clip;
                    character_start_animation(p,0,0,animation,character_get_animation_data(p));
                    character_set_animation_frame(p,0xd);
                } else {
                    animation = lie_face_down_corpse_animation_clip;
                    character_start_animation(p,0,0,animation,character_get_animation_data(p));
                    character_set_animation_frame(p,0xe);
                }
            } else {
                animation = lie_initial_animation_clip;
                character_start_animation(p,0,0,animation,character_get_animation_data(p));
            }
            ++*(int *)(p+8);
        }
        break;
    case 1:
        break;
    }
}

void lie_start_corpse_animation_callback(Object *p)
{
    extern const char lie_face_down_corpse_animation_clip[];
    switch (p->update_step) {
    case 0:
        if (p->status_flags & 0x2000) {
            character_start_animation(p, 0, 0, lie_face_down_corpse_animation_clip, character_get_animation_data(p));
            character_set_animation_frame(p, 14);
            ++p->update_step;
        }
        break;
    case 1:
        break;
    }
}

void lie_update_easy(Object_305110 *object)
{
    enemy_save_previous_transform(object->inner);
    lie_update_sense_scale((char *)object);
    lie_tick_timers((Obj_305370 *)object);
    lie_update_damage((Controller *)object);
    lie_run_action_easy((void *)object);
    lie_update_center_point((Character *)object->inner, 0.75f * object->factor);
    lie_update_loop_sound((Obj_30d8b0 *)object);
}

void lie_update_normal(Object_305110 *object)
{
    enemy_save_previous_transform(object->inner);
    lie_update_sense_scale((char *)object);
    lie_tick_timers((Obj_305370 *)object);
    lie_update_damage((Controller *)object);
    lie_run_action_normal((void *)object);
    lie_update_center_point((Character *)object->inner, 0.75f * object->factor);
    lie_update_loop_sound((Obj_30d8b0 *)object);
}

void lie_update_hard(Object_305110 *object)
{
    enemy_save_previous_transform(object->inner);
    lie_update_sense_scale((char *)object);
    lie_tick_timers((Obj_305370 *)object);
    lie_update_damage((Controller *)object);
    lie_run_action_hard((void *)object);
    lie_update_center_point((Character *)object->inner, 0.75f * object->factor);
    lie_update_loop_sound((Obj_30d8b0 *)object);
}

void lie_update_corpse(Actor2 *a0) {
    Parent *sub = a0->character;
    switch (a0->action_step) {
    case 0:
        enemy_save_previous_transform(sub);
        enemy_set_flags(sub, 2);
        enemy_set_state(a0, 0x17);
        a0->action_step++;
        break;
    case 1:
        break;
    }
    lie_update_center_point((Character *)sub, 0.0f);
}

void lie_update_sense_scale(char *p)
{
    float speed=enemy_get_sense_scale(*(void **)(p+4));
    *(float *)(p+0x80)=*(float *)(p+0x84)=speed;
    if(room_is_lit_or_flashlight_on()!=1){
        if(inventory_has_light()==1) *(float *)(p+0x80)*=0.5f;
        else *(float *)(p+0x80)*=0.25f;
    }
}

void lie_tick_timers(Obj_305370 *a0) {
    if (a0->f04->f19c > 0.0f) {
        float dt = frame_get_seconds();
        if (a0->fa0 > dt) {
            a0->fa0 -= dt;
        } else {
            a0->fa0 = 0.0f;
        }
        if (a0->f74 > 0.0f) {
            a0->f74 -= frame_get_seconds();
        }
        if (a0->fc0 > 0.0f) {
            a0->fc0 -= frame_get_seconds();
        }
    }
}

int lie_is_holding_player(int arg0)
{
    int uVar1;
    int lVar2;

    if ((((*(unsigned short *)(arg0 + 0x15a) == 7) || (*(unsigned short *)(arg0 + 0x15a) == 10)) &&
            (lVar2 = enemy_test_shared_flags(0x20), lVar2 != 0)) && (lVar2 = enemy_test_shared_flags(0x80), lVar2 != 0)) {
        uVar1 = 1;
    }
    else {
        uVar1 = 0;
    }
    return uVar1;
}

void lie_apply_damage(Obj_3073f0 *a0) {
    Sub2 *s = &a0->character->f150;
    lie_release_shared_flags((int)a0);
    s->health -= s->damage_amount;
    a0->knockdown_damage += s->hit_force;
    a0->stagger_damage += s->hit_force;
    player_get_position(a0->f10);
    a0->bait_ignore_timer = a0->bait_ignore_time;
}

int lie_check_death(Obj *entity, unsigned short id)
{
    int result;
    Character *animation = entity->character;
    Damage *status = &animation->damage;

    if (status->health <= 0.0f) {
        status->health = -1.0f;
        if (entity->kill_counted == 0) {
            game_data_count_enemy_kill(0x20a, id);
            entity->kill_counted = 1;
        }
        lie_stop_loop_sound(entity);
        lie_play_sound(0x42a7, 1.0f, entity->character->position.v);
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

void lie_pursue_after_hit(unsigned char * object0)
{
    unsigned short value0;

    value0 = *(unsigned short *)(object0 + 0x15a);
    switch (value0) {
    case 0:
    case 2:
    case 3:
    case 4:
        enemy_set_action(object0, 3);
        break;
    }
}

void lie_release_shared_flags(int arg0)
{
    unsigned short sVar1;

    sVar1 = *(unsigned short *)(arg0 + 0x15a);
    if ((sVar1 == 7) || (sVar1 == 10)) {
        enemy_clear_shared_flag_7((void *)arg0);
    }
    else if (sVar1 == 5) {
        enemy_clear_shared_flag_6((void *)arg0);
    }
}

void lie_apply_knockback(Character *actor, Input *input, float scale)
{
    actor->speed = 100.00000f * scale;
    actor->move_angle = math_wrap_angle(math_vector_heading(input));
}

/* Signature provisional. */ static void lie_set_body_height(float *p) { p[22] = 200.0f; }

void lie_update_center_point(Character *state, float offset)
{
    sh3_copy_quad(&(*(Vec4 *)&state->body_center), &(*(Vec4 *)&state->position));
    (*(Vec4 *)&state->body_center).y -= offset;
}

void lie_update_collision(Entity2 *p)
{
    float clamped=p->body_height;
    float minimum = 250.0f;
    float *a;
    clamped = clamped < minimum ? minimum : clamped;
    a=p->character;
    enemy_submit_body_collision(a,a+8,2,a+8,2,lie_snap_to_floor_alt,clamped,170.0f,p->body_height,170.0f);
}

void lie_snap_to_floor(Actor_307730 *actor)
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

/* SH3_RODATA 0x003c7f10 */
void lie_run_action_easy(void *object)
{
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: lie_action_start((Obj_308150 *)object); break;
    case 1: lie_action_dormant((Actor2 *)object); break;
    case 2: lie_action_wander_easy((Actor2 *)object); break;
    case 3: lie_action_pursue_easy((Actor2 *)object); break;
    case 4: lie_action_go_to_bait((Actor2 *)object); break;
    case 6: lie_action_charge_easy((unsigned char *)object); break;
    case 7: lie_action_grab((Actor_30a860 *)object); break;
    case 8: lie_action_strike((Actor_30aad0 *)object); break;
    case 9: lie_action_attack_from_floor((Obj_30acc0 *)object); break;
    case 10: lie_action_grab_from_floor((Actor_30a860 *)object); break;
    case 11: lie_action_rise_and_charge((Actor_30aad0 *)object); break;
    case 12: lie_action_flinch_front((Actor2 *)object); break;
    case 13: lie_action_flinch_back((Actor2 *)object); break;
    case 14: lie_action_flinch_front_again((Entity2 *)object); break;
    case 15: lie_action_flinch_back_again((Entity2 *)object); break;
    case 16: lie_action_stagger_shotgun((Actor2 *)object); break;
    case 17: lie_action_stagger_right((Actor2 *)object); break;
    case 18: lie_action_stagger_left((Actor2 *)object); break;
    case 19: lie_action_stagger_heavy((Actor2 *)object); break;
    case 20: lie_action_fall_forward((Actor2 *)object); break;
    case 21: lie_action_fall_forward_fast((Actor2 *)object); break;
    case 22: lie_action_fall_forward_shotgun((Actor2 *)object); break;
    case 23: lie_action_fall_backward((Actor2 *)object); break;
    case 24: lie_action_fall_from_grab((Actor2 *)object); break;
    case 25: lie_action_fall_forward_heavy((Actor2 *)object); break;
    case 26: lie_action_down_face_up((Entity3 *)object); break;
    case 27: lie_action_down_face_down((Entity3 *)object); break;
    case 28: lie_action_lurk_face_up((Obj *)object); break;
    case 29: lie_action_lurk_face_down((Obj *)object); break;
    case 30: lie_action_get_up_face_up((Obj_308150 *)object); break;
    case 31: lie_action_get_up_face_down((Obj_308150 *)object); break;
    case 32: lie_action_down_hit_face_up((Entity3 *)object); break;
    case 33: lie_action_down_hit_face_up_again((Actor2 *)object); break;
    case 34: lie_action_down_hit_face_down((Entity3 *)object); break;
    case 35: lie_action_down_hit_face_down_again((Actor2 *)object); break;
    case 36: lie_action_die((Entity_30d030 *)object); break;
    case 37: lie_action_dying_hit_face_up((Actor2 *)object); break;
    case 38: lie_action_dying_hit_face_up_again((Actor2 *)object); break;
    case 39: lie_action_dying_hit_face_down((Actor2 *)object); break;
    case 40: lie_action_dying_hit_face_down_again((Actor2 *)object); break;
    case 41: lie_action_dead((Actor_30d4a0 *)object); break;
    }
}

/* SH3_RODATA 0x003c7fc0 */
void lie_run_action_normal(void *object)
{
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: lie_action_start((Obj_308150 *)object); break;
    case 1: lie_action_dormant((Actor2 *)object); break;
    case 2: lie_action_wander_normal((Actor2 *)object); break;
    case 3: lie_action_pursue_normal((Actor2 *)object); break;
    case 4: lie_action_go_to_bait((Actor2 *)object); break;
    case 5: lie_action_attack_downed((Actor_309e50 *)object); break;
    case 6: lie_action_charge_normal((Actor2 *)object); break;
    case 7: lie_action_grab((Actor_30a860 *)object); break;
    case 8: lie_action_strike((Actor_30aad0 *)object); break;
    case 9: lie_action_attack_from_floor((Obj_30acc0 *)object); break;
    case 10: lie_action_grab_from_floor((Actor_30a860 *)object); break;
    case 11: lie_action_rise_and_charge((Actor_30aad0 *)object); break;
    case 12: lie_action_flinch_front((Actor2 *)object); break;
    case 13: lie_action_flinch_back((Actor2 *)object); break;
    case 14: lie_action_flinch_front_again((Entity2 *)object); break;
    case 15: lie_action_flinch_back_again((Entity2 *)object); break;
    case 16: lie_action_stagger_shotgun((Actor2 *)object); break;
    case 17: lie_action_stagger_right((Actor2 *)object); break;
    case 18: lie_action_stagger_left((Actor2 *)object); break;
    case 19: lie_action_stagger_heavy((Actor2 *)object); break;
    case 20: lie_action_fall_forward((Actor2 *)object); break;
    case 21: lie_action_fall_forward_fast((Actor2 *)object); break;
    case 22: lie_action_fall_forward_shotgun((Actor2 *)object); break;
    case 23: lie_action_fall_backward((Actor2 *)object); break;
    case 24: lie_action_fall_from_grab((Actor2 *)object); break;
    case 25: lie_action_fall_forward_heavy((Actor2 *)object); break;
    case 26: lie_action_down_face_up((Entity3 *)object); break;
    case 27: lie_action_down_face_down((Entity3 *)object); break;
    case 28: lie_action_lurk_face_up((Obj *)object); break;
    case 29: lie_action_lurk_face_down((Obj *)object); break;
    case 30: lie_action_get_up_face_up((Obj_308150 *)object); break;
    case 31: lie_action_get_up_face_down((Obj_308150 *)object); break;
    case 32: lie_action_down_hit_face_up((Entity3 *)object); break;
    case 33: lie_action_down_hit_face_up_again((Actor2 *)object); break;
    case 34: lie_action_down_hit_face_down((Entity3 *)object); break;
    case 35: lie_action_down_hit_face_down_again((Actor2 *)object); break;
    case 36: lie_action_die((Entity_30d030 *)object); break;
    case 37: lie_action_dying_hit_face_up((Actor2 *)object); break;
    case 38: lie_action_dying_hit_face_up_again((Actor2 *)object); break;
    case 39: lie_action_dying_hit_face_down((Actor2 *)object); break;
    case 40: lie_action_dying_hit_face_down_again((Actor2 *)object); break;
    case 41: lie_action_dead((Actor_30d4a0 *)object); break;
    }
}

/* SH3_RODATA 0x003c8070 */
void lie_run_action_hard(void *object)
{
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: lie_action_start((Obj_308150 *)object); break;
    case 1: lie_action_dormant((Actor2 *)object); break;
    case 2: lie_action_wander_hard((Actor2 *)object); break;
    case 3: lie_action_pursue_hard((Actor2 *)object); break;
    case 4: lie_action_go_to_bait((Actor2 *)object); break;
    case 5: lie_action_attack_downed((Actor_309e50 *)object); break;
    case 6: lie_action_charge_hard((Actor2 *)object); break;
    case 7: lie_action_grab((Actor_30a860 *)object); break;
    case 8: lie_action_strike((Actor_30aad0 *)object); break;
    case 9: lie_action_attack_from_floor((Obj_30acc0 *)object); break;
    case 10: lie_action_grab_from_floor((Actor_30a860 *)object); break;
    case 11: lie_action_rise_and_charge((Actor_30aad0 *)object); break;
    case 12: lie_action_flinch_front((Actor2 *)object); break;
    case 13: lie_action_flinch_back((Actor2 *)object); break;
    case 14: lie_action_flinch_front_again((Entity2 *)object); break;
    case 15: lie_action_flinch_back_again((Entity2 *)object); break;
    case 16: lie_action_stagger_shotgun((Actor2 *)object); break;
    case 17: lie_action_stagger_right((Actor2 *)object); break;
    case 18: lie_action_stagger_left((Actor2 *)object); break;
    case 19: lie_action_stagger_heavy((Actor2 *)object); break;
    case 20: lie_action_fall_forward((Actor2 *)object); break;
    case 21: lie_action_fall_forward_fast((Actor2 *)object); break;
    case 22: lie_action_fall_forward_shotgun((Actor2 *)object); break;
    case 23: lie_action_fall_backward((Actor2 *)object); break;
    case 24: lie_action_fall_from_grab((Actor2 *)object); break;
    case 25: lie_action_fall_forward_heavy((Actor2 *)object); break;
    case 26: lie_action_down_face_up((Entity3 *)object); break;
    case 27: lie_action_down_face_down((Entity3 *)object); break;
    case 28: lie_action_lurk_face_up((Obj *)object); break;
    case 29: lie_action_lurk_face_down((Obj *)object); break;
    case 30: lie_action_get_up_face_up((Obj_308150 *)object); break;
    case 31: lie_action_get_up_face_down((Obj_308150 *)object); break;
    case 32: lie_action_down_hit_face_up((Entity3 *)object); break;
    case 33: lie_action_down_hit_face_up_again((Actor2 *)object); break;
    case 34: lie_action_down_hit_face_down((Entity3 *)object); break;
    case 35: lie_action_down_hit_face_down_again((Actor2 *)object); break;
    case 36: lie_action_die((Entity_30d030 *)object); break;
    case 37: lie_action_dying_hit_face_up((Actor2 *)object); break;
    case 38: lie_action_dying_hit_face_up_again((Actor2 *)object); break;
    case 39: lie_action_dying_hit_face_down((Actor2 *)object); break;
    case 40: lie_action_dying_hit_face_down_again((Actor2 *)object); break;
    case 41: lie_action_dead((Actor_30d4a0 *)object); break;
    }
}

int lie_can_hear_sound(Vector *result, const Actor2 *object)
{
    Vector point;
    float amount;
    if (enemy_get_heard_sound(&point, &amount)) {
        float distance = sh3_distance3(object->character->position.v, point.v);
        float threshold = object->hearing_threshold * object->hearing_threshold_scale;
        float scaled = amount * 50000.0f / distance;
        if (!(scaled < threshold)) {
            sh3_copy_quad(result, &point);
            return 1;
        }
    }
    return 0;
}

void lie_action_start(Obj_308150 *a0) {
    Character *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        (*(int *)&ent->speed) = 0;
        lie_play_animation((char *)a0, 0x144c, 1);
        a0->action_step++;
    case 1:
        break;
    }
    enemy_set_action(a0, 2);
    lie_apply_velocity((Object_30d510 *)a0);
    lie_set_body_height((float *)a0);
    lie_update_collision((Entity2 *)a0);
}

int lie_can_see_player_near(Actor2 *actor)
{
    Parent *anim = actor->character;
    Vector origin, start, end;
    Hit hit;
    float distance;

    sh3_transfer_quad(&anim->position, &start);
    start.v[1] -= 50.0f;
    player_get_position(&origin);
    sh3_transfer_quad(&origin, &end);
    end.v[1] -= 50.0f;
    collision_ray_test(&hit, anim, &start, &end, 0x83f);

    if (hit.kind == 0) {
        distance = sh3_spatial_distance(end.v, start.v);
    } else if (hit.kind == 3) {
        if ((*(union { Vector position; Surface *surface; } *)&hit.point).surface->flags == 0x100) {
            distance = sh3_spatial_distance(end.v, start.v);
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    if (distance <= 800.0f)
        return 1;
    return 0;
}

void lie_action_dormant(Actor2 *actor)
{
    extern float math_vector_heading(const Vector *);
    extern int lie_update_turn(Actor2 *, int);
    Parent *anim = actor->character;
    Vector delta, target;

    switch (actor->action_step) {
    case 0:
        anim->speed = 0.0f;
        lie_play_animation((char *)actor, 0x144c, 1);
        character_pause_animation(anim);
        ++actor->action_step;
        /* Fall through. */
    case 1:
        if (lie_can_see_player_near(actor)) {
            anim->health = anim->max_health;
            enemy_clear_flags(anim, 2);
            enemy_set_flags(anim, 8);
            lie_start_loop_sound_normal((unsigned short *)actor);
            player_get_position(&actor->target_position);
            sh3_vec_direction(&anim->position, &actor->target_position, &delta);
            actor->target_yaw = math_vector_heading(&delta);
            actor->action_step = lie_start_turn((int)actor, actor->target_yaw) + 2;
        }
        if (lie_find_bait_dormant((float *)&target, (Controller_3098b0 *)actor)) {
            enemy_set_action(actor, 4);
            sh3_transfer_quad(&target, &actor->target_position);
            anim->health = anim->max_health;
            enemy_clear_flags(anim, 2);
            enemy_set_flags(anim, 8);
            lie_start_loop_sound_normal((unsigned short *)actor);
        }
        break;
    case 2:
    {
        float elapsed = frame_get_seconds();
        if (enemy_turn_toward_angle(&anim->angle, anim->angle, actor->target_yaw, 3.0f * elapsed)) {
            enemy_set_action(actor, 6);
            enemy_set_state(actor, 0);
        }
        break;
    }
    case 3:
        if (lie_update_turn(actor, 0)) {
            enemy_set_action(actor, 6);
            enemy_set_state(actor, 0);
        }
        break;
    case 4:
        if (lie_update_turn(actor, 1)) {
            enemy_set_action(actor, 6);
            enemy_set_state(actor, 0);
        }
        break;
    }
    lie_apply_velocity((Object_30d510 *)actor);
    lie_set_body_height((float *)actor);
    lie_update_collision((Entity2 *)actor);
}

/* SH3_RODATA 0x003c8120 */
static inline int checkTurn(float minAngle, float maxAngle, Vector *out,
                            Parent *skeleton, const Vector *base, const Vector *ahead, float speed)
{
    return enemy_find_detour_by_angle(out, skeleton, base, ahead, maxAngle, minAngle, speed);
}
void lie_update_wander(Actor2 *actor)
{
    extern int lie_update_turn(Actor2 *, int);
    Parent *skeleton = actor->character;
    int turn;
    float minAngle;
    switch (actor->action_step) {
    case 0:
        if (actor->current_animation != 0x144e)
            lie_play_animation((char *)actor, 0x144e, 1);
        skeleton->speed = 450.0f;
        lie_choose_attack((int)actor);
        ++actor->action_step;
    case 1:
        actor->phase_timer = 2.0f + 4.0f * math_random_float();
        actor->target_yaw = math_wrap_angle((2.0f * math_random_float()) * 3.1415927f - 3.1415927f);
        turn = lie_start_turn((int)actor, actor->target_yaw);
        if (turn) {
            actor->action_step = turn + 2;
            break;
        }
        actor->action_step = 2;
        /* Fall through. */
    case 2:
        if (enemy_turn_toward_angle(&skeleton->angle, skeleton->angle, actor->target_yaw, frame_get_seconds()))
            actor->action_step = 5;
        actor->phase_timer -= frame_get_seconds();
        if (actor->phase_timer <= 0)
            actor->action_step = 1;
        break;
    case 3:
        if (lie_update_turn(actor, 0)) {
            lie_play_animation((char *)actor, 0x144e, 1);
            skeleton->speed = 450.0f;
            actor->action_step = 5;
        }
        break;
    case 4:
        if (lie_update_turn(actor, 1)) {
            lie_play_animation((char *)actor, 0x144e, 1);
            skeleton->speed = 450.0f;
            actor->action_step = 5;
        }
        break;
    case 5: {
        Vector base, ahead, hit, delta;
        float speed;
        actor->phase_timer -= frame_get_seconds();
        if (actor->phase_timer <= 0)
            actor->action_step = 1;

        sh3_copy_quad(&base, &skeleton->position);
        base.v[1] -= 150.0f;
        speed = 800.0f * actor->sight_scale;
        math_heading_to_scaled_vector(&ahead, skeleton->angle, speed);
        sh3_vu_add4(&ahead, &base, &ahead);
        switch (checkTurn(minAngle = 0.3926991f, 0.7853982f,
                          &hit, skeleton, &base, &ahead, speed)) {
        case 0:
            actor->phase_timer = 2.0f + 4.0f * math_random_float();
            if ((math_random_int() >> 10) & 1)
                actor->target_yaw = math_wrap_angle(3.1415927f + skeleton->angle);
            else
                actor->target_yaw = math_wrap_angle(skeleton->angle - 3.1415927f);
            turn = lie_start_turn((int)actor, actor->target_yaw);
            if (turn)
                actor->action_step = turn + 2;
            else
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

void lie_action_wander_easy(Actor2 *actor)
{
    Parent *anim = actor->character;
    Vector target;

    lie_update_wander((Actor2 *)actor);
    anim->move_angle = anim->angle;
    lie_apply_velocity((Object_30d510 *)actor);
    if (lie_find_bait((float *)&target, (Controller_3098b0 *)actor)) {
        enemy_set_action(actor, 4);
        sh3_transfer_quad(&target, &actor->target_position);
        lie_set_body_height((float *)actor);
        lie_update_collision((Entity2 *)actor);
        return;
    }

    if (actor->attack_cooldown <= 0.0f && !enemy_test_shared_flags(0xde) && lie_try_attack((Obj_309ce0 *)actor)) {
        lie_set_body_height((float *)actor);
        lie_update_collision((Entity2 *)actor);
        return;
    }

    if (lie_can_hear_sound(&target, actor)) {
        enemy_set_action(actor, 3);
        sh3_transfer_quad(&target, &actor->target_position);
    }
    lie_set_body_height((float *)actor);
    lie_update_collision((Entity2 *)actor);
}

void lie_action_wander_normal(Actor2 *actor)
{
    Parent *anim = actor->character;
    Vector target;

    lie_update_wander(actor);
    anim->move_angle = anim->angle;
    lie_apply_velocity((Object_30d510 *)actor);

    if (actor->attack_cooldown <= 0.0f && !enemy_test_shared_flags(0xd6)) {
        if (enemy_test_shared_flags(8)) {
            if (lie_can_attack_downed_player((Character *)anim)) {
                enemy_set_action(actor, 5);
                enemy_set_shared_flag_6(actor);
                player_get_position(&actor->target_position);
                lie_set_body_height((float *)actor);
                lie_update_collision((Entity2 *)actor);
                return;
            }
        } else if (lie_try_attack((Obj_309ce0 *)actor)) {
            lie_set_body_height((float *)actor);
            lie_update_collision((Entity2 *)actor);
            return;
        }
    }

    if (lie_find_bait((float *)&target, (Controller_3098b0 *)actor)) {
        enemy_set_action(actor, 4);
        sh3_transfer_quad(&target, &actor->target_position);
        lie_set_body_height((float *)actor);
        lie_update_collision((Entity2 *)actor);
        return;
    }

    if (lie_can_hear_sound(&target, actor)) {
        enemy_set_action(actor, 3);
        sh3_transfer_quad(&target, &actor->target_position);
    }
    lie_set_body_height((float *)actor);
    lie_update_collision((Entity2 *)actor);
}

void lie_action_wander_hard(Actor2 *actor)
{
    Parent *anim = actor->character;
    Vector target;

    lie_update_wander(actor);
    anim->move_angle = anim->angle;
    lie_apply_velocity((Object_30d510 *)actor);

    if (actor->attack_cooldown <= 0.0f && !enemy_test_shared_flags(0xd6)) {
        if (enemy_test_shared_flags(8)) {
            if (lie_can_attack_downed_player((Character *)anim)) {
                enemy_set_action(actor, 5);
                enemy_set_shared_flag_6(actor);
                player_get_position(&actor->target_position);
                lie_set_body_height((float *)actor);
                lie_update_collision((Entity2 *)actor);
                return;
            }
        } else if (lie_try_attack((Obj_309ce0 *)actor)) {
            lie_set_body_height((float *)actor);
            lie_update_collision((Entity2 *)actor);
            return;
        }
    }

    if (lie_can_hear_sound(&target, actor)) {
        enemy_set_action(actor, 3);
        sh3_transfer_quad(&target, &actor->target_position);
        lie_set_body_height((float *)actor);
        lie_update_collision((Entity2 *)actor);
        return;
    }

    if (lie_find_bait((float *)&target, (Controller_3098b0 *)actor)) {
        enemy_set_action(actor, 4);
        sh3_transfer_quad(&target, &actor->target_position);
    }
    lie_set_body_height((float *)actor);
    lie_update_collision((Entity2 *)actor);
}

void lie_action_pursue_easy(Actor2 *actor)
{
    Parent *anim = actor->character;
    Vector target;

    lie_update_walk_to_target(actor);
    anim->move_angle = anim->angle;
    lie_apply_velocity((Object_30d510 *)actor);
    if (lie_find_bait((float *)&target, (Controller_3098b0 *)actor)) {
        enemy_set_action(actor, 4);
        sh3_transfer_quad(&target, &actor->target_position);
        lie_set_body_height((float *)actor);
        lie_update_collision((Entity2 *)actor);
        return;
    }

    if (actor->attack_cooldown <= 0.0f && !enemy_test_shared_flags(0xde) && lie_try_attack((Obj_309ce0 *)actor)) {
        lie_set_body_height((float *)actor);
        lie_update_collision((Entity2 *)actor);
        return;
    }

    if (lie_can_hear_sound(&target, actor)) {
        enemy_set_action(actor, 3);
        sh3_transfer_quad(&target, &actor->target_position);
    }
    lie_set_body_height((float *)actor);
    lie_update_collision((Entity2 *)actor);
}

void lie_action_pursue_normal(Actor2 *actor)
{
    Vector position;
    Parent *state = actor->character;
    lie_update_walk_to_target(actor);
    state->move_angle = state->angle;
    lie_apply_velocity((Object_30d510 *)actor);

    if (actor->attack_cooldown <= 0.0f) {
        if (!enemy_test_shared_flags(0xd6)) {
            if (enemy_test_shared_flags(8)) {
                if (lie_can_attack_downed_player((Character *)state)) {
                    enemy_set_action(actor, 5);
                    enemy_set_shared_flag_6(actor);
                    player_get_position(&actor->target_position);
                    lie_set_body_height((float *)actor);
                    lie_update_collision((Entity2 *)actor);
                    return;
                }
            } else {
                if (lie_try_attack((Obj_309ce0 *)actor)) {
                    lie_set_body_height((float *)actor);
                    lie_update_collision((Entity2 *)actor);
                    goto done;
                }
            }
        }
    }
    if (lie_find_bait((float *)&position, (Controller_3098b0 *)actor)) {
        enemy_set_action(actor, 4);
        sh3_transfer_quad(&position, &actor->target_position);
        lie_set_body_height((float *)actor);
        lie_update_collision((Entity2 *)actor);
    } else {
        if (lie_can_hear_sound(&position, actor)) {
            enemy_set_action(actor, 3);
            sh3_transfer_quad(&position, &actor->target_position);
        }
        lie_set_body_height((float *)actor);
        lie_update_collision((Entity2 *)actor);
    }
done:
    return;
}

void lie_action_pursue_hard(Actor2 *actor)
{
    Vector position;
    Parent *state = actor->character;
    lie_update_walk_to_target(actor);
    state->move_angle = state->angle;
    lie_apply_velocity((Object_30d510 *)actor);

    if (actor->attack_cooldown <= 0.0f) {
        if (!enemy_test_shared_flags(0xd6)) {
            if (enemy_test_shared_flags(8)) {
                if (lie_can_attack_downed_player((Character *)state)) {
                    enemy_set_action(actor, 5);
                    enemy_set_shared_flag_6(actor);
                    player_get_position(&actor->target_position);
                    lie_set_body_height((float *)actor);
                    lie_update_collision((Entity2 *)actor);
                    return;
                }
            } else {
                if (lie_try_attack((Obj_309ce0 *)actor)) {
                    lie_set_body_height((float *)actor);
                    lie_update_collision((Entity2 *)actor);
                    goto done;
                }
            }
        }
    }
    if (lie_can_hear_sound(&position, actor)) {
        enemy_set_action(actor, 3);
        sh3_transfer_quad(&position, &actor->target_position);
        lie_set_body_height((float *)actor);
        lie_update_collision((Entity2 *)actor);
    } else {
        if (lie_find_bait((float *)&position, (Controller_3098b0 *)actor)) {
            enemy_set_action(actor, 4);
            sh3_transfer_quad(&position, &actor->target_position);
        }
        lie_set_body_height((float *)actor);
        lie_update_collision((Entity2 *)actor);
    }
done:
    return;
}

static inline int sweep(float radius, float *output, Controller_3098b0 *controller,
                        Animation_3098b0 *animation, float reach, float spread)
{
    return enemy_find_nearest_lure(&controller->hit, output, animation, animation->position,
                        animation->angle, spread, radius, reach);
}
int lie_find_bait(float *output, Controller_3098b0 *controller)
{
    Animation_3098b0 *animation = controller->character;
    if (controller->bait_ignore_timer <= 0.0f) {
        float radius;
        controller->result = sweep(radius = 150.0f, output, controller, animation,
                                   4000.0f, 1.2566371f);
    } else {
        controller->result = 0;
    }
    return controller->result;
}

int lie_find_bait_dormant(float *output, Controller_3098b0 *controller)
{
    Animation_3098b0 *animation = controller->character;
    controller->result = enemy_find_nearest_lure(&controller->hit, output, animation,
                                     animation->position, animation->angle,
                                     2.8274333f, 800.0f, 4000.0f);
    return controller->result;
}

/* SH3_RODATA 0x003c8160 */
void lie_action_go_to_bait(Actor2 *actor)
{
    extern int lie_update_turn(Actor2 *,int);
    Vector direction, position;
    Parent *parent=actor->character;
    int mode;
    float dt,distance;
    switch (actor->action_step) {
    case 0:
        sh3_vec_direction(&parent->position,&actor->target_position,&direction);
        actor->target_yaw=math_vector_heading(&direction);
        mode=lie_start_turn((int)actor,actor->target_yaw);
        if (mode) {
            actor->action_step=mode+1;
            break;
        }
        if (actor->current_animation!=0x144e)
            lie_play_animation((char *)actor,0x144e,1);
        parent->speed=0.0f;
        ++actor->action_step;
    case 1:
        dt=frame_get_seconds();
        if (enemy_turn_toward_angle(&parent->angle, parent->angle, actor->target_yaw, dt)) {
            parent->speed=450.0f;
            actor->action_step=4;
        }
        break;
    case 2:
        if (lie_update_turn(actor,0)) {
            lie_play_animation((char *)actor,0x144e,1);
            parent->speed=450.0f;
            actor->action_step=4;
        }
        break;
    case 3:
        if (lie_update_turn(actor,1)) {
            lie_play_animation((char *)actor,0x144e,1);
            parent->speed=450.0f;
            actor->action_step=4;
        }
        break;
    case 4:
        if (lie_find_bait((float *)&actor->target_position,(Controller_3098b0 *)actor)) {
            distance=sh3_distance3(parent->position.v,actor->target_position.v);
            dt=frame_get_seconds();
            if (distance<=300.0f+parent->speed*dt) {
                parent->speed=distance-300.0f;
                lie_play_animation((char *)actor,0x144d,1);
                if (actor->variant==1)
                    lie_start_loop_sound_loud((unsigned short *)actor);
                else
                    lie_start_loop_sound_quiet((unsigned short *)actor);
                ++actor->action_step;
            }
        } else {
            enemy_set_action(actor,2);
        }
        break;
    case 5:
        parent->speed=0.0f;
        if (actor->variant==2 && !enemy_consume_bait(actor->sensor,4.0f)) {
            enemy_set_action(actor,2);
            lie_start_loop_sound_normal((unsigned short *)actor);
        }
        break;
    }
    parent->move_angle=parent->angle;
    lie_apply_velocity((Object_30d510 *)actor);
    if (lie_can_hear_sound(&position,actor)) {
        enemy_set_action(actor,3);
        sh3_transfer_quad(&position,&actor->target_position);
        lie_set_body_height((float *)actor);
        lie_update_collision((Entity2 *)actor);
        lie_start_loop_sound_normal((unsigned short *)actor);
    } else {
        lie_set_body_height((float *)actor);
        lie_update_collision((Entity2 *)actor);
    }
}

void lie_choose_attack(int arg0)
{
    float fVar1;

    fVar1 = (float)math_random_float();
    if (fVar1 <= *(float *)(arg0 + 0xb0)) {
        *(int *)(arg0 + 0x94) = 6;
    }
    else if (fVar1 <= *(float *)(arg0 + 0xb4) + *(float *)(arg0 + 0xb0)) {
        *(int *)(arg0 + 0x94) = 7;
    }
    else {
        *(int *)(arg0 + 0x94) = 8;
    }
}

int lie_try_attack(Obj_309ce0 *obj) {
    int ret = 0;
    switch (obj->chosen_attack) {
    case 6:
        if (lie_can_charge((Actor2 *)obj)) {
            enemy_set_action(obj, 6);
            ret = 1;
        }
        break;
    case 7:
        if (lie_can_grab((Character *)obj->character)) {
            enemy_set_action(obj, 7);
            enemy_set_shared_flag_7(obj);
            player_get_position(obj->f10);
            ret = 1;
        }
        break;
    case 8:
        if (lie_can_strike((Character *)obj->character)) {
            enemy_set_action(obj, 8);
            player_get_position(obj->f10);
            ret = 1;
        }
        break;
    }
    return ret;
}

int lie_can_attack_downed_player(Character *object)
{
    float value = enemy_trace_to_player(object, object->position.v);
    if (value <= 0.0f) {
        if (-value <= 350.0f)
            return 1;
    }
    return 0;
}

void lie_submit_downed_attack(int arg0)
{
    battle_attack_clear((void *)arg0, 0);
    battle_queue_attack((void *)arg0, 0, 0xca, 0);
}

static inline float direction_to(const Vector *start, const Vector *target, Vector *difference)
{
    sh3_vec_direction(start, target, difference);
    return math_vector_heading(difference);
}
void lie_action_attack_downed(Actor_309e50 *actor)
{
    extern int lie_update_turn(Actor_309e50 *, int);
    Vector difference;
    Character *parent = actor->character;
    float dt;
    int mode, frame;
    unsigned int targetAddress, parentAddress;
    switch (actor->action_step) {
    case 0:
        actor->target_yaw = direction_to((const Vector *)(parentAddress = (unsigned int)&parent->position),
                                          (const Vector *)(targetAddress = (unsigned int)&actor->target_position),
                                          &difference);
        mode = lie_start_turn((int)actor, actor->target_yaw);
        if (mode != 0) {
            actor->action_step = mode + 1;
            break;
        }
        if (actor->current_animation != 0x144e)
            lie_play_animation((char *)actor, 0x144e, 1);
        (*(int *)&parent->speed) = 0;
        ++actor->action_step;
    case 1:
        dt = frame_get_seconds();
        if (enemy_turn_toward_angle(&parent->rotation.v[1], parent->rotation.v[1], actor->target_yaw, 1.5f * dt)) {
            lie_play_animation((char *)actor, 0x144d, 1);
            battle_clear_hit(parent);
            actor->lastFrame = 0;
            actor->action_step = 4;
        }
        break;
    case 2:
        if (lie_update_turn(actor, 0)) {
            lie_play_animation((char *)actor, 0x144d, 1);
            battle_clear_hit(parent);
            actor->lastFrame = 0;
            actor->action_step = 4;
        }
        break;
    case 3:
        if (lie_update_turn(actor, 1)) {
            lie_play_animation((char *)actor, 0x144d, 1);
            battle_clear_hit(parent);
            actor->lastFrame = 0;
            actor->action_step = 4;
        }
        break;
    case 4:
        lie_submit_downed_attack((int)parent);
        frame = (unsigned short)character_get_animation_frame(parent);
        if (frame <= actor->lastFrame) {
            enemy_set_action(actor, 2);
            enemy_clear_shared_flag_6((void *)actor);
            actor->attack_cooldown = 2.0f;
        } else {
            actor->lastFrame = frame;
        }
        break;
    }
    parent->move_angle = parent->rotation.v[1];
    lie_apply_velocity((Object_30d510 *)actor);
    lie_set_body_height((float *)actor);
    lie_update_collision((Entity2 *)actor);
}

int lie_can_charge(Actor2 *actor)
{
    Vector position;
    Parent *parent = actor->character;
    float distance;
    if (lie_can_hear_sound(&position, actor) != 0) {
        sh3_copy_quad(&actor->target_position, &position);
        return 1;
    }
    distance = enemy_trace_to_player(parent, &parent->position);
    if (distance <= 0.0f) {
        if (-distance <= 450.0f) {
            player_get_position(&actor->target_position);
            return 1;
        }
    }
    return 0;
}

void lie_submit_charge_attack(Object_30a100 *object)
{
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0xcb, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0xcc, 1);
}

/* SH3_RODATA 0x003c8180 */
int lie_run_charge(Actor2 *state)
{
    extern int lie_update_turn(Actor2 *, int);
    Parent *actor = state->character;
    Vector difference, start, end;
    const Vector *position;
    Contact contact;
    float delta;
    int turn;

    switch (state->action_step) {
    case 0:
        sh3_vec_direction(&actor->position, &state->target_position, &difference);
        state->target_yaw = math_vector_heading(&difference);
        turn = lie_start_turn((int)state, state->target_yaw);
        if (turn != 0) {
            state->action_step = turn + 1;
        } else {
            if (state->current_animation != 0x144e)
                lie_play_animation((char *)state, 0x144e, 1);
            actor->speed = 0.0f;
            ++state->action_step;
        }
        /* The initial pose also performs the first rotation update. */
    case 1:
        delta = frame_get_seconds();
        if (enemy_turn_toward_angle(&actor->angle, actor->angle, state->target_yaw, 1.5f * delta)) {
            battle_clear_hit(actor);
            lie_play_animation((char *)state, 0x1450, 1);
            actor->speed = 1800.0f;
            state->action_step = 4;
        }
        break;
    case 2:
        if (lie_update_turn(state, 0)) {
            battle_clear_hit(actor);
            lie_play_animation((char *)state, 0x1450, 1);
            actor->speed = 1800.0f;
            state->action_step = 4;
        }
        break;
    case 3:
        if (lie_update_turn(state, 1)) {
            battle_clear_hit(actor);
            lie_play_animation((char *)state, 0x1450, 1);
            actor->speed = 1800.0f;
            state->action_step = 4;
        }
        break;
    case 4:
        lie_submit_charge_attack((Object_30a100 *)actor);
        if (actor->statusA == 1 || actor->statusB == 1) {
            enemy_set_action(state, 2);
            state->attack_cooldown = 2.0f;
            return 1;
        }
        if (sh3_spatial_distance(state->target_position.v, actor->position.v) <= 500.0f) {
            state->phase_timer = 1.0f;
            ++state->action_step;
            break;
        }
        sh3_vec_direction(&actor->position, &state->target_position, &difference);
        if (cosf(math_vector_heading(&difference)) < 0.0f) {
            state->phase_timer = 1.0f;
            ++state->action_step;
            break;
        }
        sh3_copy_quad(&start, &actor->position);
        start.v[1] -= 150.0f;
        math_heading_to_scaled_vector(&end, actor->move_angle, 800.0f * state->sight_scale);
        sh3_vu_add4(&end, &start, &end);
        enemy_trace_line_no_bodies(&contact, actor, &start, &end);
        if (contact.kind != 0) {
            state->phase_timer = 1.0f;
            ++state->action_step;
        }
        break;
    case 5:
        lie_submit_charge_attack((Object_30a100 *)actor);
        if (actor->statusA == 1 || actor->statusB == 1) {
            enemy_set_action(state, 2);
            state->attack_cooldown = 2.0f;
            return 1;
        }
        delta = frame_get_seconds();
        state->phase_timer -= delta;
        if (state->phase_timer <= 0.0f) {
            enemy_set_action(state, 2);
            state->attack_cooldown = 2.0f;
            return 1;
        }
        break;
    }
    return 0;
}

void lie_action_charge_easy(unsigned char *p)
{
    float *state=*(float **)(p+4);
    lie_run_charge((Actor2 *)p);
    state[68]=state[13];
    lie_apply_velocity((Object_30d510 *)p);
    lie_set_body_height((float *)p);
    lie_update_collision((Entity2 *)p);
}

void lie_action_charge_normal(Actor2 *actor)
{
    Vector candidate;
    Parent *parent = actor->character;
    int active = lie_run_charge(actor);
    parent->move_angle = parent->angle;
    lie_apply_velocity((Object_30d510 *)actor);
    if (lie_can_hear_sound(&candidate, actor) && !active) {
        float distance = sh3_distance3(candidate.v, actor->target_position.v);
        if (!(distance < 500.0f) && math_random_float() <= 0.5f) {
            enemy_set_action(actor, 6);
            sh3_copy_quad(&actor->target_position, &candidate);
        }
    }
    lie_set_body_height((float *)actor);
    lie_update_collision((Entity2 *)actor);
}

void lie_action_charge_hard(Actor2 *actor)
{
    Vector candidate;
    Parent *parent = actor->character;
    int active = lie_run_charge(actor);
    parent->move_angle = parent->angle;
    lie_apply_velocity((Object_30d510 *)actor);
    if (lie_can_hear_sound(&candidate, actor) && !active) {
        float distance = sh3_distance3(candidate.v, actor->target_position.v);
        if (!(distance < 500.0f)) {
            enemy_set_action(actor, 6);
            sh3_copy_quad(&actor->target_position, &candidate);
        }
    }
    lie_set_body_height((float *)actor);
    lie_update_collision((Entity2 *)actor);
}

int lie_can_grab(Character *object)
{
    float value = enemy_trace_to_player(object, object->position.v);
    if (value <= 0.0f) {
        if (-value <= 450.0f)
            return 1;
    }
    return 0;
}

void lie_submit_grab_attack(Object_30a100 *object)
{
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0xcd, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0xce, 1);
}

void lie_submit_hold_attack(Object_30a100 *object)
{
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0xcf, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0xd0, 1);
}

void lie_action_grab(Actor_30a860 *actor)
{
    Vector difference;
    Character *parent = actor->character;
    float dt;
    unsigned int targetAddress, parentAddress;
    switch (actor->action_step) {
    case 0:
        battle_clear_hit(parent);
        lie_play_animation((char *)actor, 0x1453, 1);
        actor->target_yaw = direction_to((const Vector *)(parentAddress = (unsigned int)&parent->position),
                                          (const Vector *)(targetAddress = (unsigned int)&actor->target_position),
                                          &difference);
        (*(int *)&parent->speed) = 0;
        ++actor->action_step;
    case 1:
        dt = frame_get_seconds();
        enemy_turn_toward_angle(&parent->rotation.v[1], parent->rotation.v[1], actor->target_yaw, dt);
        lie_submit_grab_attack((Object_30a100 *)parent);
        if (parent->damage.attack_hit_states[0] == 1 || parent->damage.attack_hit_states[1] == 1) {
            lie_play_animation((char *)actor, 0x1454, 1);
            (*(int *)&parent->speed) = 0;
            ++actor->action_step;
        } else if (character_is_animation_finished(parent)) {
            lie_play_animation((char *)actor, 0x1455, 1);
            actor->action_step = 3;
        }
        break;
    case 2:
        lie_submit_hold_attack((Object_30a100 *)parent);
        if (!player_is_held()) {
            lie_play_animation((char *)actor, 0x1455, 1);
            ++actor->action_step;
        }
        break;
    case 3:
        if (character_is_animation_finished(parent)) {
            enemy_set_action(actor, 2);
            enemy_clear_shared_flag_7(actor);
            actor->attack_cooldown = 2.0f;
        }
        break;
    }
    parent->move_angle = parent->rotation.v[1];
    lie_apply_velocity((Object_30d510 *)actor);
    lie_set_body_height((float *)actor);
    lie_update_collision((Entity2 *)actor);
}

int lie_can_strike(Character *object)
{
    float value = enemy_trace_to_player(object, object->position.v);
    if (value <= 0.0f) {
        if (-value <= 600.0f)
            return 1;
    }
    return 0;
}

void lie_submit_strike_attack(Object_30a100 *object)
{
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0xd1, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0xd2, 1);
}

void lie_action_strike(Actor_30aad0 *actor)
{
    Vector difference;
    Character *parent = actor->character;
    float dt;
    unsigned int targetAddress, parentAddress;
    switch (actor->action_step) {
    case 0:
        battle_clear_hit(parent);
        lie_play_animation((char *)actor, 0x1456, 1);
        actor->target_yaw = direction_to((const Vector *)(parentAddress = (unsigned int)&parent->position),
                                          (const Vector *)(targetAddress = (unsigned int)&actor->target_position),
                                          &difference);
        (*(int *)&parent->speed) = 0;
        lie_play_sound(0x42a6,1.0f,&parent->position);
        ++actor->action_step;
    case 1:
        dt = frame_get_seconds();
        enemy_turn_toward_angle(&parent->rotation.v[1], parent->rotation.v[1], actor->target_yaw, dt);
        lie_submit_strike_attack((Object_30a100 *)parent);
        ++actor->action_step;
        break;
    case 2:
        dt = frame_get_seconds();
        enemy_turn_toward_angle(&parent->rotation.v[1], parent->rotation.v[1], actor->target_yaw, dt);
        lie_submit_strike_attack((Object_30a100 *)parent);
        if (character_is_animation_finished(parent)) {
            enemy_set_action(actor, 3);
            player_get_position(&actor->target_position);
        }
        break;
    }
    parent->move_angle = parent->rotation.v[1];
    lie_apply_velocity((Object_30d510 *)actor);
    lie_set_body_height((float *)actor);
    lie_update_collision((Entity2 *)actor);
}

void lie_submit_floor_attack(Object_30a100 *object)
{
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0xd3, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0xd4, 1);
    battle_attack_clear(object, 2);
    battle_queue_attack(object, 0, 0xd5, 2);
    battle_attack_clear(object, 3);
    battle_queue_attack(object, 0, 0xd6, 3);
}

void lie_action_attack_from_floor(Obj_30acc0 *a0) {
    Character *s = a0->character;
    switch (a0->action_step) {
    case 0:
        battle_clear_hit(s);
        lie_play_animation((char *)a0, 0x1457, 1);
        (*(int *)&s->speed) = 0;
        a0->action_step++;
    case 1:
        lie_submit_floor_attack((Object_30a100 *)s);
        a0->action_step++;
        break;
    case 2:
        lie_submit_floor_attack((Object_30a100 *)s);
        if (character_is_animation_finished(s) != 0) {
            enemy_set_action(a0, 0x1e);
            enemy_set_state(a0, 0xe);
            a0->f78 = 0;
            enemy_clear_flags(s, 8);
            a0->attack_cooldown = 2.0f;
        }
        break;
    }
    s->move_angle = s->rotation.v[1];
    lie_apply_velocity((Object_30d510 *)a0);
    lie_set_body_height((float *)a0);
    lie_update_collision((Entity2 *)a0);
}

int lie_can_grab_from_floor(Character *object)
{
    float value = enemy_trace_to_player(object, object->position.v);
    if (value <= 0.0f) {
        if (-value <= 450.0f)
            return 1;
    }
    return 0;
}

void lie_submit_floor_grab_attack(Object_30a100 *object)
{
    battle_attack_clear(object, 0);
    battle_queue_attack(object, 0, 0xd7, 0);
    battle_attack_clear(object, 1);
    battle_queue_attack(object, 0, 0xd8, 1);
}

void lie_action_grab_from_floor(Actor_30a860 *actor)
{
    Vector difference;
    Character *parent = actor->character;
    float dt;
    unsigned int targetAddress, parentAddress;
    switch (actor->action_step) {
    case 0:
        battle_clear_hit(parent);
        lie_play_animation((char *)actor, 0x1469, 1);
        actor->target_yaw = direction_to((const Vector *)(parentAddress = (unsigned int)&parent->position),
                                          (const Vector *)(targetAddress = (unsigned int)&actor->target_position),
                                          &difference);
        (*(int *)&parent->speed) = 0;
        ++actor->action_step;
    case 1:
        dt = frame_get_seconds();
        enemy_turn_toward_angle(&parent->rotation.v[1], parent->rotation.v[1], actor->target_yaw, 3.0f * dt);
        lie_submit_floor_grab_attack((Object_30a100 *)parent);
        if (parent->damage.attack_hit_states[0] == 1 || parent->damage.attack_hit_states[1] == 1) {
            lie_play_animation((char *)actor, 0x1454, 1);
            enemy_set_state(actor, 0);
            enemy_set_flags(parent, 8);
            (*(int *)&parent->speed) = 0;
            ++actor->action_step;
        } else if (character_is_animation_finished(parent)) {
            lie_play_animation((char *)actor, 0x1455, 1);
            enemy_set_state(actor, 0);
            enemy_set_flags(parent, 8);
            actor->action_step = 3;
        }
        break;
    case 2:
        lie_submit_hold_attack((Object_30a100 *)parent);
        if (!player_is_held()) {
            lie_play_animation((char *)actor, 0x1455, 1);
            ++actor->action_step;
        }
        break;
    case 3:
        if (character_is_animation_finished(parent)) {
            enemy_set_action(actor, 2);
            enemy_clear_shared_flag_7(actor);
            actor->attack_cooldown = 2.0f;
        }
        break;
    }
    parent->move_angle = parent->rotation.v[1];
    lie_apply_velocity((Object_30d510 *)actor);
    lie_set_body_height((float *)actor);
    lie_update_collision((Entity2 *)actor);
}

void lie_action_rise_and_charge(Actor_30aad0 *actor)
{
    Vector difference;
    Character *parent = actor->character;
    float dt;
    unsigned int targetAddress, parentAddress;
    switch (actor->action_step) {
    case 0:
        lie_play_animation((char *)actor, 0x146a, 1);
        actor->target_yaw = direction_to((const Vector *)(parentAddress = (unsigned int)&parent->position),
                                          (const Vector *)(targetAddress = (unsigned int)&actor->target_position),
                                          &difference);
        (*(int *)&parent->speed) = 0;
        ++actor->action_step;
    case 1:
        dt = frame_get_seconds();
        enemy_turn_toward_angle(&parent->rotation.v[1], parent->rotation.v[1], actor->target_yaw, 3.0f * dt);
        ++actor->action_step;
        break;
    case 2:
        dt = frame_get_seconds();
        enemy_turn_toward_angle(&parent->rotation.v[1], parent->rotation.v[1], actor->target_yaw, 3.0f * dt);
        if (character_is_animation_finished(parent)) {
            enemy_set_action(actor, 6);
            enemy_set_state(actor, 0);
        }
        break;
    }
    parent->move_angle = parent->rotation.v[1];
    lie_apply_velocity((Object_30d510 *)actor);
    lie_set_body_height((float *)actor);
    lie_update_collision((Entity2 *)actor);
}

void lie_action_flinch_front(Actor2 *object)
{
    Parent *actor = object->character;
    switch (object->action_step) {
    case 0:
        lie_play_animation((char *)object, 0x1458, 1);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x14);
                enemy_set_state(object, 0x10);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else if (lie_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0x14);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else {
                enemy_set_action(object, 3);
                enemy_set_state(object, 0);
                enemy_set_flags(actor, 8);
            }
        }
        break;
    }
    lie_apply_velocity((Object_30d510 *)object);
    lie_set_body_height((float *)object);
    lie_update_collision((Entity2 *)object);
}

void lie_action_flinch_back(Actor2 *object)
{
    Parent *actor = object->character;
    switch (object->action_step) {
    case 0:
        lie_play_animation((char *)object, 0x1459, 1);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x14);
                enemy_set_state(object, 0x10);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else if (lie_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0x14);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else {
                enemy_set_action(object, 3);
                enemy_set_state(object, 0);
                enemy_set_flags(actor, 8);
            }
        }
        break;
    }
    lie_apply_velocity((Object_30d510 *)object);
    lie_set_body_height((float *)object);
    lie_update_collision((Entity2 *)object);
}

void lie_action_flinch_front_again(Entity2 *p)
{
    float *a=p->character;
    switch(p->action_step){
    case 0:
        lie_play_animation((char *)p,0x1458,1);
        enemy_clear_flags(a,8);
        ++p->action_step;
    case 1:
        character_set_animation_speed(a,0x400);
        ++p->action_step;
        break;
    case 2:
        character_set_animation_speed(a,0x400);
        if (character_is_animation_finished(a)) {
            if (a[0x19c/4]<=0.0f) {
                enemy_set_action(p,0x14);
                enemy_set_state(p,0x11);
                p->down_timer=enemy_get_down_time(a,30.0f);
            } else if (lie_check_knockdown((Controller *)p)) {
                enemy_set_action(p,0x14);
                p->down_timer=enemy_get_down_time(a,30.0f);
            } else {
                enemy_set_action(p,3);
                enemy_set_state(p,0);
                enemy_set_flags(a,8);
            }
        }
        break;
    }
    lie_apply_velocity((Object_30d510 *)p);
    lie_set_body_height((float *)p);
    lie_update_collision(p);
}

void lie_action_flinch_back_again(Entity2 *p)
{
    float *a=p->character;
    switch(p->action_step){
    case 0:
        lie_play_animation((char *)p,0x1459,1);
        enemy_clear_flags(a,8);
        ++p->action_step;
    case 1:
        character_set_animation_speed(a,0x400);
        ++p->action_step;
        break;
    case 2:
        character_set_animation_speed(a,0x400);
        if (character_is_animation_finished(a)) {
            if (a[0x19c/4]<=0.0f) {
                enemy_set_action(p,0x14);
                enemy_set_state(p,0x11);
                p->down_timer=enemy_get_down_time(a,30.0f);
            } else if (lie_check_knockdown((Controller *)p)) {
                enemy_set_action(p,0x14);
                p->down_timer=enemy_get_down_time(a,30.0f);
            } else {
                enemy_set_action(p,3);
                enemy_set_state(p,0);
                enemy_set_flags(a,8);
            }
        }
        break;
    }
    lie_apply_velocity((Object_30d510 *)p);
    lie_set_body_height((float *)p);
    lie_update_collision(p);
}

void lie_action_stagger_shotgun(Actor2 *object)
{
    Parent *actor = object->character;
    switch (object->action_step) {
    case 0:
        lie_play_animation((char *)object, 0x145a, 1);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x14);
                enemy_set_state(object, 0x10);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else if (lie_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0x14);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else {
                enemy_set_action(object, 3);
                enemy_set_state(object, 0);
                enemy_set_flags(actor, 8);
            }
        }
        break;
    }
    lie_apply_velocity((Object_30d510 *)object);
    lie_set_body_height((float *)object);
    lie_update_collision((Entity2 *)object);
}

void lie_action_stagger_right(Actor2 *object)
{
    Parent *actor = object->character;
    switch (object->action_step) {
    case 0:
        lie_play_animation((char *)object, 0x145b, 1);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x14);
                enemy_set_state(object, 0x10);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else if (lie_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0x14);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else {
                enemy_set_action(object, 3);
                enemy_set_state(object, 0);
                enemy_set_flags(actor, 8);
            }
        }
        break;
    }
    lie_apply_velocity((Object_30d510 *)object);
    lie_set_body_height((float *)object);
    lie_update_collision((Entity2 *)object);
}

void lie_action_stagger_left(Actor2 *object)
{
    Parent *actor = object->character;
    switch (object->action_step) {
    case 0:
        lie_play_animation((char *)object, 0x145c, 1);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x14);
                enemy_set_state(object, 0x10);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else if (lie_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0x14);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else {
                enemy_set_action(object, 3);
                enemy_set_state(object, 0);
                enemy_set_flags(actor, 8);
            }
        }
        break;
    }
    lie_apply_velocity((Object_30d510 *)object);
    lie_set_body_height((float *)object);
    lie_update_collision((Entity2 *)object);
}

void lie_action_stagger_heavy(Actor2 *object)
{
    Parent *actor = object->character;
    switch (object->action_step) {
    case 0:
        lie_play_animation((char *)object, 0x145d, 1);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x14);
                enemy_set_state(object, 0x10);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else if (lie_check_knockdown((Controller *)object)) {
                enemy_set_action(object, 0x14);
                object->down_timer = enemy_get_down_time(actor, 30.0f);
            } else {
                enemy_set_action(object, 3);
                enemy_set_state(object, 0);
                enemy_set_flags(actor, 8);
            }
        }
        break;
    }
    lie_apply_velocity((Object_30d510 *)object);
    lie_set_body_height((float *)object);
    lie_update_collision((Entity2 *)object);
}

void lie_action_fall_forward(Actor2 *object)
{
    Parent *actor = object->character;
    switch (object->action_step) {
    case 0:
        lie_play_animation((char *)object, 0x145e, 1);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x24);
                enemy_set_state(object, 0x14);
            } else {
                if (math_random_float() <= 0.5f) {
                    enemy_set_action(object, 0x1d);
                } else {
                    enemy_set_action(object, 0x1b);
                }
                enemy_set_state(object, 0xb);
                lie_start_loop_sound_down((unsigned short *)object);
            }
            enemy_set_flags(actor, 8);
        }
        break;
    }
    lie_apply_velocity((Object_30d510 *)object);
    lie_set_body_height((float *)object);
    lie_update_collision((Entity2 *)object);
}

void lie_action_fall_forward_fast(Actor2 *a0) {
    Parent *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        lie_play_animation((char *)a0, 0x145e, 1);
        enemy_clear_flags(ent, 8);
        a0->action_step++;
    case 1:
        character_set_animation_speed(ent, 0x400);
        a0->action_step++;
        break;
    case 2:
        character_set_animation_speed(ent, 0x400);
        if (character_is_animation_finished(ent)) {
            if (ent->health <= 0.0f) {
                enemy_set_action(a0, 0x24);
                enemy_set_state(a0, 0x14);
            } else {
                if (math_random_float() <= 0.5f) {
                    enemy_set_action(a0, 0x1d);
                } else {
                    enemy_set_action(a0, 0x1b);
                }
                enemy_set_state(a0, 0xb);
                lie_start_loop_sound_down((unsigned short *)a0);
            }
            enemy_set_flags(ent, 8);
        }
        break;
    }
    lie_apply_velocity((Object_30d510 *)a0);
    lie_set_body_height((float *)a0);
    lie_update_collision((Entity2 *)a0);
}

void lie_action_fall_forward_shotgun(Actor2 *object)
{
    Parent *actor = object->character;
    switch (object->action_step) {
    case 0:
        lie_play_animation((char *)object, 0x1461, 1);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x24);
                enemy_set_state(object, 0x14);
            } else {
                if (math_random_float() <= 0.5f) {
                    enemy_set_action(object, 0x1d);
                } else {
                    enemy_set_action(object, 0x1b);
                }
                enemy_set_state(object, 0xb);
                lie_start_loop_sound_down((unsigned short *)object);
            }
            enemy_set_flags(actor, 8);
        }
        break;
    }
    lie_apply_velocity((Object_30d510 *)object);
    lie_set_body_height((float *)object);
    lie_update_collision((Entity2 *)object);
}

void lie_action_fall_backward(Actor2 *object)
{
    Parent *actor = object->character;
    switch (object->action_step) {
    case 0:
        lie_play_animation((char *)object, 0x145f, 1);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x24);
                enemy_set_state(object, 0x12);
            } else {
                if (math_random_float() <= 0.5f) {
                    enemy_set_action(object, 0x1c);
                } else {
                    enemy_set_action(object, 0x1a);
                }
                enemy_set_state(object, 0x9);
                lie_start_loop_sound_down((unsigned short *)object);
            }
            enemy_set_flags(actor, 8);
        }
        break;
    }
    lie_apply_velocity((Object_30d510 *)object);
    lie_set_body_height((float *)object);
    lie_update_collision((Entity2 *)object);
}

void lie_action_fall_from_grab(Actor2 *object)
{
    Parent *actor = object->character;
    switch (object->action_step) {
    case 0:
        lie_play_animation((char *)object, 0x1460, 1);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x24);
                enemy_set_state(object, 0x14);
            } else {
                if (math_random_float() <= 0.5f) {
                    enemy_set_action(object, 0x1d);
                } else {
                    enemy_set_action(object, 0x1b);
                }
                enemy_set_state(object, 0xb);
                lie_start_loop_sound_down((unsigned short *)object);
            }
            enemy_set_flags(actor, 8);
        }
        break;
    }
    lie_apply_velocity((Object_30d510 *)object);
    lie_set_body_height((float *)object);
    lie_update_collision((Entity2 *)object);
}

void lie_action_fall_forward_heavy(Actor2 *object)
{
    Parent *actor = object->character;
    switch (object->action_step) {
    case 0:
        lie_play_animation((char *)object, 0x1462, 1);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x24);
                enemy_set_state(object, 0x14);
            } else {
                if (math_random_float() <= 0.5f) {
                    enemy_set_action(object, 0x1d);
                } else {
                    enemy_set_action(object, 0x1b);
                }
                enemy_set_state(object, 0xb);
                lie_start_loop_sound_down((unsigned short *)object);
            }
            enemy_set_flags(actor, 8);
        }
        break;
    }
    lie_apply_velocity((Object_30d510 *)object);
    lie_set_body_height((float *)object);
    lie_update_collision((Entity2 *)object);
}

void lie_action_down_face_up(Entity3 *p)
{
    float *a=p->character;
    float delta, timer;
    switch(p->action_step){
    case 0:
        a[0x104/4]=0.0f;
        lie_play_animation((char *)p,5219,1);

        enemy_set_flags(a,8);
        ++p->action_step;
    case 1:
        delta=frame_get_seconds();
        timer=p->down_timer-delta;
        p->down_timer=timer;
        if(timer<=0.0f) {
            enemy_set_action(p,30);
            enemy_set_state(p,14);
            p->down_timer=0.0f;
            enemy_clear_flags(a,8);
            lie_start_loop_sound_normal((unsigned short *)p);
        }
        break;
    }
    lie_set_body_height((float *)p);
    lie_update_collision((Entity2 *)p);
}

void lie_action_down_face_down(Entity3 *p)
{
    float *a=p->character;
    float delta, timer;
    switch(p->action_step){
    case 0:
        a[0x104/4]=0.0f;
        lie_play_animation((char *)p,5220,1);

        enemy_set_flags(a,8);
        ++p->action_step;
    case 1:
        delta=frame_get_seconds();
        timer=p->down_timer-delta;
        p->down_timer=timer;
        if(timer<=0.0f) {
            enemy_set_action(p,31);
            enemy_set_state(p,14);
            p->down_timer=0.0f;
            enemy_clear_flags(a,8);
            lie_start_loop_sound_normal((unsigned short *)p);
        }
        break;
    }
    lie_set_body_height((float *)p);
    lie_update_collision((Entity2 *)p);
}

void lie_action_lurk_face_up(Obj *a0) {
    Character *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        (*(int *)&ent->speed) = 0;
        lie_play_animation((char *)a0, 0x1465, 1);
        enemy_set_flags(ent, 8);
        lie_stop_loop_sound(a0);
        a0->action_step++;
    case 1:
        if (battle_is_player_attacking_downed(ent)) {
            enemy_set_action(a0, 9);
            player_get_position(a0->target_position);
            lie_start_loop_sound_normal((unsigned short *)a0);
        }
        break;
    }
    lie_set_body_height((float *)a0);
    lie_update_collision((Entity2 *)a0);
}

void lie_action_lurk_face_down(Obj *a0) {
    Character *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        (*(int *)&ent->speed) = 0;
        lie_play_animation((char *)a0, 0x1466, 1);
        enemy_set_flags(ent, 8);
        lie_stop_loop_sound(a0);
        if (math_random_float() <= 0.2f) {
            a0->action_step = 2;
        } else {
            a0->action_step = 1;
        }
        break;
    case 1:
        if (lie_can_grab_from_floor(ent)) {
            enemy_set_action(a0, 10);
            enemy_set_state(a0, 0xe);
            enemy_set_shared_flag_7(a0);
            player_get_position(a0->target_position);
            a0->down_timer = 0.0f;
            enemy_clear_flags(ent, 8);
            lie_start_loop_sound_normal((unsigned short *)a0);
        }
        break;
    case 2:
        a0->down_timer -= frame_get_seconds();
        if (a0->down_timer <= 0.0f) {
            enemy_set_action(a0, 0xb);
            enemy_set_state(a0, 0xe);
            player_get_position(a0->target_position);
            a0->down_timer = 0.0f;
            enemy_clear_flags(ent, 8);
            lie_start_loop_sound_normal((unsigned short *)a0);
        }
        break;
    }
    lie_set_body_height((float *)a0);
    lie_update_collision((Entity2 *)a0);
}

void lie_action_get_up_face_up(Obj_308150 *a0) {
    Character *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        (*(int *)&ent->speed) = 0;
        lie_play_animation((char *)a0, 0x1467, 1);
        enemy_set_flags(ent, 8);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 3);
            enemy_set_state(a0, 0);
            enemy_set_flags(ent, 8);
        }
        break;
    }
    lie_set_body_height((float *)a0);
    lie_update_collision((Entity2 *)a0);
}

void lie_action_get_up_face_down(Obj_308150 *a0) {
    Character *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        (*(int *)&ent->speed) = 0;
        lie_play_animation((char *)a0, 0x1468, 1);
        enemy_set_flags(ent, 8);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 3);
            enemy_set_state(a0, 0);
            enemy_set_flags(ent, 8);
        }
        break;
    }
    lie_set_body_height((float *)a0);
    lie_update_collision((Entity2 *)a0);
}

void lie_action_down_hit_face_up(Entity3 *p)
{
    float *a=p->character;
    switch(p->action_step){
    case 0:
        lie_play_animation((char *)p,0x146b,1);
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
                enemy_set_action(p,0x24);
                enemy_set_state(p,0x12);
            } else if(p->down_timer<=0.0f){
                enemy_set_action(p,0x1e);
                enemy_set_state(p,0xe);
                p->down_timer=0.0f;
                enemy_clear_flags(a,0x8);
                lie_start_loop_sound_normal((unsigned short *)p);
            } else {
                enemy_set_action(p,0x1a);
                enemy_set_state(p,0x9);
                enemy_set_flags(a,0x8);
                p->down_timer+=0.1f;
            }
        }
        break;
    }
    lie_set_body_height((float *)p);
    lie_update_collision((Entity2 *)p);
}

void lie_action_down_hit_face_up_again(Actor2 *object)
{
    Parent *actor = object->character;
    switch (object->action_step) {
    case 0:
        lie_play_animation((char *)object, 0x146b, 0);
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
                enemy_set_action(object, 0x24);
                enemy_set_state(object, 0x12);
            } else if (object->down_timer <= 0.0f) {
                enemy_set_action(object, 0x1e);
                enemy_set_state(object, 0xe);
                object->down_timer = 0.0f;
                enemy_clear_flags(actor, 8);
                lie_start_loop_sound_normal((unsigned short *)object);
            } else {
                enemy_set_action(object, 0x1a);
                enemy_set_state(object, 0x9);
                enemy_set_flags(actor, 8);
                object->down_timer += 0.1f;
            }
        }
        break;
    }
    lie_set_body_height((float *)object);
    lie_update_collision((Entity2 *)object);
}

void lie_action_down_hit_face_down(Entity3 *p)
{
    float *a=p->character;
    switch(p->action_step){
    case 0:
        lie_play_animation((char *)p,0x146c,1);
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
                enemy_set_action(p,0x24);
                enemy_set_state(p,0x14);
            } else if(p->down_timer<=0.0f){
                enemy_set_action(p,0x1f);
                enemy_set_state(p,0xe);
                p->down_timer=0.0f;
                enemy_clear_flags(a,0x8);
                lie_start_loop_sound_normal((unsigned short *)p);
            } else {
                enemy_set_action(p,0x1b);
                enemy_set_state(p,0xb);
                enemy_set_flags(a,0x8);
                p->down_timer+=0.1f;
            }
        }
        break;
    }
    lie_set_body_height((float *)p);
    lie_update_collision((Entity2 *)p);
}

void lie_action_down_hit_face_down_again(Actor2 *object)
{
    Parent *actor = object->character;
    switch (object->action_step) {
    case 0:
        lie_play_animation((char *)object, 0x146c, 0);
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
                enemy_set_action(object, 0x24);
                enemy_set_state(object, 0x14);
            } else if (object->down_timer <= 0.0f) {
                enemy_set_action(object, 0x1f);
                enemy_set_state(object, 0xe);
                object->down_timer = 0.0f;
                enemy_clear_flags(actor, 8);
                lie_start_loop_sound_normal((unsigned short *)object);
            } else {
                enemy_set_action(object, 0x1b);
                enemy_set_state(object, 0xb);
                enemy_set_flags(actor, 8);
                object->down_timer += 0.1f;
            }
        }
        break;
    }
    lie_set_body_height((float *)object);
    lie_update_collision((Entity2 *)object);
}

void lie_action_die(Entity_30d030 *p)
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
            enemy_set_action(p,41);
            enemy_clear_flags(x,8);
            enemy_clear_flags(x,4);
            enemy_set_flags(x,2);
            if(p->direction==18) enemy_set_state(p,22);
            else enemy_set_state(p,23);

        }
        lie_set_body_height((float *)p);
        lie_update_collision((Entity2 *)p);
        break;
    }
}

void lie_action_dying_hit_face_up(Actor2 *object)
{
    Parent *actor = object->character;
    switch (object->action_step) {
    case 0:
        lie_play_animation((char *)object, 0x146d, 1);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            enemy_set_action(object, 0x24);
            enemy_set_state(object, 0x12);
        }
        break;
    }
    lie_set_body_height((float *)object);
    lie_update_collision((Entity2 *)object);
}

void lie_action_dying_hit_face_up_again(Actor2 *object)
{
    Parent *actor = object->character;
    switch (object->action_step) {
    case 0:
        lie_play_animation((char *)object, 0x146d, 0);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        character_set_animation_speed(actor, 0x400);
        ++object->action_step;
        break;
    case 2:
        character_set_animation_speed(actor, 0x400);
        if (character_is_animation_finished(actor)) {
            enemy_set_action(object, 0x24);
            enemy_set_state(object, 0x12);
        }
        break;
    }
    lie_set_body_height((float *)object);
    lie_update_collision((Entity2 *)object);
}

void lie_action_dying_hit_face_down(Actor2 *object)
{
    Parent *actor = object->character;
    switch (object->action_step) {
    case 0:
        lie_play_animation((char *)object, 0x146e, 1);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            enemy_set_action(object, 0x24);
            enemy_set_state(object, 0x14);
        }
        break;
    }
    lie_set_body_height((float *)object);
    lie_update_collision((Entity2 *)object);
}

void lie_action_dying_hit_face_down_again(Actor2 *object)
{
    Parent *actor = object->character;
    switch (object->action_step) {
    case 0:
        lie_play_animation((char *)object, 0x146e, 0);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        character_set_animation_speed(actor, 0x400);
        ++object->action_step;
        break;
    case 2:
        character_set_animation_speed(actor, 0x400);
        if (character_is_animation_finished(actor)) {
            enemy_set_action(object, 0x24);
            enemy_set_state(object, 0x14);
        }
        break;
    }
    lie_set_body_height((float *)object);
    lie_update_collision((Entity2 *)object);
}

void lie_action_dead(Actor_30d4a0 *p)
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

void lie_apply_velocity(Object_30d510 *object)
{
    Actor_30d510 *actor = object->character;
    float time = frame_get_seconds();
    float distance = actor->speed * time;
    actor->position[0] += distance * sinf(actor->move_angle);
    actor->position[2] += distance * cosf(actor->move_angle);
}

void lie_play_animation(char *p,int id,int loop)
{
    void *result;
    Entry *entry;
    entry=&enemy_animation_table[id-5000];
    result=character_get_animation_data(*(void **)(p+4));
    character_start_animation(*(void **)(p+4),0,loop?4:2,entry,result);
    *(int *)(p+0x60)=id;
}

int lie_start_turn(int arg0,float arg1)
{
    int iVar1;
    float fVar2;

    iVar1 = *(int *)(arg0 + 4);
    fVar2 = math_wrap_angle(arg1 - *(float *)(iVar1 + 0x34));
    if (!(fVar2 < 1.5707964f)) {
        lie_play_animation((char *)arg0,0x1452,1);
        *(int *)(iVar1 + 0x104) = 0;
        iVar1 = 1;
        *(unsigned short *)(arg0 + 0x6c) = 0;
    }
    else if (fVar2 <= -1.5707964f) {
        lie_play_animation((char *)arg0,0x146f,1);
        *(int *)(iVar1 + 0x104) = 0;
        iVar1 = 2;
        *(unsigned short *)(arg0 + 0x6c) = 0;
    }
    else {
        iVar1 = 0;
    }
    return iVar1;
}

int lie_update_turn(Obj_30d6d0 *a0, int unused2) {
    extern int enemy_turn_toward_angle(volatile float *, float, float, float);
    Ent_30d6d0 *ent = a0->character;
    int cur = (unsigned short)character_get_animation_frame(ent);
    int end = (unsigned short)character_get_animation_length(ent);
    int prev = a0->f6c;
    float elapsed, total, current, target, turn, step;
    target = a0->target_yaw;
    current = ent->f34;
    elapsed = sh3_fpr_bits(cur - prev);
    total = sh3_fpr_bits(end - prev);
    elapsed = sh3_fpr_convert(elapsed);
    total = sh3_fpr_convert(total);
    turn = math_wrap_angle(target - current);
    step = turn * elapsed / total;
    enemy_turn_toward_angle(&ent->f34, ent->f34, a0->target_yaw, step);
    a0->f6c = (unsigned short)cur;
    return character_is_animation_finished(ent) != 0;
}

int lie_play_sound(int id, float scale, const void *position)
{
    return sound_se_play_at(id, (void *)position, 0, 0, scale, 10000.0f);
}

 void lie_start_loop_sound_normal(unsigned short *p) { if (p[72] != 2) { lie_stop_loop_sound((Obj *)p); p[72] = 1; } }

 void lie_start_loop_sound_down(unsigned short *p) { if (p[72] != 4) { lie_stop_loop_sound((Obj *)p); p[72] = 3; } }

 void lie_start_loop_sound_quiet(unsigned short *p) { if (p[72] != 6) { lie_stop_loop_sound((Obj *)p); p[72] = 5; } }

 void lie_start_loop_sound_loud(unsigned short *p) { if (p[72] != 8) { lie_stop_loop_sound((Obj *)p); p[72] = 7; } }

/* SH3_RODATA 0x003c81a0 */
void lie_update_loop_sound(Obj_30d8b0 *a0) {
    switch (a0->f90) {
    case 1:
        a0->f8c = lie_play_sound(0x42a4, 1.0f, a0->f04 + 0x20);
        if (a0->f8c != -1) {
            a0->f90 = 2;
        }
        break;
    case 2:
        sound_se_update_at(0x42a4, 1.0f, a0->f04 + 0x20, 0, 0, a0->f8c, 10000.0f);
        break;
    case 3:
        a0->f8c = lie_play_sound(0x42a5, 1.0f, a0->f04 + 0x20);
        if (a0->f8c != -1) {
            a0->f90 = 4;
        }
        break;
    case 4:
        sound_se_update_at(0x42a5, 1.0f, a0->f04 + 0x20, 0, 0, a0->f8c, 10000.0f);
        break;
    case 5:
        a0->f8c = lie_play_sound(0x42a9, 0.5f, a0->f04 + 0x20);
        if (a0->f8c != -1) {
            a0->f90 = 6;
        }
        break;
    case 6:
        sound_se_update_at(0x42a9, 0.5f, a0->f04 + 0x20, 0, 0, a0->f8c, 10000.0f);
        break;
    case 7:
        a0->f8c = lie_play_sound(0x42a9, 1.0f, a0->f04 + 0x20);
        if (a0->f8c != -1) {
            a0->f90 = 8;
        }
        break;
    case 8:
        sound_se_update_at(0x42a9, 1.0f, a0->f04 + 0x20, 0, 0, a0->f8c, 10000.0f);
        break;
    case 9:
        break;
    }
}

void lie_stop_loop_sound(Obj *a0) {
    switch (a0->loop_sound_state) {
    case 2:
        sound_se_stop(0x42a4, a0->f8c);
        break;
    case 4:
        sound_se_stop(0x42a5, a0->f8c);
        break;
    case 6:
        sound_se_stop(0x42a9, a0->f8c);
        break;
    case 8:
        sound_se_stop(0x42a9, a0->f8c);
        break;
    }
    a0->loop_sound_state = 9;
}

void lix_init(void *object)
{
    extern void lix_update_easy(void *);
    extern void lix_update_normal(void *);
    extern void lix_update_hard(void *);
    extern void lie_start_animation_callback(void *);
    void *actor = FIELD(object, 4, void *);
    switch (game_data_get_action_level()) {
    case 0:
    case 1:
        enemy_set_update_callback(object, lix_update_easy);
        F(actor, 0x19c) = F(actor, 0x1a0) = 800.0f + 80.0f * (frame_get_seconds() - 0.5f);
        F(object, 0xa4) = 10.0f;
        F(object, 0xac) = 5.0f;
        F(object, 0xb0) = 0.1f;
        F(object, 0xb4) = 0.45f;
        F(object, 0xb8) = 1.0f - 0.45f - 0.1f;
        F(object, 0xc4) = 0.0f;
        break;
    case 2:
        enemy_set_update_callback(object, lix_update_normal);
        F(actor, 0x19c) = F(actor, 0x1a0) = 900.0f + 80.0f * (frame_get_seconds() - 0.5f);
        F(object, 0xa4) = 20.0f;
        F(object, 0xac) = 10.0f;
        F(object, 0xb0) = 0.2f;
        F(object, 0xb4) = 0.4f;
        F(object, 0xb8) = 1.0f - 0.4f - 0.2f;
        F(object, 0xc4) = 1.0f;
        break;
    case 3:
        enemy_set_update_callback(object, lix_update_hard);
        F(actor, 0x19c) = F(actor, 0x1a0) = 1000.0f + 80.0f * (frame_get_seconds() - 0.5f);
        F(object, 0xa4) = 25.0f;
        F(object, 0xac) = 15.0f;
        F(object, 0xb0) = 0.4f;
        F(object, 0xb4) = 0.3f;
        F(object, 0xb8) = 1.0f - 0.3f - 0.4f;
        F(object, 0xc4) = 5.0f;
        break;
    default:
        enemy_set_update_callback(object, lix_update_hard);
        F(actor, 0x19c) = F(actor, 0x1a0) = 1000.0f + 80.0f * (frame_get_seconds() - 0.5f);
        F(object, 0xa4) = 25.0f;
        F(object, 0xac) = 15.0f;
        F(object, 0xb0) = 0.4f;
        F(object, 0xb4) = 0.3f;
        F(object, 0xb8) = 1.0f - 0.3f - 0.4f;
        F(object, 0xc4) = 5.0f;
        break;
    }
    character_set_update_callback(actor, lie_start_animation_callback);
    enemy_set_action(object, 2);
    F(object, 0x150) = 10.0f;
    F(object, 0xa0) = 0;
    F(object, 0xa8) = 0;
    F(object, 0x88) = 10.0f;
    F(object, 0xc0) = 0;
    H(object, 0x98) = 0;
    enemy_set_flags(actor, 8);
    lie_start_loop_sound_normal((unsigned short *)object);
    F(actor, 0x104) = 0;
    F(actor, 0x110) = F(actor, 0x34);
}

void lix_restore_state(char *p)
{
    char *a=*(char **)(p+4);
    /* The comparison form is inferred from ordered branch and register use. */
    float threshold;
    if(*(float *)(a+0x19c)<=(threshold=0.0f)){
        if(!lie_is_face_down_animation(*(unsigned short *)(a+0x10))){
            enemy_set_action(p,0x29);
            *(int *)(p+0x150)=0;
            enemy_set_flags(a,2);
            enemy_set_state(p,0x16);
            *(short *)(p+0x90)=9;
            *(short *)(p+0x92)=1;
        } else {
            enemy_set_action(p,0x29);
            *(int *)(p+0x150)=0;
            enemy_set_flags(a,2);
            enemy_set_state(p,0x17);
            *(short *)(p+0x90)=9;
            *(short *)(p+0x92)=1;
        }
    }
}

/* Case labels inferred from a comparison chain. Types and field names provisional. */

void lix_resume_loop_sound(unsigned char * object0)
{
    unsigned short value0;

    value0 = *(unsigned short *)(object0 + 0x90);
    switch (value0) {
    case 2:
        *(short *)(object0 + 0x90) = 1;
        break;
    case 4:
        *(short *)(object0 + 0x90) = 3;
        break;
    case 6:
        *(short *)(object0 + 0x90) = 5;
        break;
    case 8:
        *(short *)(object0 + 0x90) = 7;
        break;
    }
}

void lix_suspend_loop_sound(Obj *a0) {
    switch (a0->loop_sound_state) {
    case 2: sound_se_stop(0x42a4, a0->f8c); break;
    case 4: sound_se_stop(0x42a5, a0->f8c); break;
    case 6: sound_se_stop(0x42a9, a0->f8c); break;
    case 8: sound_se_stop(0x42a9, a0->f8c); break;
    }
}

/* SH3_RODATA 0x003c81d0 */
void lix_get_attack_origin(Vector *origin, Vector *direction, const Motion *motion, int attachment)
{
    Vector point, tip, delta;
    Matrix world, jointMatrix;
    Vector reference;
    int depth;
    int i;
    JointView *joint;

    reference = lix_attack_source_axis;
    sh3_copy_matrix4(&world, &motion->world_matrix);
    joint = motion->first_joint;
    /* Depth is defined for the attachment IDs used by the original dispatch. */
    switch (attachment) {
    case 202:
        depth = 6;
        break;
    case 203:
    case 205:
    case 207:
    case 209:
    case 211:
    case 215:
        depth = 14;
        break;
    case 204:
    case 206:
    case 208:
    case 210:
    case 212:
    case 216:
        depth = 13;
        break;
    case 213:
        depth = 9;
        break;
    case 214:
        depth = 7;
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

void lix_update_easy(Object_305110 *object)
{
    enemy_save_previous_transform(object->inner);
    lie_update_sense_scale((char *)object);
    lie_tick_timers((Obj_305370 *)object);
    lix_update_damage((Controller *)object);
    lie_run_action_easy((void *)object);
    lie_update_center_point((Character *)object->inner, 0.75f * object->factor);
    lie_update_loop_sound((Obj_30d8b0 *)object);
}

void lix_update_normal(Object_305110 *object)
{
    enemy_save_previous_transform(object->inner);
    lie_update_sense_scale((char *)object);
    lie_tick_timers((Obj_305370 *)object);
    lix_update_damage((Controller *)object);
    lie_run_action_normal((void *)object);
    lie_update_center_point((Character *)object->inner, 0.75f * object->factor);
    lie_update_loop_sound((Obj_30d8b0 *)object);
}

void lix_update_hard(Object_305110 *object)
{
    enemy_save_previous_transform(object->inner);
    lie_update_sense_scale((char *)object);
    lie_tick_timers((Obj_305370 *)object);
    lix_update_damage((Controller *)object);
    lie_run_action_hard((void *)object);
    lie_update_center_point((Character *)object->inner, 0.75f * object->factor);
    lie_update_loop_sound((Obj_30d8b0 *)object);
}

int lix_check_death(Obj *entity, unsigned short id)
{
    int result;
    Character *animation = entity->character;
    Damage *status = &animation->damage;

    if (status->health <= 0.0f) {
        status->health = -1.0f;
        if (entity->kill_counted == 0) {
            game_data_count_enemy_kill(0x20b, id);
            entity->kill_counted = 1;
        }
        lie_stop_loop_sound(entity);
        lie_play_sound(0x42a7, 1.0f, entity->character->position.v);
        result = 1;
    } else {
        result = 0;
    }
    return result;
}
