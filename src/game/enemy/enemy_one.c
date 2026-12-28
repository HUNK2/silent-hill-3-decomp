/* enemy/enemy_one: 0x00215fa0 to 0x00225a10. The grouping is well supported. */

#include "character.h"
#include "hit.h"
#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-fpr-v1.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-spatial-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/enemy/enemy_one.h"
#include "game/combat/battle_attack_queue.h"
#include "game/combat/battle_interface.h"
#include "game/effect/effect_requests.h"
#include "game/enemy/enemy_common.h"
#include "game/enemy/enemy_manager.h"
#include "game/event/event_main.h"
#include "game/inventory/inventory.h"
#include "game/main/frame_time.h"
#include "game/save/game_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct Object2 Object2;

typedef struct Entity Entity;

typedef struct Pose Pose;
typedef struct Actor3 Actor3;
typedef struct Entity2 Entity2;
typedef struct Actor4 Actor4;

typedef struct Entity3 Entity3;
typedef struct Obj2 Obj2;

/* Object fields, handler signatures and settings provisional. */
#define FIELD(p, offset, type) (*(type *)((char *)(p) + (offset)))
#define F(p, offset) FIELD(p, offset, float)
#define H(p, offset) FIELD(p, offset, unsigned short)
typedef void (*Callback)(void *);
typedef struct { Callback update_callback; void *character; } Object;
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
/* Six states release the corresponding positional sound. */
struct Object2 {
    int update_callback;
    Animation *character;
    char reserved08[0x88];
    int loop_sound_handle;
    unsigned short loop_sound_state;
    unsigned short kill_counted;
};
/* Only the transformations and links used by this routine are modeled. */
/* The movement phases, animation field and actor coordinates are provisional. */
/* Actor and state fields are provisional. Both vector operands are aligned. */
/* Inferred entity offsets and signatures. As at 00224510 the final call may reuse a0. */

typedef struct {
    unsigned char reserved[16];
    Matrix transform;
} JointView;
typedef struct { int reserved; JointView *joint; } JointLink;
typedef struct { int reserved; JointLink *next; } Link2;
typedef struct { int reserved; Link2 *next; } Link1;
typedef struct {
    unsigned char reserved[64];
    Matrix world_matrix;
    Link1 *first_joint;
} Object_216c00;
struct Obj216 {
    char pad0[0x8];
    int update_step;
    char pad0c[0x4];
    unsigned short pose_variant;
    char pad12[0x18a];
    float health;
    char pad1a0[0x20];
    int status_flags;
};
/* Layout and callee declarations are provisional. */
typedef struct Inner Inner;
typedef struct {
    int update_callback;
    Inner *character;
    char reserved[0x58];
    float body_height;
} Object_216ee0;
/* Layout and callee signatures are provisional. */
/* Rising part of a two-part animation: height goes from 140 to 200 with the
   clip position. Names are inferred and clip lengths are assumed nonzero. */

typedef struct {
    int f0;
    Character *f4;
    char pad8[0x6C];
    float f74;
    char pad78[0x28];
    float fA0;
    char padA4[0x14];
    float fB8;
    int padBC;
    float fC0;
} Obj;
/* Object layout and callee declarations are provisional. */
struct Actor4 {
    int update_callback;
    Character *character;
    unsigned char fields[8];
    Vector target_position;
    char reserved20[0x30];
    float phase_timer;
    float target_yaw;
    unsigned char fields_58[12];
    int current_animation;
    char reserved68[0x8];
    float alert_timer;
    float attack_cooldown;
    char reserved78[0x8];
    float sight_scale;
    char reserved84[0x34];
    float alert_call_cooldown;
    char reservedbc[0xa0];
    unsigned short action_step;
    unsigned short alert_level;
};
typedef struct {
    char reserved[0x20];
    Vector position;
    float rotation[4];
    char pad40[0xc4];
    float speed;
} Actor;
typedef struct {
    char update_callback[4];
    Actor *character;
    char pad8[8];
    Vector target_position;
    char pad20[0x44];
    int current_animation;
    int bait_id;
    char pad6c[2];
    unsigned short lure_kind;
    int timerValue;
    char pad74[0xe6];
    short animation;
    unsigned short action_step;
    unsigned short alert_level;
} State;
struct Entity {
    int update_callback;
    Character *character;
    Vector target_position;
    Vector destination;
    char pad30[32];
    float phase_timer;
    float target_yaw;
    char reserved58[8];
    float body_height;
    int current_animation;
    char reserved68[0x8];
    int mode;
    float attack_cooldown;
    unsigned char reserved78[4];
    unsigned short last_attack_frame;
    float sight_scale;
    char reserved84[0x30];
    unsigned short nextPhase;
    float alert_call_cooldown;
    char reservedbc[0x9e];
    unsigned short action;
    unsigned short action_step;
    unsigned short alert_level;
};
/* Layout provisional. */ struct S { char a[0x70]; int x; char b[0xea]; short state; };
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: one_set_alert_hurt @ 0x00217470 (16 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): b07adff2b4a181470b6cc0b3b12762a048c5c785ea91f158eefebdf29f3accaf
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
/* Inferred hit response state and field names. */

/* Callee declarations and the meanings of the actor fields are provisional. */

typedef struct {
    int update_callback;
    Character *character;
    int data08[2];
    Vector target_position;
    int data20[14];
    float down_timer;
    int data5c[4];
    unsigned short count, lure_kind;
    int data70[2], previous;
    int data7c[9];
    float knockdown_damage, knockdown_threshold, stagger_damage;
    int dataac[41];
    float dying_seconds;
    unsigned short data154, state, state_step, action, action_step;
} Controller;
typedef struct Sub2 {
    char pad0[0x28];
    float damage_amount;
    float hit_force;
    char pad1[0x1c];
    float health;
} Sub2;
typedef struct Sub_219dc0 {
    char pad0[0x150];
    Sub2 f150;
} Sub_219dc0;
typedef struct Obj_219dc0 {
    int update_callback;
    Sub_219dc0 *character;
    char pad0[0x8];
    char f10[0x90];
    float knockdown_damage;
    int fa4;
    float stagger_damage;
    char pad1[0x14];
    float bait_ignore_timer;
    float bait_ignore_time;
} Obj_219dc0;
typedef struct {
    u8 pad[0xa0];
    float f_a0;
    float f_a4;
    s32 f_a8;
} S_219ee0;
/* Field meanings and wider state layout are provisional. */
typedef struct { float fields[44]; } State_219f10;
struct S_21a040 { char a[52]; float f; char b[204]; int x; char c[8]; float g; };
typedef struct Input Input;
typedef struct { int update_callback; float *character; char pad[0x58]; float body_height; } Entity_21a100;
typedef struct {
    unsigned char beforePosition[0x20];
    Vector position;
    unsigned char beforeContact[0xf0];
    Vector contact;
    float ground;
} Actor_21a150;

struct Pose {
    char reserved00[0x20];
    float position[4];
    unsigned char other[4];
    float heading;
    char reserved38[0xcc];
    int f104;
};

struct Actor3 {
    int update_callback;
    Pose *character;
    char pad1[8];
    Vec4 target_position;
    char reserved20[0x60];
    float sight_scale;
    float hearing_threshold_scale;
    float hearing_threshold;
    char reserved8c[0x2c];
    float alert_call_cooldown;
    char pad3[160];
    unsigned short action_step;
};
typedef struct { int update_callback; float *character; char pad[0x78]; float sight_scale; } Entity_21ba50;
struct Entity2 {
    char update_callback[4];
    void *character;
    char pad1[8];
    Vec4 target_position;
    char pad2[316];
    unsigned short action_step;
};
typedef struct { unsigned char unknown[0x20]; float position[4]; } Pose_21bb00;
typedef struct {
    int update_callback;
    Pose_21bb00 *character;
    unsigned char unknown[0x7c];
    float hearing_threshold_scale;
    float hearing_threshold;
} Actor_21bb00;
typedef struct { int update_callback; float *character; int words[2]; Vector target_position; int fields[21]; float attack_cooldown; } Control;
typedef struct {
    unsigned char reserved[0x20];
    float position[4];
} Target;
typedef struct {
    int update_callback;
    Target *character;
    unsigned char reserved[8];
    float target_position[4];
    unsigned char unknown[0x6c];
    float alert_join_distance;
} Actor_21fd70;
typedef struct Obj_21fe00 {
    char update_callback[4];
    Pose *character;
    char pad1[8];
    float target_position[4];
    char pad2[0x90];
    float alert_follow_chance;
    char action_after_flinch[4];
    float alert_call_cooldown;
    char pad4[0xa0];
    unsigned short action_step;
} Obj_21fe00;

typedef struct Obj_21ff20 {
    char update_callback[4];
    Character *character;
    char pad1[0x8];
    Vec4 target_position;
    char pad2[0x13c];
    unsigned short action_step;
} Obj_21ff20;
typedef struct Vec_2200d0 {
    unsigned long long a;
    unsigned long long b;
} __attribute__((aligned(16))) Vec_2200d0;
typedef struct Obj_2200d0 {
    char update_callback[4];
    Character *character;
    char pad1[0x8];
    Vec_2200d0 target_position;
    char pad2[0x13c];
    unsigned short action_step;
} Obj_2200d0;
typedef struct Obj_220590 {
    char update_callback[4];
    Pose *character;
    char pad1[8];
    Vec4 target_position;
    char pad2[0x13c];
    unsigned short action_step;
} Obj_220590;

/* The argument layout and callee purpose are provisional. */

/* Layout and callee signatures are provisional. */
typedef struct Actor_2228d0 Actor_2228d0;
typedef struct {
    int update_callback;
    Actor_2228d0 *character;
    char reserved[0xac];
    unsigned short nextPhase;
    char padding[0xa6];
    unsigned short action_step;
} Object_2228d0;
typedef struct {
    unsigned char update_callback[0x4];
    void *character;
    unsigned char pad8[0xac];
    unsigned short fb4;
    unsigned char padb6[0xa6];
    unsigned short action_step;
} Obj_222990;
struct Entity3 {
    int update_callback;
    float *character;
    char beforeTimer[80];
    float down_timer;
    char pad[256];
    unsigned short action_step;
};
typedef struct Joint_224380 {
    int index;
    struct Joint_224380 *next;
    unsigned char fields[8];
    Matrix transform;
} Joint_224380;
typedef struct {
    unsigned char reserved[0x20];
    Vector position;
    unsigned char rotation[0x10];
    Matrix world_matrix;
    Joint_224380 *first_joint;
} Pose_224380;
typedef struct {
    unsigned char reserved[0x20];
    Vector position;
    unsigned char fields[0xe0];
    float move_angle;
} Pose_224440;

typedef struct Joint_224d20 {
    int index;
    struct Joint_224d20 *next;
    unsigned char fields[0x38];
    Vector translation;
} Joint_224d20;
typedef struct {
    unsigned char fields[0x20];
    Vector position;
    unsigned char rotation[0x10];
    Matrix world_matrix;
    Joint_224d20 *first_joint;
    unsigned char reserved84[0x80];
    float speed;
    unsigned char reserved108[8];
    float move_angle;
} Motion_224d20;
typedef struct {
    int update_callback;
    Motion_224d20 *character;
    unsigned char reserved08[0x90];
    unsigned short blood_pool_spawned;
    unsigned char reserved9a[0xb6];
    float dying_seconds;
    unsigned short reserved154;
    unsigned short state;
    unsigned char reserved158[4];
    unsigned short action_step;
} Actor_224d20;
struct Obj2 {
    int update_callback;
    Pose *character;
    char pad0[340];
    unsigned short action_step;
};
typedef struct { int first; void *anim; char unknown[0x154]; unsigned short state; } Actor_2253d0;
typedef struct {
    unsigned char prefix[0x20];
    float x;
    float y;
    float z;
    unsigned char reserved[0xd8];
    float speed;
    float applied_speed;
    float vertical_speed;
    float move_angle;
} Animation_225440;
typedef struct {
    int update_callback;
    Animation_225440 *character;
} Entity_225440;
typedef struct { int words[3]; } Entry;

typedef struct {
    int index;
    Character *model;
    unsigned char fields[8];
    Vector target;
    unsigned char reserved20[0x54];
    float timer;
    unsigned char reserved78[0x40];
    float cooldown;
    unsigned char reservedbc[0xa2];
    unsigned short state;
} Actor_21d9f0;
typedef struct { int update_callback, character, data[34], loop_sound_handle; unsigned short loop_sound_state; } Control_225740;
/* Leap attack state machine. Names, layouts and roles are inferred.
   one_update_height is a verified helper kept as earlier context, called at the end. */
/* SH3_CONTEXT 0x0021a0a0 */

typedef struct {
    char update_callback[4];
    Character *character;
    char reserved08[8];
    Vector target_position;
    char reserved20[0x30];
    float phase_timer;
    float target_yaw;
    char reserved58[8];
    float body_height;
    int current_animation;
    char reserved68[0xc];
    float attack_cooldown;
    char reserved78[8];
    float sight_scale;
    char reserved84[0xd8];
    unsigned short action_step;
} Actor_2220a0;
extern void sound_se_update_at(int, float, int, float, int, int, int);

extern void sceVu0ApplyMatrix(Vector *, const Matrix *, const Vector *);
extern float cosf(float);
extern float sinf(float);
extern int sound_se_play_at(int, void *, int, int, float, float);
extern void player_get_position(void *);
extern void game_data_count_enemy_kill(int, int);
extern float math_wrap_angle(float);
extern float math_vector_heading(const void *);
extern void math_heading_to_scaled_vector(Vector *, float, float);
extern int math_random_int(void);
extern float math_random_float(void);
extern void collision_ray_test_floor(void *, void *, const Vector *, const Vector *);
extern void *character_get_animation_data(struct Obj216 *);
extern void character_set_update_callback(void *, void (*)(void *));
extern void character_start_animation(void *, int, int, const void *, void *);
extern int character_get_animation_mode(Character *);
extern void character_set_animation_speed(void *, int);
extern int character_is_animation_finished(void *);
extern unsigned short character_get_animation_length(Character *);
extern unsigned short character_get_animation_frame(Character *);
extern void character_set_animation_frame(struct Obj216 *, int);
extern void battle_clear_hit(Character *);
extern void battle_attack_clear(void *, int);
extern void battle_collect_hits(Character *);
extern void enemy_clear_hit_result(Damage *);
extern void enemy_set_flags(void *, int);
extern void enemy_clear_flags(void *, int);
extern int enemy_turn_toward_angle(float *, float, float, float);
extern void enemy_save_previous_transform(Inner *inner);
extern void enemy_submit_body_collision(float *, float *, int, float *, int, void *, float, float, float, float);
extern float enemy_get_angle_to_player(const Vector *);
extern int enemy_can_see_player_unobstructed(unsigned char *, unsigned char *, float, float, float);
extern void enemy_set_state(void *, int);
extern void enemy_set_action(void *, int);
extern void enemy_trace_line(Hit *, Pose_224440 *, const Vector *, const Vector *);
extern float enemy_trace_to_player(void *, const void *);
extern int enemy_find_detour_by_angle(Vector *, Character *, const Vector *, const Vector *, float, float, float);
extern int enemy_find_detour_by_angle_solid(Vector *, Character *, const Vector *, const Vector *, float, float, float);
extern int enemy_find_detour_eight_way(Vector *, Character *, const Vector *, const Vector *, float);
extern float enemy_get_sense_scale(void *);
extern int enemy_notices_flashlight(void *, float);
extern void one_set_initial_pose(struct Obj216 *a0);
extern void one_update_easy(Object_216ee0 *object);
extern void one_update_normal(Object_216ee0 *object);
extern void one_update_hard(Object_216ee0 *object);
extern void one_update_variant9_easy(Object_216ee0 *object);
extern void one_update_variant9_normal(Object_216ee0 *object);
extern void one_update_variant9_hard(Object_216ee0 *object);
extern void one_update_variant10(Object_216ee0 *object);
extern void one_update_sense_scale(char *p);
extern void one_update_timers(Obj *o);
extern void one_update_alert(Actor4 *object);
static void one_clear_alert(State *state);
static void one_set_alert(Entity *entity);
extern void one_lower_alert(struct S *p);
extern void one_set_alert_hurt(u8 *a0);
extern void one_handle_damage(Controller *ctrl);
extern int one_is_holding_player(Entity *p);
extern void one_apply_damage(Obj_219dc0 *a0);
extern int one_check_death(Object2 *entity, unsigned short id);
extern int one_check_knockdown(S_219ee0 *a0);
extern int one_check_stagger(State_219f10 *state);
extern void one_pursue_after_hit(Entity *p);
extern void one_release_shared_flags(Entity *p);
extern void one_stop_movement(struct S_21a040 *p, const Vector *unused2, float unused3);
extern void one_set_knockback(Character *actor, Input *input, float scale);
static void one_update_height(Entity *actor);
extern void one_update_center_point(unsigned char *object, float shift);
extern void one_update_collision(Entity_21a100 *p);
extern void one_update_collision_lunge(Entity_21a100 *p, float weight);
extern void one_update_collision_airborne(Entity_21a100 *p, float weight);
extern void one_snap_to_ground_below_alt(float *);
extern int one_notice_target(Vector *output, Actor3 *actor, float angle, float range);
extern int one_can_see_player(float *result,Entity_21ba50 *p,float bearing,float ratio);
extern int one_notices_flashlight(void *result,Entity2 *p);
extern int one_can_hear_sound(Vector *output, const Actor_21bb00 *actor);
extern void one_start_run_around(Entity *p);
extern void one_start_pursuit(Entity *p);
extern void one_start_share_alert(Entity *p);
extern void one_start_share_alert_and_wait(Entity *p);
extern void one_start_answer_shared_alert(void *a0);
extern void one_start_go_to_bait(unsigned char *p);
extern void one_start_close_attack(Entity *entity);
extern void one_start_leap_attack(Entity *p);
extern void one_start_attack_downed_player(Entity *entity);
extern void one_update_wander(Actor4 *entity);
extern void one_action_wander_easy(Actor4 *entity);
extern void one_action_wander_normal(Actor4 *entity);
extern void one_action_wander_hard(Actor4 *entity);
extern void one_action_wander_variant9_easy(Actor4 *entity);
extern void one_action_wander_variant9_normal(Actor4 *entity);
extern void one_action_wander_variant9_hard(Actor4 *entity);
extern void one_action_wander_variant10(Actor4 *actor);
extern void one_run_in_random_directions(Actor4 *entity, float distanceLimit, float radius);
extern void one_action_run_around_easy(Actor4 *actor);
extern void one_action_run_around_normal(Actor4 *entity);
extern void one_action_run_around_hard(Actor_21d9f0 *actor);
extern void one_action_run_around_variant9_easy(Actor4 *actor);
extern void one_action_run_around_variant9_normal(Actor4 *actor);
extern void one_action_run_around_variant9_hard(Actor4 *actor);
extern void one_move_to_target(Entity *actor, int animation, unsigned short after, float speed, float reach, float turn, float broad, float narrow);
extern void one_run_to_target(Entity *entity);
extern void one_action_pursue_easy(Actor4 *actor);
extern void one_action_pursue_normal(Control *p);
extern void one_action_pursue_hard(Entity *actor);
extern void one_action_pursue_variant9_easy(Actor4 *actor);
extern void one_action_pursue_variant9_normal(Control *p);
extern void one_action_pursue_variant9_hard(Entity *actor);
extern void one_action_pursue_variant10(Actor4 *actor);
extern void one_run_away_from_player(Actor4 *entity, int transition, float distanceLimit, float radius, float threshold);
extern void one_action_retreat_easy(Actor4 *a0);
extern void one_action_retreat_normal(Actor4 *a0);
extern void one_action_retreat_variant9_easy(Actor4 *a0);
extern void one_action_retreat_variant9_normal(Actor4 *a0);
extern void one_action_share_alert(Actor3 *a0);
extern int one_can_see_player_near(unsigned char * object0);
extern void one_action_share_alert_and_wait(Entity *actor);
extern int one_is_near_shared_alert(Actor_21fd70 *actor);
extern void one_action_answer_shared_alert(Obj_21fe00 *a0);
extern void one_react_to_noise_easy(Obj_21ff20 *a0, int a1);
extern void one_react_to_noise_normal(Obj_2200d0 *a0, int a1);
extern void one_react_to_noise_hard(Obj_21ff20 *a0, int a1);
extern void one_action_hear_noise_variant10(Obj_220590 *a0);
extern int one_find_bait(void *engine,unsigned char *p);
extern void one_approach_bait(State *state, int action, int retry, float speed);
extern void one_action_go_to_bait(State *state);
extern void one_action_go_to_bait_variant9(State *state);
extern void one_action_go_to_bait_variant10(State *state);
extern int one_is_player_close(Character *o);
extern void one_submit_close_attack(char *arg0);
extern void one_action_close_attack_easy(Entity *actor);
extern void one_action_close_attack_normal(Entity *actor);
extern void one_action_close_attack_hard(Entity *actor);
extern int one_can_leap_at_player(unsigned char * object0);
extern void one_action_leap_attack(Entity *context);
extern void one_action_leap_attack_variant9(Actor_2220a0 *context);
extern int one_can_reach_downed_player(Character *object);
extern void one_action_attack_downed_player(Entity *actor);
extern void one_action_flinch(Object_2228d0 *object);
extern void one_action_flinch_repeat(Obj_222990 *obj);
extern void one_action_flinch_shotgun_front(Object_2228d0 *object);
extern void one_action_flinch_shotgun_back(Object_2228d0 *object);
extern void one_action_flinch_side_plus(Object_2228d0 *object);
extern void one_action_flinch_side_minus(Object_2228d0 *object);
extern void one_action_flinch_heavy(Object_2228d0 *object);
extern void one_action_fall(Entity *object);
extern void one_action_fall_repeat(Entity *a0);
extern void one_action_fall_shotgun_front(Entity *object);
extern void one_action_fall_shotgun_back(Entity *object);
extern void one_action_fall_side_plus(Entity *a0);
extern void one_action_fall_side_minus(Entity *object);
extern void one_action_fall_heavy(Entity *object);
extern void one_action_drop(Entity *e);
extern void one_action_drop_repeat(Entity *e);
extern void one_action_get_up_1(Entity2 *a0, unsigned short a1, int a2);
extern void one_action_get_up_2(Entity2 *a0, unsigned short a1, int a2);
extern void one_action_get_up_3(Entity2 *a0, unsigned short a1, int a2);
extern void one_action_lie_1(Entity3 *p);
extern void one_action_lie_2(Entity3 *p);
extern void one_action_lie_3(Entity3 *p);
extern float one_get_lying_heading(const Pose_224380 *pose);
extern int one_is_blocked_ahead(Pose_224440 *pose);
extern void one_action_lying_hit_1(Entity3 *p);
extern void one_action_lying_hit_1_repeat(Entity3 *p);
extern void one_action_lying_hit_2(Entity3 *p);
extern void one_action_lying_hit_3(Entity3 *p);
extern void one_action_lying_hit_3_repeat(Entity3 *p);
extern void one_action_die(Actor_224d20 *actor);
extern void one_action_dying_hit_1(Obj2 *a0);
extern void one_action_dying_hit_1_repeat(Obj2 *a0);
extern void one_action_dying_hit_2(Entity *object);
extern void one_action_dying_hit_2_repeat(Entity *object);
extern void one_action_dying_hit_3(Entity *object);
extern void one_action_dying_hit_3_repeat(Entity *object);
extern void one_action_dead(Actor_2253d0 *p);
extern void one_apply_velocity(Entity_225440 *entity);
extern void one_play_animation(char *p,int id,int loop);
extern void one_sync_animation_to_speed(char *arg0);
extern int one_play_sound(int sound, const void *position, float volume);
extern void one_start_loop_sound_normal(unsigned short *p);
extern void one_start_loop_sound_attack(unsigned short *p);
extern void one_start_loop_sound_hold(unsigned short *p);
extern void one_start_loop_sound_down(unsigned short *p);
extern void one_update_loop_sound(Control_225740 *arg0);
extern void one_stop_loop_sound(Object2 *p);
extern void enemy_set_update_callback(void *, void (*)(void *));
extern float enemy_get_down_time(Character *,float);
extern int enemy_get_heard_sound(Vector *, float *);
extern int enemy_find_nearest_lure(void *,void *,void *,void *,float,float,float,float);
extern void enemy_set_shared_alert(Actor3 *);
extern void enemy_clear_shared_alert(Entity *);
extern void effect_request_hit_impact(Damage *,Vector *,int);
extern void effect_request_blood_pool(Vector *, Motion_224d20 *, int);
extern Entry enemy_animation_table[];
extern const unsigned char enemy_animation_table_alt[];
extern const unsigned char one_first_dead_pose_clip[];
extern const unsigned char one_second_dead_pose_clip[];
extern const unsigned char one_third_dead_pose_clip[];
extern const Vector one_attack_ray_end_offset;

static void one_clear_alert(State *state)
{
    state->alert_level = 0;
    state->timerValue = 0;
}

static void one_set_alert(Entity *entity)
{
    if (entity->alert_level != 2) {
        entity->alert_level = 1;
        entity->mode = 0;
    }
}

static void one_update_height(Entity *actor)
{
    unsigned char *node = (*(unsigned char **)&actor->character->first_joint);
    Vector row;
    node = *(unsigned char **)(node + 4);
    node = *(unsigned char **)(node + 4);
    sh3_copy_quad(&row, node + 0x40);
    actor->body_height = 50.0f - row.v[1];
}

void one_action_share_alert_and_wait(Entity *actor)
{
    extern void one_play_animation(Entity *, int, int);
    extern void enemy_set_shared_alert(Entity *);
    extern int character_is_animation_finished(Character *);
    extern void enemy_clear_shared_alert(Entity *);
    extern int one_notice_target(Vector *, Entity *, float, float);
    extern void one_apply_velocity(Entity *);
    Character *motion = actor->character;
    Vector target;
    switch (actor->action_step) {
    case 0:
        motion->speed = 0.0f;
        one_play_animation(actor, 0x13a7, 1);
        enemy_set_shared_alert(actor);
        one_play_sound(0x427b, &motion->position, 1.0f);
        actor->alert_call_cooldown = 10.0f;
        ++actor->action_step;
    case 1:
        ++actor->action_step;
        break;
    case 2:
        if (character_is_animation_finished(motion)) {
            one_play_animation(actor, 0x1388, 1);
            enemy_clear_shared_alert(actor);
            ++actor->action_step;
        }
        break;
    case 3:
        if (!enemy_test_shared_flags(0xd6)) {
            if (one_notice_target(&target, actor, 1.2566371f, 4000.0f)) {
                enemy_set_action(actor, 3);
                one_set_alert(actor);
                sh3_copy_quad(&actor->target_position, &target);
            } else {
                enemy_set_action(actor, 2);
            }
        }
        break;
    }
    one_apply_velocity(actor);
    one_update_height(actor);
    one_update_collision((Entity_21a100 *)actor);
}

void one_action_wander_variant10(Actor4 *actor)
{
    extern void one_update_alert(Actor4 *);
    extern void one_update_wander(Actor4 *);
    extern void one_apply_velocity(Actor4 *);
    extern int one_is_player_close(Character *);
    extern void one_start_close_attack(Actor4 *);
    extern int one_can_see_player(Vector *, Actor4 *, float, float);
    extern void one_start_pursuit(Actor4 *);
    extern int one_find_bait(Vector *, Actor4 *);
    extern void one_start_go_to_bait(Actor4 *);
    Character *model = actor->character;
    Vector point;

    one_update_alert(actor);
    one_update_wander(actor);
    model->move_angle = model->rotation.v[1];
    one_apply_velocity(actor);
    if (actor->attack_cooldown <= 0.0f) {
        if (!enemy_test_shared_flags(0xd6) && one_is_player_close(model)) {
            one_start_close_attack(actor);
            player_get_position(&actor->target_position);
            return;
        }
    }
    if (one_can_see_player(&point, actor, 1.2566371f, 4000.0f)) {
        one_start_pursuit(actor);
        sh3_copy_quad(&actor->target_position, &point);
    } else if (one_find_bait(&point, actor)) {
        one_start_go_to_bait(actor);
        sh3_copy_quad(&actor->target_position, &point);
    } else {
        one_update_height((Entity *)actor);
        one_update_collision((Entity_21a100 *)actor);
    }
}

static inline void initialize_21dbd0(float high, float low, Actor4 *actor)
{
    extern void one_run_in_random_directions(Actor4 *, float, float);
    one_run_in_random_directions(actor, low, high);
}
static inline int search_21dbd0(float distance, float angle, Vector *point, Actor4 *actor)
{
    extern int one_notice_target(Vector *, Actor4 *, float, float);
    return one_notice_target(point, actor, angle, distance);
}

static inline void initialize_21d9f0(float high, float low, Actor_21d9f0 *actor)
{
    one_run_in_random_directions((Actor4 *)actor, low, high);
}

void one_action_run_around_hard(Actor_21d9f0 *actor)
{
    Character *model = actor->model;
    Vector point;
    float limit;

    one_update_alert((Actor4 *)actor);
    initialize_21d9f0(limit = 2500.0f, 1500.0f, actor);
    model->move_angle = model->rotation.v[1];
    one_apply_velocity((Entity_225440 *)actor);
    one_sync_animation_to_speed((void *)((int)model));
    if (actor->timer <= 0.0f) {
        if (!enemy_test_shared_flags(0xd6)) {
            if (one_is_player_close((Character *)model)) {
                one_start_close_attack((Entity *)actor);
                player_get_position((void *)&actor->target);
                return;
            }
            if (one_can_leap_at_player((unsigned char *)model)) {
                one_start_leap_attack((Entity *)actor);
                player_get_position((void *)&actor->target);
                return;
            }
        } else if (one_can_see_player_near((unsigned char *)model) && actor->cooldown <= 0.0f) {
            one_start_share_alert_and_wait((Entity *)actor);
            player_get_position((void *)&actor->target);
            return;
        }
    }
    if (one_notice_target((Vector *)&point, (Actor3 *)actor, 1.2566371f, 4000.0f)) {
        one_start_pursuit((Entity *)actor);
        sh3_copy_quad(&actor->target, &point);
    } else if (one_is_near_shared_alert((Actor_21fd70 *)actor)) {
        one_start_pursuit((Entity *)actor);
    } else if (one_find_bait((void *)&point, (unsigned char *)actor)) {
        one_start_go_to_bait((unsigned char *)actor);
        sh3_copy_quad(&actor->target, &point);
    } else {
        if (actor->state == 0)
            one_start_wander((void *)((int)actor));
        one_update_height((Entity *)actor);
        one_update_collision((Entity_21a100 *)actor);
    }
}

void one_action_run_around_variant9_easy(Actor4 *actor)
{
    extern void one_update_alert(Actor4 *);
    extern void one_apply_velocity(Actor4 *);
    extern void one_sync_animation_to_speed(char *arg0);
    extern int one_find_bait(Vector *, Actor4 *);
    extern void one_start_go_to_bait(Actor4 *);
    extern int one_is_player_close(Character *);
    extern int one_can_leap_at_player(Character *);
    extern int one_can_see_player_near(Character *);
    extern int one_is_near_shared_alert(Actor4 *);
    extern void one_start_close_attack(Actor4 *);
    extern void one_start_leap_attack(Actor4 *);
    extern void one_start_run_around(Actor4 *);
    extern void one_start_share_alert(Actor4 *);
    extern void one_start_answer_shared_alert(Actor4 *);
    Character *model = actor->character;
    Vector point;
    float limit;
    float distance;

    one_update_alert(actor);
    initialize_21dbd0(limit = 3000.0f, 2000.0f, actor);
    model->move_angle = model->rotation.v[1];
    one_apply_velocity(actor);
    one_sync_animation_to_speed((void *)model);
    if (one_find_bait(&point, actor)) {
        one_start_go_to_bait(actor);
        sh3_copy_quad(&actor->target_position, &point);
        return;
    }
    if (actor->attack_cooldown <= 0.0f) {
        if (!enemy_test_shared_flags(0xd6)) {
            if (one_is_player_close(model)) {
                one_start_close_attack(actor);
                player_get_position(&actor->target_position);
                return;
            }
            if (one_can_leap_at_player(model) && math_random_float() <= 0.1f) {
                one_start_leap_attack(actor);
                player_get_position(&actor->target_position);
                return;
            }
        } else if (one_can_see_player_near(model)) {
            one_start_run_around(actor);
            player_get_position(&actor->target_position);
            return;
        }
    }
    if (search_21dbd0(distance = 4000.0f, 1.2566371f, &point, actor) && actor->alert_call_cooldown <= 0.0f) {
        one_start_share_alert(actor);
        sh3_copy_quad(&actor->target_position, &point);
    } else if (one_is_near_shared_alert(actor)) {
        one_start_answer_shared_alert(actor);
    } else {
        if (actor->alert_level == 0)
            one_start_wander((void *)actor);
        one_update_height((Entity *)actor);
        one_update_collision((Entity_21a100 *)actor);
    }
}

void one_action_run_around_variant9_normal(Actor4 *actor)
{
    extern void one_update_alert(Actor4 *);
    extern void one_apply_velocity(Actor4 *);
    extern void one_sync_animation_to_speed(char *arg0);
    extern int one_find_bait(Vector *, Actor4 *);
    extern void one_start_go_to_bait(Actor4 *);
    extern int one_is_player_close(Character *);
    extern int one_can_leap_at_player(Character *);
    extern int one_can_see_player_near(Character *);
    extern int one_is_near_shared_alert(Actor4 *);
    extern void one_start_close_attack(Actor4 *);
    extern void one_start_leap_attack(Actor4 *);
    extern void one_start_run_around(Actor4 *);
    extern int one_notice_target(Vector *, Actor4 *, float, float);
    extern void one_start_share_alert(Actor4 *);
    extern void one_start_answer_shared_alert(Actor4 *);
    Character *model = actor->character;
    Vector point;
    float limit;

    one_update_alert(actor);
    initialize_21dbd0(limit = 3000.0f, 2000.0f, actor);
    model->move_angle = model->rotation.v[1];
    one_apply_velocity(actor);
    one_sync_animation_to_speed((void *)model);
    if (actor->attack_cooldown <= 0.0f) {
        if (!enemy_test_shared_flags(0xd6)) {
            if (one_is_player_close(model)) {
                one_start_close_attack(actor);
                player_get_position(&actor->target_position);
                return;
            }
            if (one_can_leap_at_player(model) && math_random_float() <= 0.3f) {
                one_start_leap_attack(actor);
                player_get_position(&actor->target_position);
                return;
            }
        } else if (one_can_see_player_near(model)) {
            one_start_run_around(actor);
            player_get_position(&actor->target_position);
            return;
        }
    }
    if (one_notice_target(&point, actor, 1.2566371f, 4000.0f) && actor->alert_call_cooldown <= 0.0f) {
        one_start_share_alert(actor);
        sh3_copy_quad(&actor->target_position, &point);
    } else if (one_is_near_shared_alert(actor)) {
        one_start_answer_shared_alert(actor);
    } else if (one_find_bait(&point, actor)) {
        one_start_go_to_bait(actor);
        sh3_copy_quad(&actor->target_position, &point);
    } else {
        if (actor->alert_level == 0)
            one_start_wander((void *)actor);
        one_update_height((Entity *)actor);
        one_update_collision((Entity_21a100 *)actor);
    }
}

void one_action_pursue_variant10(Actor4 *actor)
{
    extern void one_apply_velocity(Actor4 *);
    extern int one_is_player_close(Character *);
    extern void one_start_close_attack(Actor4 *);
    extern int one_notice_target(Vector *, Actor4 *, float, float);
    extern void enemy_set_action(void *, int);
    Character *model = actor->character;
    Vector point;

    one_walk_to_target((void *)actor);
    model->move_angle = model->rotation.v[1];
    one_apply_velocity(actor);
    if (actor->attack_cooldown <= 0.0f) {
        if (!enemy_test_shared_flags(0xde) && one_is_player_close(model)) {
            one_start_close_attack(actor);
            player_get_position(&actor->target_position);
            return;
        }
    }
    if (one_notice_target(&point, actor, 1.2566371f, 4000.0f)) {
        if (!(sh3_distance3(point.v, actor->target_position.v) < 500.0f)) {
            enemy_set_action(actor, 3);
            sh3_copy_quad(&actor->target_position, &point);
        }
    }
    one_update_height((Entity *)actor);
    one_update_collision((Entity_21a100 *)actor);
}

void one_start_close_attack(Entity *entity)
{
    enemy_set_action(entity, 10);
    enemy_set_shared_flag_7(entity);
    one_set_alert(entity);
    one_update_height(entity);
    one_update_collision((Entity_21a100 *)entity);
}

void one_start_attack_downed_player(Entity *entity)
{
    extern void enemy_set_action(void *, int);
    enemy_set_action(entity, 12);
    enemy_set_shared_flag_6(entity);
    one_set_alert(entity);
    one_update_height(entity);
    one_update_collision((Entity_21a100 *)entity);
}

void one_run_in_random_directions(Actor4 *entity, float distanceLimit, float radius)
{
    extern void one_play_animation(Actor4 *, int, int);
    Character *actor = entity->character;
    Vector ground, endpoint, result, difference;
    switch (entity->action_step) {
    case 0:
        if (entity->current_animation != 0x138c)
            one_play_animation(entity, 0x138c, 1);
        actor->speed = distanceLimit;
        ++entity->action_step;
    case 1:
        entity->phase_timer = 2.0f + 4.0f * math_random_float();
        entity->target_yaw = math_wrap_angle(3.1415927f * (2.0f * math_random_float()) - 3.1415927f);
        ++entity->action_step;
    case 2:
        {
            float elapsed = frame_get_seconds();
            if (enemy_turn_toward_angle(&actor->rotation.v[1], actor->rotation.v[1], entity->target_yaw, 3.0f * elapsed))
                ++entity->action_step;
        }
        entity->phase_timer -= frame_get_seconds();
        if (entity->phase_timer <= 0.0f)
            entity->action_step = 1;
        break;
    case 3:
        entity->phase_timer -= frame_get_seconds();
        if (entity->phase_timer <= 0.0f)
            entity->action_step = 1;
        sh3_copy_quad(&ground, &actor->position);
        ground.v[1] -= 150.0f;
        radius *= entity->sight_scale;
        math_heading_to_scaled_vector(&endpoint, actor->rotation.v[1], radius);
        sh3_vu_add4(&endpoint, &ground, &endpoint);
        switch (enemy_find_detour_by_angle(&result, actor, &ground, &endpoint, 0.7853982f, 0.3926991f, radius)) {
        case 0:
            entity->phase_timer = 2.0f + 4.0f * math_random_float();
            if ((math_random_int() >> 10) & 1)
                entity->target_yaw = math_wrap_angle(3.1415927f + actor->rotation.v[1]);
            else
                entity->target_yaw = math_wrap_angle(actor->rotation.v[1] - 3.1415927f);
            entity->action_step = 2;
            break;
        case 1:
            entity->phase_timer = 2.0f + 4.0f * math_random_float();
            sh3_vec_direction(&ground, &result, &difference);
            entity->target_yaw = math_vector_heading(&difference);
            entity->action_step = 2;
            break;
        case 2:
            break;
        }
        break;
    }
}

void one_approach_bait(State *state, int action, int retry, float speed)
{
    Actor *actor = state->character;
    Vector result, delta;
    register const Vector *target;
    register const Vector *position;

    switch (state->action_step) {
    case 0:
        if (state->current_animation != action)
            one_play_animation((char *)state, action, 1);
        actor->speed = speed;
        sh3_vec_direction(position = &actor->position, target = &state->target_position, &delta);
        actor->rotation[1] = math_vector_heading(&delta);
        ++state->action_step;
        /* fall through */
    case 1:
        if (one_find_bait((void *)&state->target_position, (unsigned char *)state)) {
            float distance;
            sh3_vec_direction(&actor->position, &state->target_position, &delta);
            actor->rotation[1] = math_vector_heading(&delta);
            distance = sh3_distance3(actor->position.v, state->target_position.v);
            if (distance <= 240.0f + actor->speed * frame_get_seconds()) {
                actor->speed = distance - 240.0f;
                one_play_animation((char *)state, 0x13a6, 1);
                if (state->lure_kind == 1)
                    one_start_loop_sound_eat((unsigned short *)state);
                else
                    one_start_loop_sound_eat_quiet((unsigned short *)state);
                ++state->action_step;
            }
        } else {
            one_start_wander((void *)((int)state));
        }
        break;
    case 2:
        actor->speed = 0.0f;
        if (one_can_see_player((float *)&result, (Entity_21ba50 *)state, 1.2566371f, 2000.0f)) {
            enemy_set_action(state, (unsigned short)retry);
            one_set_alert((Entity *)state);
            sh3_copy_quad(&state->target_position, &result);
            one_start_loop_sound_normal((unsigned short *)state);
        } else if (one_notices_flashlight((void *)&result, (Entity2 *)state)) {
            enemy_set_action(state, (unsigned short)retry);
            one_set_alert((Entity *)state);
            sh3_copy_quad(&state->target_position, &result);
            one_start_loop_sound_normal((unsigned short *)state);
        } else if (one_can_hear_sound(&result, (const Actor_21bb00 *)state)) {
            enemy_set_action(state, 8);
            sh3_copy_quad(&state->target_position, &result);
            one_start_loop_sound_normal((unsigned short *)state);
        } else if (state->lure_kind == 2 && !enemy_consume_bait((void *)state->bait_id, 4.0f)) {
            one_start_wander((void *)((int)state));
            one_clear_alert(state);
            one_start_loop_sound_normal((unsigned short *)state);
        }
        break;
    }
}


/* SH3_RODATA 0x003c4780 */
static inline int detect(float range, float angle, Vector *target, Entity *actor)
{
    extern int one_notice_target(Vector *, Entity *, float, float);
    return one_notice_target(target, actor, angle, range);
}
void one_action_close_attack_easy(Entity *actor)
{
    extern void one_start_loop_sound_attack(Entity *);
    extern void one_play_animation(Entity *, int, int);
    extern void one_submit_close_attack(char *arg0);
    extern void one_start_loop_sound_hold(Entity *);
    extern void one_start_loop_sound_normal(Entity *);
    extern void one_apply_velocity(Entity *);
    extern void one_update_collision_lunge(Entity *, float);
    Character *motion = actor->character;
    Vector target;
    float height = 200.0f;
    float yaw, heading, distance, range;

    switch (actor->action_step) {
    case 0:
        motion->speed = 500.0f;
        battle_clear_hit(motion);
        actor->phase_timer = 4.0f * math_random_float();
        one_start_loop_sound_attack(actor);
        ++actor->action_step;
    case 1:
        actor->phase_timer -= frame_get_seconds();
        distance = enemy_get_distance_to_player(&motion->position);
        height = 200.0f + (-50.0f * (distance - 700.0f)) / -300.0f;
        heading = enemy_get_angle_to_player(&motion->position);
        if (enemy_turn_toward_angle(&yaw, motion->rotation.v[1], heading, 3.5f * frame_get_seconds()))
            ++actor->action_step;
        motion->move_angle = (motion->rotation.v[1] = yaw);
        break;
    case 2:
        distance = enemy_get_distance_to_player(&motion->position);
        height = 200.0f + (-50.0f * (distance - 700.0f)) / -300.0f;
        motion->move_angle = motion->rotation.v[1];
        if ((actor->phase_timer -= frame_get_seconds()) <= 0.0f) {
            one_play_animation(actor, 0x13a2, 1);
            motion->speed = 500.0f;
            actor->phase_timer = 0.0f;
            ++actor->action_step;
        }
        break;
    case 3:
        motion->move_angle = motion->rotation.v[1];
        height = 150.0f;
        one_submit_close_attack((void *)motion);
        if (motion->damage.attack_hit_states[0] == 1) {
            one_play_animation(actor, 0x138d, 1);
            motion->speed = 0.0f;
            one_start_loop_sound_hold(actor);
            ++actor->action_step;
        } else if (character_is_animation_finished(motion)) {
            one_play_animation(actor, 0x13a1, 1);
            motion->speed = 500.0f;
            motion->move_angle = math_wrap_angle(3.1415927f + motion->rotation.v[1]);
            actor->phase_timer = 0.1f;
            actor->attack_cooldown = 2.0f;
            actor->action_step = 5;
        }
        break;
    case 4:
        motion->move_angle = motion->rotation.v[1];
        height = 150.0f;
        one_submit_hold_attack(motion);
        if (!player_is_held()) {
            one_play_animation(actor, 0x13a1, 1);
            motion->speed = 500.0f;
            motion->move_angle = math_wrap_angle(3.1415927f + motion->rotation.v[1]);
            actor->phase_timer = 0.1f;
            actor->attack_cooldown = 2.0f;
            one_start_loop_sound_normal(actor);
            ++actor->action_step;
        }
        break;
    case 5:
        if ((actor->phase_timer -= frame_get_seconds()) <= 0.0f) {
            actor->phase_timer = 0.0f;
            ++actor->action_step;
        }
        height = 200.0f + (-50.0f * actor->phase_timer) / 0.1f;
        motion->move_angle = math_wrap_angle(3.1415927f + motion->rotation.v[1]);
        break;
    case 6:
        if (character_is_animation_finished(motion)) {
            one_play_animation(actor, 0x1388, 1);
            enemy_clear_shared_flag_7(actor);
            motion->speed = 0.0f;
            ++actor->action_step;
        }
        motion->move_angle = math_wrap_angle(3.1415927f + motion->rotation.v[1]);
        break;
    case 7:
        if (actor->attack_cooldown <= 0.0f)
            enemy_set_action(actor, 3);
        motion->move_angle = motion->rotation.v[1];
        break;
    }

    one_apply_velocity(actor);
    if (detect(range = 4000.0f, 1.2566371f, &target, actor))
        sh3_copy_quad(&actor->target_position, &target);
    one_update_height(actor);
    one_update_collision_lunge(actor, height);
}

/* SH3_RODATA 0x003c47a0 */
void one_action_close_attack_normal(Entity *actor)
{
    extern void one_start_loop_sound_attack(Entity *);
    extern void one_play_animation(Entity *, int, int);
    extern void one_submit_close_attack(char *arg0);
    extern void one_start_loop_sound_hold(Entity *);
    extern void one_start_loop_sound_normal(Entity *);
    extern void one_apply_velocity(Entity *);
    extern void one_update_collision_lunge(Entity *, float);
    Character *motion = actor->character;
    Vector target;
    float height = 200.0f;
    float yaw, heading, distance, range;

    switch (actor->action_step) {
    case 0:
        motion->speed = 500.0f;
        battle_clear_hit(motion);
        actor->phase_timer = 2.0f * math_random_float();
        one_start_loop_sound_attack(actor);
        ++actor->action_step;
    case 1:
        actor->phase_timer -= frame_get_seconds();
        distance = enemy_get_distance_to_player(&motion->position);
        height = 200.0f + (-50.0f * (distance - 700.0f)) / -300.0f;
        heading = enemy_get_angle_to_player(&motion->position);
        if (enemy_turn_toward_angle(&yaw, motion->rotation.v[1], heading, 3.5f * frame_get_seconds()))
            ++actor->action_step;
        motion->move_angle = (motion->rotation.v[1] = yaw);
        break;
    case 2:
        distance = enemy_get_distance_to_player(&motion->position);
        height = 200.0f + (-50.0f * (distance - 700.0f)) / -300.0f;
        motion->move_angle = motion->rotation.v[1];
        if ((actor->phase_timer -= frame_get_seconds()) <= 0.0f) {
            one_play_animation(actor, 0x13a2, 1);
            motion->speed = 500.0f;
            actor->phase_timer = 0.0f;
            ++actor->action_step;
        }
        break;
    case 3:
        motion->move_angle = motion->rotation.v[1];
        height = 150.0f;
        one_submit_close_attack((void *)motion);
        if (motion->damage.attack_hit_states[0] == 1) {
            one_play_animation(actor, 0x138d, 1);
            motion->speed = 0.0f;
            one_start_loop_sound_hold(actor);
            ++actor->action_step;
        } else if (character_is_animation_finished(motion)) {
            one_play_animation(actor, 0x13a1, 1);
            motion->speed = 500.0f;
            motion->move_angle = math_wrap_angle(3.1415927f + motion->rotation.v[1]);
            actor->phase_timer = 0.1f;
            actor->attack_cooldown = 2.0f;
            actor->action_step = 5;
        }
        break;
    case 4:
        motion->move_angle = motion->rotation.v[1];
        height = 150.0f;
        one_submit_hold_attack(motion);
        if (!player_is_held()) {
            one_play_animation(actor, 0x13a1, 1);
            motion->speed = 500.0f;
            motion->move_angle = math_wrap_angle(3.1415927f + motion->rotation.v[1]);
            actor->phase_timer = 0.1f;
            actor->attack_cooldown = 2.0f;
            one_start_loop_sound_normal(actor);
            ++actor->action_step;
        }
        break;
    case 5:
        if ((actor->phase_timer -= frame_get_seconds()) <= 0.0f) {
            actor->phase_timer = 0.0f;
            ++actor->action_step;
        }
        height = 200.0f + (-50.0f * actor->phase_timer) / 0.1f;
        motion->move_angle = math_wrap_angle(3.1415927f + motion->rotation.v[1]);
        break;
    case 6:
        if (character_is_animation_finished(motion)) {
            one_play_animation(actor, 0x1388, 1);
            enemy_clear_shared_flag_7(actor);
            motion->speed = 0.0f;
            ++actor->action_step;
        }
        motion->move_angle = math_wrap_angle(3.1415927f + motion->rotation.v[1]);
        break;
    case 7:
        if (actor->attack_cooldown <= 0.0f)
            enemy_set_action(actor, 3);
        motion->move_angle = motion->rotation.v[1];
        break;
    }

    one_apply_velocity(actor);
    if (detect(range = 4000.0f, 1.2566371f, &target, actor))
        sh3_copy_quad(&actor->target_position, &target);
    one_update_height(actor);
    one_update_collision_lunge(actor, height);
}

/* SH3_RODATA 0x003c47c0 */
void one_action_close_attack_hard(Entity *actor)
{
    extern void one_start_loop_sound_attack(Entity *);
    extern void one_play_animation(Entity *, int, int);
    extern void one_submit_close_attack(char *arg0);
    extern void one_start_loop_sound_hold(Entity *);
    extern void one_start_loop_sound_normal(Entity *);
    extern void enemy_set_action(void *, int);
    extern void one_apply_velocity(Entity *);
    extern void one_update_collision_lunge(Entity *, float);
    Character *motion = actor->character;
    Vector target;
    float height = 200.0f;
    float yaw, heading, distance, range;

    switch (actor->action_step) {
    case 0:
        motion->speed = 500.0f;
        battle_clear_hit(motion);
        one_start_loop_sound_attack(actor);
        ++actor->action_step;
    case 1:
        distance = enemy_get_distance_to_player(&motion->position);
        height = 200.0f + (-50.0f * (distance - 700.0f)) / -300.0f;
        heading = enemy_get_angle_to_player(&motion->position);
        if (enemy_turn_toward_angle(&yaw, motion->rotation.v[1], heading, 3.5f * frame_get_seconds())) {
            one_play_animation(actor, 0x13a2, 1);
            motion->speed = 500.0f;
            ++actor->action_step;
        }
        motion->move_angle = (motion->rotation.v[1] = yaw);
        break;
    case 2:
        motion->move_angle = motion->rotation.v[1];
        height = 150.0f;
        one_submit_close_attack((void *)motion);
        if (motion->damage.attack_hit_states[0] == 1) {
            one_play_animation(actor, 0x138d, 1);
            motion->speed = 0.0f;
            one_start_loop_sound_hold(actor);
            ++actor->action_step;
        } else if (character_is_animation_finished(motion)) {
            one_play_animation(actor, 0x13a1, 1);
            motion->speed = 500.0f;
            motion->move_angle = math_wrap_angle(3.1415927f + motion->rotation.v[1]);
            actor->phase_timer = 0.1f;
            actor->attack_cooldown = 2.0f;
            actor->action_step = 4;
        }
        break;
    case 3:
        motion->move_angle = motion->rotation.v[1];
        height = 150.0f;
        one_submit_hold_attack(motion);
        if (!player_is_held()) {
            one_play_animation(actor, 0x13a1, 1);
            motion->speed = 500.0f;
            motion->move_angle = math_wrap_angle(3.1415927f + motion->rotation.v[1]);
            actor->phase_timer = 0.1f;
            actor->attack_cooldown = 2.0f;
            one_start_loop_sound_normal(actor);
            ++actor->action_step;
        }
        break;
    case 4:
        if ((actor->phase_timer -= frame_get_seconds()) <= 0.0f) {
            actor->phase_timer = 0.0f;
            ++actor->action_step;
        }
        height = 200.0f + (-50.0f * actor->phase_timer) / 0.1f;
        motion->move_angle = math_wrap_angle(3.1415927f + motion->rotation.v[1]);
        break;
    case 5:
        if (character_is_animation_finished(motion)) {
            one_play_animation(actor, 0x1388, 1);
            enemy_clear_shared_flag_7(actor);
            motion->speed = 0.0f;
            ++actor->action_step;
        }
        motion->move_angle = math_wrap_angle(3.1415927f + motion->rotation.v[1]);
        break;
    case 6:
        if (actor->attack_cooldown <= 0.0f)
            enemy_set_action(actor, 3);
        motion->move_angle = motion->rotation.v[1];
        break;
    }

    one_apply_velocity(actor);
    if (detect(range = 4000.0f, 1.2566371f, &target, actor))
        sh3_copy_quad(&actor->target_position, &target);
    one_update_height(actor);
    one_update_collision_lunge(actor, height);
}

/* SH3_RODATA 0x003c47e0 */
static inline float word_to_float(int word)
{
    return sh3_fpr_convert(sh3_fpr_bits(word));
}
static inline float ramp(float from, float change, int elapsed, int total)
{
    return from + change * word_to_float(elapsed) / word_to_float(total);
}
void one_action_leap_attack(Entity *context)
{
    extern void battle_clear_hit(Character *);
    extern void character_set_animation_speed(void *, int);
    extern void enemy_set_state(void *, int);
    extern void enemy_set_action(void *, int);
    Character *motion = context->character;
    unsigned int frame; /* passed whole to the raw FPR transfer, compared as signed */
    int duration;
    int moving;
    Entity *actor = context;
    float tick = frame_get_seconds();
    float height = 200.0f;
    float verticalStep = 3675.0f * tick;
    float radius, yaw;
    Vector difference, hit, start, end;

    moving = 0;
    switch (actor->action_step) {
    case 0:
        one_play_animation((char *)actor, 0x138e, 1);
        motion->speed = 2000.0f;
        sh3_vec_direction(&motion->position, &actor->target_position, &difference);
        motion->rotation.v[1] = math_vector_heading(&difference);
        battle_clear_hit(motion);
        one_start_loop_sound_attack((unsigned short *)actor);
        ++actor->action_step;
    case 1:
        character_set_animation_speed(motion, 0);
        frame = (signed char)character_get_animation_mode(motion);
        moving = 0;
        if (frame != 3 && frame != 4)
            ++actor->action_step;
        break;
    case 2:
        frame = character_get_animation_frame(motion);
        height = 200.0f + -60.0f * sh3_fpr_convert(sh3_fpr_bits(frame)) / sh3_fpr_convert(sh3_fpr_bits(9));
        if ((int)frame >= 9) {
            enemy_set_state(actor, 1);
            motion->vertical_speed = -1470.0f;
            height = 140.0f;
            one_play_sound(0x4274, &motion->position, 1.0f);
            moving = 1;
            ++actor->action_step;
        }
        break;
    case 3:
        height = 140.0f;
        motion->vertical_speed += verticalStep;
        one_submit_leap_attack((int)motion);
        moving = 1;
        if (character_get_animation_frame(motion) >= 33)
            ++actor->action_step;
        if (one_is_touching_ground((unsigned char *)motion)) {
            motion->vertical_speed = 0.0f;
            actor->action_step = 6;
        }
        break;
    case 4:
        motion->vertical_speed += verticalStep;
        frame = character_get_animation_frame(motion);
        duration = character_get_animation_length(motion);
        height = ramp(140.0f, 60.0f, frame - 33, (duration - 33));
        moving = 1;
        if (character_is_animation_finished(motion))
            ++actor->action_step;
        if (one_is_touching_ground((unsigned char *)motion)) {
            motion->vertical_speed = 0.0f;
            actor->action_step = 6;
        }
        break;
    case 5:
        moving = 1;
        motion->vertical_speed += verticalStep;
        if (one_is_touching_ground((unsigned char *)motion)) {
            one_play_animation((char *)actor, 0x138c, moving);
            motion->vertical_speed = 0.0f;
            enemy_set_state(actor, 0);
            actor->attack_cooldown = 2.0f;
            actor->action_step = 7;
        }
        break;
    case 6:
        frame = character_get_animation_frame(motion);
        duration = character_get_animation_length(motion);
        height = ramp(140.0f, 60.0f, frame - 33, (duration - 33));
        if (character_is_animation_finished(motion)) {
            one_play_animation((char *)actor, 0x138c, 1);
            height = 200.0f;
            motion->vertical_speed = 0.0f;
            enemy_set_state(actor, 0);
            actor->attack_cooldown = 2.0f;
            actor->action_step = 7;
        }
        break;
    case 7:
        if (actor->attack_cooldown <= 0.0f) {
            enemy_set_action(actor, 3);
            one_start_loop_sound_normal((unsigned short *)actor);
            break;
        }
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 150.0f;
        radius = 2500.0f * actor->sight_scale;
        math_heading_to_scaled_vector(&end, motion->rotation.v[1], radius);
        sh3_vu_add4(&end, &start, &end);
        switch (enemy_find_detour_by_angle_solid(&hit, motion, &start, &end, 0.7853982f, 0.3926991f, radius)) {
        case 0:
            if ((math_random_int() >> 10) & 1)
                actor->target_yaw = math_wrap_angle(3.1415927f + motion->rotation.v[1]);
            else
                actor->target_yaw = math_wrap_angle(motion->rotation.v[1] - 3.1415927f);
            enemy_turn_toward_angle(&motion->rotation.v[1], motion->rotation.v[1], actor->target_yaw, 3.0f * frame_get_seconds());
            ++actor->action_step;
            break;
        case 1:
            sh3_vec_direction(&start, &hit, &difference);
            yaw = math_vector_heading(&difference);
            enemy_turn_toward_angle(&motion->rotation.v[1], motion->rotation.v[1], yaw, 3.0f * frame_get_seconds());
            break;
        case 2:
            break;
        }
        break;
    case 8:
        if (actor->attack_cooldown <= 0.0f) {
            enemy_set_action(actor, 3);
            one_start_loop_sound_normal((unsigned short *)actor);
        } else if (enemy_turn_toward_angle(&motion->rotation.v[1], motion->rotation.v[1], actor->target_yaw, 3.0f * frame_get_seconds())) {
            actor->action_step = 7;
        }
        break;
    }

    motion->move_angle = motion->rotation.v[1];
    one_apply_velocity((Entity_225440 *)actor);
    if (actor->current_animation == 0x138c)
        one_sync_animation_to_speed((void *)((int)motion));
    if (one_notice_target(&hit, (Actor3 *)actor, 1.2566371f, 4000.0f))
        sh3_copy_quad(&actor->target_position, &hit);
    one_update_height((Entity *)actor);
    if (moving)
        one_update_collision_airborne((Entity_21a100 *)actor, height);
    else
        one_update_collision((Entity_21a100 *)actor);
}

static inline void finish(Entity *e,Character *b)
{
    if(b->damage.health<=0.0f){
        enemy_set_action(e, 41);
        enemy_set_state(e, 26);
    } else {
        enemy_set_action(e, 32);
        enemy_set_state(e, 13);
        one_start_loop_sound_down((unsigned short *)e);
    }
}
void one_action_drop(Entity *e)
{
    Character *b=e->character;
    int frame;
    unsigned int duration; /* passed whole to the raw FPR transfer */
    float delta=3675.0f*frame_get_seconds();
    float height=140.0f;
    switch(e->action_step){
    case 0:
        one_play_animation((char *)e,0x1397,1);
        b->vertical_speed=0;
        e->action_step++;
        /* fall through */
    case 1:
        b->vertical_speed+=delta;
        frame=character_get_animation_frame(b);
        duration=character_get_animation_length(b);
        height=140.0f+60.0f*sh3_fpr_convert(sh3_fpr_bits(frame))/sh3_fpr_convert(sh3_fpr_bits(duration));
        one_apply_velocity((Entity_225440 *)e);
        e->action_step=2;
        if(one_is_touching_ground((unsigned char *)b)){
            b->vertical_speed=0;
            e->action_step=4;
        }
        break;
    case 2:
        b->vertical_speed+=delta;
        frame=character_get_animation_frame(b);
        duration=character_get_animation_length(b);
        height=140.0f+60.0f*sh3_fpr_convert(sh3_fpr_bits(frame))/sh3_fpr_convert(sh3_fpr_bits(duration));
        if(character_is_animation_finished(b)){
            height=200;
            e->action_step=3;
        }
        one_apply_velocity((Entity_225440 *)e);
        if(one_is_touching_ground((unsigned char *)b)){
            b->vertical_speed=0;
            e->action_step=4;
        }
        break;
    case 3:
        height=200;
        b->vertical_speed+=delta;
        one_apply_velocity((Entity_225440 *)e);
        if(one_is_touching_ground((unsigned char *)b)){
            b->vertical_speed=0;
            finish(e,b);
        }
        break;
    case 4:
        frame=character_get_animation_frame(b);
        duration=character_get_animation_length(b);
        height=140.0f+60.0f*sh3_fpr_convert(sh3_fpr_bits(frame))/sh3_fpr_convert(sh3_fpr_bits(duration));
        b->speed=0;
        if(character_is_animation_finished(b)){
            height=200;
            finish(e,b);
        }
        one_apply_velocity((Entity_225440 *)e);
        break;
    }
    one_update_height(e);
    one_update_collision_airborne((Entity_21a100 *)e, height);
}

void one_action_drop_repeat(Entity *e)
{
    Character *b=e->character;
    int frame;
    unsigned int duration; /* passed whole to the raw FPR transfer */
    float delta=3675.0f*frame_get_seconds();
    float height=140.0f;
    switch(e->action_step){
    case 0:
        one_play_animation((char *)e,0x1397,0);
        e->action_step++;
        /* fall through */
    case 1:
        b->vertical_speed+=delta;
        character_set_animation_speed(b, 512);
        frame=character_get_animation_frame(b);
        duration=character_get_animation_length(b);
        height=140.0f+60.0f*sh3_fpr_convert(sh3_fpr_bits(frame))/sh3_fpr_convert(sh3_fpr_bits(duration));
        one_apply_velocity((Entity_225440 *)e);
        e->action_step=2;
        if(one_is_touching_ground((unsigned char *)b)){
            b->vertical_speed=0;
            e->action_step=4;
        }
        break;
    case 2:
        b->vertical_speed+=delta;
        character_set_animation_speed(b, 512);
        frame=character_get_animation_frame(b);
        duration=character_get_animation_length(b);
        height=140.0f+60.0f*sh3_fpr_convert(sh3_fpr_bits(frame))/sh3_fpr_convert(sh3_fpr_bits(duration));
        if(character_is_animation_finished(b)){
            height=200;
            e->action_step=3;
        }
        one_apply_velocity((Entity_225440 *)e);
        if(one_is_touching_ground((unsigned char *)b)){
            b->vertical_speed=0;
            e->action_step=4;
        }
        break;
    case 3:
        height=200;
        b->vertical_speed+=delta;
        character_set_animation_speed(b, 512);
        one_apply_velocity((Entity_225440 *)e);
        if(one_is_touching_ground((unsigned char *)b)){
            b->vertical_speed=0;
            finish(e,b);
        }
        break;
    case 4:
        character_set_animation_speed(b, 512);
        frame=character_get_animation_frame(b);
        duration=character_get_animation_length(b);
        height=140.0f+60.0f*sh3_fpr_convert(sh3_fpr_bits(frame))/sh3_fpr_convert(sh3_fpr_bits(duration));
        b->speed=0;
        if(character_is_animation_finished(b)){
            height=200;
            finish(e,b);
        }
        one_apply_velocity((Entity_225440 *)e);
        break;
    }
    one_update_height(e);
    one_update_collision_airborne((Entity_21a100 *)e, height);
}

void one_init(Object *object)
{
    extern void one_update_easy(void *);
    extern void one_update_normal(void *);
    extern void one_update_hard(void *);
    extern void one_update_variant9_easy(void *);
    extern void one_update_variant9_normal(void *);
    extern void one_update_variant9_hard(void *);
    extern void one_update_variant10(void *);
    extern void one_set_initial_pose(void *);
    extern void one_clear_alert(void *);
    extern void one_start_loop_sound_normal(void *);
    void *actor = object->character;
    switch (FIELD(actor, 0xc4, int)) {
    case 8:
        switch (game_data_get_action_level()) {
        case 0:
        case 1:
            enemy_set_update_callback(object, one_update_easy);
            F(actor, 0x19c) = F(actor, 0x1a0) = 600.0f + 60.0f * (math_random_float() - 0.5f);
            F(object, 0xa4) = 40.0f;
            F(object, 0xac) = 5.0f;
            F(object, 0xb0) = -1.0f;
            FIELD(object, 0xb4, int) = 4;
            F(object, 0xc4) = 0.0f;
            break;
        case 2:
            enemy_set_update_callback(object, one_update_normal);
            F(actor, 0x19c) = F(actor, 0x1a0) = 720.0f + 60.0f * (math_random_float() - 0.5f);
            F(object, 0xa4) = 80.0f;
            F(object, 0xac) = 10.0f;
            F(object, 0xb0) = 0.5f;
            FIELD(object, 0xb4, int) = 2;
            F(object, 0xc4) = 1.0f;
            break;
        case 3:
            enemy_set_update_callback(object, one_update_hard);
            F(actor, 0x19c) = F(actor, 0x1a0) = 840.0f + 60.0f * (math_random_float() - 0.5f);
            F(object, 0xa4) = 100.0f;
            F(object, 0xac) = 15.0f;
            F(object, 0xb0) = 1.0f;
            FIELD(object, 0xb4, int) = 3;
            F(object, 0xc4) = 5.0f;
            break;
        default:
            enemy_set_update_callback(object, one_update_hard);
            F(actor, 0x19c) = F(actor, 0x1a0) = 840.0f + 60.0f * (math_random_float() - 0.5f);
            F(object, 0xa4) = 100.0f;
            F(object, 0xac) = 15.0f;
            F(object, 0xb0) = 1.0f;
            FIELD(object, 0xb4, int) = 3;
            F(object, 0xc4) = 5.0f;
            break;
        }
        enemy_set_action(object, 1);
        F(object, 0x150) = 10.0f;
        F(object, 0xa0) = 0;
        F(object, 0xa8) = 0;
        character_set_update_callback(actor, one_set_initial_pose);
        one_clear_alert(object);
        F(object, 0x88) = 30.0f;
        F(object, 0x8c) = 5000.0f;
        F(object, 0xb8) = 0;
        F(object, 0xc0) = 0;
        H(object, 0x98) = 0;
        one_start_loop_sound_normal(object);
        break;
    case 9:
        switch (game_data_get_action_level()) {
        case 0:
        case 1:
            enemy_set_update_callback(object, one_update_variant9_easy);
            F(actor, 0x19c) = F(actor, 0x1a0) = 600.0f + 60.0f * (math_random_float() - 0.5f);
            F(object, 0xa4) = 40.0f;
            F(object, 0xac) = 5.0f;
            F(object, 0xb0) = -1.0f;
            FIELD(object, 0xb4, int) = 4;
            F(object, 0xc4) = 0.0f;
            break;
        case 2:
            enemy_set_update_callback(object, one_update_variant9_normal);
            F(actor, 0x19c) = F(actor, 0x1a0) = 720.0f + 60.0f * (math_random_float() - 0.5f);
            F(object, 0xa4) = 80.0f;
            F(object, 0xac) = 10.0f;
            F(object, 0xb0) = 0.5f;
            FIELD(object, 0xb4, int) = 2;
            F(object, 0xc4) = 1.0f;
            break;
        case 3:
            enemy_set_update_callback(object, one_update_variant9_hard);
            F(actor, 0x19c) = F(actor, 0x1a0) = 840.0f + 60.0f * (math_random_float() - 0.5f);
            F(object, 0xa4) = 100.0f;
            F(object, 0xac) = 15.0f;
            F(object, 0xb0) = 1.0f;
            FIELD(object, 0xb4, int) = 3;
            F(object, 0xc4) = 5.0f;
            break;
        default:
            enemy_set_update_callback(object, one_update_variant9_hard);
            F(actor, 0x19c) = F(actor, 0x1a0) = 840.0f + 60.0f * (math_random_float() - 0.5f);
            F(object, 0xa4) = 100.0f;
            F(object, 0xac) = 15.0f;
            F(object, 0xb0) = 1.0f;
            FIELD(object, 0xb4, int) = 3;
            F(object, 0xc4) = 5.0f;
            break;
        }
        enemy_set_action(object, 1);
        F(object, 0x150) = 10.0f;
        F(object, 0xa0) = 0;
        F(object, 0xa8) = 0;
        character_set_update_callback(object->character, one_set_initial_pose);
        one_clear_alert(object);
        F(object, 0x88) = 20.0f;
        F(object, 0x8c) = 25000.0f;
        F(object, 0xb8) = 0;
        F(object, 0xc0) = 0;
        H(object, 0x98) = 0;
        one_start_loop_sound_normal(object);
        break;
    case 10:
        switch (game_data_get_action_level()) {
        case 0:
        case 1:
            enemy_set_update_callback(object, one_update_variant10);
            F(actor, 0x19c) = F(actor, 0x1a0) = 600.0f + 60.0f * (math_random_float() - 0.5f);
            F(object, 0xa4) = 40.0f;
            F(object, 0xac) = 5.0f;
            F(object, 0xb0) = -1.0f;
            F(object, 0xc4) = 0.0f;
            break;
        case 2:
            enemy_set_update_callback(object, one_update_variant10);
            F(actor, 0x19c) = F(actor, 0x1a0) = 720.0f + 60.0f * (math_random_float() - 0.5f);
            F(object, 0xa4) = 80.0f;
            F(object, 0xac) = 10.0f;
            F(object, 0xb0) = 0.5f;
            F(object, 0xc4) = 1.0f;
            break;
        case 3:
            enemy_set_update_callback(object, one_update_variant10);
            F(actor, 0x19c) = F(actor, 0x1a0) = 840.0f + 60.0f * (math_random_float() - 0.5f);
            F(object, 0xa4) = 100.0f;
            F(object, 0xac) = 15.0f;
            F(object, 0xb0) = 1.0f;
            F(object, 0xc4) = 5.0f;
            break;
        default:
            enemy_set_update_callback(object, one_update_variant10);
            F(actor, 0x19c) = F(actor, 0x1a0) = 840.0f + 60.0f * (math_random_float() - 0.5f);
            F(object, 0xa4) = 100.0f;
            F(object, 0xac) = 15.0f;
            F(object, 0xb0) = 1.0f;
            F(object, 0xc4) = 5.0f;
            break;
        }
        enemy_set_action(object, 1);
        F(object, 0x150) = 10.0f;
        F(object, 0xa0) = 0;
        F(object, 0xa8) = 0;
        character_set_update_callback(object->character, one_set_initial_pose);
        one_clear_alert(object);
        F(object, 0x88) = 30.0f;
        F(object, 0x8c) = 5000.0f;
        FIELD(object, 0xb4, int) = 3;
        F(object, 0xb8) = 0;
        F(object, 0xc0) = 0;
        H(object, 0x98) = 0;
        one_start_loop_sound_normal(object);
        break;
    default:
        switch (game_data_get_action_level()) {
        case 0:
        case 1:
            enemy_set_update_callback(object, one_update_easy);
            F(actor, 0x19c) = F(actor, 0x1a0) = 600.0f + 60.0f * (math_random_float() - 0.5f);
            F(object, 0xa4) = 40.0f;
            F(object, 0xac) = 5.0f;
            F(object, 0xb0) = -1.0f;
            FIELD(object, 0xb4, int) = 4;
            F(object, 0xc4) = 0.0f;
            break;
        case 2:
            enemy_set_update_callback(object, one_update_normal);
            F(actor, 0x19c) = F(actor, 0x1a0) = 720.0f + 60.0f * (math_random_float() - 0.5f);
            F(object, 0xa4) = 80.0f;
            F(object, 0xac) = 10.0f;
            F(object, 0xb0) = 0.5f;
            FIELD(object, 0xb4, int) = 2;
            F(object, 0xc4) = 1.0f;
            break;
        case 3:
            enemy_set_update_callback(object, one_update_hard);
            F(actor, 0x19c) = F(actor, 0x1a0) = 840.0f + 60.0f * (math_random_float() - 0.5f);
            F(object, 0xa4) = 100.0f;
            F(object, 0xac) = 15.0f;
            F(object, 0xb0) = 1.0f;
            FIELD(object, 0xb4, int) = 3;
            F(object, 0xc4) = 5.0f;
            break;
        default:
            enemy_set_update_callback(object, one_update_hard);
            F(actor, 0x19c) = F(actor, 0x1a0) = 840.0f + 60.0f * (math_random_float() - 0.5f);
            F(object, 0xa4) = 100.0f;
            F(object, 0xac) = 15.0f;
            F(object, 0xb0) = 1.0f;
            FIELD(object, 0xb4, int) = 3;
            F(object, 0xc4) = 5.0f;
            break;
        }
        enemy_set_action(object, 1);
        F(object, 0x150) = 10.0f;
        F(object, 0xa0) = 0;
        F(object, 0xa8) = 0;
        character_set_update_callback(actor, one_set_initial_pose);
        one_clear_alert(object);
        F(object, 0x88) = 30.0f;
        F(object, 0x8c) = 5000.0f;
        F(object, 0xb8) = 0;
        F(object, 0xc0) = 0;
        H(object, 0x98) = 0;
        one_start_loop_sound_normal(object);
        break;
    }
    F(actor, 0x104) = 0;
    F(actor, 0x110) = F(actor, 0x34);
}

void one_restore_dead_state(unsigned char *arg0)
{
    unsigned char *iVar1;
    int lVar2;
    unsigned char *iVar3;

    float threshold;
    iVar3 = arg0;
    iVar1 = *(unsigned char **)(iVar3 + 4);
    if (*(float *)(iVar1 + 0x19c) <= (threshold = 0.0f)) {
        lVar2 = one_get_dead_pose_index(*(unsigned short *)(iVar1 + 0x10));
        if (lVar2 == 0) {
            enemy_set_action(arg0, 0x30);
            *(int *)(iVar3 + 0x150) = 0;
            enemy_set_flags(iVar1, 2);
            enemy_set_state(arg0, 0x20);
            *(unsigned short *)(iVar3 + 0x94) = 0xd;
            *(unsigned short *)(iVar3 + 0x96) = 1;
        }
        else {
            lVar2 = one_get_dead_pose_index(*(unsigned short *)(iVar1 + 0x10));
            if (lVar2 == 1) {
                enemy_set_action(arg0, 0x30);
                *(int *)(iVar3 + 0x150) = 0;
                enemy_set_flags(iVar1, 2);
                enemy_set_state(arg0, 0x21);
                *(unsigned short *)(iVar3 + 0x94) = 0xd;
                *(unsigned short *)(iVar3 + 0x96) = 1;
            }
            else {
                enemy_set_action(arg0, 0x30);
                *(int *)(iVar3 + 0x150) = 0;
                enemy_set_flags(iVar1, 2);
                enemy_set_state(arg0, 0x22);
                *(unsigned short *)(iVar3 + 0x94) = 0xd;
                *(unsigned short *)(iVar3 + 0x96) = 1;
            }
        }
    }
}

/* SH3_RODATA 0x003c3f00 */
/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */

int one_get_dead_pose_index(int arg0)
{
    int iVar1;

    switch(arg0) {
    case 0x1393:
    case 0x1395:
    case 0x1397:
    case 0x1398:
    case 0x139b:
    case 0x139e:
    case 0x13a5:
    case 0x13aa:
        iVar1 = 0;
        break;
    case 0x1396:
    case 0x1399:
    case 0x139c:
    case 0x139f:
    case 0x13ab:
        iVar1 = 1;
        break;
    case 0x1394:
    case 0x139a:
    case 0x139d:
    case 0x13a0:
    case 0x13ac:
        iVar1 = 2;
        break;
    default:
        iVar1 = 0;
    }
    return iVar1;
}

/* Case labels inferred from a comparison chain. Types and field names provisional. */

void one_restart_loop_sound_on_activate(unsigned char * object0)
{
    unsigned short value0;

    value0 = *(unsigned short *)(object0 + 0x94);
    switch (value0) {
    case 2:
        *(short *)(object0 + 0x94) = 1;
        break;
    case 4:
        *(short *)(object0 + 0x94) = 3;
        break;
    case 6:
        *(short *)(object0 + 0x94) = 5;
        break;
    case 8:
        *(short *)(object0 + 0x94) = 7;
        break;
    case 10:
        *(short *)(object0 + 0x94) = 9;
        break;
    case 12:
        *(short *)(object0 + 0x94) = 11;
        break;
    }
}

void one_stop_loop_sound_on_deactivate(Object2 *p)
{
    switch (p->loop_sound_state) {
    case 2: sound_se_stop(0x4272, p->loop_sound_handle); break;
    case 4: sound_se_stop(0x4273, p->loop_sound_handle); break;
    case 6: sound_se_stop(0x4275, p->loop_sound_handle); break;
    case 8: sound_se_stop(0x4278, p->loop_sound_handle); break;
    case 10: sound_se_stop(0x427a, p->loop_sound_handle); break;
    case 12: sound_se_stop(0x427a, p->loop_sound_handle); break;
    }
}

void one_get_attack_ray(Vector *origin, Vector *direction, const Object_216c00 *object, int unused4)
{
    Vector start, endpoint, delta;
    Matrix objectMatrix, jointMatrix;
    Vector offset = one_attack_ray_end_offset;
    const JointView *joint;

    sh3_copy_matrix4(&objectMatrix, &object->world_matrix);
    joint = object->first_joint->next->next->joint;
    sh3_copy_matrix4(&jointMatrix, &joint->transform);
    sh3_copy_quad(&start, &joint->transform.row[3]);
    jointMatrix.row[3].v[3] = 1.0f;
    jointMatrix.row[3].v[2] = 0.0f;
    jointMatrix.row[3].v[1] = 0.0f;
    jointMatrix.row[3].v[0] = 0.0f;
    sceVu0ApplyMatrix(&start, &objectMatrix, &start);
    sh3_copy_quad(origin, &start);

    sceVu0ApplyMatrix(&endpoint, &jointMatrix, &offset);
    endpoint.v[0] += joint->transform.row[3].v[0];
    endpoint.v[1] += joint->transform.row[3].v[1];
    endpoint.v[2] += joint->transform.row[3].v[2];
    endpoint.v[3] = joint->transform.row[3].v[3];
    sceVu0ApplyMatrix(&endpoint, &objectMatrix, &endpoint);
    sh3_vec_direction(&start, &endpoint, &delta);
    sh3_vu_normalize3(direction, &delta);
}

void one_set_initial_pose(struct Obj216 *a0) {
    const void *animation;
    switch (a0->update_step) {
    case 0:
        if (a0->status_flags & 0x2000) {
            if (a0->health <= 0.0f) {
                if (one_get_dead_pose_index(a0->pose_variant) == 0) {
                    animation = one_first_dead_pose_clip;
                    character_start_animation(a0, 0, 0, animation, character_get_animation_data(a0));
                    character_set_animation_frame(a0, 0x22);
                } else if (one_get_dead_pose_index(a0->pose_variant) == 1) {
                    animation = one_second_dead_pose_clip;
                    character_start_animation(a0, 0, 0, animation, character_get_animation_data(a0));
                    character_set_animation_frame(a0, 0x1d);
                } else {
                    animation = one_third_dead_pose_clip;
                    character_start_animation(a0, 0, 0, animation, character_get_animation_data(a0));
                    character_set_animation_frame(a0, 0x1d);
                }
            } else {
                animation = enemy_animation_table_alt;
                character_start_animation(a0, 0, 0, animation, character_get_animation_data(a0));
            }
            a0->update_step++;
        }
        break;
    case 1:
        break;
    }
}

void one_update_easy(Object_216ee0 *object)
{
    extern void one_update_sense_scale(Object_216ee0 *object);
    extern void one_update_timers(Object_216ee0 *object);
    extern void one_handle_damage(Object_216ee0 *object);
    extern void one_update_center_point(Inner *inner, float factor);
    enemy_save_previous_transform(object->character);
    one_update_sense_scale(object);
    one_update_timers(object);
    one_handle_damage(object);
    one_run_action_easy(object);
    one_update_center_point(object->character, 0.75f * object->body_height);
    one_update_loop_sound((Control_225740 *)object);
}

void one_update_normal(Object_216ee0 *object)
{
    extern void one_update_sense_scale(Object_216ee0 *object);
    extern void one_update_timers(Object_216ee0 *object);
    extern void one_handle_damage(Object_216ee0 *object);
    extern void one_update_center_point(Inner *inner, float factor);
    enemy_save_previous_transform(object->character);
    one_update_sense_scale(object);
    one_update_timers(object);
    one_handle_damage(object);
    one_run_action_normal(object);
    one_update_center_point(object->character, 0.75f * object->body_height);
    one_update_loop_sound((Control_225740 *)object);
}

void one_update_hard(Object_216ee0 *object)
{
    extern void one_update_sense_scale(Object_216ee0 *object);
    extern void one_update_timers(Object_216ee0 *object);
    extern void one_handle_damage(Object_216ee0 *object);
    extern void one_update_center_point(Inner *inner, float factor);
    enemy_save_previous_transform(object->character);
    one_update_sense_scale(object);
    one_update_timers(object);
    one_handle_damage(object);
    one_run_action_hard(object);
    one_update_center_point(object->character, 0.75f * object->body_height);
    one_update_loop_sound((Control_225740 *)object);
}

void one_update_variant9_easy(Object_216ee0 *object)
{
    extern void one_update_sense_scale(Object_216ee0 *object);
    extern void one_update_timers(Object_216ee0 *object);
    extern void one_handle_damage(Object_216ee0 *object);
    extern void one_update_center_point(Inner *inner, float factor);
    enemy_save_previous_transform(object->character);
    one_update_sense_scale(object);
    one_update_timers(object);
    one_handle_damage(object);
    one_run_action_variant9_easy(object);
    one_update_center_point(object->character, 0.75f * object->body_height);
    one_update_loop_sound((Control_225740 *)object);
}

void one_update_variant9_normal(Object_216ee0 *object)
{
    extern void one_update_sense_scale(Object_216ee0 *object);
    extern void one_update_timers(Object_216ee0 *object);
    extern void one_handle_damage(Object_216ee0 *object);
    extern void one_update_center_point(Inner *inner, float factor);
    enemy_save_previous_transform(object->character);
    one_update_sense_scale(object);
    one_update_timers(object);
    one_handle_damage(object);
    one_run_action_variant9_normal(object);
    one_update_center_point(object->character, 0.75f * object->body_height);
    one_update_loop_sound((Control_225740 *)object);
}

void one_update_variant9_hard(Object_216ee0 *object)
{
    extern void one_update_sense_scale(Object_216ee0 *object);
    extern void one_update_timers(Object_216ee0 *object);
    extern void one_handle_damage(Object_216ee0 *object);
    extern void one_update_center_point(Inner *inner, float factor);
    enemy_save_previous_transform(object->character);
    one_update_sense_scale(object);
    one_update_timers(object);
    one_handle_damage(object);
    one_run_action_variant9_hard(object);
    one_update_center_point(object->character, 0.75f * object->body_height);
    one_update_loop_sound((Control_225740 *)object);
}

void one_update_variant10(Object_216ee0 *object)
{
    extern void one_update_sense_scale(Object_216ee0 *object);
    extern void one_update_timers(Object_216ee0 *object);
    extern void one_handle_damage(Object_216ee0 *object);
    extern void one_update_center_point(Inner *inner, float factor);
    enemy_save_previous_transform(object->character);
    one_update_sense_scale(object);
    one_update_timers(object);
    one_handle_damage(object);
    one_run_action_variant10(object);
    one_update_center_point(object->character, 0.75f * object->body_height);
    one_update_loop_sound((Control_225740 *)object);
}

void one_update_sense_scale(char *p)
{
    float speed=enemy_get_sense_scale(*(void **)(p+4));
    *(float *)(p+0x80)=*(float *)(p+0x84)=speed;
    if(room_is_lit_or_flashlight_on()!=1){
        if(inventory_has_light()==1) *(float *)(p+0x80)*=0.5f;
        else *(float *)(p+0x80)*=0.25f;
    }
}

void one_update_timers(Obj *o) {
    float elapsed;
    if (o->f4->damage.health <= 0.0f) {
        return;
    }
    elapsed = frame_get_seconds();
    if (o->fA0 > elapsed) {
        o->fA0 -= elapsed;
    } else {
        o->fA0 = 0.0f;
    }
    if (o->f74 > 0.0f) {
        o->f74 -= frame_get_seconds();
    }
    if (o->fB8 > 0.0f) {
        o->fB8 -= frame_get_seconds();
    }
    if (o->fC0 > 0.0f) {
        o->fC0 -= frame_get_seconds();
    }
}

void one_update_alert(Actor4 *object)
{
    extern void one_lower_alert(Actor4 *object);
    if (object->alert_level == 2) {
        object->alert_timer += frame_get_seconds();
        if (!(object->alert_timer < 20.0f))
            one_lower_alert(object);
    } else if (object->alert_level == 1) {
        object->alert_timer += frame_get_seconds();
        if (!(object->alert_timer < 20.0f))
            one_clear_alert((State *)object);
    }
}

 void one_lower_alert(struct S *p) { p->state = 1; p->x = 0; }

#define true 1
#define false 0
void one_set_alert_hurt(u8 *a0) {
    *(u16 *)(a0 + 0x15e) = 2;
    *(u32 *)(a0 + 0x70) = 0;
}
#undef true
#undef false

/* SH3_RODATA 0x003c3f70 */
/* SH3_RODATA 0x003c3fa0 */
/* SH3_RODATA 0x003c3fd0 */
/* SH3_RODATA 0x003c4000 */
/* SH3_RODATA 0x003c4030 */
/* SH3_RODATA 0x003c4060 */
/* SH3_RODATA 0x003c4090 */
/* SH3_RODATA 0x003c40c0 */
/* SH3_RODATA 0x003c40f0 */
/* SH3_RODATA 0x003c4120 */
void one_handle_damage(Controller *ctrl)
{
    extern int one_is_holding_player(Controller *);
    extern int one_check_death(Controller *,unsigned short);
    extern void one_stop_movement(Character *,Vector *,float);
    extern void one_set_knockback(Character *,Vector *,float);
    extern void one_start_loop_sound_normal(Controller *);
    extern void one_release_shared_flags(Controller *);
    extern void one_set_alert_hurt(Controller *);
    extern int one_check_knockdown(Controller *);
    extern int one_check_stagger(Controller *);
    extern void one_apply_damage(Controller *);
    extern void one_pursue_after_hit(Controller *);
    Character *actor;
    Damage *hit;
    int type, result;
    float value;
    actor = ctrl->character;
    battle_collect_hits(actor);
    hit = &actor->damage;
    type = battle_attack_get_hit_type(hit->attack);
    if (one_is_holding_player(ctrl) && type != 0) type = 0;
    switch (ctrl->state) {
    case 0:
        switch (type) {
        case 1:
            one_apply_damage(ctrl);
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl, 0x14);
                enemy_set_state(ctrl, 0x15);
                one_stop_movement(actor,&hit->direction,hit->force);
            }
            else {
                result = one_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl, 0x14);
                    enemy_set_state(ctrl, 6);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    one_stop_movement(actor,&hit->direction,hit->force);
                    one_play_sound(0x4276,&actor->position,1.0f);
                    one_start_loop_sound_normal(ctrl);
                }
                else {
                    result = one_check_stagger(ctrl);
                    if (result != 0) {
                        enemy_set_action(ctrl, 0xd);
                        enemy_set_state(ctrl, 2);
                        one_stop_movement(actor,&hit->direction,hit->force);
                        one_play_sound(0x4276,&actor->position,1.0f);
                        one_start_loop_sound_normal(ctrl);
                    }
                    else {
                        one_pursue_after_hit(ctrl);
                        one_play_sound(0x4276,&actor->position,1.0f);
                        one_start_loop_sound_normal(ctrl);
                    }
                }
            }
            one_set_alert_hurt(ctrl);
            if (hit->attack == 0x25) {
                effect_request_hit_impact(hit,&hit->direction,0);
            }
            else if (hit->attack != 0x26) {
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            break;
        case 2:
            one_apply_damage(ctrl);
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl, 0x14);
                enemy_set_state(ctrl, 0x15);
                one_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = one_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl, 0x14);
                    enemy_set_state(ctrl, 7);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    one_stop_movement(actor,&hit->direction,hit->force);
                    one_play_sound(0x4276,&actor->position,1.0f);
                    one_start_loop_sound_normal(ctrl);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    result = one_check_stagger(ctrl);
                    if (result != 0) {
                        enemy_set_action(ctrl, 0xd);
                        enemy_set_state(ctrl, 3);
                        one_stop_movement(actor,&hit->direction,hit->force);
                        one_play_sound(0x4276,&actor->position,1.0f);
                        one_start_loop_sound_normal(ctrl);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                    else {
                        one_pursue_after_hit(ctrl);
                        if (ctrl->previous != type) {
                            one_play_sound(0x4276,&actor->position,1.0f);
                            effect_request_blood_hit(hit,&hit->direction,actor,0);
                        }
                        one_start_loop_sound_normal(ctrl);
                    }
                }
            }
            one_set_alert_hurt(ctrl);
            break;
        case 3:
            one_apply_damage(ctrl);
            value = math_vector_heading(&hit->direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_action(ctrl, 0x16);
                    enemy_set_state(ctrl, 0x17);
                }
                else {
                    enemy_set_action(ctrl, 0x17);
                    enemy_set_state(ctrl, 0x15);
                }
                if (hit->attack == 4) {
                    one_set_knockback(actor,&hit->direction,hit->force);
                }
                else {
                    one_stop_movement(actor,&hit->direction,hit->force);
                }
            }
            else {
                result = one_check_knockdown(ctrl);
                if (result != 0) {
                    value = cosf(value);
                    if (value <= 0.0f) {
                        enemy_set_action(ctrl, 0x16);
                    }
                    else {
                        enemy_set_action(ctrl, 0x17);
                    }
                    if (hit->attack == 4) {
                        enemy_set_state(ctrl, 8);
                        one_set_knockback(actor,&hit->direction,hit->force);
                    }
                    else {
                        enemy_set_state(ctrl, 6);
                        one_stop_movement(actor,&hit->direction,hit->force);
                    }
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    one_play_sound(0x4276,&actor->position,1.0f);
                    one_start_loop_sound_normal(ctrl);
                }
                else {
                    result = one_check_stagger(ctrl);
                    if (result != 0) {
                        value = cosf(value);
                        if (value <= 0.0f) {
                            enemy_set_action(ctrl, 0xf);
                        }
                        else {
                            enemy_set_action(ctrl, 0x10);
                        }
                        if (hit->attack == 4) {
                            enemy_set_state(ctrl, 4);
                            one_set_knockback(actor,&hit->direction,hit->force);
                        }
                        else {
                            enemy_set_state(ctrl, 2);
                            one_stop_movement(actor,&hit->direction,hit->force);
                        }
                        one_play_sound(0x4276,&actor->position,1.0f);
                        one_start_loop_sound_normal(ctrl);
                    }
                    else {
                        one_pursue_after_hit(ctrl);
                        one_play_sound(0x4276,&actor->position,1.0f);
                        one_start_loop_sound_normal(ctrl);
                    }
                }
            }
            one_set_alert_hurt(ctrl);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 4:
            one_apply_damage(ctrl);
            value = math_vector_heading(&hit->direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                if (value >= 0.0f) {
                    enemy_set_action(ctrl, 0x18);
                    enemy_set_state(ctrl, 0x16);
                }
                else {
                    enemy_set_action(ctrl, 0x19);
                    enemy_set_state(ctrl, 0x15);
                }
                one_stop_movement(actor,&hit->direction,hit->force);
            }
            else {
                result = one_check_knockdown(ctrl);
                if (result != 0) {
                    if (value >= 0.0f) {
                        enemy_set_action(ctrl, 0x18);
                    }
                    else {
                        enemy_set_action(ctrl, 0x19);
                    }
                    enemy_set_state(ctrl, 6);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    one_stop_movement(actor,&hit->direction,hit->force);
                    one_play_sound(0x4277,&actor->position,1.0f);
                    one_start_loop_sound_normal(ctrl);
                }
                else {
                    result = one_check_stagger(ctrl);
                    if (result != 0) {
                        if (value >= 0.0f) {
                            enemy_set_action(ctrl, 0x11);
                        }
                        else {
                            enemy_set_action(ctrl, 0x12);
                        }
                        enemy_set_state(ctrl, 2);
                        one_stop_movement(actor,&hit->direction,hit->force);
                        one_play_sound(0x4277,&actor->position,1.0f);
                        one_start_loop_sound_normal(ctrl);
                    }
                    else {
                        one_pursue_after_hit(ctrl);
                        one_play_sound(0x4277,&actor->position,1.0f);
                        one_start_loop_sound_normal(ctrl);
                    }
                }
            }
            one_set_alert_hurt(ctrl);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 5:
            one_apply_damage(ctrl);
            value = math_vector_heading(&hit->direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                if (value >= 0.0f) {
                    enemy_set_action(ctrl, 0x18);
                    enemy_set_state(ctrl, 0x16);
                }
                else {
                    enemy_set_action(ctrl, 0x19);
                    enemy_set_state(ctrl, 0x15);
                }
                one_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = one_check_knockdown(ctrl);
                if (result != 0) {
                    if (value >= 0.0f) {
                        enemy_set_action(ctrl, 0x18);
                    }
                    else {
                        enemy_set_action(ctrl, 0x19);
                    }
                    enemy_set_state(ctrl, 7);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    one_stop_movement(actor,&hit->direction,hit->force);
                    one_play_sound(0x4277,&actor->position,1.0f);
                    one_start_loop_sound_normal(ctrl);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    result = one_check_stagger(ctrl);
                    if (result != 0) {
                        if (value >= 0.0f) {
                            enemy_set_action(ctrl, 0x11);
                        }
                        else {
                            enemy_set_action(ctrl, 0x12);
                        }
                        enemy_set_state(ctrl, 3);
                        one_stop_movement(actor,&hit->direction,hit->force);
                        one_play_sound(0x4277,&actor->position,1.0f);
                        one_start_loop_sound_normal(ctrl);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                    else {
                        one_pursue_after_hit(ctrl);
                        if (ctrl->previous != type) {
                            one_play_sound(0x4277,&actor->position,1.0f);
                            effect_request_blood_hit(hit,&hit->direction,actor,0);
                        }
                        one_start_loop_sound_normal(ctrl);
                    }
                }
            }
            one_set_alert_hurt(ctrl);
            break;
        case 6:
            one_apply_damage(ctrl);
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl, 0x1a);
                enemy_set_state(ctrl, 0x15);
                one_stop_movement(actor,&hit->direction,hit->force);
            }
            else {
                result = one_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl, 0x1a);
                    enemy_set_state(ctrl, 6);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    one_stop_movement(actor,&hit->direction,hit->force);
                    one_play_sound(0x4277,&actor->position,1.0f);
                    one_start_loop_sound_normal(ctrl);
                }
                else {
                    result = one_check_stagger(ctrl);
                    if (result != 0) {
                        enemy_set_action(ctrl, 0x13);
                        enemy_set_state(ctrl, 2);
                        one_stop_movement(actor,&hit->direction,hit->force);
                        one_play_sound(0x4277,&actor->position,1.0f);
                        one_start_loop_sound_normal(ctrl);
                    }
                    else {
                        one_pursue_after_hit(ctrl);
                        one_play_sound(0x4277,&actor->position,1.0f);
                        one_start_loop_sound_normal(ctrl);
                    }
                }
            }
            one_set_alert_hurt(ctrl);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 7:
            one_apply_damage(ctrl);
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl, 0x1a);
                enemy_set_state(ctrl, 0x15);
                one_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = one_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl, 0x1a);
                    enemy_set_state(ctrl, 7);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    one_stop_movement(actor,&hit->direction,hit->force);
                    one_play_sound(0x4277,&actor->position,1.0f);
                    one_start_loop_sound_normal(ctrl);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    result = one_check_stagger(ctrl);
                    if (result != 0) {
                        enemy_set_action(ctrl, 0x13);
                        enemy_set_state(ctrl, 3);
                        one_stop_movement(actor,&hit->direction,hit->force);
                        one_play_sound(0x4277,&actor->position,1.0f);
                        one_start_loop_sound_normal(ctrl);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                    else {
                        one_pursue_after_hit(ctrl);
                        if (ctrl->previous != type) {
                            one_play_sound(0x4277,&actor->position,1.0f);
                            effect_request_blood_hit(hit,&hit->direction,actor,0);
                        }
                        one_start_loop_sound_normal(ctrl);
                    }
                }
            }
            one_set_alert_hurt(ctrl);
            break;
        case 8:
            one_apply_damage(ctrl);
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl, 0x14);
                enemy_set_state(ctrl, 0x18);
                one_stop_movement(actor,&hit->direction,hit->force);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            else {
                result = one_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl, 0x14);
                    enemy_set_state(ctrl, 9);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    one_stop_movement(actor,&hit->direction,hit->force);
                    one_play_sound(0x4276,&actor->position,1.0f);
                    one_start_loop_sound_normal(ctrl);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
                else {
                    result = one_check_stagger(ctrl);
                    if (result != 0) {
                        enemy_set_action(ctrl, 0xd);
                        enemy_set_state(ctrl, 5);
                        one_stop_movement(actor,&hit->direction,hit->force);
                        one_play_sound(0x4276,&actor->position,1.0f);
                        one_start_loop_sound_normal(ctrl);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                    else {
                        one_pursue_after_hit(ctrl);
                        if (ctrl->previous != type) {
                            one_play_sound(0x4276,&actor->position,1.0f);
                            effect_request_blood_hit(hit,&hit->direction,actor,0);
                        }
                        one_start_loop_sound_normal(ctrl);
                    }
                }
            }
            one_set_alert_hurt(ctrl);
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
        }
        break;
    case 3:
        switch (type) {
        case 2:
            hit->health -= hit->amount;
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl, 0x14);
                enemy_set_state(ctrl, 0x15);
            }
            break;
        case 5:
            hit->health -= hit->amount;
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                value = math_vector_heading(&hit->direction);
                value = math_wrap_angle(value - actor->rotation.v[1]);
                if (value >= 0.0f) {
                    enemy_set_action(ctrl, 0x18);
                    enemy_set_state(ctrl, 0x16);
                }
                else {
                    enemy_set_action(ctrl, 0x19);
                    enemy_set_state(ctrl, 0x15);
                }
            }
            break;
        case 7:
            hit->health -= hit->amount;
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl, 0x1a);
                enemy_set_state(ctrl, 0x15);
            }
            break;
        }
        break;
    case 4:
        if (hit->attack == 4) {
            hit->health -= hit->amount;
            ctrl->knockdown_damage += hit->force;
            value = math_vector_heading(&hit->direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_action(ctrl, 0x16);
                    enemy_set_state(ctrl, 0x17);
                }
                else {
                    enemy_set_action(ctrl, 0x17);
                    enemy_set_state(ctrl, 0x15);
                }
            }
            else {
                result = one_check_knockdown(ctrl);
                if (result != 0) {
                    value = cosf(value);
                    if (value <= 0.0f) {
                        enemy_set_action(ctrl, 0x16);
                    }
                    else {
                        enemy_set_action(ctrl, 0x17);
                    }
                    enemy_set_state(ctrl, 8);
                }
            }
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 5:
        if (type == 8) {
            one_apply_damage(ctrl);
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl, 0x15);
                enemy_set_state(ctrl, 0x18);
            }
            else {
                result = one_check_knockdown(ctrl);
                if (result != 0) {
                    enemy_set_action(ctrl, 0x15);
                    enemy_set_state(ctrl, 9);
                    value = enemy_get_down_time(actor,30.0f);
                    ctrl->down_timer = value;
                    one_play_sound(0x4276,&actor->position,1.0f);
                }
                else {
                    if (ctrl->count >= 3) {
                        ctrl->count = 0;
                        enemy_set_action(ctrl, 0xe);
                        one_play_sound(0x4276,&actor->position,1.0f);
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                    one_set_alert_hurt(ctrl);
                    player_get_position(&ctrl->target_position);
                }
            }
            one_stop_movement(actor,&hit->direction,hit->force);
        }
        break;
    case 7:
        switch (type) {
        case 2:
        case 5:
        case 7:
            hit->health -= hit->amount;
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                if (ctrl->action == 0x11) {
                    enemy_set_state(ctrl, 0x16);
                }
                else {
                    enemy_set_state(ctrl, 0x15);
                }
            }
            break;
        }
        break;
    case 8:
        if (hit->attack == 4) {
            hit->health -= hit->amount;
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                if (ctrl->action == 0x16) {
                    enemy_set_state(ctrl, 0x17);
                }
                else {
                    enemy_set_state(ctrl, 0x15);
                }
            }
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 9:
        if (type == 8) {
            one_release_shared_flags(ctrl);
            hit->health -= hit->amount;
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl, 0x18);
            }
            one_set_alert_hurt(ctrl);
            player_get_position(&ctrl->target_position);
            one_stop_movement(actor,&hit->direction,hit->force);
        }
        break;
    case 1:
        switch (type) {
        case 1:
        case 3:
        case 4:
        case 6:
            one_release_shared_flags(ctrl);
            hit->health -= hit->amount;
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl, 0x1b);
                enemy_set_state(ctrl, 0x15);
                if (hit->attack == 4) {
                    one_set_knockback(actor,&hit->direction,hit->force);
                }
                else {
                    one_stop_movement(actor,&hit->direction,hit->force);
                }
            }
            else {
                enemy_set_action(ctrl, 0x1b);
                if (hit->attack == 4) {
                    enemy_set_state(ctrl, 8);
                    one_set_knockback(actor,&hit->direction,hit->force);
                }
                else {
                    enemy_set_state(ctrl, 10);
                    one_stop_movement(actor,&hit->direction,hit->force);
                }
                value = enemy_get_down_time(actor,30.0f);
                ctrl->down_timer = value;
                one_play_sound(0x4276,&actor->position,1.0f);
                one_start_loop_sound_normal(ctrl);
            }
            ctrl->knockdown_damage = 0.0f;
            ctrl->stagger_damage = 0.0f;
            one_set_alert_hurt(ctrl);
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
            one_release_shared_flags(ctrl);
            hit->health -= hit->amount;
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl, 0x1b);
                enemy_set_state(ctrl, 0x15);
                ctrl->knockdown_damage = 0.0f;
            }
            else {
                enemy_set_action(ctrl, 0x1b);
                enemy_set_state(ctrl, 0xb);
                value = enemy_get_down_time(actor,30.0f);
                ctrl->down_timer = value;
                one_play_sound(0x4276,&actor->position,1.0f);
                one_start_loop_sound_normal(ctrl);
                ctrl->knockdown_damage = 0.0f;
            }
            ctrl->stagger_damage = 0.0f;
            one_set_alert_hurt(ctrl);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            one_stop_movement(actor,&hit->direction,hit->force);
            break;
        case 8:
            one_release_shared_flags(ctrl);
            hit->health -= hit->amount;
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_action(ctrl, 0x1b);
                enemy_set_state(ctrl, 0x19);
            }
            else {
                enemy_set_action(ctrl, 0x1b);
                enemy_set_state(ctrl, 0xc);
                value = enemy_get_down_time(actor,30.0f);
                ctrl->down_timer = value;
                one_play_sound(0x4276,&actor->position,1.0f);
                one_start_loop_sound_normal(ctrl);
            }
            one_set_alert_hurt(ctrl);
            player_get_position(&ctrl->target_position);
            ctrl->knockdown_damage = 0.0f;
            ctrl->stagger_damage = 0.0f;
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            one_stop_movement(actor,&hit->direction,hit->force);
        }
        break;
    case 0xb:
        switch (type) {
        case 2:
        case 5:
        case 7:
            hit->health -= hit->amount;
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl, 0x15);
            }
            break;
        }
        break;
    case 0xc:
        if (type == 8) {
            one_release_shared_flags(ctrl);
            hit->health -= hit->amount;
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl, 0x19);
            }
            ctrl->knockdown_damage = 0.0f;
            ctrl->stagger_damage = 0.0f;
            one_stop_movement(actor,&hit->direction,hit->force);
        }
        break;
    case 0xd:
        switch (type) {
        case 1:
        case 3:
        case 4:
        case 6:
        case 9:
            one_release_shared_flags(ctrl);
            hit->health -= hit->amount;
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl, 0x15);
            }
            else {
                if (hit->attack == 4) {
                    enemy_set_state(ctrl, 0x13);
                }
                else {
                    enemy_set_state(ctrl, 2);
                }
                one_play_sound(0x4277,&actor->position,1.0f);
            }
            enemy_set_action(ctrl, 0x23);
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
            one_release_shared_flags(ctrl);
            hit->health -= hit->amount;
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl, 0x15);
            }
            else {
                enemy_set_state(ctrl, 3);
                one_play_sound(0x4277,&actor->position,1.0f);
            }
            enemy_set_action(ctrl, 0x23);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 8:
            one_release_shared_flags(ctrl);
            hit->health -= hit->amount;
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl, 0x1b);
            }
            else {
                enemy_set_state(ctrl, 0xe);
                one_play_sound(0x4276,&actor->position,1.0f);
            }
            enemy_set_action(ctrl, 0x23);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 0xe:
        if (type == 8) {
            one_release_shared_flags(ctrl);
            hit->health -= hit->amount;
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl, 0x1b);
            }
            else {
                if (ctrl->count >= 3) {
                    ctrl->count = 0;
                    enemy_set_action(ctrl, 0x24);
                    one_play_sound(0x4276,&actor->position,1.0f);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
            }
        }
        break;
    case 0xf:
        switch (type) {
        case 1:
        case 3:
        case 4:
        case 6:
        case 9:
            one_release_shared_flags(ctrl);
            hit->health -= hit->amount;
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl, 0x16);
            }
            else {
                if (hit->attack == 4) {
                    enemy_set_state(ctrl, 0x13);
                }
                else {
                    enemy_set_state(ctrl, 2);
                }
                one_play_sound(0x4277,&actor->position,1.0f);
            }
            enemy_set_action(ctrl, 0x25);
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
            one_release_shared_flags(ctrl);
            hit->health -= hit->amount;
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl, 0x16);
            }
            else {
                enemy_set_state(ctrl, 3);
                one_play_sound(0x4277,&actor->position,1.0f);
            }
            enemy_set_action(ctrl, 0x25);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 8:
            one_release_shared_flags(ctrl);
            hit->health -= hit->amount;
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl, 0x1d);
            }
            else {
                enemy_set_state(ctrl, 0x10);
            }
            enemy_set_action(ctrl, 0x25);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 0x10:
        if (type == 8) {
            one_release_shared_flags(ctrl);
            hit->health -= hit->amount;
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl, 0x1d);
            }
            else {
                if (ctrl->count >= 3) {
                    ctrl->count = 0;
                    enemy_set_action(ctrl, 0x26);
                    one_play_sound(0x4276,&actor->position,1.0f);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
            }
        }
        break;
    case 0x11:
        switch (type) {
        case 1:
        case 3:
        case 4:
        case 6:
        case 9:
            one_release_shared_flags(ctrl);
            hit->health -= hit->amount;
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl, 0x17);
            }
            else {
                if (hit->attack == 4) {
                    enemy_set_state(ctrl, 0x13);
                }
                else {
                    enemy_set_state(ctrl, 2);
                }
                one_play_sound(0x4277,&actor->position,1.0f);
            }
            enemy_set_action(ctrl, 0x27);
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
            one_release_shared_flags(ctrl);
            hit->health -= hit->amount;
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl, 0x17);
            }
            else {
                enemy_set_state(ctrl, 3);
                one_play_sound(0x4277,&actor->position,1.0f);
            }
            enemy_set_action(ctrl, 0x27);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 8:
            one_release_shared_flags(ctrl);
            hit->health -= hit->amount;
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl, 0x1f);
            }
            else {
                enemy_set_state(ctrl, 0x12);
                one_play_sound(0x4276,&actor->position,1.0f);
            }
            enemy_set_action(ctrl, 0x25);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 0x12:
        if (type == 8) {
            one_release_shared_flags(ctrl);
            hit->health -= hit->amount;
            ctrl->count++;
            if (0x1e < ctrl->count) {
                ctrl->count = 0x1e;
            }
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                enemy_set_state(ctrl, 0x1f);
            }
            else {
                if (ctrl->count >= 3) {
                    ctrl->count = 0;
                    enemy_set_action(ctrl, 0x28);
                    one_play_sound(0x4276,&actor->position,1.0f);
                    effect_request_blood_hit(hit,&hit->direction,actor,0);
                }
            }
        }
        break;
    case 0x13:
        if (hit->attack == 4) {
            hit->health -= hit->amount;
            result = one_check_death(ctrl,hit->attack);
            if (result != 0) {
                if (ctrl->action == 0x25) {
                    enemy_set_state(ctrl, 0x16);
                }
                else if (ctrl->action == 0x27) {
                    enemy_set_state(ctrl, 0x17);
                }
                else {
                    enemy_set_state(ctrl, 0x15);
                }
            }
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 0x14:
        switch (type) {
        case 1:
        case 3:
        case 8:
            hit->health -= hit->amount;
            if (hit->health <= 1.0f) {
                hit->health = 1.0f;
            }
            one_play_sound(0x4276,&actor->position,1.0f);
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
            if (hit->health <= 1.0f) {
                hit->health = 1.0f;
            }
            if (ctrl->previous != type) {
                one_play_sound(0x4277,&actor->position,1.0f);
                player_get_position(&ctrl->target_position);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            break;
        case 4:
        case 6:
        case 9:
            hit->health -= hit->amount;
            if (hit->health <= 1.0f) {
                hit->health = 1.0f;
            }
            one_play_sound(0x4277,&actor->position,1.0f);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 0x1a:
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
            if (ctrl->dying_seconds > value) {
                one_release_shared_flags(ctrl);
                enemy_set_action(ctrl, 0x2a);
                enemy_set_state(ctrl, 0x15);
                if (hit->attack == 0x25) {
                    effect_request_hit_impact(hit,&hit->direction,0);
                }
                else {
                    if (hit->attack != 0x26) {
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                }
                ctrl->dying_seconds *= 0.5f;
            }
            break;
        case 8:
            value = frame_get_seconds();
            if (ctrl->dying_seconds > value) {
                one_release_shared_flags(ctrl);
                ctrl->count++;
                if (0x1e < ctrl->count) {
                    ctrl->count = 0x1e;
                }
                enemy_set_action(ctrl, 0x2a);
                enemy_set_state(ctrl, 0x1b);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
                ctrl->dying_seconds *= 0.5f;
            }
        }
        break;
    case 0x1b:
        if ((type == 8) && (value = frame_get_seconds(), ctrl->dying_seconds > value)) {
            one_release_shared_flags(ctrl);
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl, 0x2b);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
                ctrl->dying_seconds *= 0.5f;
            }
        }
        break;
    case 0x1c:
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
            if (ctrl->dying_seconds > value) {
                one_release_shared_flags(ctrl);
                enemy_set_action(ctrl, 0x2c);
                enemy_set_state(ctrl, 0x16);
                if (hit->attack == 0x25) {
                    effect_request_hit_impact(hit,&hit->direction,0);
                }
                else {
                    if (hit->attack != 0x26) {
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                }
                ctrl->dying_seconds *= 0.5f;
            }
            break;
        case 8:
            value = frame_get_seconds();
            if (ctrl->dying_seconds > value) {
                one_release_shared_flags(ctrl);
                ctrl->count++;
                if (0x1e < ctrl->count) {
                    ctrl->count = 0x1e;
                }
                enemy_set_action(ctrl, 0x2c);
                enemy_set_state(ctrl, 0x1d);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
                ctrl->dying_seconds *= 0.5f;
            }
        }
        break;
    case 0x1d:
        if ((type == 8) && (value = frame_get_seconds(), ctrl->dying_seconds > value)) {
            one_release_shared_flags(ctrl);
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl, 0x2d);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
                ctrl->dying_seconds *= 0.5f;
            }
        }
        break;
    case 0x1e:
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
            if (ctrl->dying_seconds > value) {
                one_release_shared_flags(ctrl);
                enemy_set_action(ctrl, 0x2e);
                enemy_set_state(ctrl, 0x17);
                if (hit->attack == 0x25) {
                    effect_request_hit_impact(hit,&hit->direction,0);
                }
                else {
                    if (hit->attack != 0x26) {
                        effect_request_blood_hit(hit,&hit->direction,actor,0);
                    }
                }
                ctrl->dying_seconds *= 0.5f;
            }
            break;
        case 8:
            value = frame_get_seconds();
            if (ctrl->dying_seconds > value) {
                one_release_shared_flags(ctrl);
                ctrl->count++;
                if (0x1e < ctrl->count) {
                    ctrl->count = 0x1e;
                }
                enemy_set_action(ctrl, 0x2e);
                enemy_set_state(ctrl, 0x1f);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
                ctrl->dying_seconds *= 0.5f;
            }
        }
        break;
    case 0x1f:
        if ((type == 8) && (value = frame_get_seconds(), ctrl->dying_seconds > value)) {
            one_release_shared_flags(ctrl);
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl, 0x2f);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
                ctrl->dying_seconds *= 0.5f;
            }
        }
        break;
    case 2:
    case 6:
    case 0xa:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
        break;
    }
    ctrl->previous = type;
    enemy_clear_hit_result(hit);
}

int one_is_holding_player(Entity *p)
{
    int ready;
    if(p->action==10 && enemy_test_shared_flags(0x20) && enemy_test_shared_flags(0x80)) ready=1;
    else ready=0;
    return ready;
}

void one_apply_damage(Obj_219dc0 *a0) {
    extern void one_release_shared_flags(Obj_219dc0 *);
    Sub2 *s = &a0->character->f150;
    one_release_shared_flags(a0);
    s->health -= s->damage_amount;
    a0->knockdown_damage += s->hit_force;
    a0->stagger_damage += s->hit_force;
    player_get_position(a0->f10);
    a0->bait_ignore_timer = a0->bait_ignore_time;
}

int one_check_death(Object2 *entity, unsigned short id)
{
    extern void one_stop_loop_sound(Object2 *);
    int result;
    Animation *animation = entity->character;
    Status *status = &animation->status;

    if (status->health <= 0.0f) {
        status->health = -1.0f;
        if (entity->kill_counted == 0) {
            game_data_count_enemy_kill(0x200, id);
            entity->kill_counted = 1;
        }
        one_stop_loop_sound(entity);
        one_play_sound(0x4279, &entity->character->position[0], 1.0f);
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

#define true 1
#define false 0
int one_check_knockdown(S_219ee0 *a0) {
    int ret = 0;
    if (a0->f_a0 >= a0->f_a4) {
        a0->f_a0 -= a0->f_a4;
        a0->f_a8 = 0;
        ret = 1;
    }
    return ret;
}
#undef true
#undef false

int one_check_stagger(State_219f10 *state)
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

/* SH3_RODATA 0x003c41a0 */
void one_pursue_after_hit(Entity *p)
{
    switch(p->action){
    case 0: case 1: case 2: case 3:
    case 5: case 6: case 7: case 8: case 9:
        enemy_set_action(p, 3);
        break;
    }
}

void one_release_shared_flags(Entity *p)
{
    unsigned short state=p->action;
    if(state==10) enemy_clear_shared_flag_7(p);
    else if(state==12) enemy_clear_shared_flag_6(p);
    else if(state==5 || state==6) enemy_clear_shared_alert(p);
}

 void one_stop_movement(struct S_21a040 *p, const Vector *unused2, float unused3) { p->x = 0; p->g = p->f; }

void one_set_knockback(Character *actor, Input *input, float scale)
{
    actor->speed = 70.0f * scale;
    actor->move_angle = math_wrap_angle(math_vector_heading(input));
}

void one_update_center_point(unsigned char *object, float shift)
{
    sh3_copy_quad(object + 0x90, object + 0x20);
    *(float *)(object + 0x94) -= shift;
}

void one_update_collision(Entity_21a100 *p)
{
    extern void one_snap_to_ground_alt(void);
    float clamped=p->body_height;
    float minimum = 250.0f;
    float *a;
    clamped = clamped < minimum ? minimum : clamped;
    a=p->character;
    enemy_submit_body_collision(a,a+8,2,a+8,2,one_snap_to_ground_alt,clamped,200.0f,p->body_height,200.0f);
}

void one_snap_to_ground(Actor_21a150 *actor)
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

void one_update_collision_lunge(Entity_21a100 *p, float weight)
{
    extern void one_snap_to_ground_alt(float *);
    float clamped=p->body_height;
    float minimum = 250.0f;
    float *a;
    clamped = clamped < minimum ? minimum : clamped;
    a=p->character;
    enemy_submit_body_collision(a,a+8,2,a+8,2,one_snap_to_ground_alt,clamped,weight,p->body_height,200.0f);
}

void one_update_collision_airborne(Entity_21a100 *p, float weight)
{
    float clamped=p->body_height;
    float minimum = 250.0f;
    float *a;
    clamped = clamped < minimum ? minimum : clamped;
    a=p->character;
    enemy_submit_body_collision(a,a+8,2,a+8,2,one_snap_to_ground_below_alt,clamped,weight,p->body_height,200.0f);
}

void one_snap_to_ground_below(Actor_21a150 *actor)
{
    Vector start, end;
    Hit hit;
    start.f.x = actor->position.f.x;
    start.f.y = -500.0f + actor->position.f.y;
    start.f.z = actor->position.f.z;
    start.f.w = 1.0f;
    end.f.x = actor->position.f.x;
    end.f.y = 1.0f + actor->position.f.y;
    end.f.z = actor->position.f.z;
    end.f.w = 1.0f;
    collision_ray_test_floor(&hit, 0, &start, &end);
    if (hit.kind == 1) {
        actor->position.f.y = hit.point.v[1];
        sh3_copy_quad(&actor->contact, &hit.normal);
        actor->ground = hit.point.v[1];
    }
}

/* SH3_RODATA 0x003c41d0 */
void one_run_action_easy(void *object)
{
    extern void one_action_wander_easy(void *);
    extern void one_action_run_around_easy(void *);
    extern void one_action_pursue_easy(void *);
    extern void one_action_retreat_easy(void *);
    extern void one_action_share_alert(void *);
    extern void one_action_close_attack_easy(void *);
    extern void one_action_leap_attack(void *);
    extern void one_action_flinch(void *);
    extern void one_action_flinch_repeat(void *);
    extern void one_action_flinch_shotgun_front(void *);
    extern void one_action_flinch_shotgun_back(void *);
    extern void one_action_flinch_side_plus(void *);
    extern void one_action_flinch_side_minus(void *);
    extern void one_action_flinch_heavy(void *);
    extern void one_action_fall(void *);
    extern void one_action_fall_repeat(void *);
    extern void one_action_fall_shotgun_front(void *);
    extern void one_action_fall_shotgun_back(void *);
    extern void one_action_fall_side_plus(void *);
    extern void one_action_fall_side_minus(void *);
    extern void one_action_fall_heavy(void *);
    extern void one_action_drop(void *);
    extern void one_action_drop_repeat(void *);
    extern void one_action_get_up_1(void *, int, int);
    extern void one_action_get_up_2(void *, int, int);
    extern void one_action_get_up_3(void *, int, int);
    extern void one_action_lie_1(void *);
    extern void one_action_lie_2(void *);
    extern void one_action_lie_3(void *);
    extern void one_action_lying_hit_1(void *);
    extern void one_action_lying_hit_1_repeat(void *);
    extern void one_action_lying_hit_2(void *);
    extern void one_action_lying_hit_3(void *);
    extern void one_action_lying_hit_3_repeat(void *);
    extern void one_action_die(void *);
    extern void one_action_dying_hit_1(void *);
    extern void one_action_dying_hit_1_repeat(void *);
    extern void one_action_dying_hit_2(void *);
    extern void one_action_dying_hit_2_repeat(void *);
    extern void one_action_dying_hit_3(void *);
    extern void one_action_dying_hit_3_repeat(void *);
    extern void one_action_dead(void *);
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: one_action_begin(object); break;
    case 1: one_action_wander_easy(object); break;
    case 2: one_action_run_around_easy(object); break;
    case 3: one_action_pursue_easy(object); break;
    case 4: one_action_retreat_easy(object); break;
    case 5: one_action_share_alert(object); break;
    case 8: one_action_hear_noise_easy(object); break;
    case 9: one_action_go_to_bait((State *)object); break;
    case 10: one_action_close_attack_easy(object); break;
    case 11: one_action_leap_attack(object); break;
    case 13: one_action_flinch(object); break;
    case 14: one_action_flinch_repeat(object); break;
    case 15: one_action_flinch_shotgun_front(object); break;
    case 16: one_action_flinch_shotgun_back(object); break;
    case 17: one_action_flinch_side_plus(object); break;
    case 18: one_action_flinch_side_minus(object); break;
    case 19: one_action_flinch_heavy(object); break;
    case 20: one_action_fall(object); break;
    case 21: one_action_fall_repeat(object); break;
    case 22: one_action_fall_shotgun_front(object); break;
    case 23: one_action_fall_shotgun_back(object); break;
    case 24: one_action_fall_side_plus(object); break;
    case 25: one_action_fall_side_minus(object); break;
    case 26: one_action_fall_heavy(object); break;
    case 27: one_action_drop(object); break;
    case 28: one_action_drop_repeat(object); break;
    case 29: one_action_get_up_1(object, 4, 0); break;
    case 30: one_action_get_up_2(object, 4, 0); break;
    case 31: one_action_get_up_3(object, 4, 0); break;
    case 32: one_action_lie_1(object); break;
    case 33: one_action_lie_2(object); break;
    case 34: one_action_lie_3(object); break;
    case 35: one_action_lying_hit_1(object); break;
    case 36: one_action_lying_hit_1_repeat(object); break;
    case 37: one_action_lying_hit_2(object); break;
    case 39: one_action_lying_hit_3(object); break;
    case 40: one_action_lying_hit_3_repeat(object); break;
    case 41: one_action_die(object); break;
    case 42: one_action_dying_hit_1(object); break;
    case 43: one_action_dying_hit_1_repeat(object); break;
    case 44: one_action_dying_hit_2(object); break;
    case 45: one_action_dying_hit_2_repeat(object); break;
    case 46: one_action_dying_hit_3(object); break;
    case 47: one_action_dying_hit_3_repeat(object); break;
    case 48: one_action_dead(object); break;
    }
}

/* SH3_RODATA 0x003c42a0 */
void one_run_action_normal(void *object)
{
    extern void one_action_wander_normal(void *);
    extern void one_action_run_around_normal(void *);
    extern void one_action_pursue_normal(void *);
    extern void one_action_retreat_normal(void *);
    extern void one_action_share_alert(void *);
    extern void one_action_answer_shared_alert(void *);
    extern void one_action_close_attack_normal(void *);
    extern void one_action_leap_attack(void *);
    extern void one_action_attack_downed_player(void *);
    extern void one_action_flinch(void *);
    extern void one_action_flinch_repeat(void *);
    extern void one_action_flinch_shotgun_front(void *);
    extern void one_action_flinch_shotgun_back(void *);
    extern void one_action_flinch_side_plus(void *);
    extern void one_action_flinch_side_minus(void *);
    extern void one_action_flinch_heavy(void *);
    extern void one_action_fall(void *);
    extern void one_action_fall_repeat(void *);
    extern void one_action_fall_shotgun_front(void *);
    extern void one_action_fall_shotgun_back(void *);
    extern void one_action_fall_side_plus(void *);
    extern void one_action_fall_side_minus(void *);
    extern void one_action_fall_heavy(void *);
    extern void one_action_drop(void *);
    extern void one_action_drop_repeat(void *);
    extern void one_action_get_up_1(void *, int, int);
    extern void one_action_get_up_2(void *, int, int);
    extern void one_action_get_up_3(void *, int, int);
    extern void one_action_lie_1(void *);
    extern void one_action_lie_2(void *);
    extern void one_action_lie_3(void *);
    extern void one_action_lying_hit_1(void *);
    extern void one_action_lying_hit_1_repeat(void *);
    extern void one_action_lying_hit_2(void *);
    extern void one_action_lying_hit_3(void *);
    extern void one_action_lying_hit_3_repeat(void *);
    extern void one_action_die(void *);
    extern void one_action_dying_hit_1(void *);
    extern void one_action_dying_hit_1_repeat(void *);
    extern void one_action_dying_hit_2(void *);
    extern void one_action_dying_hit_2_repeat(void *);
    extern void one_action_dying_hit_3(void *);
    extern void one_action_dying_hit_3_repeat(void *);
    extern void one_action_dead(void *);
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: one_action_begin(object); break;
    case 1: one_action_wander_normal(object); break;
    case 2: one_action_run_around_normal(object); break;
    case 3: one_action_pursue_normal(object); break;
    case 4: one_action_retreat_normal(object); break;
    case 5: one_action_share_alert(object); break;
    case 7: one_action_answer_shared_alert(object); break;
    case 8: one_action_hear_noise_normal(object); break;
    case 9: one_action_go_to_bait((State *)object); break;
    case 10: one_action_close_attack_normal(object); break;
    case 11: one_action_leap_attack(object); break;
    case 12: one_action_attack_downed_player(object); break;
    case 13: one_action_flinch(object); break;
    case 14: one_action_flinch_repeat(object); break;
    case 15: one_action_flinch_shotgun_front(object); break;
    case 16: one_action_flinch_shotgun_back(object); break;
    case 17: one_action_flinch_side_plus(object); break;
    case 18: one_action_flinch_side_minus(object); break;
    case 19: one_action_flinch_heavy(object); break;
    case 20: one_action_fall(object); break;
    case 21: one_action_fall_repeat(object); break;
    case 22: one_action_fall_shotgun_front(object); break;
    case 23: one_action_fall_shotgun_back(object); break;
    case 24: one_action_fall_side_plus(object); break;
    case 25: one_action_fall_side_minus(object); break;
    case 26: one_action_fall_heavy(object); break;
    case 27: one_action_drop(object); break;
    case 28: one_action_drop_repeat(object); break;
    case 29: one_action_get_up_1(object, 4, 0); break;
    case 30: one_action_get_up_2(object, 4, 0); break;
    case 31: one_action_get_up_3(object, 4, 0); break;
    case 32: one_action_lie_1(object); break;
    case 33: one_action_lie_2(object); break;
    case 34: one_action_lie_3(object); break;
    case 35: one_action_lying_hit_1(object); break;
    case 36: one_action_lying_hit_1_repeat(object); break;
    case 37: one_action_lying_hit_2(object); break;
    case 39: one_action_lying_hit_3(object); break;
    case 40: one_action_lying_hit_3_repeat(object); break;
    case 41: one_action_die(object); break;
    case 42: one_action_dying_hit_1(object); break;
    case 43: one_action_dying_hit_1_repeat(object); break;
    case 44: one_action_dying_hit_2(object); break;
    case 45: one_action_dying_hit_2_repeat(object); break;
    case 46: one_action_dying_hit_3(object); break;
    case 47: one_action_dying_hit_3_repeat(object); break;
    case 48: one_action_dead(object); break;
    }
}

/* SH3_RODATA 0x003c4370 */
void one_run_action_hard(void *object)
{
    extern void one_action_wander_hard(void *);
    extern void one_action_pursue_hard(void *);
    extern void one_action_share_alert(void *);
    extern void one_action_share_alert_and_wait(void *);
    extern void one_action_answer_shared_alert(void *);
    extern void one_action_close_attack_hard(void *);
    extern void one_action_leap_attack(void *);
    extern void one_action_attack_downed_player(void *);
    extern void one_action_flinch(void *);
    extern void one_action_flinch_repeat(void *);
    extern void one_action_flinch_shotgun_front(void *);
    extern void one_action_flinch_shotgun_back(void *);
    extern void one_action_flinch_side_plus(void *);
    extern void one_action_flinch_side_minus(void *);
    extern void one_action_flinch_heavy(void *);
    extern void one_action_fall(void *);
    extern void one_action_fall_repeat(void *);
    extern void one_action_fall_shotgun_front(void *);
    extern void one_action_fall_shotgun_back(void *);
    extern void one_action_fall_side_plus(void *);
    extern void one_action_fall_side_minus(void *);
    extern void one_action_fall_heavy(void *);
    extern void one_action_drop(void *);
    extern void one_action_drop_repeat(void *);
    extern void one_action_get_up_1(void *, int, int);
    extern void one_action_get_up_2(void *, int, int);
    extern void one_action_get_up_3(void *, int, int);
    extern void one_action_lie_1(void *);
    extern void one_action_lie_2(void *);
    extern void one_action_lie_3(void *);
    extern void one_action_lying_hit_1(void *);
    extern void one_action_lying_hit_1_repeat(void *);
    extern void one_action_lying_hit_2(void *);
    extern void one_action_lying_hit_3(void *);
    extern void one_action_lying_hit_3_repeat(void *);
    extern void one_action_die(void *);
    extern void one_action_dying_hit_1(void *);
    extern void one_action_dying_hit_1_repeat(void *);
    extern void one_action_dying_hit_2(void *);
    extern void one_action_dying_hit_2_repeat(void *);
    extern void one_action_dying_hit_3(void *);
    extern void one_action_dying_hit_3_repeat(void *);
    extern void one_action_dead(void *);
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: one_action_begin(object); break;
    case 1: one_action_wander_hard(object); break;
    case 2: one_action_run_around_hard((Actor_21d9f0 *)object); break;
    case 3: one_action_pursue_hard(object); break;
    case 5: one_action_share_alert(object); break;
    case 6: one_action_share_alert_and_wait(object); break;
    case 7: one_action_answer_shared_alert(object); break;
    case 8: one_action_hear_noise_hard(object); break;
    case 9: one_action_go_to_bait((State *)object); break;
    case 10: one_action_close_attack_hard(object); break;
    case 11: one_action_leap_attack(object); break;
    case 12: one_action_attack_downed_player(object); break;
    case 13: one_action_flinch(object); break;
    case 14: one_action_flinch_repeat(object); break;
    case 15: one_action_flinch_shotgun_front(object); break;
    case 16: one_action_flinch_shotgun_back(object); break;
    case 17: one_action_flinch_side_plus(object); break;
    case 18: one_action_flinch_side_minus(object); break;
    case 19: one_action_flinch_heavy(object); break;
    case 20: one_action_fall(object); break;
    case 21: one_action_fall_repeat(object); break;
    case 22: one_action_fall_shotgun_front(object); break;
    case 23: one_action_fall_shotgun_back(object); break;
    case 24: one_action_fall_side_plus(object); break;
    case 25: one_action_fall_side_minus(object); break;
    case 26: one_action_fall_heavy(object); break;
    case 27: one_action_drop(object); break;
    case 28: one_action_drop_repeat(object); break;
    case 29: one_action_get_up_1(object, 3, 1); break;
    case 30: one_action_get_up_2(object, 3, 1); break;
    case 31: one_action_get_up_3(object, 3, 1); break;
    case 32: one_action_lie_1(object); break;
    case 33: one_action_lie_2(object); break;
    case 34: one_action_lie_3(object); break;
    case 35: one_action_lying_hit_1(object); break;
    case 36: one_action_lying_hit_1_repeat(object); break;
    case 37: one_action_lying_hit_2(object); break;
    case 39: one_action_lying_hit_3(object); break;
    case 40: one_action_lying_hit_3_repeat(object); break;
    case 41: one_action_die(object); break;
    case 42: one_action_dying_hit_1(object); break;
    case 43: one_action_dying_hit_1_repeat(object); break;
    case 44: one_action_dying_hit_2(object); break;
    case 45: one_action_dying_hit_2_repeat(object); break;
    case 46: one_action_dying_hit_3(object); break;
    case 47: one_action_dying_hit_3_repeat(object); break;
    case 48: one_action_dead(object); break;
    }
}

/* SH3_RODATA 0x003c4440 */
void one_run_action_variant9_easy(void *object)
{
    extern void one_action_wander_variant9_easy(void *);
    extern void one_action_run_around_variant9_easy(void *);
    extern void one_action_pursue_variant9_easy(void *);
    extern void one_action_retreat_variant9_easy(void *);
    extern void one_action_share_alert(void *);
    extern void one_action_answer_shared_alert(void *);
    extern void one_action_close_attack_easy(void *);
    extern void one_action_flinch(void *);
    extern void one_action_flinch_repeat(void *);
    extern void one_action_flinch_shotgun_front(void *);
    extern void one_action_flinch_shotgun_back(void *);
    extern void one_action_flinch_side_plus(void *);
    extern void one_action_flinch_side_minus(void *);
    extern void one_action_flinch_heavy(void *);
    extern void one_action_fall(void *);
    extern void one_action_fall_repeat(void *);
    extern void one_action_fall_shotgun_front(void *);
    extern void one_action_fall_shotgun_back(void *);
    extern void one_action_fall_side_plus(void *);
    extern void one_action_fall_side_minus(void *);
    extern void one_action_fall_heavy(void *);
    extern void one_action_drop(void *);
    extern void one_action_drop_repeat(void *);
    extern void one_action_get_up_1(void *, int, int);
    extern void one_action_get_up_2(void *, int, int);
    extern void one_action_get_up_3(void *, int, int);
    extern void one_action_lie_1(void *);
    extern void one_action_lie_2(void *);
    extern void one_action_lie_3(void *);
    extern void one_action_lying_hit_1(void *);
    extern void one_action_lying_hit_1_repeat(void *);
    extern void one_action_lying_hit_2(void *);
    extern void one_action_lying_hit_3(void *);
    extern void one_action_lying_hit_3_repeat(void *);
    extern void one_action_die(void *);
    extern void one_action_dying_hit_1(void *);
    extern void one_action_dying_hit_1_repeat(void *);
    extern void one_action_dying_hit_2(void *);
    extern void one_action_dying_hit_2_repeat(void *);
    extern void one_action_dying_hit_3(void *);
    extern void one_action_dying_hit_3_repeat(void *);
    extern void one_action_dead(void *);
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: one_action_begin(object); break;
    case 1: one_action_wander_variant9_easy(object); break;
    case 2: one_action_run_around_variant9_easy(object); break;
    case 3: one_action_pursue_variant9_easy(object); break;
    case 4: one_action_retreat_variant9_easy(object); break;
    case 5: one_action_share_alert(object); break;
    case 7: one_action_answer_shared_alert(object); break;
    case 8: one_action_hear_noise_variant9_easy(object); break;
    case 9: one_action_go_to_bait_variant9((State *)object); break;
    case 10: one_action_close_attack_easy(object); break;
    case 11: one_action_leap_attack_variant9((Actor_2220a0 *)object); break;
    case 13: one_action_flinch(object); break;
    case 14: one_action_flinch_repeat(object); break;
    case 15: one_action_flinch_shotgun_front(object); break;
    case 16: one_action_flinch_shotgun_back(object); break;
    case 17: one_action_flinch_side_plus(object); break;
    case 18: one_action_flinch_side_minus(object); break;
    case 19: one_action_flinch_heavy(object); break;
    case 20: one_action_fall(object); break;
    case 21: one_action_fall_repeat(object); break;
    case 22: one_action_fall_shotgun_front(object); break;
    case 23: one_action_fall_shotgun_back(object); break;
    case 24: one_action_fall_side_plus(object); break;
    case 25: one_action_fall_side_minus(object); break;
    case 26: one_action_fall_heavy(object); break;
    case 27: one_action_drop(object); break;
    case 28: one_action_drop_repeat(object); break;
    case 29: one_action_get_up_1(object, 4, 0); break;
    case 30: one_action_get_up_2(object, 4, 0); break;
    case 31: one_action_get_up_3(object, 4, 0); break;
    case 32: one_action_lie_1(object); break;
    case 33: one_action_lie_2(object); break;
    case 34: one_action_lie_3(object); break;
    case 35: one_action_lying_hit_1(object); break;
    case 36: one_action_lying_hit_1_repeat(object); break;
    case 37: one_action_lying_hit_2(object); break;
    case 39: one_action_lying_hit_3(object); break;
    case 40: one_action_lying_hit_3_repeat(object); break;
    case 41: one_action_die(object); break;
    case 42: one_action_dying_hit_1(object); break;
    case 43: one_action_dying_hit_1_repeat(object); break;
    case 44: one_action_dying_hit_2(object); break;
    case 45: one_action_dying_hit_2_repeat(object); break;
    case 46: one_action_dying_hit_3(object); break;
    case 47: one_action_dying_hit_3_repeat(object); break;
    case 48: one_action_dead(object); break;
    }
}

/* SH3_RODATA 0x003c4510 */
void one_run_action_variant9_normal(void *object)
{
    extern void one_action_wander_variant9_normal(void *);
    extern void one_action_run_around_variant9_normal(void *);
    extern void one_action_pursue_variant9_normal(void *);
    extern void one_action_retreat_variant9_normal(void *);
    extern void one_action_share_alert(void *);
    extern void one_action_answer_shared_alert(void *);
    extern void one_action_close_attack_normal(void *);
    extern void one_action_attack_downed_player(void *);
    extern void one_action_flinch(void *);
    extern void one_action_flinch_repeat(void *);
    extern void one_action_flinch_shotgun_front(void *);
    extern void one_action_flinch_shotgun_back(void *);
    extern void one_action_flinch_side_plus(void *);
    extern void one_action_flinch_side_minus(void *);
    extern void one_action_flinch_heavy(void *);
    extern void one_action_fall(void *);
    extern void one_action_fall_repeat(void *);
    extern void one_action_fall_shotgun_front(void *);
    extern void one_action_fall_shotgun_back(void *);
    extern void one_action_fall_side_plus(void *);
    extern void one_action_fall_side_minus(void *);
    extern void one_action_fall_heavy(void *);
    extern void one_action_drop(void *);
    extern void one_action_drop_repeat(void *);
    extern void one_action_get_up_1(void *, int, int);
    extern void one_action_get_up_2(void *, int, int);
    extern void one_action_get_up_3(void *, int, int);
    extern void one_action_lie_1(void *);
    extern void one_action_lie_2(void *);
    extern void one_action_lie_3(void *);
    extern void one_action_lying_hit_1(void *);
    extern void one_action_lying_hit_1_repeat(void *);
    extern void one_action_lying_hit_2(void *);
    extern void one_action_lying_hit_3(void *);
    extern void one_action_lying_hit_3_repeat(void *);
    extern void one_action_die(void *);
    extern void one_action_dying_hit_1(void *);
    extern void one_action_dying_hit_1_repeat(void *);
    extern void one_action_dying_hit_2(void *);
    extern void one_action_dying_hit_2_repeat(void *);
    extern void one_action_dying_hit_3(void *);
    extern void one_action_dying_hit_3_repeat(void *);
    extern void one_action_dead(void *);
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: one_action_begin(object); break;
    case 1: one_action_wander_variant9_normal(object); break;
    case 2: one_action_run_around_variant9_normal(object); break;
    case 3: one_action_pursue_variant9_normal(object); break;
    case 4: one_action_retreat_variant9_normal(object); break;
    case 5: one_action_share_alert(object); break;
    case 7: one_action_answer_shared_alert(object); break;
    case 8: one_action_hear_noise_variant9_normal(object); break;
    case 9: one_action_go_to_bait_variant9((State *)object); break;
    case 10: one_action_close_attack_normal(object); break;
    case 11: one_action_leap_attack_variant9((Actor_2220a0 *)object); break;
    case 12: one_action_attack_downed_player(object); break;
    case 13: one_action_flinch(object); break;
    case 14: one_action_flinch_repeat(object); break;
    case 15: one_action_flinch_shotgun_front(object); break;
    case 16: one_action_flinch_shotgun_back(object); break;
    case 17: one_action_flinch_side_plus(object); break;
    case 18: one_action_flinch_side_minus(object); break;
    case 19: one_action_flinch_heavy(object); break;
    case 20: one_action_fall(object); break;
    case 21: one_action_fall_repeat(object); break;
    case 22: one_action_fall_shotgun_front(object); break;
    case 23: one_action_fall_shotgun_back(object); break;
    case 24: one_action_fall_side_plus(object); break;
    case 25: one_action_fall_side_minus(object); break;
    case 26: one_action_fall_heavy(object); break;
    case 27: one_action_drop(object); break;
    case 28: one_action_drop_repeat(object); break;
    case 29: one_action_get_up_1(object, 4, 0); break;
    case 30: one_action_get_up_2(object, 4, 0); break;
    case 31: one_action_get_up_3(object, 4, 0); break;
    case 32: one_action_lie_1(object); break;
    case 33: one_action_lie_2(object); break;
    case 34: one_action_lie_3(object); break;
    case 35: one_action_lying_hit_1(object); break;
    case 36: one_action_lying_hit_1_repeat(object); break;
    case 37: one_action_lying_hit_2(object); break;
    case 39: one_action_lying_hit_3(object); break;
    case 40: one_action_lying_hit_3_repeat(object); break;
    case 41: one_action_die(object); break;
    case 42: one_action_dying_hit_1(object); break;
    case 43: one_action_dying_hit_1_repeat(object); break;
    case 44: one_action_dying_hit_2(object); break;
    case 45: one_action_dying_hit_2_repeat(object); break;
    case 46: one_action_dying_hit_3(object); break;
    case 47: one_action_dying_hit_3_repeat(object); break;
    case 48: one_action_dead(object); break;
    }
}

/* SH3_RODATA 0x003c45e0 */
void one_run_action_variant9_hard(void *object)
{
    extern void one_action_wander_variant9_hard(void *);
    extern void one_action_run_around_variant9_hard(void *);
    extern void one_action_pursue_variant9_hard(void *);
    extern void one_action_share_alert(void *);
    extern void one_action_share_alert_and_wait(void *);
    extern void one_action_answer_shared_alert(void *);
    extern void one_action_close_attack_hard(void *);
    extern void one_action_attack_downed_player(void *);
    extern void one_action_flinch(void *);
    extern void one_action_flinch_repeat(void *);
    extern void one_action_flinch_shotgun_front(void *);
    extern void one_action_flinch_shotgun_back(void *);
    extern void one_action_flinch_side_plus(void *);
    extern void one_action_flinch_side_minus(void *);
    extern void one_action_flinch_heavy(void *);
    extern void one_action_fall(void *);
    extern void one_action_fall_repeat(void *);
    extern void one_action_fall_shotgun_front(void *);
    extern void one_action_fall_shotgun_back(void *);
    extern void one_action_fall_side_plus(void *);
    extern void one_action_fall_side_minus(void *);
    extern void one_action_fall_heavy(void *);
    extern void one_action_drop(void *);
    extern void one_action_drop_repeat(void *);
    extern void one_action_get_up_1(void *, int, int);
    extern void one_action_get_up_2(void *, int, int);
    extern void one_action_get_up_3(void *, int, int);
    extern void one_action_lie_1(void *);
    extern void one_action_lie_2(void *);
    extern void one_action_lie_3(void *);
    extern void one_action_lying_hit_1(void *);
    extern void one_action_lying_hit_1_repeat(void *);
    extern void one_action_lying_hit_2(void *);
    extern void one_action_lying_hit_3(void *);
    extern void one_action_lying_hit_3_repeat(void *);
    extern void one_action_die(void *);
    extern void one_action_dying_hit_1(void *);
    extern void one_action_dying_hit_1_repeat(void *);
    extern void one_action_dying_hit_2(void *);
    extern void one_action_dying_hit_2_repeat(void *);
    extern void one_action_dying_hit_3(void *);
    extern void one_action_dying_hit_3_repeat(void *);
    extern void one_action_dead(void *);
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: one_action_begin(object); break;
    case 1: one_action_wander_variant9_hard(object); break;
    case 2: one_action_run_around_variant9_hard(object); break;
    case 3: one_action_pursue_variant9_hard(object); break;
    case 5: one_action_share_alert(object); break;
    case 6: one_action_share_alert_and_wait(object); break;
    case 7: one_action_answer_shared_alert(object); break;
    case 8: one_action_hear_noise_variant9_hard(object); break;
    case 9: one_action_go_to_bait_variant9((State *)object); break;
    case 10: one_action_close_attack_hard(object); break;
    case 11: one_action_leap_attack_variant9((Actor_2220a0 *)object); break;
    case 12: one_action_attack_downed_player(object); break;
    case 13: one_action_flinch(object); break;
    case 14: one_action_flinch_repeat(object); break;
    case 15: one_action_flinch_shotgun_front(object); break;
    case 16: one_action_flinch_shotgun_back(object); break;
    case 17: one_action_flinch_side_plus(object); break;
    case 18: one_action_flinch_side_minus(object); break;
    case 19: one_action_flinch_heavy(object); break;
    case 20: one_action_fall(object); break;
    case 21: one_action_fall_repeat(object); break;
    case 22: one_action_fall_shotgun_front(object); break;
    case 23: one_action_fall_shotgun_back(object); break;
    case 24: one_action_fall_side_plus(object); break;
    case 25: one_action_fall_side_minus(object); break;
    case 26: one_action_fall_heavy(object); break;
    case 27: one_action_drop(object); break;
    case 28: one_action_drop_repeat(object); break;
    case 29: one_action_get_up_1(object, 3, 1); break;
    case 30: one_action_get_up_2(object, 3, 1); break;
    case 31: one_action_get_up_3(object, 3, 1); break;
    case 32: one_action_lie_1(object); break;
    case 33: one_action_lie_2(object); break;
    case 34: one_action_lie_3(object); break;
    case 35: one_action_lying_hit_1(object); break;
    case 36: one_action_lying_hit_1_repeat(object); break;
    case 37: one_action_lying_hit_2(object); break;
    case 39: one_action_lying_hit_3(object); break;
    case 40: one_action_lying_hit_3_repeat(object); break;
    case 41: one_action_die(object); break;
    case 42: one_action_dying_hit_1(object); break;
    case 43: one_action_dying_hit_1_repeat(object); break;
    case 44: one_action_dying_hit_2(object); break;
    case 45: one_action_dying_hit_2_repeat(object); break;
    case 46: one_action_dying_hit_3(object); break;
    case 47: one_action_dying_hit_3_repeat(object); break;
    case 48: one_action_dead(object); break;
    }
}

/* SH3_RODATA 0x003c46b0 */
void one_run_action_variant10(void *object)
{
    extern void one_action_wander_variant10(void *);
    extern void one_action_pursue_variant10(void *);
    extern void one_action_hear_noise_variant10(void *);
    extern void one_action_close_attack_normal(void *);
    extern void one_action_flinch(void *);
    extern void one_action_flinch_repeat(void *);
    extern void one_action_flinch_shotgun_front(void *);
    extern void one_action_flinch_shotgun_back(void *);
    extern void one_action_flinch_side_plus(void *);
    extern void one_action_flinch_side_minus(void *);
    extern void one_action_flinch_heavy(void *);
    extern void one_action_fall(void *);
    extern void one_action_fall_repeat(void *);
    extern void one_action_fall_shotgun_front(void *);
    extern void one_action_fall_shotgun_back(void *);
    extern void one_action_fall_side_plus(void *);
    extern void one_action_fall_side_minus(void *);
    extern void one_action_fall_heavy(void *);
    extern void one_action_drop(void *);
    extern void one_action_drop_repeat(void *);
    extern void one_action_get_up_1(void *, int, int);
    extern void one_action_get_up_2(void *, int, int);
    extern void one_action_get_up_3(void *, int, int);
    extern void one_action_lie_1(void *);
    extern void one_action_lie_2(void *);
    extern void one_action_lie_3(void *);
    extern void one_action_lying_hit_1(void *);
    extern void one_action_lying_hit_1_repeat(void *);
    extern void one_action_lying_hit_2(void *);
    extern void one_action_lying_hit_3(void *);
    extern void one_action_lying_hit_3_repeat(void *);
    extern void one_action_die(void *);
    extern void one_action_dying_hit_1(void *);
    extern void one_action_dying_hit_1_repeat(void *);
    extern void one_action_dying_hit_2(void *);
    extern void one_action_dying_hit_2_repeat(void *);
    extern void one_action_dying_hit_3(void *);
    extern void one_action_dying_hit_3_repeat(void *);
    extern void one_action_dead(void *);
    unsigned short selector = *(unsigned short *)((char *)object + 0x15a);
    switch (selector) {
    case 0: one_action_begin(object); break;
    case 1: one_action_wander_variant10(object); break;
    case 3: one_action_pursue_variant10(object); break;
    case 8: one_action_hear_noise_variant10(object); break;
    case 9: one_action_go_to_bait_variant10((State *)object); break;
    case 10: one_action_close_attack_normal(object); break;
    case 13: one_action_flinch(object); break;
    case 14: one_action_flinch_repeat(object); break;
    case 15: one_action_flinch_shotgun_front(object); break;
    case 16: one_action_flinch_shotgun_back(object); break;
    case 17: one_action_flinch_side_plus(object); break;
    case 18: one_action_flinch_side_minus(object); break;
    case 19: one_action_flinch_heavy(object); break;
    case 20: one_action_fall(object); break;
    case 21: one_action_fall_repeat(object); break;
    case 22: one_action_fall_shotgun_front(object); break;
    case 23: one_action_fall_shotgun_back(object); break;
    case 24: one_action_fall_side_plus(object); break;
    case 25: one_action_fall_side_minus(object); break;
    case 26: one_action_fall_heavy(object); break;
    case 27: one_action_drop(object); break;
    case 28: one_action_drop_repeat(object); break;
    case 29: one_action_get_up_1(object, 3, 0); break;
    case 30: one_action_get_up_2(object, 3, 0); break;
    case 31: one_action_get_up_3(object, 3, 0); break;
    case 32: one_action_lie_1(object); break;
    case 33: one_action_lie_2(object); break;
    case 34: one_action_lie_3(object); break;
    case 35: one_action_lying_hit_1(object); break;
    case 36: one_action_lying_hit_1_repeat(object); break;
    case 37: one_action_lying_hit_2(object); break;
    case 39: one_action_lying_hit_3(object); break;
    case 40: one_action_lying_hit_3_repeat(object); break;
    case 41: one_action_die(object); break;
    case 42: one_action_dying_hit_1(object); break;
    case 43: one_action_dying_hit_1_repeat(object); break;
    case 44: one_action_dying_hit_2(object); break;
    case 45: one_action_dying_hit_2_repeat(object); break;
    case 46: one_action_dying_hit_3(object); break;
    case 47: one_action_dying_hit_3_repeat(object); break;
    case 48: one_action_dead(object); break;
    }
}

int one_notice_target(Vector *output, Actor3 *actor, float angle, float range)
{
    Pose *pose = actor->character;
    Vector source;
    float amount;
    if (enemy_can_see_player(pose, pose->position, pose->heading, angle, range * actor->sight_scale)) {
        player_get_position(output);
        return 1;
    }
    if (enemy_notices_flashlight(pose, 4000.0f)) {
        player_get_position(output);
        return 1;
    }
    if (enemy_get_heard_sound(&source, &amount)) {
        const float *point = source.v;
        float length = sh3_distance3(pose->position, point);
        float threshold = actor->hearing_threshold * actor->hearing_threshold_scale;
        float scaled = 50000.0f * amount / length;
        if (!(scaled < threshold)) {
            sh3_copy_quad(output, point);
            return 1;
        }
    }
    return 0;
}

int one_can_see_player(float *result,Entity_21ba50 *p,float bearing,float ratio)
{
    float *a=p->character;
    if(enemy_can_see_player(a,a+8,a[13],bearing,ratio*p->sight_scale)){
        player_get_position(result);
        return 1;
    }
    return 0;
}

int one_notices_flashlight(void *result,Entity2 *p)
{
    if(enemy_notices_flashlight(p->character,4000.0f)){
        player_get_position(result);
        return 1;
    }
    return 0;
}

int one_can_hear_sound(Vector *output, const Actor_21bb00 *actor)
{
    extern int enemy_get_heard_sound(Vector *, float *);
    Vector source;
    float gain;
    if (enemy_get_heard_sound(&source, &gain)) {
        const float *point = source.v;
        float distance = sh3_distance3(actor->character->position, point);
        float threshold = actor->hearing_threshold * actor->hearing_threshold_scale;
        float scaled = 50000.0f * gain / distance;
        if (!(scaled < threshold)) {
            sh3_copy_quad(output, point);
            return 1;
        }
    }
    return 0;
}

void one_start_wander(char *arg0)
{
    enemy_set_action((void *)arg0, 1);
}

void one_start_run_around(Entity *p) {
    enemy_set_action(p, 2); one_set_alert(p); one_update_height(p); one_update_collision((Entity_21a100 *)p); }

void one_start_pursuit(Entity *p) {
    enemy_set_action(p, 3); one_set_alert(p); one_update_height(p); one_update_collision((Entity_21a100 *)p); }

void one_start_share_alert(Entity *p) {
    enemy_set_action(p, 5); one_set_alert(p); one_update_height(p); one_update_collision((Entity_21a100 *)p); }

void one_start_share_alert_and_wait(Entity *p) {
    enemy_set_action(p, 6); one_set_alert(p); one_update_height(p); one_update_collision((Entity_21a100 *)p); }

void one_start_answer_shared_alert(void *a0) {
    enemy_set_action(a0, 7);
    one_update_height((Entity *)a0);
    one_update_collision((Entity_21a100 *)a0);
}

void one_start_go_to_bait(unsigned char *p) {
    enemy_set_action(p, 9); one_clear_alert((State *)p); one_update_height((Entity *)p); one_update_collision((Entity_21a100 *)p); }

void one_start_leap_attack(Entity *p) {
    enemy_set_action(p, 11); one_set_alert(p); one_update_height(p); one_update_collision((Entity_21a100 *)p); }

void one_action_begin(void *p) {
    enemy_set_action(p, 1); one_update_height((Entity *)p); one_update_collision((Entity_21a100 *)p); }

static inline int checkTurn(float maxAngle, float minAngle, Vector *result, Character *actor,
                            const Vector *ground, const Vector *endpoint, float radius)
{
    return enemy_find_detour_by_angle(result, actor, ground, endpoint, maxAngle, minAngle, radius);
}
void one_update_wander(Actor4 *entity)
{
    extern void one_play_animation(Actor4 *, int, int);
    Character *actor = entity->character;
    Vector ground, endpoint, result, difference;
    float radius, maxAngle, minAngle;
    switch (entity->action_step) {
    case 0:
        if (entity->current_animation != 0x1389)
            one_play_animation(entity, 0x1389, 1);
        actor->speed = 500.0f;
        ++entity->action_step;
    case 1:
        entity->phase_timer = 2.0f + 4.0f * math_random_float();
        entity->target_yaw = math_wrap_angle(3.1415927f * (2.0f * math_random_float()) - 3.1415927f);
        ++entity->action_step;
    case 2:
        {
            float elapsed = frame_get_seconds();
            if (enemy_turn_toward_angle(&actor->rotation.v[1], actor->rotation.v[1], entity->target_yaw, 1.5f * elapsed))
                ++entity->action_step;
        }
        entity->phase_timer -= frame_get_seconds();
        if (entity->phase_timer <= 0.0f)
            entity->action_step = 1;
        break;
    case 3:
        entity->phase_timer -= frame_get_seconds();
        if (entity->phase_timer <= 0.0f)
            entity->action_step = 1;
        sh3_copy_quad(&ground, &actor->position);
        ground.v[1] -= 150.0f;
        radius = 2000.0f * entity->sight_scale;
        math_heading_to_scaled_vector(&endpoint, actor->rotation.v[1], radius);
        sh3_vu_add4(&endpoint, &ground, &endpoint);
        switch (checkTurn(maxAngle = 0.7853982f, minAngle = 0.3926991f, &result, actor, &ground, &endpoint, radius)) {
        case 0:
            entity->phase_timer = 2.0f + 4.0f * math_random_float();
            if ((math_random_int() >> 10) & 1)
                entity->target_yaw = math_wrap_angle(3.1415927f + actor->rotation.v[1]);
            else
                entity->target_yaw = math_wrap_angle(actor->rotation.v[1] - 3.1415927f);
            entity->action_step = 2;
            break;
        case 1:
            entity->phase_timer = 2.0f + 4.0f * math_random_float();
            sh3_vec_direction(&ground, &result, &difference);
            entity->target_yaw = math_vector_heading(&difference);
            entity->action_step = 2;
            break;
        case 2:
            break;
        }
        break;
    }
}

void one_action_wander_easy(Actor4 *entity)
{
    extern void one_update_alert(Actor4 *);
    extern void one_update_wander(Actor4 *);
    extern void one_apply_velocity(Actor4 *);
    extern int one_is_player_close(Character *);
    extern int one_can_see_player_near(Character *);
    extern void one_start_close_attack(Actor4 *);
    extern int one_can_see_player(Vector *, Actor4 *, float, float);
    extern int one_notices_flashlight(Vector *, Actor4 *);
    extern int one_can_hear_sound(Vector *, Actor4 *);
    extern int one_find_bait(Vector *, Actor4 *);
    extern void one_start_pursuit(Actor4 *);
    extern void one_start_run_around(Actor4 *);
    extern void one_start_go_to_bait(Actor4 *);
    Vector result;
    Character *actor = entity->character;
    float zero = 0.0f;
    one_update_alert(entity);
    one_update_wander(entity);
    actor->move_angle = actor->rotation.v[1];
    one_apply_velocity(entity);
    if (one_find_bait(&result, entity)) {
        one_start_go_to_bait(entity);
        sh3_copy_quad(&entity->target_position, &result);
        return;
    }
    if (entity->attack_cooldown <= zero) {
        if (!enemy_test_shared_flags(214)) {
            if (one_is_player_close(actor)) {
                one_start_close_attack(entity);
                player_get_position(&entity->target_position);
                return;
            }
        } else if (one_can_see_player_near(actor)) {
            one_start_run_around(entity);
            player_get_position(&entity->target_position);
            return;
        }
    }
    if (one_can_see_player(&result, entity, 1.2566371f, 4000.0f)) {
        one_start_pursuit(entity);
        sh3_copy_quad(&entity->target_position, &result);
        return;
    }
    if (one_notices_flashlight(&result, entity)) {
        unsigned short mode = entity->alert_level;
        if (mode == 2) {
            one_start_pursuit(entity);
            sh3_copy_quad(&entity->target_position, &result);
        } else if (mode == 1) {
            one_start_run_around(entity);
        } else {
            one_set_alert((Entity *)entity);
            one_update_height((Entity *)entity);
            one_update_collision((Entity_21a100 *)entity);
        }
        return;
    }
    if (one_can_hear_sound(&result, entity)) {
        unsigned short mode = entity->alert_level;
        if (mode == 2) {
            one_start_pursuit(entity);
            sh3_copy_quad(&entity->target_position, &result);
        } else if (mode == 1) {
            one_start_run_around(entity);
        } else {
            one_set_alert((Entity *)entity);
            one_update_height((Entity *)entity);
            one_update_collision((Entity_21a100 *)entity);
        }
        return;
    }
    one_update_height((Entity *)entity);
    one_update_collision((Entity_21a100 *)entity);
}

void one_action_wander_normal(Actor4 *entity)
{
    extern void one_update_alert(Actor4 *);
    extern void one_update_wander(Actor4 *);
    extern void one_apply_velocity(Actor4 *);
    extern int one_is_player_close(Character *);
    extern int one_can_see_player_near(Character *);
    extern void one_start_close_attack(Actor4 *);
    extern int one_can_see_player(Vector *, Actor4 *, float, float);
    extern int one_notices_flashlight(Vector *, Actor4 *);
    extern int one_can_hear_sound(Vector *, Actor4 *);
    extern int one_is_near_shared_alert(Actor4 *);
    extern int one_find_bait(Vector *, Actor4 *);
    extern void one_start_pursuit(Actor4 *);
    extern void one_start_run_around(Actor4 *);
    extern void one_start_go_to_bait(Actor4 *);
    Vector result;
    Character *actor = entity->character;
    float zero = 0.0f;
    one_update_alert(entity);
    one_update_wander(entity);
    actor->move_angle = actor->rotation.v[1];
    one_apply_velocity(entity);
    if (entity->attack_cooldown <= zero) {
        if (!enemy_test_shared_flags(214)) {
            if (one_is_player_close(actor)) {
                one_start_close_attack(entity);
                player_get_position(&entity->target_position);
                return;
            }
        } else if (one_can_see_player_near(actor)) {
            one_start_run_around(entity);
            player_get_position(&entity->target_position);
            return;
        }
    }
    if (!entity->alert_level) {
        if (one_find_bait(&result, entity)) {
            one_start_go_to_bait(entity);
            sh3_copy_quad(&entity->target_position, &result);
            return;
        }
        if (one_can_see_player(&result, entity, 1.2566371f, 4000.0f)) {
            one_start_pursuit(entity);
            sh3_copy_quad(&entity->target_position, &result);
            return;
        }
        if (one_is_near_shared_alert(entity) && math_random_float() <= 0.5f) {
            one_start_pursuit(entity);
            return;
        }
        if (one_notices_flashlight(&result, entity)) {
            if (entity->alert_level == 2) {
                one_start_pursuit(entity);
                sh3_copy_quad(&entity->target_position, &result);
            } else {
                one_start_run_around(entity);
            }
            return;
        }
        if (one_can_hear_sound(&result, entity)) {
            if (entity->alert_level == 2) {
                one_start_pursuit(entity);
                sh3_copy_quad(&entity->target_position, &result);
            } else {
                one_start_run_around(entity);
            }
            return;
        }
    } else {
        if (one_can_see_player(&result, entity, 1.2566371f, 4000.0f)) {
            one_start_pursuit(entity);
            sh3_copy_quad(&entity->target_position, &result);
            return;
        }
        if (one_is_near_shared_alert(entity) && math_random_float() <= 0.5f) {
            one_start_pursuit(entity);
            return;
        }
        if (one_notices_flashlight(&result, entity)) {
            if (entity->alert_level == 2) {
                one_start_pursuit(entity);
                sh3_copy_quad(&entity->target_position, &result);
            } else {
                one_start_run_around(entity);
            }
            return;
        }
        if (one_can_hear_sound(&result, entity)) {
            if (entity->alert_level == 2) {
                one_start_pursuit(entity);
                sh3_copy_quad(&entity->target_position, &result);
            } else {
                one_start_run_around(entity);
            }
            return;
        }
        if (one_find_bait(&result, entity)) {
            one_start_go_to_bait(entity);
            sh3_copy_quad(&entity->target_position, &result);
            return;
        }
    }
    one_update_height((Entity *)entity);
    one_update_collision((Entity_21a100 *)entity);
}

void one_action_wander_hard(Actor4 *entity)
{
    extern void one_update_alert(Actor4 *);
    extern void one_update_wander(Actor4 *);
    extern void one_apply_velocity(Actor4 *);
    extern int one_is_player_close(Character *);
    extern int one_can_see_player_near(Character *);
    extern void one_start_close_attack(Actor4 *);
    extern void one_start_share_alert_and_wait(Actor4 *);
    extern int one_can_see_player(Vector *, Actor4 *, float, float);
    extern int one_notices_flashlight(Vector *, Actor4 *);
    extern int one_can_hear_sound(Vector *, Actor4 *);
    extern int one_is_near_shared_alert(Actor4 *);
    extern int one_find_bait(Vector *, Actor4 *);
    extern void one_start_pursuit(Actor4 *);
    extern void one_start_run_around(Actor4 *);
    extern void one_start_go_to_bait(Actor4 *);
    Vector result;
    Character *actor = entity->character;
    one_update_alert(entity);
    one_update_wander(entity);
    actor->move_angle = actor->rotation.v[1];
    one_apply_velocity(entity);
    if (entity->attack_cooldown <= 0) {
        if (!enemy_test_shared_flags(214)) {
            if (one_is_player_close(actor)) {
                one_start_close_attack(entity);
                player_get_position(&entity->target_position);
                return;
            }
        } else if (one_can_see_player_near(actor) && entity->alert_call_cooldown <= 0) {
            one_start_share_alert_and_wait(entity);
            player_get_position(&entity->target_position);
            return;
        }
    }
    if (one_can_see_player(&result, entity, 1.2566371f, 4000.0f)) {
        one_start_pursuit(entity);
        sh3_copy_quad(&entity->target_position, &result);
        return;
    }
    if (one_is_near_shared_alert(entity)) {
        one_start_pursuit(entity);
        return;
    }
    if (one_notices_flashlight(&result, entity)) {
        if (!entity->alert_level)
            one_start_run_around(entity);
        else {
            one_start_pursuit(entity);
            sh3_copy_quad(&entity->target_position, &result);
        }
        return;
    }
    if (one_can_hear_sound(&result, entity)) {
        if (!entity->alert_level)
            one_start_run_around(entity);
        else {
            one_start_pursuit(entity);
            sh3_copy_quad(&entity->target_position, &result);
        }
        return;
    }
    if (one_find_bait(&result, entity)) {
        one_start_go_to_bait(entity);
        sh3_copy_quad(&entity->target_position, &result);
        return;
    }
    one_update_height((Entity *)entity);
    one_update_collision((Entity_21a100 *)entity);
}

void one_action_wander_variant9_easy(Actor4 *entity)
{
    extern void one_update_alert(Actor4 *);
    extern void one_update_wander(Actor4 *);
    extern void one_apply_velocity(Actor4 *);
    extern int one_is_player_close(Character *);
    extern int one_can_see_player_near(Character *);
    extern void one_start_close_attack(Actor4 *);
    extern int one_can_see_player(Vector *, Actor4 *, float, float);
    extern int one_notices_flashlight(Vector *, Actor4 *);
    extern int one_can_hear_sound(Vector *, Actor4 *);
    extern int one_is_near_shared_alert(Actor4 *);
    extern int one_find_bait(Vector *, Actor4 *);
    extern void one_start_run_around(Actor4 *);
    extern void one_start_go_to_bait(Actor4 *);
    extern void one_update_collision(void);
    extern void one_start_share_alert(Actor4 *);
    extern void one_start_answer_shared_alert(Actor4 *);
    Vector result;
    Character *actor = entity->character;
    float zero = 0.0f;
    one_update_alert(entity);
    one_update_wander(entity);
    actor->move_angle = actor->rotation.v[1];
    one_apply_velocity(entity);
    if (one_find_bait(&result, entity)) {
        one_start_go_to_bait(entity);
        sh3_copy_quad(&entity->target_position, &result);
        return;
    }
    if (entity->attack_cooldown <= 0) {
        if (!enemy_test_shared_flags(214)) {
            if (one_is_player_close(actor)) {
                one_start_close_attack(entity);
                player_get_position(&entity->target_position);
                return;
            }
        } else if (one_can_see_player_near(actor)) {
            one_start_run_around(entity);
            player_get_position(&entity->target_position);
            return;
        }
    }
    if (one_can_see_player(&result, entity, 1.2566371f, 4000.0f) && entity->alert_call_cooldown <= zero) {
        one_start_share_alert(entity);
        sh3_copy_quad(&entity->target_position, &result);
        return;
    }
    if (one_is_near_shared_alert(entity)) {
        one_start_answer_shared_alert(entity);
        return;
    }
    if (one_notices_flashlight(&result, entity)) {
        unsigned short mode = entity->alert_level;
        if (mode == 2 && entity->alert_call_cooldown <= zero) {
            one_start_share_alert(entity);
            sh3_copy_quad(&entity->target_position, &result);
        } else if (mode == 1) {
            one_start_run_around(entity);
        } else {
            one_set_alert((Entity *)entity);
            one_update_height((Entity *)entity);
            one_update_collision();
        }
        return;
    }
    if (one_can_hear_sound(&result, entity)) {
        unsigned short mode = entity->alert_level;
        if (mode == 2 && entity->alert_call_cooldown <= zero) {
            one_start_share_alert(entity);
            sh3_copy_quad(&entity->target_position, &result);
        } else if (mode == 1) {
            one_start_run_around(entity);
        } else {
            one_set_alert((Entity *)entity);
            one_update_height((Entity *)entity);
            one_update_collision();
        }
        return;
    }
    one_update_height((Entity *)entity);
    one_update_collision();
}

void one_action_wander_variant9_normal(Actor4 *entity)
{
    extern void one_update_alert(Actor4 *);
    extern void one_update_wander(Actor4 *);
    extern void one_apply_velocity(Actor4 *);
    extern int one_is_player_close(Character *);
    extern int one_can_see_player_near(Character *);
    extern void one_start_close_attack(Actor4 *);
    extern int one_can_see_player(Vector *, Actor4 *, float, float);
    extern int one_notices_flashlight(Vector *, Actor4 *);
    extern int one_can_hear_sound(Vector *, Actor4 *);
    extern int one_is_near_shared_alert(Actor4 *);
    extern int one_find_bait(Vector *, Actor4 *);
    extern void one_start_run_around(Actor4 *);
    extern void one_start_go_to_bait(Actor4 *);
    extern void one_start_share_alert(Actor4 *);
    extern void one_start_answer_shared_alert(Actor4 *);
    Vector result;
    Character *actor = entity->character;
    float zero = 0.0f;
    one_update_alert(entity);
    one_update_wander(entity);
    actor->move_angle = actor->rotation.v[1];
    one_apply_velocity(entity);
    if (entity->attack_cooldown <= 0) {
        if (!enemy_test_shared_flags(214)) {
            if (one_is_player_close(actor)) {
                one_start_close_attack(entity);
                player_get_position(&entity->target_position);
                return;
            }
        } else if (one_can_see_player_near(actor)) {
            one_start_run_around(entity);
            player_get_position(&entity->target_position);
            return;
        }
    }
    if (!entity->alert_level) {
        if (one_find_bait(&result, entity)) {
            one_start_go_to_bait(entity);
            sh3_copy_quad(&entity->target_position, &result);
            return;
        }
        if (one_can_see_player(&result, entity, 1.2566371f, 4000.0f) && entity->alert_call_cooldown <= zero) {
            one_start_share_alert(entity);
            sh3_copy_quad(&entity->target_position, &result);
            return;
        }
        if (one_is_near_shared_alert(entity)) {
            one_start_answer_shared_alert(entity);
            return;
        }
        if (one_notices_flashlight(&result, entity)) {
            if (entity->alert_level == 2 && entity->alert_call_cooldown <= zero) {
                one_start_share_alert(entity);
                sh3_copy_quad(&entity->target_position, &result);
            } else {
                one_start_run_around(entity);
            }
            return;
        }
        if (one_can_hear_sound(&result, entity)) {
            if (entity->alert_level == 2 && entity->alert_call_cooldown <= zero) {
                one_start_share_alert(entity);
                sh3_copy_quad(&entity->target_position, &result);
            } else {
                one_start_run_around(entity);
            }
            return;
        }
    } else {
        if (one_can_see_player(&result, entity, 1.2566371f, 4000.0f) && entity->alert_call_cooldown <= zero) {
            one_start_share_alert(entity);
            sh3_copy_quad(&entity->target_position, &result);
            return;
        }
        if (one_is_near_shared_alert(entity)) {
            one_start_answer_shared_alert(entity);
            return;
        }
        if (one_notices_flashlight(&result, entity)) {
            if (entity->alert_level == 2 && entity->alert_call_cooldown <= zero) {
                one_start_share_alert(entity);
                sh3_copy_quad(&entity->target_position, &result);
            } else {
                one_start_run_around(entity);
            }
            return;
        }
        if (one_can_hear_sound(&result, entity)) {
            if (entity->alert_level == 2 && entity->alert_call_cooldown <= zero) {
                one_start_share_alert(entity);
                sh3_copy_quad(&entity->target_position, &result);
            } else {
                one_start_run_around(entity);
            }
            return;
        }
        if (one_find_bait(&result, entity)) {
            one_start_go_to_bait(entity);
            sh3_copy_quad(&entity->target_position, &result);
            return;
        }
    }
    one_update_height((Entity *)entity);
    one_update_collision((Entity_21a100 *)entity);
}

void one_action_wander_variant9_hard(Actor4 *entity)
{
    extern void one_update_alert(Actor4 *);
    extern void one_update_wander(Actor4 *);
    extern void one_apply_velocity(Actor4 *);
    extern int one_is_player_close(Character *);
    extern int one_can_see_player_near(Character *);
    extern void one_start_close_attack(Actor4 *);
    extern void one_start_share_alert_and_wait(Actor4 *);
    extern int one_can_see_player(Vector *, Actor4 *, float, float);
    extern int one_notices_flashlight(Vector *, Actor4 *);
    extern int one_can_hear_sound(Vector *, Actor4 *);
    extern int one_is_near_shared_alert(Actor4 *);
    extern int one_find_bait(Vector *, Actor4 *);
    extern void one_start_run_around(Actor4 *);
    extern void one_start_go_to_bait(Actor4 *);
    extern void one_start_share_alert(Actor4 *);
    extern void one_start_answer_shared_alert(Actor4 *);
    Vector result;
    Character *actor = entity->character;
    float zero = 0.0f;
    one_update_alert(entity);
    one_update_wander(entity);
    actor->move_angle = actor->rotation.v[1];
    one_apply_velocity(entity);
    if (entity->attack_cooldown <= 0) {
        if (!enemy_test_shared_flags(214)) {
            if (one_is_player_close(actor)) {
                one_start_close_attack(entity);
                player_get_position(&entity->target_position);
                return;
            }
        } else if (one_can_see_player_near(actor) && entity->alert_call_cooldown <= 0) {
            one_start_share_alert_and_wait(entity);
            player_get_position(&entity->target_position);
            return;
        }
    }
    if (one_can_see_player(&result, entity, 1.2566371f, 4000.0f) && entity->alert_call_cooldown <= zero) {
        one_start_share_alert(entity);
        sh3_copy_quad(&entity->target_position, &result);
        return;
    }
    if (one_is_near_shared_alert(entity)) {
        one_start_answer_shared_alert(entity);
        return;
    }
    if (one_notices_flashlight(&result, entity)) {
        if (entity->alert_level && entity->alert_call_cooldown <= zero) {
            one_start_share_alert(entity);
            sh3_copy_quad(&entity->target_position, &result);
        } else {
            one_start_run_around(entity);
        }
        return;
    }
    if (one_can_hear_sound(&result, entity)) {
        if (entity->alert_level && entity->alert_call_cooldown <= zero) {
            one_start_share_alert(entity);
            sh3_copy_quad(&entity->target_position, &result);
        } else {
            one_start_run_around(entity);
        }
        return;
    }
    if (one_find_bait(&result, entity)) {
        one_start_go_to_bait(entity);
        sh3_copy_quad(&entity->target_position, &result);
        return;
    }
    one_update_height((Entity *)entity);
    one_update_collision((Entity_21a100 *)entity);
}

static inline int search(float distance, float angle, Vector *point, Actor4 *actor)
{
    extern int one_notice_target(Vector *, Actor4 *, float, float);
    return one_notice_target(point, actor, angle, distance);
}
static inline void initialize(float high, float low, Actor4 *actor)
{
    extern void one_run_in_random_directions(Actor4 *, float, float);
    one_run_in_random_directions(actor, low, high);
}
void one_action_run_around_easy(Actor4 *actor)
{
    extern void one_update_alert(Actor4 *);
    extern void one_apply_velocity(Actor4 *);
    extern void one_sync_animation_to_speed(char *arg0);
    extern int one_find_bait(Vector *, Actor4 *);
    extern void one_start_go_to_bait(Actor4 *);
    extern int one_is_player_close(Character *);
    extern int one_can_leap_at_player(Character *);
    extern int one_can_see_player_near(Character *);
    extern void one_start_close_attack(Actor4 *);
    extern void one_start_leap_attack(Actor4 *);
    extern void one_start_run_around(Actor4 *);
    extern void one_start_pursuit(Actor4 *);
    Character *model = actor->character;
    Vector point;
    float distance;
    float limit;

    one_update_alert(actor);
    initialize(limit = 2500.0f, 1500.0f, actor);
    model->move_angle = model->rotation.v[1];
    one_apply_velocity(actor);
    one_sync_animation_to_speed((void *)model);
    if (one_find_bait(&point, actor)) {
        one_start_go_to_bait(actor);
        sh3_copy_quad(&actor->target_position, &point);
        return;
    }
    if (actor->attack_cooldown <= 0.0f) {
        if (!enemy_test_shared_flags(0xd6)) {
            if (one_is_player_close(model)) {
                one_start_close_attack(actor);
                player_get_position(&actor->target_position);
                return;
            }
            if (one_can_leap_at_player(model) && math_random_float() <= 0.05f) {
                one_start_leap_attack(actor);
                player_get_position(&actor->target_position);
                return;
            }
        } else if (one_can_see_player_near(model)) {
            one_start_run_around(actor);
            player_get_position(&actor->target_position);
            return;
        }
    }
    if (search(distance = 4000.0f, 1.2566371f, &point, actor)) {
        one_start_pursuit(actor);
        sh3_copy_quad(&actor->target_position, &point);
    } else {
        if (actor->alert_level == 0)
            one_start_wander((void *)actor);
        one_update_height((Entity *)actor);
        one_update_collision((Entity_21a100 *)actor);
    }
}

static inline void updateRange(float nearLimit, float farLimit, Actor4 *entity)
{
    extern void one_run_in_random_directions(Actor4 *, float, float);
    one_run_in_random_directions(entity, nearLimit, farLimit);
}
void one_action_run_around_normal(Actor4 *entity)
{
    extern void one_update_alert(Actor4 *);
    extern void one_apply_velocity(Actor4 *);
    extern int one_is_player_close(Character *);
    extern int one_can_see_player_near(Character *);
    extern void one_start_close_attack(Actor4 *);
    extern int one_is_near_shared_alert(Actor4 *);
    extern int one_find_bait(Vector *, Actor4 *);
    extern void one_start_pursuit(Actor4 *);
    extern void one_start_run_around(Actor4 *);
    extern void one_start_go_to_bait(Actor4 *);
    extern void one_sync_animation_to_speed(char *arg0);
    extern int one_can_leap_at_player(Character *);
    extern int one_notice_target(Vector *, Actor4 *, float, float);
    extern void one_start_leap_attack(Actor4 *);
    Vector result;
    Character *actor = entity->character;
    float zero = 0.0f;
    float nearLimit, farLimit;
    one_update_alert(entity);
    updateRange(nearLimit = 1500.0f, farLimit = 2500.0f, entity);
    actor->move_angle = actor->rotation.v[1];
    one_apply_velocity(entity);
    one_sync_animation_to_speed((void *)actor);
    if (entity->attack_cooldown <= zero) {
        if (!enemy_test_shared_flags(214)) {
            if (one_is_player_close(actor)) {
                one_start_close_attack(entity);
                player_get_position(&entity->target_position);
                return;
            }
            if (one_can_leap_at_player(actor) && math_random_float() <= 0.15f) {
                one_start_leap_attack(entity);
                player_get_position(&entity->target_position);
                return;
            }
        } else if (one_can_see_player_near(actor)) {
            one_start_run_around(entity);
            player_get_position(&entity->target_position);
            return;
        }
    }
    if (one_notice_target(&result, entity, 1.2566371f, 4000.0f)) {
        one_start_pursuit(entity);
        sh3_copy_quad(&entity->target_position, &result);
        return;
    }
    if (one_is_near_shared_alert(entity) && math_random_float() <= 0.5f) {
        one_start_pursuit(entity);
        return;
    }
    if (one_find_bait(&result, entity)) {
        one_start_go_to_bait(entity);
        sh3_copy_quad(&entity->target_position, &result);
        return;
    }
    if (!entity->alert_level)
        one_start_wander((void *)entity);
    one_update_height((Entity *)entity);
    one_update_collision((Entity_21a100 *)entity);
}

void one_action_run_around_variant9_hard(Actor4 *actor)
{
    extern void one_update_alert(Actor4 *);
    extern void one_apply_velocity(Actor4 *);
    extern void one_sync_animation_to_speed(char *arg0);
    extern int one_find_bait(Vector *, Actor4 *);
    extern void one_start_go_to_bait(Actor4 *);
    extern int one_is_player_close(Character *);
    extern int one_can_leap_at_player(Character *);
    extern int one_can_see_player_near(Character *);
    extern int one_is_near_shared_alert(Actor4 *);
    extern void one_start_close_attack(Actor4 *);
    extern void one_start_leap_attack(Actor4 *);
    extern void one_start_share_alert_and_wait(Actor4 *);
    extern int one_notice_target(Vector *, Actor4 *, float, float);
    extern void one_start_share_alert(Actor4 *);
    extern void one_start_answer_shared_alert(Actor4 *);
    Character *model = actor->character;
    Vector point;
    float limit;

    one_update_alert(actor);
    initialize_21dbd0(limit = 3000.0f, 2000.0f, actor);
    model->move_angle = model->rotation.v[1];
    one_apply_velocity(actor);
    one_sync_animation_to_speed((void *)model);
    if (actor->attack_cooldown <= 0.0f) {
        if (!enemy_test_shared_flags(0xd6)) {
            if (one_is_player_close(model)) {
                one_start_close_attack(actor);
                player_get_position(&actor->target_position);
                return;
            }
            if (one_can_leap_at_player(model)) {
                one_start_leap_attack(actor);
                player_get_position(&actor->target_position);
                return;
            }
        } else if (one_can_see_player_near(model) && actor->alert_call_cooldown <= 0.0f) {
            one_start_share_alert_and_wait(actor);
            player_get_position(&actor->target_position);
            return;
        }
    }
    if (one_notice_target(&point, actor, 1.2566371f, 4000.0f) && actor->alert_call_cooldown <= 0.0f) {
        one_start_share_alert(actor);
        sh3_copy_quad(&actor->target_position, &point);
    } else if (one_is_near_shared_alert(actor)) {
        one_start_answer_shared_alert(actor);
    } else if (one_find_bait(&point, actor)) {
        one_start_go_to_bait(actor);
        sh3_copy_quad(&actor->target_position, &point);
    } else {
        if (actor->alert_level == 0)
            one_start_wander((void *)actor);
        one_update_height((Entity *)actor);
        one_update_collision((Entity_21a100 *)actor);
    }
}

void one_move_to_target(Entity *actor, int animation, unsigned short after,
                  float speed, float reach, float turn, float broad, float narrow)
{
    extern void one_play_animation(Entity *, int, int);
    Character *motion = actor->character;
    Vector delta, result, ground, end;

    switch (actor->action_step) {
    case 0:
        if (actor->current_animation != animation)
            one_play_animation(actor, animation, 1);
        motion->speed = speed;
        actor->phase_timer = 0.0f;
        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= 150.0f;
        ground.v[3] = 1.0f;
        sh3_copy_quad(&end, &actor->target_position);
        end.v[1] -= 150.0f;
        end.v[3] = 1.0f;
        if (enemy_find_detour_eight_way(&result, motion, &ground, &end, reach * actor->sight_scale)) {
            result.v[1] += 150.0f;
            sh3_copy_quad(&actor->destination, &result);
            ++actor->action_step;
        } else {
            enemy_set_action(actor, after);
            return;
        }
    case 1: {
        float target, radius;
        actor->phase_timer += frame_get_seconds();
        if (!(actor->phase_timer < 3.0f)) {
            actor->phase_timer = 0.0f;
            motion->speed = 0.5f * speed;
            actor->action_step = 2;
        }
        sh3_vec_direction(&motion->position, &actor->destination, &delta);
        target = math_vector_heading(&delta);
        if (enemy_turn_toward_angle(&motion->rotation.v[1], motion->rotation.v[1], target, turn * frame_get_seconds()))
            actor->phase_timer = 0.0f;

        if (sh3_spatial_distance(actor->target_position.v, motion->position.v) <= 500.0f) {
            enemy_set_action(actor, after);
            break;
        }

        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= 150.0f;
        ground.v[3] = 1.0f;
        radius = reach * actor->sight_scale;
        if (sh3_spatial_distance(actor->destination.v, motion->position.v) <= 500.0f) {
            float angle;
            sh3_copy_quad(&end, &actor->target_position);
            end.v[1] -= 150.0f;
            end.v[3] = 1.0f;
            if (enemy_find_detour_eight_way(&result, motion, &ground, &end, radius)) {
                result.v[1] += 150.0f;
                sh3_vec_direction(&motion->position, &result, &delta);
                angle = math_wrap_angle(motion->rotation.v[1] - math_vector_heading(&delta));
                if (!(angle < -0.7853982f) && angle <= 0.7853982f) {
                    enemy_set_action(actor, after);
                    break;
                }
                sh3_copy_quad(&actor->destination, &result);
            } else {
                enemy_set_action(actor, after);
            }
        } else {
            sh3_copy_quad(&end, &actor->destination);
            end.v[1] -= 150.0f;
            end.v[3] = 1.0f;
            if (enemy_find_detour_by_angle(&result, motion, &ground, &end, broad, narrow, radius)) {
                result.v[1] += 150.0f;
                sh3_copy_quad(&actor->destination, &result);
            } else {
                enemy_set_action(actor, after);
            }
        }
        break;
    }
    case 2: {
        float target, radius;
        sh3_vec_direction(&motion->position, &actor->destination, &delta);
        target = math_vector_heading(&delta);
        if (enemy_turn_toward_angle(&motion->rotation.v[1], motion->rotation.v[1], target, turn * frame_get_seconds())) {
            motion->speed = speed;
            actor->action_step = 1;
        }

        if (sh3_spatial_distance(actor->target_position.v, motion->position.v) <= 500.0f) {
            enemy_set_action(actor, after);
            break;
        }

        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= 150.0f;
        ground.v[3] = 1.0f;
        radius = reach * actor->sight_scale;
        if (sh3_spatial_distance(actor->destination.v, motion->position.v) <= 500.0f) {
            float angle;
            sh3_copy_quad(&end, &actor->target_position);
            end.v[1] -= 150.0f;
            end.v[3] = 1.0f;
            if (enemy_find_detour_eight_way(&result, motion, &ground, &end, radius)) {
                result.v[1] += 150.0f;
                sh3_vec_direction(&motion->position, &result, &delta);
                angle = math_wrap_angle(motion->rotation.v[1] - math_vector_heading(&delta));
                if (!(angle < -0.7853982f) && angle <= 0.7853982f) {
                    enemy_set_action(actor, after);
                    break;
                }
                sh3_copy_quad(&actor->destination, &result);
                motion->speed = speed;
                actor->action_step = 1;
            } else {
                enemy_set_action(actor, after);
            }
        } else {
            sh3_copy_quad(&end, &actor->destination);
            end.v[1] -= 150.0f;
            end.v[3] = 1.0f;
            if (enemy_find_detour_by_angle(&result, motion, &ground, &end, broad, narrow, radius)) {
                result.v[1] += 150.0f;
                sh3_copy_quad(&actor->destination, &result);
                motion->speed = speed;
                actor->action_step = 1;
            } else {
                enemy_set_action(actor, after);
            }
        }
        break;
    }
    }
}

static inline void configure(float maxAngle, float nearLimit, float minAngle,
                             float speed, float farLimit, Entity *entity)
{
    one_move_to_target(entity, 0x138c, 2, nearLimit, farLimit, speed, maxAngle, minAngle);
}
void one_run_to_target(Entity *entity)
{
    float farLimit, speed, minAngle, nearLimit, maxAngle;
    configure(maxAngle = 0.7853982f, nearLimit = 1500.0f, minAngle = 0.3926991f,
              speed = 3.0f, farLimit = 2500.0f, entity);
}

void one_run_to_target_fast(char *entity)
{
    float farLimit, speed, minAngle, nearLimit, maxAngle;
    configure(maxAngle = 0.7853982f, nearLimit = 2000.0f, minAngle = 0.3926991f,
              speed = 3.0f, farLimit = 3000.0f, (Entity *)entity);
}

static inline void configure_21e930(float maxAngle, float nearLimit, float minAngle, float speed, float farLimit, Entity *entity)
{
    one_move_to_target(entity, 0x1389, 1, nearLimit, farLimit, speed, maxAngle, minAngle);
}
void one_walk_to_target(char *entity)
{
    float farLimit, speed, minAngle, nearLimit, maxAngle;
    configure_21e930(maxAngle = 0.7853982f, nearLimit = 500.0f, minAngle = 0.3926991f,
              speed = 1.5f, farLimit = 2000.0f, (Entity *)entity);
}

void one_action_pursue_easy(Actor4 *actor)
{
    extern void one_run_to_target(Actor4 *);
    extern void one_apply_velocity(Actor4 *);
    extern void one_sync_animation_to_speed(char *arg0);
    extern int one_find_bait(Vector *, Actor4 *);
    extern void one_start_go_to_bait(Actor4 *);
    extern int one_is_player_close(Character *);
    extern int one_can_leap_at_player(Character *);
    extern int one_can_see_player_near(Character *);
    extern void one_start_close_attack(Actor4 *);
    extern void one_start_leap_attack(Actor4 *);
    extern void one_start_run_around(Actor4 *);
    extern int one_notice_target(Vector *, Actor4 *, float, float);
    Character *model = actor->character;
    Vector point;

    one_run_to_target(actor);
    model->move_angle = model->rotation.v[1];
    one_apply_velocity(actor);
    one_sync_animation_to_speed((void *)model);
    if (one_find_bait(&point, actor)) {
        one_start_go_to_bait(actor);
        sh3_copy_quad(&actor->target_position, &point);
        return;
    }
    if (actor->attack_cooldown <= 0.0f) {
        if (!enemy_test_shared_flags(0xde)) {
            if (one_is_player_close(model)) {
                one_start_close_attack(actor);
                player_get_position(&actor->target_position);
                return;
            }
            if (one_can_leap_at_player(model) && math_random_float() <= 0.05f) {
                one_start_leap_attack(actor);
                player_get_position(&actor->target_position);
                return;
            }
        } else if (one_can_see_player_near(model)) {
            one_start_run_around(actor);
            player_get_position(&actor->target_position);
            return;
        }
    }
    if (one_notice_target(&point, actor, 1.2566371f, 4000.0f)) {
        if (!(sh3_distance3(point.v, actor->target_position.v) < 500.0f)) {
            enemy_set_action(actor, 3);
            sh3_copy_quad(&actor->target_position, &point);
        }
    }
    one_update_height((Entity *)actor);
    one_update_collision((Entity_21a100 *)actor);
}

void one_action_pursue_normal(Control *p)
{
    extern void one_run_to_target(Control *);
    extern void one_apply_velocity(Control *);
    extern void one_sync_animation_to_speed(char *arg0);
    extern int one_is_player_close(float *);
    extern int one_can_leap_at_player(float *);
    extern int one_can_reach_downed_player(float *);
    extern int one_can_see_player_near(float *);
    extern void one_start_close_attack(Control *);
    extern void one_start_leap_attack(Control *);
    extern void one_start_attack_downed_player(Control *);
    extern void one_start_run_around(Control *);
    extern int one_notice_target(Vector *,Control *,float,float);
    float *a=p->character;
    Vector target;
    one_run_to_target(p);
    a[0x110/4]=a[0x34/4];
    one_apply_velocity(p);
    one_sync_animation_to_speed((void *)a);
    if(p->attack_cooldown<=0.0f){
        if(!enemy_test_shared_flags(0xd6)){
            if(enemy_test_shared_flags(8)){
                if(one_can_reach_downed_player(a) && math_random_float()<=0.15f){
                    one_start_attack_downed_player(p);
                    player_get_position(&p->target_position);
                    return;
                }
            } else {
                if(one_is_player_close(a)){
                    one_start_close_attack(p);
                    player_get_position(&p->target_position);
                    return;
                }
                if(one_can_leap_at_player(a) && math_random_float()<=0.15f){
                    one_start_leap_attack(p);
                    player_get_position(&p->target_position);
                    return;
                }
            }
        } else if(one_can_see_player_near(a)){
            one_start_run_around(p);
            player_get_position(&p->target_position);
            return;
        }
    }
    if(one_notice_target(&target,p,1.2566371f,4000.0f)){
        if (!(sh3_distance3(target.v, p->target_position.v) < 500.0f)) {
            enemy_set_action(p, 3);
            sh3_copy_quad(&p->target_position, &target);
        }
    }
    one_update_height((Entity *)p);
    one_update_collision((Entity_21a100 *)p);
}

static inline int search_21ed80(float distance, float angle, Vector *point, Entity *actor)
{
    extern int one_notice_target(Vector *, Entity *, float, float);
    return one_notice_target(point, actor, angle, distance);
}
void one_action_pursue_hard(Entity *actor)
{
    extern void one_run_to_target(Entity *);
    extern void one_apply_velocity(Entity *);
    extern void one_sync_animation_to_speed(char *arg0);
    extern int one_is_player_close(Character *);
    extern int one_can_leap_at_player(Character *);
    extern int one_can_see_player_near(Character *);
    extern int one_can_reach_downed_player(Character *);
    extern void one_start_attack_downed_player(Entity *);
    extern void one_start_close_attack(Entity *);
    extern void one_start_leap_attack(Entity *);
    extern void one_start_share_alert_and_wait(Entity *);
    Character *model = actor->character;
    Vector point;
    float distance;

    one_run_to_target(actor);
    model->move_angle = model->rotation.v[1];
    one_apply_velocity(actor);
    one_sync_animation_to_speed((void *)model);
    if (actor->attack_cooldown <= 0.0f) {
        if (!enemy_test_shared_flags(0xd6)) {
            if (enemy_test_shared_flags(8)) {
                if (one_can_reach_downed_player(model)) {
                    one_start_attack_downed_player(actor);
                    player_get_position(&actor->target_position);
                    return;
                }
            } else {
                if (one_is_player_close(model)) {
                    one_start_close_attack(actor);
                    player_get_position(&actor->target_position);
                    return;
                }
                if (one_can_leap_at_player(model)) {
                    one_start_leap_attack(actor);
                    player_get_position(&actor->target_position);
                    return;
                }
            }
        } else if (one_can_see_player_near(model) && actor->alert_call_cooldown <= 0.0f) {
            one_start_share_alert_and_wait(actor);
            player_get_position(&actor->target_position);
            return;
        }
    }
    if (search_21ed80(distance = 4000.0f, 1.2566371f, &point, actor)) {
        if (!(sh3_distance3(point.v, actor->target_position.v) < 500.0f)) {
            enemy_set_action(actor, 3);
            sh3_copy_quad(&actor->target_position, &point);
        }
    }
    one_update_height(actor);
    one_update_collision((Entity_21a100 *)actor);
}

void one_action_pursue_variant9_easy(Actor4 *actor)
{
    extern void one_apply_velocity(Actor4 *);
    extern void one_sync_animation_to_speed(char *arg0);
    extern int one_find_bait(Vector *, Actor4 *);
    extern void one_start_go_to_bait(Actor4 *);
    extern int one_is_player_close(Character *);
    extern int one_can_leap_at_player(Character *);
    extern int one_can_see_player_near(Character *);
    extern void one_start_close_attack(Actor4 *);
    extern void one_start_leap_attack(Actor4 *);
    extern void one_start_run_around(Actor4 *);
    extern int one_notice_target(Vector *, Actor4 *, float, float);
    Character *model = actor->character;
    Vector point;

    one_run_to_target_fast((void *)actor);
    model->move_angle = model->rotation.v[1];
    one_apply_velocity(actor);
    one_sync_animation_to_speed((void *)model);
    if (one_find_bait(&point, actor)) {
        one_start_go_to_bait(actor);
        sh3_copy_quad(&actor->target_position, &point);
        return;
    }
    if (actor->attack_cooldown <= 0.0f) {
        if (!enemy_test_shared_flags(0xde)) {
            if (one_is_player_close(model)) {
                one_start_close_attack(actor);
                player_get_position(&actor->target_position);
                return;
            }
            if (one_can_leap_at_player(model) && math_random_float() <= 0.1f) {
                one_start_leap_attack(actor);
                player_get_position(&actor->target_position);
                return;
            }
        } else if (one_can_see_player_near(model)) {
            one_start_run_around(actor);
            player_get_position(&actor->target_position);
            return;
        }
    }
    if (one_notice_target(&point, actor, 1.2566371f, 4000.0f)) {
        if (!(sh3_distance3(point.v, actor->target_position.v) < 500.0f)) {
            enemy_set_action(actor, 3);
            sh3_copy_quad(&actor->target_position, &point);
        }
    }
    one_update_height((Entity *)actor);
    one_update_collision((Entity_21a100 *)actor);
}

void one_action_pursue_variant9_normal(Control *p)
{
    extern void one_apply_velocity(Control *);
    extern void one_sync_animation_to_speed(char *arg0);
    extern int one_is_player_close(float *);
    extern int one_can_leap_at_player(float *);
    extern int one_can_reach_downed_player(float *);
    extern int one_can_see_player_near(float *);
    extern void one_start_close_attack(Control *);
    extern void one_start_leap_attack(Control *);
    extern void one_start_attack_downed_player(Control *);
    extern void one_start_run_around(Control *);
    extern int one_notice_target(Vector *,Control *,float,float);
    float *a=p->character;
    Vector target;
    one_run_to_target_fast((void *)p);
    a[0x110/4]=a[0x34/4];
    one_apply_velocity(p);
    one_sync_animation_to_speed((void *)a);
    if(p->attack_cooldown<=0.0f){
        if(!enemy_test_shared_flags(0xd6)){
            if(enemy_test_shared_flags(8)){
                if(one_can_reach_downed_player(a) && math_random_float()<=0.15f){
                    one_start_attack_downed_player(p);
                    player_get_position(&p->target_position);
                    return;
                }
            } else {
                if(one_is_player_close(a)){
                    one_start_close_attack(p);
                    player_get_position(&p->target_position);
                    return;
                }
                if(one_can_leap_at_player(a) && math_random_float()<=0.3f){
                    one_start_leap_attack(p);
                    player_get_position(&p->target_position);
                    return;
                }
            }
        } else if(one_can_see_player_near(a)){
            one_start_run_around(p);
            player_get_position(&p->target_position);
            return;
        }
    }
    if(one_notice_target(&target,p,1.2566371f,4000.0f)){
        if (!(sh3_distance3(target.v, p->target_position.v) < 500.0f)) {
            enemy_set_action(p, 3);
            sh3_copy_quad(&p->target_position, &target);
        }
    }
    one_update_height((Entity *)p);
    one_update_collision((Entity_21a100 *)p);
}

void one_action_pursue_variant9_hard(Entity *actor)
{
    extern void one_apply_velocity(Entity *);
    extern void one_sync_animation_to_speed(char *arg0);
    extern int one_is_player_close(Character *);
    extern int one_can_leap_at_player(Character *);
    extern int one_can_see_player_near(Character *);
    extern int one_can_reach_downed_player(Character *);
    extern void one_start_attack_downed_player(Entity *);
    extern void one_start_close_attack(Entity *);
    extern void one_start_leap_attack(Entity *);
    extern void one_start_share_alert_and_wait(Entity *);
    Character *model = actor->character;
    Vector point;
    float distance;

    one_run_to_target_fast((void *)actor);
    model->move_angle = model->rotation.v[1];
    one_apply_velocity(actor);
    one_sync_animation_to_speed((void *)model);
    if (actor->attack_cooldown <= 0.0f) {
        if (!enemy_test_shared_flags(0xd6)) {
            if (enemy_test_shared_flags(8)) {
                if (one_can_reach_downed_player(model)) {
                    one_start_attack_downed_player(actor);
                    player_get_position(&actor->target_position);
                    return;
                }
            } else {
                if (one_is_player_close(model)) {
                    one_start_close_attack(actor);
                    player_get_position(&actor->target_position);
                    return;
                }
                if (one_can_leap_at_player(model)) {
                    one_start_leap_attack(actor);
                    player_get_position(&actor->target_position);
                    return;
                }
            }
        } else if (one_can_see_player_near(model) && actor->alert_call_cooldown <= 0.0f) {
            one_start_share_alert_and_wait(actor);
            player_get_position(&actor->target_position);
            return;
        }
    }
    if (search_21ed80(distance = 4000.0f, 1.2566371f, &point, actor)) {
        if (!(sh3_distance3(point.v, actor->target_position.v) < 500.0f)) {
            enemy_set_action(actor, 3);
            sh3_copy_quad(&actor->target_position, &point);
        }
    }
    one_update_height(actor);
    one_update_collision((Entity_21a100 *)actor);
}

void one_run_away_from_player(Actor4 *entity, int transition, float distanceLimit,
                  float radius, float threshold)
{
    extern void one_play_animation(Actor4 *, int, int);
    extern float enemy_get_angle_to_player(const Vector *);
    extern void one_start_run_around(Actor4 *);
    Character *actor = entity->character;
    Vector ground, endpoint, result, difference;
    switch (entity->action_step) {
    case 0:
        if (entity->current_animation != 0x138c)
            one_play_animation(entity, 0x138c, 1);
        actor->speed = distanceLimit;
        entity->target_yaw = math_wrap_angle(3.1415927f + (enemy_get_angle_to_player(&actor->position) - actor->rotation.v[1]));
        ++entity->action_step;
    case 1:
        {
            float elapsed = frame_get_seconds();
            if (enemy_turn_toward_angle(&actor->rotation.v[1], actor->rotation.v[1], entity->target_yaw, 3.0f * elapsed))
                ++entity->action_step;
        }
        break;
    case 2: {
        float scaledRadius;
        sh3_copy_quad(&ground, &actor->position);
        ground.v[1] -= 150.0f;
        scaledRadius = radius * entity->sight_scale;
        math_heading_to_scaled_vector(&endpoint, actor->rotation.v[1], scaledRadius);
        sh3_vu_add4(&endpoint, &ground, &endpoint);
        switch (enemy_find_detour_by_angle(&result, actor, &ground, &endpoint, 0.7853982f, 0.3926991f, scaledRadius)) {
        case 0:
            one_start_run_around(entity);
            break;
        case 1:
            sh3_vec_direction(&ground, &result, &difference);
            entity->target_yaw = math_vector_heading(&difference);
            entity->action_step = 1;
            break;
        case 2:
            break;
        }
        if (!(enemy_get_distance_to_player(&actor->position) < threshold))
            enemy_set_action(entity, (unsigned short)transition);
        break;
    }
    }
}

static inline void updateRanges(float middle, Actor4 *object, int mode, float nearDistance, float farDistance)
{
    extern void one_run_away_from_player(Actor4 *, int, float, float, float);
    one_run_away_from_player(object, mode, nearDistance, middle, farDistance);
}
void one_action_retreat_easy(Actor4 *a0) {
    extern void one_apply_velocity(Actor4 *);
    extern void one_sync_animation_to_speed(char *arg0);
    Character *ent = a0->character;
    float middle;
    updateRanges(middle = 2500.0f, a0, 1, 1500.0f, 3000.0f);
    ent->move_angle = ent->rotation.v[1];
    one_apply_velocity(a0);
    one_sync_animation_to_speed((void *)ent);
    one_update_height((Entity *)a0);
    one_update_collision((Entity_21a100 *)a0);
}

void one_action_retreat_normal(Actor4 *a0) {
    extern void one_apply_velocity(Actor4 *);
    extern void one_sync_animation_to_speed(char *arg0);
    Character *ent = a0->character;
    float middle;
    updateRanges(middle = 2500.0f, a0, 2, 1500.0f, 3000.0f);
    ent->move_angle = ent->rotation.v[1];
    one_apply_velocity(a0);
    one_sync_animation_to_speed((void *)ent);
    one_update_height((Entity *)a0);
    one_update_collision((Entity_21a100 *)a0);
}

/* The three floating-point parameters are inferred distance thresholds. */
static inline void configure_21f9c0(float middle, Actor4 *object, int mode, float near, float far)
{
    extern void one_run_away_from_player(Actor4 *, int, float, float, float);
    one_run_away_from_player(object, mode, near, middle, far);
}
void one_action_retreat_variant9_easy(Actor4 *a0) {
    extern void one_apply_velocity(Actor4 *);
    extern void one_sync_animation_to_speed(char *arg0);
    Character *ent = a0->character;
    float middle;
    configure_21f9c0(middle = 3000.0f, a0, 1, 2000.0f, 5000.0f);
    ent->move_angle = ent->rotation.v[1];
    one_apply_velocity(a0);
    one_sync_animation_to_speed((void *)ent);
    one_update_height((Entity *)a0);
    one_update_collision((Entity_21a100 *)a0);
}

void one_action_retreat_variant9_normal(Actor4 *a0) {
    extern void one_apply_velocity(Actor4 *);
    extern void one_sync_animation_to_speed(char *arg0);
    Character *ent = a0->character;
    float middle;
    updateRanges(middle = 3000.0f, a0, 2, 2000.0f, 5000.0f);
    ent->move_angle = ent->rotation.v[1];
    one_apply_velocity(a0);
    one_sync_animation_to_speed((void *)ent);
    one_update_height((Entity *)a0);
    one_update_collision((Entity_21a100 *)a0);
}

void one_action_share_alert(Actor3 *a0) {
    extern void one_play_animation(Actor3 *, int, int);
    extern void enemy_clear_shared_alert(Actor3 *);
    extern void one_set_alert(Actor3 *);
    extern int one_notice_target(Vec4 *, Actor3 *, float, float);
    extern void one_apply_velocity(Actor3 *);
    Pose *ent = a0->character;
    Vec4 buf;
    switch (a0->action_step) {
    case 0:
        ent->f104 = 0;
        one_play_animation(a0, 0x13a7, 1);
        enemy_set_shared_alert(a0);
        player_get_position(&a0->target_position);
        one_play_sound(0x427b, (char *)ent + 0x20, 1.0f);
        a0->alert_call_cooldown = 10.0f;
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_clear_shared_alert(a0);
            enemy_set_action(a0, 3);
            one_set_alert(a0);
        }
        if (one_notice_target(&buf, a0, 1.2566371f, 4000.0f)) {
            sh3_copy_quad(&a0->target_position, &buf);
        }
        break;
    }
    one_apply_velocity(a0);
    one_update_height((Entity *)a0);
    one_update_collision((Entity_21a100 *)a0);
}

int one_can_see_player_near(unsigned char * object0)
{
    float value0;

    value0 = *(float *)(object0 + 0x34);
    return enemy_can_see_player_unobstructed(object0, (object0 + 0x20), value0, 0.7853982f, 1900.0f);
}

int one_is_near_shared_alert(Actor_21fd70 *actor)
{
    if (enemy_get_shared_alert(actor->target_position)) {
        float distance = sh3_distance3(actor->character->position, actor->target_position);
        if (distance <= actor->alert_join_distance)
            return 1;
    }
    return 0;
}

void one_action_answer_shared_alert(Obj_21fe00 *a0) {
    extern void one_play_animation(Obj_21fe00 *, int, int);
    extern void one_apply_velocity(void *);
    Pose *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        ent->f104 = 0;
        one_play_animation(a0, 0x1388, 1);
        a0->action_step++;
    case 1:
        if (!enemy_get_shared_alert(a0->target_position)) {
            one_play_animation(a0, 0x13a7, 1);
            one_play_sound(0x427b, (char *)ent + 0x20, 1.0f);
            a0->alert_call_cooldown = 10.0f;
            a0->action_step++;
        }
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            if (math_random_float() <= a0->alert_follow_chance) {
                enemy_set_action(a0, 3);
                one_set_alert((Entity *)a0);
            } else {
                enemy_set_action(a0, 1);
            }
        }
        break;
    }
    one_apply_velocity(a0);
    one_update_height((Entity *)a0);
    one_update_collision((Entity_21a100 *)a0);
}

void one_react_to_noise_easy(Obj_21ff20 *a0, int a1) {
    extern int one_can_see_player(Vec4 *, Obj_21ff20 *, float, float);
    extern int one_notices_flashlight(void *, void *);
    extern void one_set_alert(Obj_21ff20 *);
    Character *ent = a0->character;
    Vec4 v;
    switch (a0->action_step) {
    case 0:
        ent->speed = 0.0f;
        one_play_animation((void *)a0, 0x13a9, 1);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (one_can_see_player(&v, a0, 1.2566371f, 4000.0f)) {
            sh3_copy_quad(&a0->target_position, &v);
            a0->action_step = 3;
        } else if (one_notices_flashlight(&v, a0)) {
            sh3_copy_quad(&a0->target_position, &v);
            a0->action_step = 3;
        } else if (character_is_animation_finished(ent)) {
            if (one_find_bait(&a0->target_position, (unsigned char *)a0)) {
                enemy_set_action(a0, 9);
            } else {
                enemy_set_action(a0, 1);
            }
        }
        break;
    case 3:
        if (one_notices_flashlight(&v, a0)) {
            sh3_copy_quad(&a0->target_position, &v);
        }
        if (one_can_see_player(&v, a0, 1.2566371f, 4000.0f)) {
            sh3_copy_quad(&a0->target_position, &v);
        }
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, (unsigned short)a1);
            one_set_alert(a0);
        }
        break;
    }
}

void one_react_to_noise_normal(Obj_2200d0 *a0, int a1) {
    extern void one_play_animation(Obj_2200d0 *, int, int);
    extern int one_can_see_player(Vec_2200d0 *, Obj_2200d0 *, float, float);
    extern int one_notices_flashlight(Vec_2200d0 *, Obj_2200d0 *);
    Character *ent = a0->character;
    Vec_2200d0 v;
    switch (a0->action_step) {
    case 0:
        ent->speed = 0.0f;
        one_play_animation(a0, 0x13a9, 1);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (one_can_see_player(&v, a0, 1.2566371f, 4000.0f)) {
            sh3_copy_quad(&a0->target_position, &v);
            a0->action_step = 3;
        } else if (one_notices_flashlight(&v, a0)) {
            sh3_copy_quad(&a0->target_position, &v);
            a0->action_step = 3;
        } else if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 2);
            one_set_alert((Entity *)a0);
        }
        break;
    case 3:
        if (one_notices_flashlight(&v, a0)) {
            sh3_copy_quad(&a0->target_position, &v);
        }
        if (one_can_see_player(&v, a0, 1.2566371f, 4000.0f)) {
            sh3_copy_quad(&a0->target_position, &v);
        }
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, (unsigned short)a1);
            one_set_alert((Entity *)a0);
        }
        break;
    }
}

void one_react_to_noise_hard(Obj_21ff20 *a0, int a1) {
    extern void one_play_animation(Obj_21ff20 *, int, int);
    extern int one_can_see_player(Vec4 *, Obj_21ff20 *, float, float);
    extern int one_notices_flashlight(Vec4 *, Obj_21ff20 *);
    extern void one_set_alert(Obj_21ff20 *);
    Character *ent = a0->character;
    Vec4 v;
    switch (a0->action_step) {
    case 0:
        ent->speed = 0.0f;
        one_play_animation(a0, 0x13a9, 1);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (one_can_see_player(&v, a0, 1.2566371f, 4000.0f)) {
            enemy_set_action(a0, (unsigned short)a1);
            one_set_alert(a0);
            sh3_copy_quad(&a0->target_position, &v);
        } else if (one_notices_flashlight(&v, a0)) {
            enemy_set_action(a0, (unsigned short)a1);
            one_set_alert(a0);
            sh3_copy_quad(&a0->target_position, &v);
        } else if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 3);
            one_set_alert(a0);
        }
        break;
    case 3:
        if (one_notices_flashlight(&v, a0)) {
            sh3_copy_quad(&a0->target_position, &v);
        }
        if (one_can_see_player(&v, a0, 1.2566371f, 4000.0f)) {
            sh3_copy_quad(&a0->target_position, &v);
        }
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, (unsigned short)a1);
            one_set_alert(a0);
        }
        break;
    }
}

void one_action_hear_noise_easy(void *p) {
    extern void one_react_to_noise_easy(void *,int);
    extern void one_apply_velocity(void *);
    one_react_to_noise_easy(p,3); one_apply_velocity(p); one_update_height((Entity *)p); one_update_collision((Entity_21a100 *)p); }

void one_action_hear_noise_normal(void *p) {
    extern void one_react_to_noise_normal(void *,int);
    extern void one_apply_velocity(void *);
    one_react_to_noise_normal(p,3); one_apply_velocity(p); one_update_height((Entity *)p); one_update_collision((Entity_21a100 *)p); }

void one_action_hear_noise_hard(void *p) {
    extern void one_react_to_noise_hard(void *,int);
    one_react_to_noise_hard(p,3); one_apply_velocity(p); one_update_height((Entity *)p); one_update_collision((Entity_21a100 *)p); }

void one_action_hear_noise_variant9_easy(void *p) {
    extern void one_react_to_noise_easy(void *,int);
    extern void one_apply_velocity(void *);
    one_react_to_noise_easy(p,5); one_apply_velocity(p); one_update_height((Entity *)p); one_update_collision((Entity_21a100 *)p); }

void one_action_hear_noise_variant9_normal(void *p) {
    extern void one_react_to_noise_normal(void *,int);
    extern void one_apply_velocity(void *);
    one_react_to_noise_normal(p,5); one_apply_velocity(p); one_update_height((Entity *)p); one_update_collision((Entity_21a100 *)p); }

void one_action_hear_noise_variant9_hard(void *p) {
    extern void one_react_to_noise_hard(void *,int);
    extern void one_apply_velocity(void *);
    one_react_to_noise_hard(p,5); one_apply_velocity(p); one_update_height((Entity *)p); one_update_collision((Entity_21a100 *)p); }

void one_action_hear_noise_variant10(Obj_220590 *a0) {
    extern int one_notices_flashlight(Vec4 *, Obj_220590 *);
    extern int one_can_see_player(Vec4 *, Obj_220590 *, float, float);
    extern void one_apply_velocity(Obj_220590 *);
    extern void one_play_animation(Obj_220590 *, int, int);
    Pose *ent = a0->character;
    Vec4 buf;
    switch (a0->action_step) {
    case 0:
        ent->f104 = 0;
        one_play_animation(a0, 0x13a9, 1);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (one_can_see_player(&buf, a0, 1.2566371f, 4000.0f)) {
            enemy_set_action(a0, 3);
            one_set_alert((Entity *)a0);
            sh3_copy_quad(&a0->target_position, &buf);
        } else if (one_notices_flashlight(&buf, a0)) {
            enemy_set_action(a0, 3);
            one_set_alert((Entity *)a0);
            sh3_copy_quad(&a0->target_position, &buf);
        } else if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 3);
            one_set_alert((Entity *)a0);
        }
        break;
    }
    one_apply_velocity(a0);
    one_update_height((Entity *)a0);
    one_update_collision((Entity_21a100 *)a0);
}

int one_find_bait(void *engine,unsigned char *p)
{
    unsigned char *work=*(unsigned char **)(p+4);
    if (*(float *)(p+0xc0)<=0.0f) {
        *(unsigned short *)(p+0x6e)=enemy_find_nearest_lure(p+0x68,engine,work,work+0x20,*(float *)(work+0x34),1.2566371f,120.0f,4000.0f);
    } else {
        *(unsigned short *)(p+0x6e)=0;
    }
    return *(unsigned short *)(p+0x6e);
}

void one_action_go_to_bait(State *state)
{
    char *actor = (char *)state->character;

    one_approach_bait(state,0x138c,5,1500.0f);
    *(float *)(actor + 0x110) = *(float *)(actor + 0x34);
    one_apply_velocity((Entity_225440 *)state);
    if (state->current_animation == 0x138c)
        one_sync_animation_to_speed(actor);
    if ((game_data_get_action_level() & 0xff) != 1 && (game_data_get_action_level() & 0xff) != 0 &&
        one_is_near_shared_alert((Actor_21fd70 *)state)) {
        enemy_set_action(state, 3);
        one_start_loop_sound_normal((unsigned short *)state);
    }
    one_update_height((Entity *)state);
    one_update_collision((Entity_21a100 *)state);
}

void one_action_go_to_bait_variant9(State *state)
{
    char *actor;

    actor = (char *)state->character;
    one_approach_bait(state,0x138c,5,2000.0f);
    *(float *)(actor + 0x110) = *(float *)(actor + 0x34);
    one_apply_velocity((Entity_225440 *)state);
    if (state->current_animation == 0x138c) {
        one_sync_animation_to_speed(actor);
    }
    if (one_is_near_shared_alert((Actor_21fd70 *)state)) {
        enemy_set_action(state, 7);
        one_start_loop_sound_normal((unsigned short *)state);
    }
    one_update_height((Entity *)state);
    one_update_collision((Entity_21a100 *)state);
}

void one_action_go_to_bait_variant10(State *state)
{
    char *actor;

    actor = (char *)state->character;
    one_approach_bait(state,0x1389,8,500.0f);
    *(float *)(actor + 0x110) = *(float *)(actor + 0x34);
    one_apply_velocity((Entity_225440 *)state);
    one_update_height((Entity *)state);
    one_update_collision((Entity_21a100 *)state);
}

int one_is_player_close(Character *o) {
    Vec4 v;
    float dy;
    float d;

    player_get_position(&v);
    dy = (*(Vec4 *)&o->position).y - v.y;
    if (dy <= 400.0f && dy >= -400.0f) {
        d = enemy_trace_to_player(o, &(*(Vec4 *)&o->position));
        if (d < 0.0f && -d <= 700.0f) {
            return 1;
        }
    }
    return 0;
}

void one_submit_close_attack(char *arg0)
{
    battle_attack_clear((void *)(int)arg0, 0);
    battle_queue_attack((void *)((int)arg0), 0, 0x79, 0);
}

void one_submit_hold_attack(Character *motion)
{
    battle_attack_clear(motion, 0);
    battle_queue_attack(motion, 0, 0x78, 0);
}

int one_can_leap_at_player(unsigned char * object0)
{
    float value0;

    value0 = *(float *)(object0 + 0x34);
    return enemy_can_see_player_unobstructed(object0, (object0 + 0x20), value0, 0.7853982f, 1900.0f);
}

void one_submit_leap_attack(int arg0)
{
    battle_attack_clear((void *)arg0, 0);
    battle_queue_attack((void *)arg0, 0, 0x7a, 0);
}

/* SH3_RODATA 0x003c4810 */
void one_action_leap_attack_variant9(Actor_2220a0 *context)
{
    extern float math_vector_heading(const Vector *);
    extern void character_set_animation_speed(void *, int);
    extern void enemy_set_state(void *, int);
    extern void enemy_set_action(void *, int);
    Character *motion = context->character;
    unsigned int frame; /* passed whole to the raw FPR transfer, compared as signed */
    int duration;
    int moving;
    Actor_2220a0 *actor = context;
    float tick = frame_get_seconds();
    float height = 200.0f;
    float verticalStep = 3675.0f * tick;
    float radius, yaw;
    Vector difference, hit, start, end;

    moving = 0;
    switch (actor->action_step) {
    case 0:
        one_play_animation((char *)actor, 0x138e, 1);
        motion->speed = 2000.0f;
        sh3_vec_direction(&motion->position, &actor->target_position, &difference);
        motion->rotation.v[1] = math_vector_heading(&difference);
        battle_clear_hit((Character *)motion);
        one_start_loop_sound_attack((unsigned short *)actor);
        ++actor->action_step;
    case 1:
        character_set_animation_speed(motion, 0);
        frame = (signed char)character_get_animation_mode((Character *)motion);
        moving = 0;
        if (frame != 3 && frame != 4)
            ++actor->action_step;
        break;
    case 2:
        frame = character_get_animation_frame((Character *)motion);
        height = 200.0f + -60.0f * sh3_fpr_convert(sh3_fpr_bits(frame)) / sh3_fpr_convert(sh3_fpr_bits(9));
        if ((int)frame >= 9) {
            enemy_set_state(actor, 1);
            motion->vertical_speed = -1470.0f;
            height = 140.0f;
            one_play_sound(0x4274, &motion->position, 1.0f);
            moving = 1;
            ++actor->action_step;
        }
        break;
    case 3:
        height = 140.0f;
        motion->vertical_speed += verticalStep;
        one_submit_leap_attack((int)motion);
        moving = 1;
        if (character_get_animation_frame((Character *)motion) >= 33)
            ++actor->action_step;
        if (one_is_touching_ground((unsigned char *)motion)) {
            motion->vertical_speed = 0.0f;
            actor->action_step = 6;
        }
        break;
    case 4:
        motion->vertical_speed += verticalStep;
        frame = character_get_animation_frame((Character *)motion);
        duration = character_get_animation_length((Character *)motion);
        height = ramp(140.0f, 60.0f, frame - 33, (duration - 33));
        moving = 1;
        if (character_is_animation_finished((void *)motion))
            ++actor->action_step;
        if (one_is_touching_ground((unsigned char *)motion)) {
            motion->vertical_speed = 0.0f;
            actor->action_step = 6;
        }
        break;
    case 5:
        moving = 1;
        motion->vertical_speed += verticalStep;
        if (one_is_touching_ground((unsigned char *)motion)) {
            one_play_animation((char *)actor, 0x138c, moving);
            motion->vertical_speed = 0.0f;
            enemy_set_state(actor, 0);
            actor->attack_cooldown = 2.0f;
            actor->action_step = 7;
        }
        break;
    case 6:
        frame = character_get_animation_frame((Character *)motion);
        duration = character_get_animation_length((Character *)motion);
        height = ramp(140.0f, 60.0f, frame - 33, (duration - 33));
        if (character_is_animation_finished((void *)motion)) {
            one_play_animation((char *)actor, 0x138c, 1);
            height = 200.0f;
            motion->vertical_speed = 0.0f;
            enemy_set_state(actor, 0);
            actor->attack_cooldown = 2.0f;
            actor->action_step = 7;
        }
        break;
    case 7:
        if (actor->attack_cooldown <= 0.0f) {
            enemy_set_action(actor, 3);
            one_start_loop_sound_normal((unsigned short *)actor);
            break;
        }
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 150.0f;
        radius = 3000.0f * actor->sight_scale;
        math_heading_to_scaled_vector((Vector *)&end, motion->rotation.v[1], radius);
        sh3_vu_add4(&end, &start, &end);
        switch (enemy_find_detour_by_angle_solid((Vector *)&hit, (Character *)motion, (const Vector *)&start, (const Vector *)&end, 0.7853982f, 0.3926991f, radius)) {
        case 0:
            if ((math_random_int() >> 10) & 1)
                actor->target_yaw = math_wrap_angle(3.1415927f + motion->rotation.v[1]);
            else
                actor->target_yaw = math_wrap_angle(motion->rotation.v[1] - 3.1415927f);
            enemy_turn_toward_angle(&motion->rotation.v[1], motion->rotation.v[1], actor->target_yaw, 3.0f * frame_get_seconds());
            ++actor->action_step;
            break;
        case 1:
            sh3_vec_direction(&start, &hit, &difference);
            yaw = math_vector_heading(&difference);
            enemy_turn_toward_angle(&motion->rotation.v[1], motion->rotation.v[1], yaw, 3.0f * frame_get_seconds());
            break;
        case 2:
            break;
        }
        break;
    case 8:
        if (actor->attack_cooldown <= 0.0f) {
            enemy_set_action(actor, 3);
            one_start_loop_sound_normal((unsigned short *)actor);
        } else if (enemy_turn_toward_angle(&motion->rotation.v[1], motion->rotation.v[1], actor->target_yaw, 3.0f * frame_get_seconds())) {
            actor->action_step = 7;
        }
        break;
    }

    motion->move_angle = motion->rotation.v[1];
    one_apply_velocity((Entity_225440 *)actor);
    if (actor->current_animation == 0x138c)
        one_sync_animation_to_speed((void *)((int)motion));
    if (one_notice_target((Vector *)&hit, (Actor3 *)actor, 1.2566371f, 4000.0f))
        sh3_copy_quad(&actor->target_position, &hit);
    one_update_height((Entity *)actor);
    if (moving)
        one_update_collision_airborne((Entity_21a100 *)actor, height);
    else
        one_update_collision((Entity_21a100 *)actor);
}

int one_can_reach_downed_player(Character *object)
{
    float value = enemy_trace_to_player(object, object->position.v);
    if (value <= 0.0f) {
        if (-value <= 350.0f)
            return 1;
    }
    return 0;
}

void one_submit_downed_attack(char *arg0)
{
    battle_attack_clear((void *)(int)arg0, 0);
    battle_queue_attack((void *)((int)arg0), 0, 0x7b, 0);
}

void one_action_attack_downed_player(Entity *actor)
{
    extern void one_play_animation(Entity *, int, int);
    extern void one_start_loop_sound_attack(Entity *);
    extern void one_start_loop_sound_normal(Entity *);
    extern void one_apply_velocity(Entity *);
    Character *motion = actor->character;
    switch (actor->action_step) {
    case 0:
    {
        Vector difference;
        one_play_animation(actor, 0x13a8, 1);
        motion->speed = 0.0f;
        sh3_vec_direction(&motion->position, &actor->target_position, &difference);
        motion->rotation.v[1] = math_vector_heading(&difference);
        battle_clear_hit(motion);
        one_start_loop_sound_attack(actor);
        actor->last_attack_frame = 0;
        ++actor->action_step;
    }
    case 1:
        one_submit_downed_attack((void *)motion);
        ++actor->action_step;
        break;
    case 2:
    {
        int frame;
        one_submit_downed_attack((void *)motion);
        frame = (unsigned short)character_get_animation_frame(motion);
        if (frame <= actor->last_attack_frame) {
            enemy_set_action(actor, 2);
            enemy_clear_shared_flag_6(actor);
            actor->attack_cooldown = 2.0f;
            one_start_loop_sound_normal(actor);
        }
        actor->last_attack_frame = frame;
        break;
    }
    }
    motion->move_angle = motion->rotation.v[1];
    one_apply_velocity(actor);
    one_update_height(actor);
    one_update_collision((Entity_21a100 *)actor);
}

void one_action_flinch(Object_2228d0 *object)
{
    extern void one_play_animation(Object_2228d0 *object, int id, int mode);
    extern void one_apply_velocity(Object_2228d0 *object);
    Actor_2228d0 *actor = object->character;
    switch (object->action_step) {
    case 0:
        one_play_animation(object, 0x138f, 1);
        ++object->action_step;
        /* fall through */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            enemy_set_action(object, object->nextPhase);
            enemy_set_state(object, 0);
        }
        break;
    }
    one_apply_velocity(object);
    one_update_height((Entity *)object);
    one_update_collision((Entity_21a100 *)object);
}

void one_action_flinch_repeat(Obj_222990 *obj) {
    extern void one_play_animation(Obj_222990 *, int, int);
    extern void one_apply_velocity(Obj_222990 *);
    void *sub = obj->character;
    switch (obj->action_step) {
    case 0:
        one_play_animation(obj, 0x138f, 0);
        obj->action_step++;
        /* fallthrough */
    case 1:
        obj->action_step++;
        character_set_animation_speed(sub, 0x200);
        break;
    case 2:
        character_set_animation_speed(sub, 0x200);
        if (character_is_animation_finished(sub)) {
            enemy_set_action(obj, obj->fb4);
            enemy_set_state(obj, 0);
        }
        break;
    }
    one_apply_velocity(obj);
    one_update_height((Entity *)obj);
    one_update_collision((Entity_21a100 *)obj);
}

void one_action_flinch_shotgun_front(Object_2228d0 *object)
{
    extern void one_play_animation(Object_2228d0 *object, int id, int mode);
    extern void one_apply_velocity(Object_2228d0 *object);
    Actor_2228d0 *actor = object->character;
    switch (object->action_step) {
    case 0:
        one_play_animation(object, 0x13a3, 1);
        ++object->action_step;
        /* fall through */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            enemy_set_action(object, object->nextPhase);
            enemy_set_state(object, 0);
        }
        break;
    }
    one_apply_velocity(object);
    one_update_height((Entity *)object);
    one_update_collision((Entity_21a100 *)object);
}

void one_action_flinch_shotgun_back(Object_2228d0 *object)
{
    extern void one_play_animation(Object_2228d0 *object, int id, int mode);
    extern void one_apply_velocity(Object_2228d0 *object);
    Actor_2228d0 *actor = object->character;
    switch (object->action_step) {
    case 0:
        one_play_animation(object, 0x13a4, 1);
        ++object->action_step;
        /* fall through */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            enemy_set_action(object, object->nextPhase);
            enemy_set_state(object, 0);
        }
        break;
    }
    one_apply_velocity(object);
    one_update_height((Entity *)object);
    one_update_collision((Entity_21a100 *)object);
}

void one_action_flinch_side_plus(Object_2228d0 *object)
{
    extern void one_play_animation(Object_2228d0 *object, int id, int mode);
    extern void one_apply_velocity(Object_2228d0 *object);
    Actor_2228d0 *actor = object->character;
    switch (object->action_step) {
    case 0:
        one_play_animation(object, 0x1390, 1);
        ++object->action_step;
        /* fall through */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            enemy_set_action(object, object->nextPhase);
            enemy_set_state(object, 0);
        }
        break;
    }
    one_apply_velocity(object);
    one_update_height((Entity *)object);
    one_update_collision((Entity_21a100 *)object);
}

void one_action_flinch_side_minus(Object_2228d0 *object)
{
    extern void one_play_animation(Object_2228d0 *object, int id, int mode);
    extern void one_apply_velocity(Object_2228d0 *object);
    Actor_2228d0 *actor = object->character;
    switch (object->action_step) {
    case 0:
        one_play_animation(object, 0x1391, 1);
        ++object->action_step;
        /* fall through */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            enemy_set_action(object, object->nextPhase);
            enemy_set_state(object, 0);
        }
        break;
    }
    one_apply_velocity(object);
    one_update_height((Entity *)object);
    one_update_collision((Entity_21a100 *)object);
}

void one_action_flinch_heavy(Object_2228d0 *object)
{
    extern void one_play_animation(Object_2228d0 *object, int id, int mode);
    extern void one_apply_velocity(Object_2228d0 *object);
    Actor_2228d0 *actor = object->character;
    switch (object->action_step) {
    case 0:
        one_play_animation(object, 0x1392, 1);
        ++object->action_step;
        /* fall through */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            enemy_set_action(object, object->nextPhase);
            enemy_set_state(object, 0);
        }
        break;
    }
    one_apply_velocity(object);
    one_update_height((Entity *)object);
    one_update_collision((Entity_21a100 *)object);
}

void one_action_fall(Entity *object)
{
    extern void one_play_animation(Entity *object, int id, int mode);
    extern void one_apply_velocity(Entity *object);
    extern void one_start_loop_sound_down(Entity *object);
    Character *actor = object->character;
    switch (object->action_step) {
    case 0:
        one_play_animation(object, 0x1393, 1);
        ++object->action_step;
        /* fall through */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->damage.health <= 0.0f) {
                enemy_set_action(object, 0x29);
                enemy_set_state(object, 0x1a);
            } else {
                enemy_set_action(object, 0x20);
                enemy_set_state(object, 0xd);
                one_start_loop_sound_down(object);
            }
        }
        break;
    }
    one_apply_velocity(object);
    one_update_height(object);
    one_update_collision((Entity_21a100 *)object);
}

void one_action_fall_repeat(Entity *a0) {
    extern void one_play_animation(Entity *, int, int);
    extern void one_start_loop_sound_down(Entity *);
    extern void one_apply_velocity(Entity *);
    Character *sub = a0->character;
    switch (a0->action_step) {
    case 0:
        one_play_animation(a0, 0x1393, 0);
        a0->action_step++;
    case 1:
        character_set_animation_speed(sub, 0x200);
        a0->action_step++;
        break;
    case 2:
        character_set_animation_speed(sub, 0x200);
        if (character_is_animation_finished(sub) != 0) {
            if (sub->damage.health <= 0.0f) {
                enemy_set_action(a0, 0x29);
                enemy_set_state(a0, 0x1a);
            } else {
                enemy_set_action(a0, 0x20);
                enemy_set_state(a0, 0x0d);
                one_start_loop_sound_down(a0);
            }
        }
        break;
    }
    one_apply_velocity(a0);
    one_update_height(a0);
    one_update_collision((Entity_21a100 *)a0);
}

void one_action_fall_shotgun_front(Entity *object)
{
    extern void one_play_animation(Entity *object, int id, int mode);
    extern void one_apply_velocity(Entity *object);
    extern void one_start_loop_sound_down(Entity *object);
    Character *actor = object->character;
    switch (object->action_step) {
    case 0:
        one_play_animation(object, 0x1394, 1);
        ++object->action_step;
        /* fall through */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->damage.health <= 0.0f) {
                enemy_set_action(object, 0x29);
                enemy_set_state(object, 0x1e);
            } else {
                enemy_set_action(object, 0x22);
                enemy_set_state(object, 0x11);
                one_start_loop_sound_down(object);
            }
        }
        break;
    }
    one_apply_velocity(object);
    one_update_height(object);
    one_update_collision((Entity_21a100 *)object);
}

void one_action_fall_shotgun_back(Entity *object)
{
    extern void one_play_animation(Entity *object, int id, int mode);
    extern void one_apply_velocity(Entity *object);
    extern void one_start_loop_sound_down(Entity *object);
    Character *actor = object->character;
    switch (object->action_step) {
    case 0:
        one_play_animation(object, 0x13a5, 1);
        ++object->action_step;
        /* fall through */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->damage.health <= 0.0f) {
                enemy_set_action(object, 0x29);
                enemy_set_state(object, 0x1a);
            } else {
                enemy_set_action(object, 0x20);
                enemy_set_state(object, 0xd);
                one_start_loop_sound_down(object);
            }
        }
        break;
    }
    one_apply_velocity(object);
    one_update_height(object);
    one_update_collision((Entity_21a100 *)object);
}

void one_action_fall_side_plus(Entity *a0) {
    extern void one_play_animation(Entity *, int, int);
    extern void one_stop_loop_sound(Entity *);
    extern void one_start_loop_sound_down(Entity *);
    extern void one_apply_velocity(Entity *);
    Character *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        one_play_animation(a0, 0x1396, 1);
        if (ent->damage.health <= 0.0f) {
            one_stop_loop_sound(a0);
            one_play_sound(0x4279, (char *)ent + 0x20, 1.0f);
        } else {
            one_play_sound(0x4277, (char *)ent + 0x20, 1.0f);
        }
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            if (ent->damage.health <= 0.0f) {
                enemy_set_action(a0, 0x29);
                enemy_set_state(a0, 0x1a);
            } else {
                enemy_set_action(a0, 0x20);
                enemy_set_state(a0, 0xd);
                one_start_loop_sound_down(a0);
            }
        }
        break;
    }
    one_apply_velocity(a0);
    one_update_height(a0);
    one_update_collision((Entity_21a100 *)a0);
}

void one_action_fall_side_minus(Entity *object)
{
    extern void one_play_animation(Entity *object, int id, int mode);
    extern void one_apply_velocity(Entity *object);
    extern void one_start_loop_sound_down(Entity *object);
    Character *actor = object->character;
    switch (object->action_step) {
    case 0:
        one_play_animation(object, 0x1395, 1);
        ++object->action_step;
        /* fall through */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->damage.health <= 0.0f) {
                enemy_set_action(object, 0x29);
                enemy_set_state(object, 0x1c);
            } else {
                enemy_set_action(object, 0x21);
                enemy_set_state(object, 0xf);
                one_start_loop_sound_down(object);
            }
        }
        break;
    }
    one_apply_velocity(object);
    one_update_height(object);
    one_update_collision((Entity_21a100 *)object);
}

void one_action_fall_heavy(Entity *object)
{
    extern void one_play_animation(Entity *object, int id, int mode);
    extern void one_apply_velocity(Entity *object);
    extern void one_start_loop_sound_down(Entity *object);
    Character *actor = object->character;
    switch (object->action_step) {
    case 0:
        one_play_animation(object, 0x1397, 1);
        ++object->action_step;
        /* fall through */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->damage.health <= 0.0f) {
                enemy_set_action(object, 0x29);
                enemy_set_state(object, 0x1a);
            } else {
                enemy_set_action(object, 0x20);
                enemy_set_state(object, 0xd);
                one_start_loop_sound_down(object);
            }
        }
        break;
    }
    one_apply_velocity(object);
    one_update_height(object);
    one_update_collision((Entity_21a100 *)object);
}

int one_is_touching_ground(unsigned char *arg0) {
    Vec4 a;
    Vec4 b;
    int res[16];
    Vec4 *src = (Vec4 *)(arg0 + 0x20);
    a.x = src->x;
    a.y = src->y + -500.0f;
    a.z = src->z;
    a.w = 1.0f;
    b.x = src->x;
    b.y = src->y + 1.0f;
    b.z = src->z;
    b.w = 1.0f;
    collision_ray_test_floor((void *)res, (void *)0, (const Vector *)&a, (const Vector *)&b);
    return res[0] == 1;
}

void one_action_get_up_1(Entity2 *a0, unsigned short a1, int a2) {
    extern void one_play_animation(Entity2 *, int, int);
    extern int one_notices_flashlight(Vec4 *, Entity2 *);
    extern int one_can_hear_sound(Vec4 *, Entity2 *);
    void *ent = a0->character;
    Vec4 buf;
    switch (a0->action_step) {
    case 0:
        one_play_animation(a0, 0x1398, 1);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, a1);
            enemy_set_state(a0, 0);
        }
        break;
    }
    if (a2) {
        if (one_notices_flashlight(&buf, a0)) {
            sh3_copy_quad(&a0->target_position, &buf);
        } else if (one_can_hear_sound(&buf, a0)) {
            sh3_copy_quad(&a0->target_position, &buf);
        }
    }
    one_update_height((Entity *)a0);
    one_update_collision((Entity_21a100 *)a0);
}

void one_action_get_up_2(Entity2 *a0, unsigned short a1, int a2) {
    extern void one_play_animation(Entity2 *, int, int);
    extern int one_notices_flashlight(Vec4 *, Entity2 *);
    extern int one_can_hear_sound(Vec4 *, Entity2 *);
    void *ent = a0->character;
    Vec4 buf;
    switch (a0->action_step) {
    case 0:
        one_play_animation(a0, 0x1399, 1);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, a1);
            enemy_set_state(a0, 0);
        }
        break;
    }
    if (a2) {
        if (one_notices_flashlight(&buf, a0)) {
            sh3_copy_quad(&a0->target_position, &buf);
        } else if (one_can_hear_sound(&buf, a0)) {
            sh3_copy_quad(&a0->target_position, &buf);
        }
    }
    one_update_height((Entity *)a0);
    one_update_collision((Entity_21a100 *)a0);
}

void one_action_get_up_3(Entity2 *a0, unsigned short a1, int a2) {
    extern void one_play_animation(Entity2 *, int, int);
    extern int one_notices_flashlight(Vec4 *, Entity2 *);
    extern int one_can_hear_sound(Vec4 *, Entity2 *);
    void *ent = a0->character;
    Vec4 buf;
    switch (a0->action_step) {
    case 0:
        one_play_animation(a0, 0x139a, 1);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, a1);
            enemy_set_state(a0, 0);
        }
        break;
    }
    if (a2) {
        if (one_notices_flashlight(&buf, a0)) {
            sh3_copy_quad(&a0->target_position, &buf);
        } else if (one_can_hear_sound(&buf, a0)) {
            sh3_copy_quad(&a0->target_position, &buf);
        }
    }
    one_update_height((Entity *)a0);
    one_update_collision((Entity_21a100 *)a0);
}

void one_action_lie_1(Entity3 *p)
{
    extern float one_get_lying_heading(void *);
    extern void one_play_animation(Entity3 *,int,int);
    extern void one_start_loop_sound_normal(Entity3 *);
    extern void one_apply_velocity(Entity3 *);
    extern int one_is_blocked_ahead(void *);
    float *a=p->character;
    float amount=math_random_float()*100.0f;
    switch(p->action_step){
    case 0:
        one_play_animation(p,0x139b,1);
        enemy_set_flags(a, 0x8);
        ++p->action_step;
    case 1:
        a[0x104/4]=amount;
        a[0x110/4]=one_get_lying_heading(a);
        {
        float delta=frame_get_seconds();
        float timer=p->down_timer-delta;
        p->down_timer=timer;
        if(timer<=0.0f){
            p->down_timer=0.0f;
            enemy_set_action(p, 0x1d);
            enemy_set_state(p, 0x14);
            enemy_clear_flags(a,0x8);
            one_start_loop_sound_normal(p);
        }
        }
        break;
    }
    if(one_is_blocked_ahead(a)) a[0x104/4]=0.0f;
    else one_apply_velocity(p);
    one_update_height((Entity *)p);
    one_update_collision((Entity_21a100 *)p);
}

void one_action_lie_2(Entity3 *p)
{
    extern float one_get_lying_heading(void *);
    extern void one_play_animation(Entity3 *,int,int);
    extern void one_start_loop_sound_normal(Entity3 *);
    extern void one_apply_velocity(Entity3 *);
    extern int one_is_blocked_ahead(void *);
    float *a=p->character;
    float amount=math_random_float()*100.0f;
    switch(p->action_step){
    case 0:
        one_play_animation(p,0x139c,1);
        enemy_set_flags(a, 0x8);
        ++p->action_step;
    case 1:
        a[0x104/4]=amount;
        a[0x110/4]=one_get_lying_heading(a);
        {
        float delta=frame_get_seconds();
        float timer=p->down_timer-delta;
        p->down_timer=timer;
        if(timer<=0.0f){
            p->down_timer=0.0f;
            enemy_set_action(p, 0x1e);
            enemy_set_state(p, 0x14);
            enemy_clear_flags(a,0x8);
            one_start_loop_sound_normal(p);
        }
        }
        break;
    }
    if(one_is_blocked_ahead(a)) a[0x104/4]=0.0f;
    else one_apply_velocity(p);
    one_update_height((Entity *)p);
    one_update_collision((Entity_21a100 *)p);
}

void one_action_lie_3(Entity3 *p)
{
    extern float one_get_lying_heading(void *);
    extern void one_play_animation(Entity3 *,int,int);
    extern void one_start_loop_sound_normal(Entity3 *);
    extern void one_apply_velocity(Entity3 *);
    extern int one_is_blocked_ahead(void *);
    float *a=p->character;
    float amount=math_random_float()*100.0f;
    switch(p->action_step){
    case 0:
        one_play_animation(p,0x139d,1);
        enemy_set_flags(a, 0x8);
        ++p->action_step;
    case 1:
        a[0x104/4]=amount;
        a[0x110/4]=one_get_lying_heading(a);
        {
        float delta=frame_get_seconds();
        float timer=p->down_timer-delta;
        p->down_timer=timer;
        if(timer<=0.0f){
            p->down_timer=0.0f;
            enemy_set_action(p, 0x1f);
            enemy_set_state(p, 0x14);
            enemy_clear_flags(a,0x8);
            one_start_loop_sound_normal(p);
        }
        }
        break;
    }
    if(one_is_blocked_ahead(a)) a[0x104/4]=0.0f;
    else one_apply_velocity(p);
    one_update_height((Entity *)p);
    one_update_collision((Entity_21a100 *)p);
}

float one_get_lying_heading(const Pose_224380 *pose)
{
    Vector point, direction;
    Matrix poseTransform, jointTransform;
    const Joint_224380 *joint;
    sh3_copy_matrix4(&poseTransform, &pose->world_matrix);
    joint = pose->first_joint->next->next->next;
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

int one_is_blocked_ahead(Pose_224440 *pose)
{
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
        collision_ray_test_floor(&hit, pose, &end, &high);
        return hit.kind == 0;
    }
    return 1;
}

void one_action_lying_hit_1(Entity3 *p)
{
    extern void one_play_animation(Entity3 *,int,int);
    extern void one_start_loop_sound_normal(Entity3 *);
    float *a=p->character;
    switch(p->action_step){
    case 0:
        one_play_animation(p,5022,1);
        a[0x104/4]=0.0f;
        enemy_clear_flags(a,8);

        ++p->action_step;
    case 1:

        p->down_timer-=frame_get_seconds();
        ++p->action_step;
        break;
    case 2:

        p->down_timer-=frame_get_seconds();

        if(character_is_animation_finished(a)){
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p, 0x29);
                enemy_set_state(p, 26);
            } else if(p->down_timer<=0.0f) {
                p->down_timer=0.0f;
                enemy_set_action(p, 29);
                enemy_set_state(p, 0x14);

                one_start_loop_sound_normal(p);
            } else {
                enemy_set_action(p, 32);
                enemy_set_state(p, 13);
                enemy_set_flags(a, 8);
                p->down_timer+=0.1f;
            }
        }
        break;
    }
    one_update_height((Entity *)p);
    one_update_collision((Entity_21a100 *)p);
}

void one_action_lying_hit_1_repeat(Entity3 *p)
{
    extern void one_play_animation(Entity3 *,int,int);
    extern void one_start_loop_sound_normal(Entity3 *);
    float *a=p->character;
    switch(p->action_step){
    case 0:
        one_play_animation(p,5022,0);

        enemy_clear_flags(a,8);
        a[0x104/4]=0.0f;
        ++p->action_step;
    case 1:
        character_set_animation_speed(a, 0x200);
        p->down_timer-=frame_get_seconds();
        ++p->action_step;
        break;
    case 2:

        p->down_timer-=frame_get_seconds();
        character_set_animation_speed(a, 0x200);
        if(character_is_animation_finished(a)){
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p, 0x29);
                enemy_set_state(p, 26);
            } else if(p->down_timer<=0.0f) {
                p->down_timer=0.0f;
                enemy_set_action(p, 29);
                enemy_set_state(p, 0x14);
                enemy_clear_flags(a,8);
                one_start_loop_sound_normal(p);
            } else {
                enemy_set_action(p, 32);
                enemy_set_state(p, 13);
                enemy_set_flags(a, 8);
                p->down_timer+=0.1f;
            }
        }
        break;
    }
    one_update_height((Entity *)p);
    one_update_collision((Entity_21a100 *)p);
}

void one_action_lying_hit_2(Entity3 *p)
{
    extern void one_play_animation(Entity3 *,int,int);
    extern void one_start_loop_sound_normal(Entity3 *);
    float *a=p->character;
    switch(p->action_step){
    case 0:
        one_play_animation(p,0x139f,1);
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
                enemy_set_action(p, 0x29);
                enemy_set_state(p, 0x1c);
            } else if(p->down_timer<=0.0f){
                p->down_timer=0.0f;
                enemy_set_action(p, 0x1e);
                enemy_set_state(p, 0x14);
                enemy_clear_flags(a,0x8);
                one_start_loop_sound_normal(p);
            } else {
                enemy_set_action(p, 0x21);
                enemy_set_state(p, 0xf);
                enemy_set_flags(a, 0x8);
                p->down_timer+=0.1f;
            }
        }
        break;
    }
    one_update_height((Entity *)p);
    one_update_collision((Entity_21a100 *)p);
}

void one_action_lying_hit_3(Entity3 *p)
{
    extern void one_play_animation(Entity3 *,int,int);
    extern void one_start_loop_sound_normal(Entity3 *);
    float *a=p->character;
    switch(p->action_step){
    case 0:
        one_play_animation(p,0x13a0,1);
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
                enemy_set_action(p, 0x29);
                enemy_set_state(p, 0x1e);
            } else if(p->down_timer<=0.0f){
                p->down_timer=0.0f;
                enemy_set_action(p, 0x1f);
                enemy_set_state(p, 0x14);
                enemy_clear_flags(a,0x8);
                one_start_loop_sound_normal(p);
            } else {
                enemy_set_action(p, 0x22);
                enemy_set_state(p, 0x11);
                enemy_set_flags(a, 0x8);
                p->down_timer+=0.1f;
            }
        }
        break;
    }
    one_update_height((Entity *)p);
    one_update_collision((Entity_21a100 *)p);
}

void one_action_lying_hit_3_repeat(Entity3 *p)
{
    extern void one_play_animation(Entity3 *,int,int);
    extern void one_start_loop_sound_normal(Entity3 *);
    float *a=p->character;
    switch(p->action_step){
    case 0:
        one_play_animation(p,5024,0);

        enemy_clear_flags(a,8);

        ++p->action_step;
    case 1:
        character_set_animation_speed(a, 0x200);
        p->down_timer-=frame_get_seconds();
        ++p->action_step;
        break;
    case 2:
        character_set_animation_speed(a, 0x200);
        p->down_timer-=frame_get_seconds();

        if(character_is_animation_finished(a)){
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p, 0x29);
                enemy_set_state(p, 30);
            } else if(p->down_timer<=0.0f) {
                p->down_timer=0.0f;
                enemy_set_action(p, 31);
                enemy_set_state(p, 0x14);
                enemy_clear_flags(a,8);
                one_start_loop_sound_normal(p);
            } else {
                enemy_set_action(p, 34);
                enemy_set_state(p, 17);
                enemy_set_flags(a, 8);
                p->down_timer+=0.1f;
            }
        }
        break;
    }
    one_update_height((Entity *)p);
    one_update_collision((Entity_21a100 *)p);
}

void one_action_die(Actor_224d20 *actor)
{
    Motion_224d20 *motion = actor->character;
    switch (actor->action_step) {
    case 0:
        enemy_set_flags(motion, 8);
        enemy_set_flags(motion, 4);
        motion->speed = 0.0f;
        motion->move_angle = 0.0f;
        if (!actor->blood_pool_spawned) {
            Vector point;
            Matrix matrix;
            sh3_copy_matrix4(&matrix, &motion->world_matrix);
            sh3_copy_quad(&point, &motion->first_joint->next->next->translation);
            sceVu0ApplyMatrix(&point, &matrix, &point);
            point.v[1] = motion->position.v[1];
            sh3_spatial_mix3(&motion->position, &point, 0.1f, &point);
            effect_request_blood_pool(&point, motion, 0);
            actor->blood_pool_spawned = 1;
        }
        ++actor->action_step;
    case 1:
        if ((actor->dying_seconds -= frame_get_seconds()) <= 0.0f) {
            enemy_set_action(actor, 48);
            enemy_clear_flags(motion, 8);
            enemy_clear_flags(motion, 4);
            enemy_set_flags(motion, 2);
            if (actor->state == 28)
                enemy_set_state(actor, 33);
            else if (actor->state == 30)
                enemy_set_state(actor, 34);
            else
                enemy_set_state(actor, 32);
        }
        one_update_height((Entity *)actor);
        one_update_collision((Entity_21a100 *)actor);
        break;
    }
}

void one_action_dying_hit_1(Obj2 *a0) {
    extern void one_play_animation(Obj2 *, int, int);
    Pose *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        one_play_animation(a0, 0x13aa, 1);
        ent->f104 = 0;
        enemy_clear_flags(ent, 8);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 0x29);
            enemy_set_state(a0, 0x1a);
        }
        break;
    }
    one_update_height((Entity *)a0);
    one_update_collision((Entity_21a100 *)a0);
}

void one_action_dying_hit_1_repeat(Obj2 *a0) {
    extern void one_play_animation(Obj2 *, int, int);
    Pose *s = a0->character;
    switch (a0->action_step) {
    case 0:
        one_play_animation(a0, 0x13aa, 0);
        enemy_clear_flags(s, 8);
        s->f104 = 0;
        a0->action_step++;
    case 1:
        character_set_animation_speed(s, 0x200);
        a0->action_step++;
        break;
    case 2:
        character_set_animation_speed(s, 0x200);
        if (character_is_animation_finished(s) != 0) {
            enemy_set_action(a0, 0x29);
            enemy_set_state(a0, 0x1a);
        }
        break;
    }
    one_update_height((Entity *)a0);
    one_update_collision((Entity_21a100 *)a0);
}

void one_action_dying_hit_2(Entity *object)
{
    extern void one_play_animation(Entity *object, int action, int mode);
    Character *actor = object->character;
    switch (object->action_step) {
    case 0:
        one_play_animation(object, 0x13ab, 1);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            enemy_set_action(object, 0x29);
            enemy_set_state(object, 0x1c);
        }
        break;
    }
    one_update_height(object);
    one_update_collision((Entity_21a100 *)object);
}

void one_action_dying_hit_2_repeat(Entity *object)
{
    extern void one_play_animation(Entity *object, int action, int mode);
    Character *actor = object->character;
    switch (object->action_step) {
    case 0:
        one_play_animation(object, 0x13ab, 0);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        character_set_animation_speed(actor, 0x200);
        ++object->action_step;
        break;
    case 2:
        character_set_animation_speed(actor, 0x200);
        if (character_is_animation_finished(actor)) {
            enemy_set_action(object, 0x29);
            enemy_set_state(object, 0x1c);
        }
        break;
    }
    one_update_height(object);
    one_update_collision((Entity_21a100 *)object);
}

void one_action_dying_hit_3(Entity *object)
{
    extern void one_play_animation(Entity *object, int action, int mode);
    Character *actor = object->character;
    switch (object->action_step) {
    case 0:
        one_play_animation(object, 0x13ac, 1);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            enemy_set_action(object, 0x29);
            enemy_set_state(object, 0x1e);
        }
        break;
    }
    one_update_height(object);
    one_update_collision((Entity_21a100 *)object);
}

void one_action_dying_hit_3_repeat(Entity *object)
{
    extern void one_play_animation(Entity *object, int action, int mode);
    Character *actor = object->character;
    switch (object->action_step) {
    case 0:
        one_play_animation(object, 0x13ac, 0);
        enemy_clear_flags(actor, 8);
        ++object->action_step;
        /* Fall through. */
    case 1:
        character_set_animation_speed(actor, 0x200);
        ++object->action_step;
        break;
    case 2:
        character_set_animation_speed(actor, 0x200);
        if (character_is_animation_finished(actor)) {
            enemy_set_action(object, 0x29);
            enemy_set_state(object, 0x1e);
        }
        break;
    }
    one_update_height(object);
    one_update_collision((Entity_21a100 *)object);
}

void one_action_dead(Actor_2253d0 *p)
{
    int *anim=p->anim;
    switch(p->state){
    case 0:
        enemy_set_flags(anim, 2);
        anim[0x104/4]=0;
        anim[0x110/4]=0;
        ++p->state;
    case 1:
        break;
    }
}

void one_apply_velocity(Entity_225440 *entity)
{
    Animation_225440 *animation = entity->character;
    float speed = animation->speed * frame_get_seconds();
    float vertical = animation->vertical_speed * frame_get_seconds();
    animation->x += speed * sinf(animation->move_angle);
    animation->y += vertical;
    animation->z += speed * cosf(animation->move_angle);
}

void one_play_animation(char *p,int id,int loop)
{
    void *result;
    Entry *entry;
    entry=&enemy_animation_table[id-5000];
    result=character_get_animation_data(*(void **)(p+4));
    character_start_animation(*(void **)(p+4),0,loop?4:2,entry,result);
    *(int *)(p+0x64)=id;
}

void one_sync_animation_to_speed(char *arg0)
{
    character_set_animation_speed((void *)arg0, (short)(int)((*(float *)(arg0 + 0x104) / 1000.0f - 1.0f) * 2048.0f));
}

int one_play_sound(int sound, const void *position, float volume)
{
    return sound_se_play_at(sound, (void *)position, 0, 0, volume, 10000.0f);
}

 void one_start_loop_sound_normal(unsigned short *p) {
    extern void one_stop_loop_sound(void *); if (p[0x94/2] != 2) { one_stop_loop_sound(p); p[0x94/2] = 1; } }

 void one_start_loop_sound_attack(unsigned short *p) {
    extern void one_stop_loop_sound(void *); if (p[74] != 4) { one_stop_loop_sound(p); p[74] = 3; } }

 void one_start_loop_sound_hold(unsigned short *p) {
    extern void one_stop_loop_sound(void *); if (p[74] != 6) { one_stop_loop_sound(p); p[74] = 5; } }

 void one_start_loop_sound_down(unsigned short *p) {
    extern void one_stop_loop_sound(void *); if (p[74] != 8) { one_stop_loop_sound(p); p[74] = 7; } }

 void one_start_loop_sound_eat_quiet(unsigned short *p) {
    extern void one_stop_loop_sound(void *); if (p[74] != 10) { one_stop_loop_sound(p); p[74] = 9; } }

 void one_start_loop_sound_eat(unsigned short *p) {
    extern void one_stop_loop_sound(void *); if (p[74] != 12) { one_stop_loop_sound(p); p[74] = 11; } }

static inline void send(int id,float volume,int position,float range,int handle)
{
    sound_se_update_at(id,volume,position,range,0,0,handle);
}

static inline void updateHalf(Control_225740 *p,int id)
{
    float range=10000.0f;
    send(id,0.5f,p->character+0x20,range,p->loop_sound_handle);
}

static inline void updateFull(Control_225740 *p,int id)
{
    float range=10000.0f;
    send(id,1.0f,p->character+0x20,range,p->loop_sound_handle);
}

/* SH3_RODATA 0x003c4840 */
void one_update_loop_sound(Control_225740 *arg0)
{
    extern int one_play_sound(int, float, int);
    int iVar1;

    switch(arg0->loop_sound_state) {
    case 0:
    case 13:
        break;
    case 1:
        iVar1 = one_play_sound(0x4272,1.0f,arg0->character + 0x20);
        arg0->loop_sound_handle = iVar1;
        if (arg0->loop_sound_handle != -1) {
            arg0->loop_sound_state = 2;
        }
        break;
    case 2:
        sound_se_update_at(0x4272,1.0f,arg0->character + 0x20,10000.0f,0,0,arg0->loop_sound_handle);
        break;
    case 3:
        iVar1 = one_play_sound(0x4273,1.0f,arg0->character + 0x20);
        arg0->loop_sound_handle = iVar1;
        if (arg0->loop_sound_handle != -1) {
            arg0->loop_sound_state = 4;
        }
        break;
    case 4:
        sound_se_update_at(0x4273,1.0f,arg0->character + 0x20,10000.0f,0,0,arg0->loop_sound_handle);
        break;
    case 5:
        iVar1 = one_play_sound(0x4275,1.0f,arg0->character + 0x20);
        arg0->loop_sound_handle = iVar1;
        if (arg0->loop_sound_handle != -1) {
            arg0->loop_sound_state = 6;
        }
        break;
    case 6:
        sound_se_update_at(0x4275,1.0f,arg0->character + 0x20,10000.0f,0,0,arg0->loop_sound_handle);
        break;
    case 7:
        iVar1 = one_play_sound(0x4278,1.0f,arg0->character + 0x20);
        arg0->loop_sound_handle = iVar1;
        if (arg0->loop_sound_handle != -1) {
            arg0->loop_sound_state = 8;
        }
        break;
    case 8:
        sound_se_update_at(0x4278,1.0f,arg0->character + 0x20,10000.0f,0,0,arg0->loop_sound_handle);
        break;
    case 9:
        iVar1 = one_play_sound(0x427a,0.5f,arg0->character + 0x20);
        arg0->loop_sound_handle = iVar1;
        if (arg0->loop_sound_handle != -1) {
            arg0->loop_sound_state = 10;
        }
        break;
    case 10:
        updateHalf(arg0,0x427a);
        break;
    case 0xb:
        iVar1 = one_play_sound(0x427a,1.0f,arg0->character + 0x20);
        arg0->loop_sound_handle = iVar1;
        if (arg0->loop_sound_handle != -1) {
            arg0->loop_sound_state = 0xc;
        }
        break;
    case 0xc:
        updateFull(arg0,0x427a);
    }
}

void one_stop_loop_sound(Object2 *p)
{
    switch (p->loop_sound_state) {
    case 2: sound_se_stop(0x4272, p->loop_sound_handle); break;
    case 4: sound_se_stop(0x4273, p->loop_sound_handle); break;
    case 6: sound_se_stop(0x4275, p->loop_sound_handle); break;
    case 8: sound_se_stop(0x4278, p->loop_sound_handle); break;
    case 10: sound_se_stop(0x427a, p->loop_sound_handle); break;
    case 12: sound_se_stop(0x427a, p->loop_sound_handle); break;
    }
    p->loop_sound_state = 13;
}
