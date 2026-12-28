/* enemy/enemy_hpb: 0x002c3ad0 to 0x002cd8f0. The grouping is well supported. */

#include "character.h"
#include "hit.h"
#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-spatial-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-geometry-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/enemy/enemy_hpb.h"
#include "game/character/character_core.h"
#include "game/combat/battle_attack_queue.h"
#include "game/combat/battle_interface.h"
#include "game/effect/effect_requests.h"
#include "game/enemy/enemy_manager.h"
#include "game/input/pad_manager.h"
#include "game/main/frame_time.h"
#include "game/main/result_statistics.h"
#include "game/save/game_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct Parameters2 Parameters2;
typedef struct Input Input;
typedef struct Controller Controller;
typedef struct Ent Ent;
typedef struct Arg Arg;
typedef struct Sub Sub;
typedef struct Obj Obj;

typedef struct Entity Entity;

typedef struct ShapeConfig ShapeConfig;
typedef struct Actor Actor;

typedef struct Frame Frame;
typedef struct Entity2 Entity2;
typedef struct Motion2 Motion2;
typedef struct Work Work;
typedef struct Actor2 Actor2;
typedef struct Entity3 Entity3;

/* Both vector fields are 16-byte aligned. */

/* Field meaning and linked declarations are provisional. */
/* Per-frame controller, action table, and debug controls. Field names are provisional. */
struct Entity {
    int unknown[2];
    int update_step;
    unsigned short kind;
    unsigned short id;
    char reserved10[0x10];
    Vec4 position;
    char beforeAdjusted[96];
    Vec4 body_center;
    char reserveda0[0xfc];
    float health;
    float max_health;
};
typedef struct {
    char prefix[0xc];
    float body_height;
    char middle[0x10];
    float body_radius, width_scale, height_scale;
    char tail[0x70];
    int update_count;
} State;
struct Controller {
    int update_callback;
    Entity *character;
    char prefix[72];
    State data;
    char middle[96];
    int pending;
    char reserved[6];
    unsigned short action;
};
typedef struct {
    unsigned health;
    char other[0x28];
    float animationRate;
} Parameters;
/* Provisional motion fields and probe parameter indices. */
/* Field names and argument types inferred from offsets and register usage. */

typedef struct Node Node;
struct Node {
    int index;
    Node *next;
    char beforeBasis[8];
    Matrix basis;
};
typedef struct {
    char beforeWorld[0x40];
    Matrix world_matrix;
    Node *first_joint;
} Motion;
/* Controller and parameter field names are provisional. */
typedef struct { unsigned char prefix[0x19c]; float health; } Entity_2c3f50;
typedef struct {
    unsigned char prefix[8];
    float knockdown_damage;
    unsigned char unknown[0x28];
    unsigned int behaviour_flags;
    unsigned char other[0x58];
    float stagger_damage;
} State_2c3f50;
typedef struct {
    int update_callback;
    Entity_2c3f50 *character;
    unsigned char prefix[0x48];
    State_2c3f50 stateData;
    unsigned char other[0x72];
    unsigned short state;
} Controller_2c3f50;
struct Parameters2 {
    unsigned int health;
    char reserved[8];
    float factor;
    float amount;
    float stagger;
    unsigned char part[16];
    float speed;
    float animationRate;
    float force;
    unsigned char work[236];
    unsigned int frames;
    unsigned int limit1;
    unsigned int limit3;
    unsigned int limit8;
    int unknown;
    float interval;
    int strikes;
    int next[2];
    float cooldown;
};
typedef struct {
    unsigned char prefix[8];
    float knockdown_damage;
    unsigned char unknown[0x84];
    float stagger_damage;
} State_2c4070;
typedef struct {
    int update_callback;
    Entity_2c3f50 *character;
    unsigned char prefix[0x48];
    State_2c4070 stateData;
} Controller_2c4070;
/* The timing and action field names are provisional. */
typedef struct {
    char prefix[0x18];
    float elapsed;
    char reserved[0x18];
    unsigned behaviour_flags;
    char beforeTimer[0x40];
    float seconds_since_attack;
    unsigned quick_attack_count;
    char beforeCounter[0x20];
    unsigned short flinch_speed_offset;
} State_2c40c0;
typedef struct {
    char prefix[0x50];
    State_2c40c0 data;
    char trailing[0x68];
    unsigned short action_step, alert_level;
} Controller_2c40c0;
struct Input {
    char reserved00[0x13c];
    float timerLimit;
    unsigned int limit;
    char reserved144[0xc];
    short angle;
    char reserved152[0x2];
    short angle_154;
    char reserved156[0x2];
    short angle_158;
    char reserved15a[0x2];
    short angle_15c;
    char reserved15e[0x2];
    short angle_160;
    char reserved162[0x12];
    short angle_174;
};
typedef void (*Action)(Controller *, const Parameters2 *);
/* Local helper preserves the object argument for the following call. */
/* Uncertain types and field names are provisional based on observed offsets. */
/* Inferred hit response, timings and combo limits. Assume valid
   controller/entity references and small nonnegative hit counts.
   002c3f50 and 002c3ff0 retain a1.
   002c4070 preserves f12 across the stagger check. 002c4580 keeps
   the controller in a0 for the event call. Repeated offset resets
   in the type 36 branches occur in the original. */
/* Actor and event-field types are provisional. */

struct Ent {
    char pad0[32];
    Vector position;
    char pad1[4];
    float f34;
};
struct Arg {
    char pad00[56];
    float duration;
    char pad3c[64];
    float angle;
    float range;
    float limit;
    float accel;
    char pad8c[12];
    float probe;
    float turn;
    char pada0[8];
    float attackAngle;
    float attackRange;
    char padb0[32];
    float stopDistance;
};
struct Sub {
    float phase_timer;
    char pad0[12];
    int current_animation;
    char pad1[32];
    int behaviour_flags;
    char pad2[24];
    Vector f50;
};
struct Obj {
    char update_callback[4];
    Ent *character;
    char pad1[8];
    Vector target_position;
    char pad2[48];
    Sub s;
    char pad3[172];
    unsigned short action_step;
};
typedef struct {
    char pad0[0x18];
    int f18;
} Sub_2c4540;
typedef struct {
    char pad0[0x50];
    Sub_2c4540 sub;
    char pad6c[0xf2];
    unsigned short alert_level;
} Obj_2c4540;
/* Layout provisional. */ struct S { char a[104]; int x; char b[242]; short alert_level; };

typedef struct {
    float phase_timer,target_yaw,knockdown_damage;
    int work0c[9];
    int phase; unsigned behaviour_flags;
    int work38[11];
    int combo_hit_is_counted;
    float combo_reset_timer;
    int previous_hit_type;
    float combo_timer;
    int combo_hit_count;
    float seconds_since_attack;
    int work7c[2];
    unsigned repeat_hit_frame_count,repeat_hit_count;
    float hurt_sound_timer,stagger_damage;
    int last_hit_type,other[2];
    short flinch_speed_offset,get_up_speed_offset;
    unsigned short rapid_hit_count;
    unsigned char worka6[0x60];
    unsigned short state;
} State_2c4590;
typedef struct {
    int update_callback;
    Character *character;
    int before[2];
    Vector target_position;
    int data[12];
    State_2c4590 stateData;
    unsigned short state_step,action,action_step,alert_level;
} Controller_2c4590;
typedef struct Node_2c5f20 Node_2c5f20;
struct Node_2c5f20 {
    int unknown;
    Node_2c5f20 *next;
    char beforePosition[0x38];
    Vector position;
};
typedef struct {
    char beforeRoot[0x80];
    Node_2c5f20 *root;
} Animation;
typedef struct {
    int update_callback;
    Animation *character;
    char beforeBounds[0x48];
    Vector bounds;
} Object_2c5f20;
/* Actor and secondary context roles are provisional. */

struct ShapeConfig {
    float phase_timer;
    char reserved04[0x8];
    float body_height;
    int current_animation;
    char reserved14[0xc];
    float body_radius;
    float width_scale;
    char reserved28[0x8];
    float action_timer;
    unsigned int behaviour_flags;
};
struct Actor {
    int update_callback;
    Character *character;
    char reserved08[0x48];
    ShapeConfig config;
    char reserved88[0xd2];
    unsigned short action;
    unsigned short action_step;
};
typedef struct {
    unsigned char kind, flags;
    unsigned short reserved;
    int type, group, extra;
    Vector start, end;
} Shape;

typedef struct {
    char pad[0x2c];
    float fall_speed;
} State_2c61a0;
typedef struct {
    int update_callback;
    Character *character;
    char beforeDrift[0x18];
    Vector fall_direction;
    char beforeState[0x20];
    State_2c61a0 state;
    char beforeMode[0xda];
    unsigned short action;
} Actor_2c61a0;

/* Actor, animation state and event context types are provisional. */
typedef struct Animation_2c6320 Animation_2c6320;
typedef struct Context Context;
typedef struct {
    float elapsed;
} Timeline;
typedef struct {
    char update_callback[4];
    Animation_2c6320 *character;
    char pad08[0x48];
    Timeline phase_timer;
    char pad54[0x108];
    unsigned short action_step;
} Actor_2c6320;
struct Frame {
    float phase_timer;
    char reserved[12];
    int current_animation;
    char gap[28];
    float action_timer;
};
struct Entity2 {
    int update_callback;
    float *character;
    char head[72];
    Frame frame;
    char data[216];
    unsigned short action_step;
};
/* Inferred actor probes in the forward and two flanking directions. */
typedef struct { float data[12],action_timer; } Action_2c64d0;
typedef struct {
    int update_callback;
    float *character;
    int fields[18];
    Action_2c64d0 action;
    int work[54];
    unsigned short action_step;
} State_2c64d0;
struct Motion2 {
    char unused0[32];
    Vector position;
    float pad30;
    float yaw;
    char unused38[204];
    float speed;
    char unused108[8];
    float move_angle;
};
struct Work {
    char unused0[16];
    int current_animation;
    char unused14[28];
    float action_timer;
    unsigned int behaviour_flags;
    char unused38[24];
    Vector remembered;
};
struct Actor2 {
    int update_callback;
    Motion2 *character;
    char unused8[8];
    Vector target_position;
    char unused20[32];
    Vector action_start_position;
    Work state;
    char unusedb0[172];
    unsigned short action_step;
};
typedef struct {
    char beforeBase[8];
    float knockdown_damage;
    int unused,current_animation;
    char beforeTimer[0x1c];
    float action_timer;
    unsigned behaviour_flags;
    char beforeEnd[0x58];
    float stagger_damage;
    char beforeBlend[0xc];
    short flinch_speed_offset, get_up_speed_offset;
} Frame_2c9250;
/* Animation offsets and phase meanings are provisional. */
struct Entity3 {
    int update_callback;
    float *character;
    char reserved08[0x48];
    Frame_2c9250 frame;
    char gap[104];
    unsigned short action_step;
};
typedef struct { float fields[5], limit; char reserved[0x98]; unsigned frames; char pad[0x98]; short blend; } Context_2c9250;
typedef struct Ent_2c9510 {
    char pad0[0x20];
    Vector position;
    float f30;
    float f34;
    char pad1[0xcc];
    float speed;
    char pad2[0x8];
    float move_angle;
} Ent_2c9510;
typedef struct Arg_2c9510 {
    char pad0[0xa8];
    float fa8;
    float fac;
    char pad1[0x10];
    float fc0;
    float fc4;
    float fc8;
    char pad2[0xc];
    float fd8;
} Arg_2c9510;
typedef struct Sub_2c9510 {
    char pad0[0x10];
    int f10;
} Sub_2c9510;
typedef struct Obj_2c9510 {
    char update_callback[4];
    Ent_2c9510 *character;
    char pad1[0x8];
    Vector target_position;
    char pad2[0x30];
    Sub_2c9510 s;
    char pad3[0xf8];
    unsigned short action_step;
} Obj_2c9510;
/* Layout, argument roles, and callee declarations are provisional. */
/* Controller state and timing roles inferred from halfword accesses. */

typedef struct { char reserved[0x10]; int action; } State_2c9750;
typedef struct {
    int update_callback;
    Character *character;
    float reserved[2];
    float target_position[4];
    char padding[0x30];
    State_2c9750 state;
    char rest[0xf8];
    unsigned short action_step;
} Object_2c9750;
/* Frame fields and animation offsets are provisional. */
typedef struct { char unused[8]; float knockdown_damage; int reserved, current_animation; char gap[0x20]; unsigned behaviour_flags; char beforeEnd[0x58]; float stagger_damage; } Frame_2ca050;
typedef struct { int update_callback; float *character; char head[0x48]; Frame_2ca050 frame; char data[0x78]; unsigned short action_step; } Entity_2ca050;
typedef struct { int data[2],step,other,animation,params[8],flags; } State_2ca7d0;
typedef struct { int update_callback; Character *character; int fields[18]; State_2ca7d0 state; char rest[0x15c-0x50-sizeof(State_2ca7d0)]; unsigned short action_step; } Controller_2ca7d0;
typedef struct { int data[91],base,offset; } Config_2ca7d0;
/* Layout and linked declarations are provisional. */

typedef struct {
    float reserved[2];
    float knockdown_damage;
    char padding[0x94];
    short flinch_speed_offset;
} State_2caba0;
typedef struct {
    int update_callback;
    Character *character;
    char reserved[0x48];
    State_2caba0 state;
    char padding[0x68];
    unsigned short action_step;
} Object_2caba0;
typedef struct {
    float reserved[5];
    float threshold;
    char padding[0x98];
    unsigned int limit;
    char gap[0x98];
    short angle;
} Input_2caba0;
typedef struct {
    Vector reserved;
    Matrix transform;
} Node_2cc7f0;
typedef struct {
    char prefix[0x20];
    Vector position, rotation;
    Matrix world_matrix;
    Node_2cc7f0 *first_joint;
} Object_2cc7f0;
typedef union {
    __int128 aligned;
    int kind;
    unsigned char storage[0x40];
} Hit_2cc880;
typedef struct {
    char prefix[0x20];
    Vector position;
    char beforeAngle[0xe0];
    float move_angle;
} Object_2cc880;

typedef struct Sub_2cd050 {
    char pad0[0x94];
    unsigned short f94;
} Sub_2cd050;
typedef struct Obj_2cd050 {
    char update_callback[4];
    Character *character;
    char pad1[0x48];
    Sub_2cd050 s;
    char pad2[0x6e];
    char pad2b[0x2];
    unsigned short state;
    char pad3[0x4];
    unsigned short action_step;
} Obj_2cd050;

typedef struct {
    char beforeFallSpeed[0x2c];
    float fall_speed;
    char beforeTrack[0x72];
    short get_up_speed_offset;
} State_2cd180;
typedef struct {
    int update_callback;
    Character *character;
    char pad08[0x18];
    Vector fall_direction;
    char pad30[0x20];
    State_2cd180 state;
    char beforeStep[0x68];
    unsigned short action_step;
} Actor_2cd180;
typedef struct { int fields[3]; } Entry;
typedef struct {
    char prefix[0x20];
    Vector position;
} Actor_2cd4a0;
typedef struct {
    int update_callback;
    Actor_2cd4a0 *character;
    char beforeRadius[0x64];
    float radius;
} Object_2cd4a0;
typedef struct { char pad[0x80]; unsigned short loop_sound_state; } Inner;
 typedef struct { char pad[0x50]; Inner data; } S_2cd570;
typedef struct {
    int update_callback;
    char *character;
    char pad08[0x48];
    char pad50[0x98];
    int footstep_window;
} Obj_2cd5b0;
typedef struct {
    char pad[0x80];
    unsigned short loop_sound_state;
    unsigned short loop_sound_handle;
} Work_2cd710;
typedef struct {
    char pad0[0x20];
    float position[4];
} Sub_2cd710;
typedef struct {
    char update_callback[4];
    Sub_2cd710 *character;
    char pad8[0x48];
    Work_2cd710 work;
} Obj_2cd710;
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: hpb_resume_loop_sound @ 0x002cd8b0 (60 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): a069cc1b1c66d27fd14968fd05ea479befd4859fc2feabea95736218a3885b5d
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
typedef struct {
    u8 pad[0x80];
    u16 loop_sound_state;
} S22_Sub;
typedef struct {
    u8 pad[0x50];
    S22_Sub sub;
} S22;
/* SH3_CONTEXT 0x002c4460 */

typedef struct {
    char prefix[0x20]; Vector position; float pad30,yaw;
    char pad38[0xcc]; float speed; char pad108[8]; float move_angle;
} Motion_2c73e0;
typedef struct {
    float phase_timer,target_yaw; char pad08[8]; int current_animation; char pad14[12]; float body_radius;
    char pad24[12]; float action_timer; int behaviour_flags; char pad38[0x18]; Vector remembered;
} Work_2c73e0;
typedef struct {
    int update_callback; Motion_2c73e0 *character; char pad08[8]; Vector target_position;
    char pad20[0x30]; Work_2c73e0 work; char padb0[0xac]; unsigned short action_step;
} Actor_2c73e0;
typedef struct {
    char pad00[0x34]; float duration; char pad38[4]; float speed,turn,searchTurn;
    char pad48[0x28]; float noticeAngle,noticeRange; char pad78[0x5c]; float stopDistance;
} Config;
/* SH3_CONTEXT 0x002c4460 */

typedef struct {
    char pad00[0x20];
    Vector position;
    float other, yaw;
    char pad38[0xcc];
    float speed;
    char pad108[8];
    float move_angle;
} Motion_2c6ba0;
typedef struct {
    float phase_timer, target_yaw;
    char pad08[8];
    int current_animation;
    char pad14[12];
    float body_radius;
    char pad24[12];
    float action_timer;
    int behaviour_flags;
    char pad38[24];
    Vector destination;
} Walk;
typedef struct {
    int update_callback;
    Motion_2c6ba0 *character;
    char pad08[8];
    Vector target_position;
    char pad20[0x30];
    Walk walk;
    char padb0[0xac];
    unsigned short action_step;
} Actor_2c6ba0;
typedef struct {
    char pad00[8];
    float maxSpeed;
    char pad0c[0x3c];
    float timeout, turn;
    char pad50[0x1c];
    float slowTurn, broad, narrow;
} Settings;
/* Navigation timer, speed and steering fields are inferred from accesses. */

typedef struct {
    char prefix[0x20];
    Vector position;
    float pitch, yaw;
    char reserved38[0xcc];
    float speed;
    char reserved108[8];
    float move_angle;
} Motion_2c7c30;
typedef struct {
    float phase_timer, target_yaw;
    char reserved08[8];
    int current_animation;
    char reserved14[0xc];
    float body_radius;
    char reserved24[0xc];
    float action_timer;
} Navigation;
typedef struct {
    int update_callback;
    Motion_2c7c30 *character;
    char reserved08[8];
    Vector target_position;
    char reserved20[0x30];
    Navigation navigation;
    char reserved84[0xd8];
    unsigned short action_step;
} Actor_2c7c30;
typedef struct {
    char prefix[0xd4];
    float arrivalRange;
    char reservedd8[0xac];
    float topSpeed, acceleration, maxTurn, lowSpeed, searchTurn;
    float scanAngle, scanRange, scanDelay, extraDelay;
} Config_2c7c30;
extern void hpb_update_wander_footsteps(Obj_2cd5b0 *a0);
extern void hpb_update_alert(Controller_2c40c0 *ctrl);
extern int math_random_int(void);
extern int enemy_find_detour_by_angle(Vector *,Motion_2c73e0 *,const Vector *,const Vector *,float,float,float);
extern int enemy_offset_target_from_walls(Vector *,Motion_2c73e0 *,const Vector *,const Vector *,float);
extern int enemy_find_detour_along_wall(Vector *,Motion_2c73e0 *,const Vector *,const Vector *,float,float);
extern int hpb_is_player_nearby(const Object_2cd4a0 *object);
extern void hpb_set_alert_noticed(Obj_2c4540 *p);

extern int rand(void);
extern int sprintf(char *, const char *, ...);
extern void sceVu0ApplyMatrix(Vector *, const Matrix *, const Vector *);
extern void sceVu0AddVector(Vector *, const Vector *, const Vector *);
extern void sceVu0SubVector(Vector *, const Vector *, const Vector *);
extern void sceVu0CopyVector(void *, const void *);
extern void sceVu0CopyMatrix(Matrix *, const Matrix *);
extern float cosf(float);
extern float sinf(float);
extern float fmodf(float,float);
extern void pad_get_mode(int, int *);
extern int sound_se_play_at(int, void *, int, int, float, float);
extern int sound_se_update_at(int, float, void *, int, int, unsigned short, float);
extern void player_get_position(void *);
extern int player_get_weapon(void);
extern float math_wrap_angle(float);
extern float math_vector_heading(const void *);
extern void math_heading_to_scaled_vector(Vector *, float, float);
extern void math_matrix_rotate_y(Matrix *, const Matrix *, float);
extern float math_random_float(void);
extern int collision_add_body(Shape *, Shape *, Character *, void (*)(void), int);
extern void collision_ray_test(Hit *, void *, const Vector *, const Vector *, unsigned);
extern void collision_ray_test_floor(Hit_2cc880 *, Object_2cc880 *, const Vector *, const Vector *);
extern void *character_get_animation_data(void *);
extern void character_set_update_callback(Entity *, void (*)(Entity *));
extern void character_start_animation(void *, int, int, const void *, void *);
extern void character_set_animation_speed(void *, short angle);
extern int character_is_animation_finished(void *);
extern unsigned short character_get_animation_frame(void *);
extern void battle_clear_hit(void *);
extern void battle_attack_clear(void *, int);
extern void battle_collect_hits(Character *);
extern void enemy_clear_hit_result(Damage *);
extern void enemy_set_flags(void *, int);
extern void enemy_clear_flags(void *, int flag);
extern int enemy_turn_toward_angle(float *, float, float, float);
extern void enemy_save_previous_transform(Entity *);
extern int enemy_can_see_player_past_open_walls(void *, const void *, float, float, float);
extern int enemy_can_see_player_unobstructed(void *, const void *, float, float, float);
extern void enemy_set_state(void *, int);
extern void enemy_set_action(void *, int);
extern void enemy_trace_line(Hit_2cc880 *, Object_2cc880 *, const Vector *, const Vector *);
extern int enemy_find_detour_eight_way(Vector *, Motion2 *, const Vector *, const Vector *, float);
extern void enemy_set_update_callback(Controller *, void (*)(Controller *));
extern void effect_request_hit_impact(Damage *,Vector *,int);
static int hpb_check_hit_reaction(Controller_2c3f50 *ctrl, const Parameters2 *params);
static int hpb_check_shotgun_reaction(Controller_2c3f50 *ctrl, const Parameters2 *params);
static int hpb_check_knockdown(Controller_2c4070 *ctrl, const Parameters2 *params);
extern void hpb_apply_pending_action(Controller_2c40c0 *ctrl, const void *unused2);
extern void hpb_choose_action_after_attack(Controller_2c40c0 *ctrl, const Input *p);
extern void hpb_update_initial_animation(Entity *object);
extern void hpb_update(Controller *ctrl);
static int hpb_has_behaviour_flag_1(Obj *object, Arg *unused);
extern void hpb_lower_alert(struct S *p);
static void hpb_set_alert_hurt(struct S *p);
extern void hpb_handle_damage(Controller_2c4590 *ctrl,const Parameters2 *params);
extern void hpb_update_height(Object_2c5f20 *object, const void *unused2);
extern void hpb_update_center_point(Entity *state, float offset);
extern void hpb_update_collision(Actor *actor);
extern void hpb_check_drop(Actor_2c61a0 *actor);
extern float hpb_get_lying_heading(const Object_2cc7f0 *object);
extern int hpb_is_path_blocked(Object_2cc880 *object);
extern void hpb_start_loop_sound_stance2(S_2cd570 *p);
extern void hpb_start_loop_sound_down(S_2cd570 *p);
extern void hpb_update_chase_footsteps(Obj_2cd5b0 *a0);
extern void hpb_update_loop_sound(Obj_2cd710 *obj);
extern Entry enemy_animation_table[];
extern const char hpb_initial_animation_clip[];
extern unsigned char hpb_low_action_level_params[];
extern unsigned char hpb_action_level_two_params[];
extern unsigned char hpb_action_level_three_params[];
extern unsigned char hpb_action_level_four_params[];
extern Vector hpb_attack_ray_axis;
extern Action hpb_action_handlers[];
extern const char hpb_debug_mode_title_text[];
extern int hpb_debug_toggle_is_on;
extern const Vector hpb_attack_ray_end_offset;

static int hpb_has_behaviour_flag_1(Obj *object, Arg *unused)
{
    return object->s.behaviour_flags & 1;
}

void hpb_action_idle(Obj *a0, Arg *a1) {
    extern void hpb_update_height(Obj *, Arg *);
    Sub *s = &a0->s;
    Ent *ent = a0->character;
    Vector v;

    switch (a0->action_step) {
    case 0:
        s->phase_timer = 0.0f;
        hpb_play_animation((char *)a0, 0x14c3, 1);
        enemy_set_state(a0, 0);
        enemy_clear_flags(ent, 0x8000);
        s->current_animation = 0x14c3;
        a0->action_step++;
        break;
    case 1:
        if (s->phase_timer > 3.0f) {
            if (rand() % 2 != 0) {
                enemy_set_action(a0, 5);
            } else {
                enemy_set_action(a0, 0x2a);
            }
        }
        break;
    }

    if (hpb_has_behaviour_flag_1(a0, a1) != 0) {
        enemy_set_action(a0, 7);
        sceVu0CopyVector(&a0->target_position, &s->f50);
    }

    if (enemy_can_see_player_past_open_walls(ent, &ent->position, ent->f34, a1->angle, a1->range) != 0) {
        enemy_set_action(a0, 7);
        player_get_position(&v);
        sceVu0CopyVector(&s->f50, &v);
        sceVu0CopyVector(&a0->target_position, &v);
    }

    s->phase_timer += frame_get_seconds();
    hpb_update_height(a0, a1);
    hpb_update_collision((Actor *)a0);
}

void hpb_action_stance2_idle(Obj *a0, Arg *a1) {
    extern void hpb_update_height(Obj *, Arg *);
    Sub *s = &a0->s;
    Ent *ent = a0->character;
    Vector v;
    switch (a0->action_step) {
    case 0:
        s->phase_timer = 0.0f;
        hpb_play_animation((char *)a0, 0x14c5, 1);
        enemy_set_state(a0, 4);
        enemy_set_flags(ent, 0x8000);
        s->current_animation = 0x14c5;
        a0->action_step++;
        break;
    case 1:
        if (s->phase_timer > 3.0f) {
            if (rand() % 2 != 0) {
                enemy_set_action(a0, 0x2b);
            } else {
                enemy_set_action(a0, 6);
            }
        }
        break;
    }
    if (hpb_has_behaviour_flag_1(a0, a1)) {
        enemy_set_action(a0, 8);
        sceVu0CopyVector(&a0->target_position, &s->f50);
    }
    if (enemy_can_see_player_past_open_walls(ent, &ent->position, ent->f34, a1->angle, a1->range)) {
        enemy_set_action(a0, 8);
        player_get_position(&v);
        sceVu0CopyVector(&s->f50, &v);
        sceVu0CopyVector(&a0->target_position, &v);
    }
    s->phase_timer += frame_get_seconds();
    hpb_update_height(a0, a1);
    hpb_update_collision((Actor *)a0);
}

static inline float wrap_2c8480(float angle)
{
    if (angle > 0.0f) {
        angle = fmodf(angle, 6.2831855f);
        if (angle > 3.1415927f)
            angle -= 6.2831855f;
    } else {
        angle = fmodf(angle, -6.2831855f);
        if (angle < -3.1415927f)
            angle += 6.2831855f;
    }
    return angle;
}

static inline int probe(Vector *hit,Motion_2c73e0 *motion,Vector *start,Vector *end,float far,float near)
{
    return enemy_find_detour_along_wall(hit,motion,start,end,near,far);
}

static inline int wakeProbe(Motion_2c73e0 *motion,Vector *position,float yaw,float range,float width)
{
    return enemy_can_see_player_unobstructed((void *)motion,(const void *)position,yaw,width,range);
}

static inline int probe_case_three(Vector *hit, Motion_2c6ba0 *motion, const Vector *start, const Vector *end, float narrow, float broad, float radius)
{
    return enemy_find_detour_by_angle((Vector *)hit, (Motion_2c73e0 *)motion, (const Vector *)start, (const Vector *)end, broad, narrow, radius);
}

static inline int sweep_route(Motion_2c6ba0 *motion, const Vector *position,
                              float yaw, float range, float width)
{
    return enemy_can_see_player_unobstructed((void *)motion, (const void *)position, yaw, width, range);
}

void hpb_action_wander(Actor_2c6ba0 *actor, const Settings *settings)
{
    extern int enemy_offset_target_from_walls(Vector *, Motion_2c6ba0 *, Vector *, const Vector *, float);
    extern void enemy_set_action(Actor_2c6ba0 *, int);
    extern void hpb_update_height(Actor_2c6ba0 *, const Settings *);
    float maxSpeed, turn, slowTurn, brake, minSpeed, impulse, yaw, reach;
    Vector delta, hit, ground, end;
    Walk *walk = &actor->walk;
    Motion_2c6ba0 *motion;
    hpb_update_alert((Controller_2c40c0 *)actor);
    motion = actor->character;
    maxSpeed = settings->maxSpeed * frame_get_seconds();
    turn = settings->turn * frame_get_seconds();
    minSpeed = 30.0f * frame_get_seconds();
    slowTurn = settings->slowTurn * frame_get_seconds();
    impulse = (500.0f * frame_get_seconds()) * frame_get_seconds();
    brake = 1000.0f * frame_get_seconds();
    brake *= frame_get_seconds();
    walk->action_timer += frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        hpb_play_animation((char *)actor, 0x14c6, 1);
        enemy_set_state((void *)actor, 0);
        enemy_clear_flags((void *)motion, 0x8000);
        walk->current_animation = 0x14c6;
        walk->phase_timer = 0.0f;
        walk->action_timer = 0.0f;
        motion->speed = 0.0f;
        hpb_stop_loop_sound((char *)actor);
        ++actor->action_step;
        break;
    case 1:
        motion->speed += impulse;
        if (!(motion->speed <= maxSpeed))
            motion->speed = maxSpeed;
        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= 50.0f;
        walk->phase_timer += frame_get_seconds();
        if (!(walk->phase_timer < 5.0f)) {
            float heading, broad, narrow, radius;
            if ((math_random_int() >> 10) & 1) {
                heading = 1.5707964f + motion->yaw;
                if (!(heading <= 3.1415927f))
                    heading -= 6.2831855f;
            } else {
                heading = motion->yaw - 1.5707964f;
                if (heading <= -3.1415927f)
                    heading += 6.2831855f;
            }
            radius = 2000.0f;
            math_heading_to_scaled_vector((Vector *)&end, heading, radius);
            sh3_vec_add(&ground, &end, &end);
            narrow = 0.15707964f;
            broad = 0.31415927f;
            if (enemy_find_detour_by_angle((Vector *)&hit, (Motion_2c73e0 *)motion, (const Vector *)&ground, (const Vector *)&end, broad, narrow, radius)) {
                sh3_copy_quad(&end, &hit);
                enemy_offset_target_from_walls(&hit, motion, &ground, &end, walk->body_radius);
                sh3_vec_direction(&ground, &hit, &delta);
                yaw = math_vector_heading((const void *)&delta);
                walk->target_yaw = yaw;
                if (!enemy_turn_toward_angle(&yaw, motion->yaw, yaw, slowTurn))
                    actor->action_step = 2;
                motion->yaw = yaw;
            }
            walk->phase_timer = 0.0f;
        } else {
            math_heading_to_scaled_vector((Vector *)&end, motion->yaw, 2000.0f);
            sh3_vec_add(&ground, &end, &end);
            switch (enemy_find_detour_along_wall((Vector *)&hit, (Motion_2c73e0 *)motion, (const Vector *)&ground, (const Vector *)&end, 500.0f, 1500.0f)) {
            case 0:
                walk->phase_timer = 0.0f;
                walk->target_yaw = math_wrap_angle(motion->yaw + 3.1415927f * (0.9f + 0.2f * math_random_float()));
                enemy_turn_toward_angle(&yaw, motion->yaw, walk->target_yaw, turn);
                motion->yaw = yaw;
                actor->action_step = 2;
                break;
            case 1:
                sh3_copy_quad(&actor->target_position, &hit);
                actor->target_position.v[1] = motion->position.v[1];
                actor->action_step = 3;
                break;
            case 2:
                sh3_vec_direction(&ground, &hit, &delta);
                yaw = math_vector_heading((const void *)&delta);
                walk->target_yaw = yaw;
                enemy_turn_toward_angle(&yaw, motion->yaw, yaw, turn);
                motion->yaw = yaw;
                break;
            }
        }
        break;
    case 2:
        motion->speed -= brake;
        if (motion->speed < minSpeed)
            motion->speed = minSpeed;
        if (enemy_turn_toward_angle(&yaw, motion->yaw, walk->target_yaw, slowTurn))
            actor->action_step = 1;
        motion->yaw = yaw;
        break;
    case 3: {
        float broad, narrow;
        motion->speed += impulse;
        if (!(motion->speed <= maxSpeed))
            motion->speed = maxSpeed;
        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= 50.0f;
        broad = 0.31415927f;
        sh3_copy_quad(&end, &actor->target_position);
        end.v[1] -= 50.0f;
        switch (probe_case_three(&hit, motion, &ground, &end, narrow = 0.15707964f, broad, 2000.0f)) {
        case 0:
            walk->phase_timer = 0.0f;
            walk->target_yaw = math_wrap_angle(motion->yaw + 3.1415927f * (0.9f + 0.2f * math_random_float()));
            enemy_turn_toward_angle(&yaw, motion->yaw, walk->target_yaw, turn);
            motion->yaw = yaw;
            actor->action_step = 2;
            break;
        case 1:
            sh3_vec_direction(&ground, &hit, &delta);
            enemy_turn_toward_angle(&yaw, motion->yaw, math_vector_heading((const void *)&delta), turn);
            motion->yaw = yaw;
            break;
        case 2:
            sh3_vec_direction(&ground, &hit, &delta);
            walk->target_yaw = math_vector_heading((const void *)&delta);
            enemy_turn_toward_angle(&yaw, motion->yaw, walk->target_yaw, turn);
            motion->yaw = yaw;
            if (sh3_spatial_distance(actor->target_position.v, motion->position.v) <= 500.0f)
                actor->action_step = 1;
            break;
        }
        break;
    }
    }
    motion->move_angle = motion->yaw;
    hpb_apply_velocity((char *)actor);
    if (!(walk->action_timer <= 5.0f)) {
        rand();
        walk->action_timer = 0.0f;
    }
    if (!enemy_test_shared_flags(150) && !enemy_test_shared_flags(8) &&
        !enemy_can_see_player_unobstructed((void *)motion, (const void *)&motion->position, motion->yaw, 0.7853982f, 600.0f))
        sweep_route(motion, &motion->position, motion->yaw, reach = 1000.0f, 0.15707964f);
    if (enemy_can_see_player_past_open_walls((void *)motion, (const void *)&motion->position, motion->yaw, settings->broad, settings->narrow)
        || hpb_is_player_nearby((const Object_2cd4a0 *)actor)) {
        enemy_set_action(actor, 7);
        hpb_set_alert_noticed((Obj_2c4540 *)actor);
        player_get_position((void *)&actor->target_position);
    }
    if (hpb_has_behaviour_flag_1((Obj *)actor, (Arg *)settings)) {
        enemy_set_action(actor, 7);
        sceVu0CopyVector((void *)&actor->target_position, (const void *)&walk->destination);
    }
    if (!(walk->action_timer <= settings->timeout))
        enemy_set_action(actor, 0x2a);
    hpb_update_wander_footsteps((Obj_2cd5b0 *)actor);
    hpb_update_height(actor, settings);
    hpb_update_collision((Actor *)actor);
}

void hpb_action_stance2_wander(Actor_2c73e0 *actor,Config *config)
{
    extern void rand(void);
    extern void enemy_set_action(Actor_2c73e0 *,int);
    extern void hpb_update_height(Actor_2c73e0 *,Config *);
    Work_2c73e0 *work=&actor->work;
    Motion_2c73e0 *motion;
    Vector difference,hit,start,end;
    float speed,turn,searchTurn,decelerate,minSpeed,accelerate,yaw;
    float near,far,arc,arcStep,reach,angle;

    hpb_update_alert((Controller_2c40c0 *)actor);
    motion=actor->character;
    speed=config->speed*frame_get_seconds();
    turn=config->turn*frame_get_seconds();
    minSpeed=30.0f*frame_get_seconds();
    searchTurn=config->searchTurn*frame_get_seconds();
    accelerate=(500.0f*frame_get_seconds())*frame_get_seconds();
    decelerate=1000.0f*frame_get_seconds();
    decelerate*=frame_get_seconds();
    work->action_timer+=frame_get_seconds();

    switch (actor->action_step) {
    case 0:
        hpb_play_animation((char *)actor,0x14c9,1);
        enemy_set_state((void *)actor,4);
        enemy_set_flags((void *)motion,0x8000);
        work->current_animation=0x14c9;
        work->phase_timer=0.0f;
        work->action_timer=0.0f;
        hpb_stop_loop_sound((char *)actor);
        hpb_start_loop_sound_stance2((S_2cd570 *)actor);
        ++actor->action_step;
    case 1:
        if (!((motion->speed+=accelerate)<=speed))
            motion->speed=speed;
        sh3_copy_quad(&start,&motion->position);
        start.v[1]-=50.0f;
        if (!((work->phase_timer+=frame_get_seconds())<5.0f)) {
            float side;
            if ((math_random_int()>>10)&1) {
                side=1.5707964f+motion->yaw;
                if (!(side<=3.1415927f))
                    side-=6.2831855f;
            } else {
                side=motion->yaw-1.5707964f;
                if (side<=-3.1415927f)
                    side+=6.2831855f;
            }
            math_heading_to_scaled_vector((Vector *)&end,side,2000.0f);
            sh3_vu_add4(&end,&start,&end);
            if (enemy_find_detour_by_angle(&hit,motion,&start,&end,arc=0.31415927f,arcStep=0.15707964f,reach=2000.0f)) {
                sh3_copy_quad(&end,&hit);
                enemy_offset_target_from_walls(&hit,motion,&start,&end,work->body_radius);
                sh3_vec_direction(&start,&hit,&difference);
                work->target_yaw=yaw=math_vector_heading((const void *)&difference);
                if (!enemy_turn_toward_angle(&yaw,motion->yaw,yaw,searchTurn))
                    actor->action_step=2;
                motion->yaw=yaw;
            }
            work->phase_timer=0.0f;
        } else {
            math_heading_to_scaled_vector((Vector *)&end,motion->yaw,2000.0f);
            sh3_vu_add4(&end,&start,&end);
            switch (probe(&hit,motion,&start,&end,far=1500.0f,500.0f)) {
            case 0:
                work->phase_timer=0.0f;
                work->target_yaw=math_wrap_angle(motion->yaw+3.1415927f*(0.9f+0.2f*math_random_float()));
                enemy_turn_toward_angle(&yaw,motion->yaw,work->target_yaw,turn);
                motion->yaw=yaw;
                actor->action_step=2;
                break;
            case 1:
                sh3_copy_quad(&actor->target_position,&hit);
                actor->target_position.v[1]=motion->position.v[1];
                actor->action_step=3;
                break;
            case 2:
                sh3_vec_direction(&start,&hit,&difference);
                work->target_yaw=yaw=math_vector_heading((const void *)&difference);
                enemy_turn_toward_angle(&yaw,motion->yaw,yaw,turn);
                motion->yaw=yaw;
                break;
            }
        }
        break;
    case 2:
        if ((motion->speed-=decelerate)<minSpeed)
            motion->speed=minSpeed;
        if (enemy_turn_toward_angle(&yaw,motion->yaw,work->target_yaw,searchTurn))
            actor->action_step=1;
        motion->yaw=yaw;
        break;
    case 3:
        if (!((motion->speed+=accelerate)<=speed))
            motion->speed=speed;
        sh3_copy_quad(&start,&motion->position);
        start.v[1]-=50.0f;
        sh3_copy_quad(&end,&actor->target_position);
        end.v[1]-=50.0f;
        switch (enemy_find_detour_by_angle(&hit,motion,&start,&end,arc=0.31415927f,arcStep=0.15707964f,reach=2000.0f)) {
        case 0:
            work->phase_timer=0.0f;
            work->target_yaw=math_wrap_angle(motion->yaw+3.1415927f*(0.9f+0.2f*math_random_float()));
            enemy_turn_toward_angle(&yaw,motion->yaw,work->target_yaw,turn);
            motion->yaw=yaw;
            actor->action_step=2;
            break;
        case 1:
            sh3_vec_direction(&start,&hit,&difference);
            enemy_turn_toward_angle(&yaw,motion->yaw,math_vector_heading((const void *)&difference),turn);
            motion->yaw=yaw;
            break;
        case 2:
            sh3_vec_direction(&start,&hit,&difference);
            work->target_yaw=math_vector_heading((const void *)&difference);
            enemy_turn_toward_angle(&yaw,motion->yaw,work->target_yaw,turn);
            motion->yaw=yaw;
            if (sh3_distance3(motion->position.v,actor->target_position.v)<=config->stopDistance)
                actor->action_step=1;
            break;
        }
        break;
    }
    motion->move_angle=motion->yaw;
    hpb_apply_velocity((char *)actor);
    if (!(work->action_timer<=5.0f)) {
        rand();
        work->action_timer=0.0f;
    }
    if (!enemy_test_shared_flags(0x96) && !enemy_test_shared_flags(8) &&
        !enemy_can_see_player_unobstructed((void *)motion,(const void *)&motion->position,motion->yaw,0.7853982f,600.0f))
        wakeProbe(motion,&motion->position,motion->yaw,reach=1000.0f,0.15707964f);

    if (enemy_can_see_player_past_open_walls((void *)motion,(const void *)&motion->position,motion->yaw,config->noticeAngle,config->noticeRange) ||
        hpb_is_player_nearby((const Object_2cd4a0 *)actor)) {
        enemy_set_action(actor,8);
        hpb_set_alert_noticed((Obj_2c4540 *)actor);
        player_get_position((void *)&actor->target_position);
    }
    if (hpb_has_behaviour_flag_1((Obj *)actor,(Arg *)config)) {
        enemy_set_action(actor,8);
        sceVu0CopyVector((void *)&actor->target_position,(const void *)&work->remembered);
    }
    if (hpb_has_behaviour_flag_1((Obj *)actor,(Arg *)config)) {
        enemy_set_action(actor,8);
        sceVu0CopyVector((void *)&actor->target_position,(const void *)&work->remembered);
    }
    if (!(work->action_timer<=config->duration))
        enemy_set_action(actor,0x2b);
    hpb_update_height(actor,config);
    hpb_update_collision((Actor *)actor);
}

void hpb_action_chase(Actor2 *actor, const float *settings)
{
    extern void hpb_update_height(Actor2 *, const float *);
    Work *state;
    Motion2 *motion;
    Vector player, delta, hit, from, to;
    float turn, acceleration, cap, yaw;
    motion = actor->character;
    state = &actor->state;
    cap = settings[33] * frame_get_seconds();
    turn = settings[36] * frame_get_seconds();
    acceleration = settings[34] * frame_get_seconds();
    acceleration *= frame_get_seconds();
    state->action_timer += frame_get_seconds();

    switch (actor->action_step) {
    case 0:
        hpb_play_animation((char *)actor, 0x14c7, 1);
        enemy_set_state(actor, 0);
        enemy_clear_flags(motion, 0x8000);
        state->current_animation = 0x14c7;
        state->action_timer = 0.0f;
        sceVu0CopyVector(&actor->action_start_position, &motion->position);
        sceVu0CopyVector(&actor->target_position, &state->remembered);
        hpb_stop_loop_sound((char *)actor);
        ++actor->action_step;
        /* Fall through. */
    case 1:
        motion->speed += acceleration;
        if (!(motion->speed <= cap))
            motion->speed = cap;
        if (enemy_can_see_player_past_open_walls(motion, &motion->position, motion->yaw, settings[31], settings[32])) {
            int allow;
            float left, right, angle, speed, destination;
            allow = 0;
            player_get_position(&player);
            sh3_vec_direction(&motion->position, &player, &delta);
            destination = math_vector_heading(&delta);
            enemy_turn_toward_angle(&yaw, motion->yaw, destination, turn);
            motion->yaw = yaw;
            if (state->behaviour_flags & 0x40) {
                if (!(state->action_timer <= settings[30] * settings[107]))
                    state->behaviour_flags &= ~0x40;
            } else {
                allow = 1;
            }
            if (!enemy_test_shared_flags(0x9e) && allow) {
                left = wrap_2c8480(motion->yaw + settings[59]);
                right = wrap_2c8480(motion->yaw - settings[59]);
                angle = settings[57];
                speed = settings[58];
                /* The later angular probes call the remainder routine even
                   though their normalized values are not used here. */
                wrap_2c8480(motion->yaw + settings[62]);
                wrap_2c8480(motion->yaw - settings[62]);
                wrap_2c8480(motion->yaw + settings[65]);
                wrap_2c8480(motion->yaw - settings[65]);
                wrap_2c8480(motion->yaw);
                wrap_2c8480(motion->yaw + settings[71]);
                wrap_2c8480(motion->yaw - settings[71]);
                if (enemy_can_see_player_unobstructed(motion, &motion->position, left, angle, speed))
                    enemy_set_action(actor, 0xf);
                else if (enemy_can_see_player_unobstructed(motion, &motion->position, right, angle, speed))
                    enemy_set_action(actor, 0x10);
            }
        } else {
            sh3_copy_quad(&from, &motion->position);
            from.v[1] -= 50.0f;
            sh3_copy_quad(&to, &state->remembered);
            to.v[1] -= 50.0f;
            if (enemy_find_detour_eight_way(&hit, motion, &from, &to, settings[38])) {
                float destination;
                sh3_vec_direction(&motion->position, &hit, &delta);
                destination = math_vector_heading(&delta);
                enemy_turn_toward_angle(&yaw, motion->yaw, destination, turn);
                motion->yaw = yaw;
            }
            if (sh3_distance3(motion->position.v, to.v) <= settings[52])
                enemy_set_action(actor, 0xd);
        }
        break;
    case 2:
        motion->speed += acceleration;
        if (!(motion->speed <= cap))
            motion->speed = cap;
        sh3_copy_quad(&from, &motion->position);
        from.v[1] -= 50.0f;
        sh3_copy_quad(&to, &state->remembered);
        to.v[1] -= 50.0f;
        if (enemy_find_detour_eight_way(&hit, motion, &from, &to, settings[38])) {
            float destination;
            sh3_vec_direction(&motion->position, &hit, &delta);
            destination = math_vector_heading(&delta);
            enemy_turn_toward_angle(&yaw, motion->yaw, destination, turn);
            motion->yaw = yaw;
        }
        if (sh3_distance3(motion->position.v, state->remembered.v) <= settings[52])
            enemy_set_action(actor, 5);
        break;
    }

    motion->move_angle = motion->yaw;
    hpb_apply_velocity((char *)actor);
    hpb_has_behaviour_flag_1((Obj *)actor, (Arg *)settings);
    if (!(state->action_timer <= settings[30]))
        enemy_set_action(actor, 0x2a);
    hpb_update_chase_footsteps((Obj_2cd5b0 *)actor);
    hpb_update_height(actor, settings);
    hpb_update_collision((Actor *)actor);
}

void hpb_action_stance2_chase(Actor2 *actor,Arg *config)
{
    extern void hpb_update_height(Actor2 *,Arg *);
    Work *work;
    Motion2 *motion;
    Vector player,delta,hit,start,end;
    float increment,turn,limit,yaw;
    motion=actor->character;
    work=&actor->state;
    limit=config->limit*frame_get_seconds();
    turn=config->turn*frame_get_seconds();
    increment=config->accel*frame_get_seconds();
    increment*=frame_get_seconds();
    work->action_timer+=frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        hpb_play_animation((char *)actor,0x14ca,1);
        enemy_set_state(actor,4);
        enemy_set_flags(motion,0x8000);
        work->current_animation=0x14ca;
        work->action_timer=0.0f;
        sceVu0CopyVector(&actor->action_start_position,&motion->position);
        sceVu0CopyVector(&actor->target_position,&work->remembered);
        hpb_stop_loop_sound((char *)actor);
        hpb_start_loop_sound_stance2((S_2cd570 *)actor);
        ++actor->action_step;
    case 1:
        if (!((motion->speed+=increment)<=limit))
            motion->speed=limit;
        if (enemy_can_see_player_past_open_walls(motion,&motion->position,motion->yaw,config->angle,config->range)) {
            player_get_position(&player);
            sh3_vec_direction(&motion->position,&player,&delta);
            enemy_turn_toward_angle(&yaw,motion->yaw,math_vector_heading(&delta),turn);
            motion->yaw=yaw;
            sceVu0CopyVector(&actor->target_position,&motion->position);
            if (!enemy_test_shared_flags(0x9e) &&
                enemy_can_see_player_past_open_walls(motion,&motion->position,motion->yaw,config->attackAngle,config->attackRange))
                enemy_set_action(actor,0x16);
        } else {
            sh3_copy_quad(&start,&motion->position);
            start.v[1]-=50.0f;
            sh3_copy_quad(&end,&actor->target_position);
            end.v[1]-=50.0f;
            if (enemy_find_detour_eight_way(&hit,motion,&start,&end,config->probe)) {
                sceVu0SubVector(&delta,&end,&motion->position);
                enemy_turn_toward_angle(&yaw,motion->yaw,math_vector_heading(&delta),turn);
                motion->yaw=yaw;
            } else {
                sceVu0SubVector(&delta,&end,&motion->position);
                enemy_turn_toward_angle(&yaw,motion->yaw,math_vector_heading(&delta),turn);
                motion->yaw=yaw;
            }
            if (sh3_distance3(motion->position.v,end.v)<=config->stopDistance)
                enemy_set_action(actor,3);
        }
        break;
    case 2:
        if (!((motion->speed+=increment)<=limit))
            motion->speed=limit;
        sh3_copy_quad(&start,&motion->position);
        start.v[1]-=50.0f;
        sh3_copy_quad(&end,&work->remembered);
        end.v[1]-=50.0f;
        if (enemy_find_detour_eight_way(&hit,motion,&start,&end,config->probe)) {
            sh3_vec_direction(&motion->position,&hit,&delta);
            enemy_turn_toward_angle(&yaw,motion->yaw,math_vector_heading(&delta),turn);
            motion->yaw=yaw;
        }
        if (sh3_distance3(motion->position.v,work->remembered.v)<=config->stopDistance)
            enemy_set_action(actor,0x2b);
        break;
    }
    motion->move_angle=motion->yaw;
    hpb_apply_velocity((char *)actor);
    hpb_has_behaviour_flag_1((Obj *)actor,config);
    if (!(work->action_timer<=config->duration))
        enemy_set_action(actor,0x2b);
    hpb_update_height(actor,config);
    hpb_update_collision((Actor *)actor);
}

const void *hpb_get_parameters(void)
{
    unsigned mode = (unsigned char)game_data_get_action_level();
    switch (mode) {
    case 0: case 1: return hpb_low_action_level_params;
    case 4: return hpb_action_level_four_params;
    case 2: return hpb_action_level_two_params;
    case 3: default: return hpb_action_level_three_params;
    }
}

void hpb_init(Controller *ctrl)
{
    const Parameters *params = hpb_get_parameters();
    State *s = &ctrl->data;
    float sign = 1.0f;
    float health;
    if (rand() % 2) sign = -1.0f;
    enemy_set_update_callback(ctrl, hpb_update);
    enemy_set_action(ctrl, 0);
    health = sign * 150.0f * math_random_float();
    health = (float)params->health + health;
    ctrl->character->max_health = health;
    ctrl->character->health = health;
    ctrl->pending = 0;
    character_set_update_callback(ctrl->character, hpb_update_initial_animation);
    hpb_clear_alert((unsigned char *)ctrl);
    s->width_scale = 1.0f;
    s->height_scale = 1.0f;
    s->body_height = s->height_scale * 600.0f;
    s->body_radius = params->animationRate * s->width_scale;
    s->update_count = 0;
}

/* Depths are defined for the attachment IDs supplied by the original callers. */
void hpb_get_attack_ray(Vector *out, Vector *direction, const Motion *motion, int attachment)
{
    Vector origin, endpoint, delta;
    Matrix world, basis;
    Vector offset = hpb_attack_ray_end_offset;
    int i, depth, secondDepth;
    Node *second, *first;
    int usesSecond = 0;

    sceVu0CopyMatrix(&world, &motion->world_matrix);
    first = motion->first_joint;
    second = motion->first_joint;
    switch (attachment) {
    case 0x6f:
    case 0x71:
        hpb_attack_ray_axis.v[0] = 1.0f;
        depth = 20;
        break;
    case 0x70:
    case 0x73:
        hpb_attack_ray_axis.v[0] = 1.0f;
        depth = 23;
        break;
    case 0x72:
        depth = 20;
        secondDepth = 23;
        usesSecond = 1;
        break;
    }

    for (i = 0; i < depth; ++i)
        first = first->next;

    sceVu0CopyMatrix(&basis, &first->basis);
    sceVu0ApplyMatrix(&origin, &world, &first->basis.row[3]);
    if (usesSecond) {
        for (i = 0; i < secondDepth; ++i)
            second = second->next;
        sceVu0ApplyMatrix(&endpoint, &world, &second->basis.row[3]);
    } else {
        sceVu0ApplyMatrix(&endpoint, &basis, &hpb_attack_ray_axis);
        endpoint.v[0] += first->basis.row[3].v[0];
        endpoint.v[1] += first->basis.row[3].v[1];
        endpoint.v[2] += first->basis.row[3].v[2];
        endpoint.v[3] = first->basis.row[3].v[3];
        sceVu0AddVector(&endpoint, &endpoint, &offset);
        sceVu0ApplyMatrix(&endpoint, &world, &endpoint);
    }
    sh3_copy_quad(out, &origin);
    sh3_vec_direction(&origin, &endpoint, &delta);
    sh3_vu_normalize3(direction, &delta);
}

static int hpb_check_hit_reaction(Controller_2c3f50 *ctrl, const Parameters2 *params)
{
    State_2c3f50 *s = &ctrl->stateData;
    int result = 0;
    if (!(ctrl->stateData.behaviour_flags & 0x80) && ctrl->state != 1 && ctrl->state != 2 &&
        (ctrl->character->health <= 0.0f ||
         !(s->knockdown_damage < params->stagger) ||
         !(s->stagger_damage < params->force))) {
        s->stagger_damage = 0.0f;
        result = 1;
    }
    s->behaviour_flags &= ~0x80;
    return result;
}

static int hpb_check_shotgun_reaction(Controller_2c3f50 *ctrl, const Parameters2 *params)
{
    State_2c3f50 *s = &ctrl->stateData;
    int result = 0;
    if (!(ctrl->stateData.behaviour_flags & 0x80) &&
        (ctrl->character->health <= 0.0f ||
         !(s->knockdown_damage < params->stagger) ||
         !(s->stagger_damage < params->force))) {
        s->stagger_damage = 0.0f;
        result = 1;
    }
    s->behaviour_flags &= ~0x80;
    return result;
}

static int hpb_check_knockdown(Controller_2c4070 *ctrl, const Parameters2 *params)
{
    State_2c4070 *state = &ctrl->stateData;
    int result = 0;
    if (ctrl->character->health <= 0.0f || !(state->knockdown_damage < params->stagger)) {
        state->knockdown_damage = 0.0f;
        result = 1;
        state->stagger_damage = 0.0f;
    }
    return result;
}

void hpb_apply_pending_action(Controller_2c40c0 *ctrl, const void *unused2)
{
    State_2c40c0 *s = &ctrl->data;
    unsigned flags = ctrl->data.behaviour_flags;
    if (flags & 4) {
        s->behaviour_flags = flags & ~4u;
        if (ctrl->action_step != 14) enemy_set_action(ctrl, 14);
        s->flinch_speed_offset = 0;
    } else if (flags & 2) {
        s->behaviour_flags = flags & ~2u;
        s->behaviour_flags |= 0x10;
        enemy_set_action(ctrl, 42);
        s->flinch_speed_offset = 0;
    }
}

void hpb_choose_action_after_attack(Controller_2c40c0 *ctrl, const Input *p)
{
    State_2c40c0 *s = &ctrl->data;
    unsigned flags = ctrl->data.behaviour_flags;
    if (flags & 0x20) {
        s->behaviour_flags = flags & ~0x20u;
        enemy_set_action(ctrl, 25);
    } else {
        if (s->seconds_since_attack < p->timerLimit) {
            ++s->quick_attack_count;
        } else {
            s->quick_attack_count = 0;
        }
        if (s->quick_attack_count >= p->limit) {
            s->quick_attack_count = 0;
            s->behaviour_flags |= 0x10;
            enemy_set_action(ctrl, 42);
            s->seconds_since_attack = 0;
        } else {
            s->behaviour_flags |= 0x40;
            enemy_set_action(ctrl, 7);
            s->seconds_since_attack = 0;
        }
    }
}

void hpb_update_initial_animation(Entity *object)
{
    switch (object->update_step) {
    case 0:
        character_start_animation(object, 0, 0, hpb_initial_animation_clip, character_get_animation_data(object));
        ++object->update_step;
        break;
    case 1:
        break;
    }
}

void hpb_update(Controller *ctrl)
{
    const Parameters2 *params = hpb_get_parameters();
    State *s = &ctrl->data;
    int mode;
    game_data_add_time(2);
    enemy_save_previous_transform(ctrl->character);
    hpb_handle_damage((Controller_2c4590 *)ctrl, params);
    ++s->update_count;
    if (s->update_count > 600) hpb_check_drop((Actor_2c61a0 *)ctrl);
    character_set_scale_by_id(ctrl->character->kind, ctrl->character->id, s->width_scale, s->height_scale, s->width_scale);
    hpb_action_handlers[ctrl->action](ctrl, params);
    hpb_update_center_point(ctrl->character, params->amount * params->factor);
    pad_get_mode(1, &mode);
    if (mode == 12) {
        char buffer[140];
        sprintf(buffer, hpb_debug_mode_title_text);
        if (hpb_debug_is_button_on(0x20)) { hpb_debug_toggle_is_on = hpb_debug_toggle_is_on ? 0 : 1; }
        if (hpb_debug_is_button_on(0x200)) {
            s->width_scale += 0.01f;
            s->height_scale += 0.01f;
        }
        if (hpb_debug_is_button_on(0x400)) {
            s->width_scale -= 0.01f;
            s->height_scale -= 0.01f;
        }
        s->body_height = s->height_scale * 600.0f;
        s->body_radius = s->width_scale * 250.0f;
    }
    hpb_update_loop_sound((Obj_2cd710 *)ctrl);
}

void hpb_update_alert(Controller_2c40c0 *ctrl)
{
    State_2c40c0 *s = &ctrl->data;
    if (ctrl->alert_level == 2) {
        float dt = frame_get_seconds();
        s->elapsed += dt;
        if (!(s->elapsed < 20.0f)) hpb_lower_alert((struct S *)ctrl);
    } else if (ctrl->alert_level == 1) {
        float dt = frame_get_seconds();
        s->elapsed += dt;
        if (!(s->elapsed < 20.0f)) hpb_clear_alert((unsigned char *)ctrl);
    }
}

/* Field types and callback signatures are inferred from register use. */

void hpb_clear_alert(unsigned char * object0)
{
    *(short *)(object0 + 0x15e) = 0;
    *(int *)(object0 + 0x68) = 0;
}

void hpb_set_alert_noticed(Obj_2c4540 *p) {
    Sub_2c4540 *s = &p->sub;
    switch (p->alert_level) {
    case 2:
        break;
    default:
        p->alert_level = 1;
        s->f18 = 0;
        break;
    }
}

 void hpb_lower_alert(struct S *p) { p->alert_level = 1; p->x = 0; }

static inline int query_side(Vector *hit, Motion_2c7c30 *motion, const Vector *start, const Vector *end,
                             float narrow, float sweep, float wide)
{
    return enemy_find_detour_by_angle((Vector *)hit, (Motion_2c73e0 *)motion, (const Vector *)start, (const Vector *)end, wide, narrow, sweep);
}

static inline int query_goal(float reach, float wide, Vector *hit, Motion_2c7c30 *motion,
                             const Vector *start, const Vector *end, float narrow)
{
    return enemy_find_detour_by_angle((Vector *)hit, (Motion_2c73e0 *)motion, (const Vector *)start, (const Vector *)end, wide, narrow, reach);
}

/* SH3_RODATA 0x003c7780 */
void hpb_action_stance2_retreat(Actor_2c7c30 *actor, const Config_2c7c30 *config)
{
    extern void enemy_set_action(Actor_2c7c30 *, int);
    extern void hpb_update_height(Actor_2c7c30 *, const Config_2c7c30 *);
    Vector difference, hit, start, end;
    float yaw;
    float topSpeed, maxTurn, lowSpeed, searchTurn, acceleration, deceleration;
    Navigation *nav = &actor->navigation;
    Motion_2c7c30 *motion;

    hpb_update_alert((Controller_2c40c0 *)actor);
    motion = actor->character;
    topSpeed = config->topSpeed * frame_get_seconds();
    maxTurn = config->maxTurn * frame_get_seconds();
    lowSpeed = config->lowSpeed * frame_get_seconds();
    searchTurn = config->searchTurn * frame_get_seconds();
    acceleration = config->acceleration * frame_get_seconds();
    acceleration *= frame_get_seconds();
    deceleration = 1000.0f * frame_get_seconds();
    deceleration *= frame_get_seconds();
    nav->phase_timer += frame_get_seconds();
    nav->action_timer += frame_get_seconds();

    switch (actor->action_step) {
    case 0:
        if (nav->current_animation != 0x14c9) {
            hpb_play_animation((char *)actor, 0x14c9, 1);
            nav->current_animation = 0x14c9;
        }
        enemy_set_state((void *)actor, 4);
        enemy_set_flags((void *)motion, 0x8000);
        hpb_stop_loop_sound((char *)actor);
        hpb_start_loop_sound_stance2((S_2cd570 *)actor);
        nav->phase_timer = 0.0f;
        actor->action_step = 1;
        /* Fall through. */
    case 1:
        nav->action_timer = 0.0f;
        nav->target_yaw = math_wrap_angle(3.1415927f + motion->yaw);
        actor->action_step = 2;
        break;
    case 2:
        if ((motion->speed -= deceleration) < lowSpeed)
            motion->speed = lowSpeed;
        if (enemy_turn_toward_angle(&yaw, motion->yaw, nav->target_yaw, searchTurn))
            actor->action_step = 3;
        motion->yaw = yaw;
        break;
    case 3:
        if (!((motion->speed += acceleration) <= topSpeed))
            motion->speed = topSpeed;
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 50.0f;

        if (!((nav->action_timer += frame_get_seconds()) < 5.0f)) {
            float side;
            if ((math_random_int() >> 10) & 1) {
                side = 1.5707964f + motion->yaw;
                if (!(side <= 3.1415927f))
                    side -= 6.2831855f;
            } else {
                side = motion->yaw - 1.5707964f;
                if (side <= -3.1415927f)
                    side += 6.2831855f;
            }
            math_heading_to_scaled_vector((Vector *)&end, side, 2000.0f);
            sh3_vu_add4(&end, &start, &end);
            if (query_side(&hit, motion, &start, &end, 0.15707964f, 2000.0f, 0.31415927f)) {
                sh3_copy_quad(&end, &hit);
                enemy_offset_target_from_walls((Vector *)&hit, (Motion_2c73e0 *)motion, (const Vector *)&start, (const Vector *)&end, nav->body_radius);
                sh3_vec_direction(&start, &hit, &difference);
                nav->target_yaw = yaw = math_vector_heading((const void *)&difference);
                if (!enemy_turn_toward_angle(&yaw, motion->yaw, yaw, searchTurn))
                    actor->action_step = 4;
                motion->yaw = yaw;
            }
            nav->action_timer = 0.0f;
        } else {
            math_heading_to_scaled_vector((Vector *)&end, motion->yaw, 2000.0f);
            sh3_vu_add4(&end, &start, &end);
            switch (enemy_find_detour_along_wall((Vector *)&hit, (Motion_2c73e0 *)motion, (const Vector *)&start, (const Vector *)&end, 500.0f, 1500.0f)) {
            case 0:
                nav->action_timer = 0.0f;
                nav->target_yaw = math_wrap_angle(motion->yaw + 3.1415927f * (0.9f + 0.2f * math_random_float()));
                enemy_turn_toward_angle(&yaw, motion->yaw, nav->target_yaw, maxTurn);
                motion->yaw = yaw;
                actor->action_step = 4;
                break;
            case 1:
                sh3_copy_quad(&actor->target_position, &hit);
                actor->target_position.v[1] = motion->position.v[1];
                actor->action_step = 5;
                break;
            case 2:
                sh3_vec_direction(&start, &hit, &difference);
                nav->target_yaw = yaw = math_vector_heading((const void *)&difference);
                enemy_turn_toward_angle(&yaw, motion->yaw, yaw, maxTurn);
                motion->yaw = yaw;
                break;
            }
        }
        break;
    case 4:
        if ((motion->speed -= deceleration) < lowSpeed)
            motion->speed = lowSpeed;
        if (enemy_turn_toward_angle(&yaw, motion->yaw, nav->target_yaw, searchTurn))
            actor->action_step = 3;
        motion->yaw = yaw;
        break;
    case 5: {
        float reach;
        if (!((motion->speed += acceleration) <= topSpeed))
            motion->speed = topSpeed;
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 50.0f;
        sh3_copy_quad(&end, &actor->target_position);
        end.v[1] -= 50.0f;
        switch (query_goal(reach = 2000.0f, 0.31415927f, &hit, motion, &start, &end, 0.15707964f)) {
        case 0:
            nav->action_timer = 0.0f;
            nav->target_yaw = math_wrap_angle(motion->yaw + 3.1415927f * (0.9f + 0.2f * math_random_float()));
            enemy_turn_toward_angle(&yaw, motion->yaw, nav->target_yaw, maxTurn);
            motion->yaw = yaw;
            actor->action_step = 4;
            break;
        case 1:
            sh3_vec_direction(&start, &hit, &difference);
            enemy_turn_toward_angle(&yaw, motion->yaw, math_vector_heading((const void *)&difference), maxTurn);
            motion->yaw = yaw;
            break;
        case 2:
            sh3_vec_direction(&start, &hit, &difference);
            nav->target_yaw = math_vector_heading((const void *)&difference);
            enemy_turn_toward_angle(&yaw, motion->yaw, nav->target_yaw, maxTurn);
            motion->yaw = yaw;
            if (sh3_distance3(motion->position.v, actor->target_position.v) <= config->arrivalRange)
                actor->action_step = 3;
            break;
        }
        break;
    }
    }

    motion->move_angle = motion->yaw;
    hpb_apply_velocity((char *)actor);
    if (!(nav->action_timer <= config->scanDelay)) {
        unsigned short phase = actor->action_step;
        if (phase != 0 && phase != 1 && phase != 2 &&
            enemy_can_see_player_past_open_walls((void *)motion, (const void *)&motion->position, motion->yaw, config->scanAngle, config->scanRange))
            actor->action_step = 1;
    }
    {
        float timeout = config->scanDelay + config->extraDelay;
        if (!(nav->action_timer <= timeout) || !(nav->phase_timer <= 2.0f * timeout)) {
            if (rand() % 2)
                enemy_set_action(actor, 0x2b);
            else
                enemy_set_action(actor, 6);
        }
    }
    hpb_update_height(actor, config);
    hpb_update_collision((Actor *)actor);
}

 static void hpb_set_alert_hurt(struct S *p) { p->alert_level = 2; p->x = 0; }

/* SH3_RODATA 0x003c7620 */
/* SH3_RODATA 0x003c7650 */
/* SH3_RODATA 0x003c7680 */
/* SH3_RODATA 0x003c76a0 */
/* SH3_RODATA 0x003c76d0 */
/* SH3_RODATA 0x003c7710 */
/* SH3_RODATA 0x003c7750 */
static inline void takeDamage(Damage *hit)
{
    hit->health-=hit->amount;
}
static inline void emit(Controller_2c4590 *ctrl,Character *actor,State_2c4590 *s,int id)
{
    if(s->hurt_sound_timer>0.5f){
        hpb_stop_loop_sound((char *)ctrl);
        hpb_play_sound(id, 1.0f, &actor->position);
        s->hurt_sound_timer=0;
    }
}
static inline void decay(State_2c4590 *s)
{
    float time=frame_get_seconds();
    if(s->knockdown_damage>time) s->knockdown_damage-=time;
    else s->knockdown_damage=0;
}
void hpb_handle_damage(Controller_2c4590 *ctrl,const Parameters2 *params)
{
    extern void hpb_apply_pending_action(Controller_2c4590 *,const Parameters2 *);
    State_2c4590 *s=&ctrl->stateData;
    Character *actor=ctrl->character;
    Damage *hit=&actor->damage;
    int type;
    int active=ctrl->stateData.combo_hit_is_counted;
    battle_collect_hits(actor);
    type=battle_attack_get_hit_type(hit->attack);
    switch(type){
    case 0: s->combo_hit_is_counted=0; break;
    case 1: case 3: case 8:
        s->repeat_hit_frame_count=0;
        if(type==s->previous_hit_type) s->repeat_hit_count++;
        else s->repeat_hit_count=0;
        break;
    case 2: case 4: case 5: case 6: case 7: default:
        if(player_get_weapon()!=9 && !s->combo_hit_is_counted){
            s->combo_timer=0;
            s->combo_hit_count++;
            s->combo_hit_is_counted=1;
        }
        break;
    }
    if(s->behaviour_flags&0x100){
        if(s->combo_reset_timer>params->cooldown){
            s->behaviour_flags&=~0x100;
            s->combo_reset_timer=0;
            s->repeat_hit_count=0;
            s->repeat_hit_frame_count=0;
            s->combo_hit_count=0;
            s->combo_timer=0;
        }
        s->combo_reset_timer+=frame_get_seconds();
    }
    s->seconds_since_attack+=frame_get_seconds();
    s->hurt_sound_timer+=frame_get_seconds();
    if(s->repeat_hit_count){
        unsigned limit=0;
        if(s->repeat_hit_frame_count>params->frames){
            s->repeat_hit_count=0;
            s->repeat_hit_frame_count=0;
        }else s->repeat_hit_frame_count++;
        switch(type){
        case 1: limit=params->limit1; break;
        case 3: limit=params->limit3; break;
        case 8: limit=params->limit8; break;
        }
        if(type && s->repeat_hit_count>=limit){
            switch(ctrl->stateData.state){
            case 2: case 8: break;
            case 0: case 1: case 3: default: s->behaviour_flags|=2; break;
            }
            s->repeat_hit_count=0;
            s->repeat_hit_frame_count=0;
        }
    }
    if(s->combo_hit_count){
        if(s->combo_timer>=params->interval){
            s->combo_hit_count=0;
            s->combo_timer=0;
        }else s->combo_timer+=frame_get_seconds();
        if(s->combo_hit_count>=params->strikes){
            switch(ctrl->stateData.state){
            case 4: case 5: case 6: case 7: case 9: case 10: case 11: case 12:
                s->behaviour_flags|=0x100;
                break;
            case 0: case 1: case 2: case 3: default:
                s->behaviour_flags|=4;
                break;
            case 8: break;
            }
            s->combo_hit_count=0;
            s->combo_timer=0;
        }
    }
    switch(ctrl->stateData.state){
    case 0:
        decay(s);
    case 1: case 2: case 3:
        switch(type){
        case 1: {
            hpb_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            s->knockdown_damage+=hit->force;
            s->stagger_damage+=hit->force;
            if(hpb_check_hit_reaction((Controller_2c3f50 *)ctrl,params)){
                float angle=math_wrap_angle(math_vector_heading(&hit->direction)-actor->rotation.v[1]);
                if(cosf(angle)<=0.0f) enemy_set_action(ctrl,28);
                else enemy_set_action(ctrl,29);
            }else hpb_apply_pending_action(ctrl,params);
            enemy_set_state(ctrl,1);
            hpb_set_alert_hurt((struct S *)ctrl);
            emit(ctrl,actor,s,0x42c3);
            s->flinch_speed_offset=0; s->get_up_speed_offset=0;
            player_get_position(&ctrl->target_position);
            if(hit->attack==37) effect_request_hit_impact(hit,&hit->direction,0);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        }
        case 2: {
            hpb_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            s->knockdown_damage+=hit->force;
            s->stagger_damage+=hit->force;
            if(hpb_check_hit_reaction((Controller_2c3f50 *)ctrl,params)){
                float angle=math_wrap_angle(math_vector_heading(&hit->direction)-actor->rotation.v[1]);
                if(cosf(angle)<=0.0f) enemy_set_action(ctrl,28);
                else enemy_set_action(ctrl,29);
            }else hpb_apply_pending_action(ctrl,params);
            enemy_set_state(ctrl,2);
            hpb_set_alert_hurt((struct S *)ctrl);
            if(!active) emit(ctrl,actor,s,0x42c3);
            s->flinch_speed_offset=0; s->get_up_speed_offset=0;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        }
        case 3: {
            hpb_clear_shared_flag_6(ctrl);
            hit->health-=0.66f*hit->amount;
            s->knockdown_damage+=hit->force;
            s->stagger_damage+=hit->force;
            if(hpb_check_shotgun_reaction((Controller_2c3f50 *)ctrl,params)){
                float angle=math_wrap_angle(math_vector_heading(&hit->direction)-actor->rotation.v[1]);
                if(cosf(angle)<=0.0f){
                    if(actor->damage.health<=0.0f || s->knockdown_damage>=params->stagger) enemy_set_action(ctrl,39);
                    else enemy_set_action(ctrl,30);
                }else{
                    if(actor->damage.health<=0.0f || s->knockdown_damage>=params->stagger) enemy_set_action(ctrl,40);
                    else enemy_set_action(ctrl,31);
                }
                s->flinch_speed_offset=0;
            }else hpb_apply_pending_action(ctrl,params);
            emit(ctrl,actor,s,0x42c3);
            enemy_set_state(ctrl,1);
            hpb_set_alert_hurt((struct S *)ctrl);
            s->get_up_speed_offset=0; s->flinch_speed_offset=0;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        }
        case 4: {
            hpb_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            s->knockdown_damage+=hit->force;
            s->stagger_damage+=hit->force;
            if(hpb_check_hit_reaction((Controller_2c3f50 *)ctrl,params)){
                float angle=math_wrap_angle(math_vector_heading(&hit->direction)-actor->rotation.v[1]);
                if(angle>=0.0f) enemy_set_action(ctrl,32);
                else enemy_set_action(ctrl,33);
            }else hpb_apply_pending_action(ctrl,params);
            enemy_set_state(ctrl,1);
            hpb_set_alert_hurt((struct S *)ctrl);
            emit(ctrl,actor,s,0x42c3);
            s->get_up_speed_offset=0; s->flinch_speed_offset=0;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        }
        case 5: {
            hpb_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            s->knockdown_damage+=hit->force;
            s->stagger_damage+=0.2f*hit->force;
            if(hpb_check_hit_reaction((Controller_2c3f50 *)ctrl,params)){
                float angle=math_wrap_angle(math_vector_heading(&hit->direction)-actor->rotation.v[1]);
                if(angle>=0.0f) enemy_set_action(ctrl,32);
                else enemy_set_action(ctrl,33);
            }else hpb_apply_pending_action(ctrl,params);
            enemy_set_state(ctrl,2);
            hpb_set_alert_hurt((struct S *)ctrl);
            if(!active) emit(ctrl,actor,s,0x42c3);
            s->get_up_speed_offset=0; s->flinch_speed_offset=0;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        }
        case 6: {
            hpb_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            s->knockdown_damage+=hit->force;
            s->stagger_damage+=hit->force;
            if(hpb_check_hit_reaction((Controller_2c3f50 *)ctrl,params)){
                enemy_set_action(ctrl,34);
            }else hpb_apply_pending_action(ctrl,params);
            enemy_set_state(ctrl,1);
            hpb_set_alert_hurt((struct S *)ctrl);
            if(hit->attack==36){s->get_up_speed_offset=0; s->flinch_speed_offset=0;}
            else{s->get_up_speed_offset=0; s->flinch_speed_offset=0;}
            emit(ctrl,actor,s,0x42c3);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        }
        case 7: {
            hpb_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            s->knockdown_damage+=hit->force;
            s->stagger_damage+=0.2f*hit->force;
            if(hpb_check_hit_reaction((Controller_2c3f50 *)ctrl,params)){
                enemy_set_action(ctrl,34);
            }else hpb_apply_pending_action(ctrl,params);
            enemy_set_state(ctrl,2);
            hpb_set_alert_hurt((struct S *)ctrl);
            if(!active) emit(ctrl,actor,s,0x42c3);
            s->get_up_speed_offset=0; s->flinch_speed_offset=0;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        }
        case 8: {
            hpb_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            s->knockdown_damage+=hit->force;
            s->stagger_damage+=hit->force;
            {
                float angle;
                hpb_check_hit_reaction((Controller_2c3f50 *)ctrl,params);
                angle=math_wrap_angle(math_vector_heading(&hit->direction)-actor->rotation.v[1]);
                if(hpb_check_knockdown((Controller_2c4070 *)ctrl,params)){
                    hpb_apply_pending_action(ctrl,params);
                    enemy_set_action(ctrl,38);
                }else{
                    if(ctrl->stateData.state!=3){
                        if(cosf(angle)<=0.0f) enemy_set_action(ctrl,35);
                        else enemy_set_action(ctrl,36);
                    }
                    hpb_apply_pending_action(ctrl,params);
                }
            }
            hpb_set_alert_hurt((struct S *)ctrl);
            s->get_up_speed_offset=0;
            emit(ctrl,actor,s,0x42c3);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            s->rapid_hit_count++;
            break;
        }
        }
        break;
    case 4:
        decay(s);
    case 5: case 6:
        switch(type){
        case 0: case 1: case 2: case 3: break;
        case 4: {
            hpb_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            s->knockdown_damage+=hit->force;
            s->stagger_damage+=hit->force;
            if(hpb_check_hit_reaction((Controller_2c3f50 *)ctrl,params)) enemy_set_action(ctrl,37);
            enemy_set_state(ctrl,5);
            hpb_set_alert_hurt((struct S *)ctrl);
            s->get_up_speed_offset=0; s->flinch_speed_offset=0;
            emit(ctrl,actor,s,0x42c9);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        }
        case 5: {
            hpb_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            s->knockdown_damage+=hit->force;
            s->stagger_damage+=hit->force;
            if(hpb_check_hit_reaction((Controller_2c3f50 *)ctrl,params)) enemy_set_action(ctrl,37);
            enemy_set_state(ctrl,6);
            hpb_set_alert_hurt((struct S *)ctrl);
            if(!active) emit(ctrl,actor,s,0x42c9);
            s->get_up_speed_offset=0; s->flinch_speed_offset=0;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        }
        case 6: {
            hpb_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            s->knockdown_damage+=hit->force;
            s->stagger_damage+=hit->force;
            if(hpb_check_hit_reaction((Controller_2c3f50 *)ctrl,params)) enemy_set_action(ctrl,37);
            enemy_set_state(ctrl,5);
            hpb_set_alert_hurt((struct S *)ctrl);
            emit(ctrl,actor,s,0x42c9);
            if(hit->attack==36){s->get_up_speed_offset=0; s->flinch_speed_offset=0;}
            else{s->get_up_speed_offset=0; s->flinch_speed_offset=0;}
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        }
        case 7: {
            hpb_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            s->knockdown_damage+=hit->force;
            s->stagger_damage+=hit->force;
            if(hpb_check_hit_reaction((Controller_2c3f50 *)ctrl,params)) enemy_set_action(ctrl,37);
            enemy_set_state(ctrl,6);
            hpb_set_alert_hurt((struct S *)ctrl);
            if(!active) emit(ctrl,actor,s,0x42c9);
            s->get_up_speed_offset=0; s->flinch_speed_offset=0;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        }
        }
        break;
    case 9:
        switch(type){
        case 1: case 2: case 3: case 4: case 6:
            s->phase_timer*=1.5f;
            hpb_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            enemy_set_action(ctrl,48);
            emit(ctrl,actor,s,0x42c9);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 9:
            s->phase_timer=params->speed;
            hpb_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            enemy_set_action(ctrl,48);
            emit(ctrl,actor,s,0x42c9);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 5: case 7:
            hpb_clear_shared_flag_6(ctrl);
            s->phase_timer*=1.5f;
            takeDamage(hit);
            enemy_set_action(ctrl,48);
            emit(ctrl,actor,s,0x42c9);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 8:
            hpb_clear_shared_flag_6(ctrl);
            s->phase_timer*=1.2f;
            takeDamage(hit);
            s->rapid_hit_count++;
            emit(ctrl,actor,s,0x42c9);
            if(s->rapid_hit_count>=3){
                s->rapid_hit_count=0;
                enemy_set_action(ctrl,48);
                enemy_set_state(ctrl,10);
                hpb_set_alert_hurt((struct S *)ctrl);
                s->get_up_speed_offset=0;
                player_get_position(&ctrl->target_position);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            break;
        }
        break;
    case 10:
        if(hit->attack==6 || hit->attack==48){
            hpb_clear_shared_flag_6(ctrl);
            s->phase_timer*=1.2f;
            takeDamage(hit);
            s->rapid_hit_count++;
            emit(ctrl,actor,s,0x42c9);
            if(s->rapid_hit_count>=3){
                s->rapid_hit_count=0;
                enemy_set_action(ctrl,50);
                hpb_set_alert_hurt((struct S *)ctrl);
                s->get_up_speed_offset=0;
                player_get_position(&ctrl->target_position);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
        }
        break;
    case 11:
        switch(type){
        case 1: case 2: case 3: case 4: case 6:
            s->phase_timer*=1.5f;
            hpb_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            enemy_set_action(ctrl,49);
            emit(ctrl,actor,s,0x42c9);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 9:
            s->phase_timer=params->speed;
            hpb_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            enemy_set_action(ctrl,49);
            emit(ctrl,actor,s,0x42c9);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 5: case 7:
            hpb_clear_shared_flag_6(ctrl);
            s->phase_timer*=1.5f;
            takeDamage(hit);
            enemy_set_action(ctrl,49);
            emit(ctrl,actor,s,0x42c9);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
            break;
        case 8:
            hpb_clear_shared_flag_6(ctrl);
            s->phase_timer*=1.2f;
            takeDamage(hit);
            s->rapid_hit_count++;
            emit(ctrl,actor,s,0x42c9);
            if(s->rapid_hit_count>=3){
                s->rapid_hit_count=0;
                enemy_set_action(ctrl,49);
                enemy_set_state(ctrl,12);
                hpb_set_alert_hurt((struct S *)ctrl);
                s->get_up_speed_offset=0;
                player_get_position(&ctrl->target_position);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
            break;
        }
        break;
    case 12:
        if(hit->attack==6 || hit->attack==48){
            hpb_clear_shared_flag_6(ctrl);
            s->phase_timer*=1.2f;
            takeDamage(hit);
            s->rapid_hit_count++;
            emit(ctrl,actor,s,0x42c9);
            if(s->rapid_hit_count>=3){
                s->rapid_hit_count=0;
                enemy_set_action(ctrl,51);
                hpb_set_alert_hurt((struct S *)ctrl);
                s->get_up_speed_offset=0;
                player_get_position(&ctrl->target_position);
                effect_request_blood_hit(hit,&hit->direction,actor,0);
            }
        }
        break;
    case 15:
        if(type){
            hpb_clear_shared_flag_6(ctrl);
            effect_request_blood_hit(hit,&hit->direction,actor,0);
        }
        break;
    case 8: hpb_clear_shared_flag_6(ctrl); break;
    }
    if(type){
        s->previous_hit_type=type;
        s->last_hit_type=hit->attack;
    }
    enemy_clear_hit_result(hit);
    hit->status=0;
}

 void hpb_clear_shared_flag_6(void *x) { enemy_clear_shared_flag_6(x); }

/* Position of the node a fixed number of links below the root. */
static inline void nodePosition(Vector *out, Animation *animation, int index)
{
    Node_2c5f20 *node = animation->root;
    int i;

    for (i = 0; i < index; ++i)
        node = node->next;
    sh3_copy_quad(out, &node->position);
}
void hpb_update_height(Object_2c5f20 *object, const void *unused2)
{
    Vector *bounds = &object->bounds;
    Vector position;

    nodePosition(&position, object->character, 22);
    bounds->v[3] = 100.0f - position.v[1];
}

void hpb_update_center_point(Entity *state, float offset)
{
    sh3_copy_quad(&state->body_center, &state->position);
    state->body_center.y -= offset;
}

void hpb_update_collision(Actor *actor)
{
    Shape first, second;
    Matrix rotation;
    Vector offset;
    ShapeConfig *config = &actor->config;
    int secondEnabled = 1;

    sh3_vu_identity4(&rotation);
    math_matrix_rotate_y(&rotation, &rotation, actor->character->rotation.v[1]);
    second.kind = first.kind = secondEnabled;
    second.flags = first.flags = 3;
    second.type = first.type = 2;
    second.group = first.group = 0x1000;

    if (config->behaviour_flags & 0x10)
        secondEnabled = 0;
    if (config->behaviour_flags & 0x100)
        secondEnabled = 0;

    switch (actor->action) {
    case 0x34:
        secondEnabled = 0;
        break;
    case 3:
    case 6:
    case 8:
        break;
    }
    offset.v[0] = 0.0f;
    offset.v[2] = -100.0f * config->width_scale;
    offset.v[1] = 0.0f;
    offset.v[3] = 1.0f;
    sceVu0ApplyMatrix(&offset, &rotation, &offset);
    sceVu0AddVector(&first.start, &offset, &actor->character->position);
    first.end.v[1] = first.start.v[1] - config->body_height;
    first.end.v[3] = config->body_radius;
    sceVu0AddVector(&second.start, &offset, &actor->character->position);
    second.end.v[1] = second.start.v[1] - config->body_height;
    if (secondEnabled)
        second.end.v[3] = config->body_radius;
    else
        second.end.v[3] = 0.0f;
    collision_add_body(&first, &second, actor->character, hpb_body_callback, 0);
}

void hpb_body_callback(void) {}

static inline void applyContact(const Vector *contact, const float *height, Actor_2c61a0 *actor)
{
    actor->character->position.v[1] = *height;
    sh3_copy_quad(&actor->character->ground_normal, contact);
    actor->character->ground_height = *height;
}
/* Mode 0x35 bypasses the trace. Its caller contract for the contact data
 * still needs confirmation. */
void hpb_check_drop(Actor_2c61a0 *actor)
{
    State_2c61a0 *state = &actor->state;
    Vector start, end, delta;
    Hit hit;

    if (actor->action != 0x35) {
        sh3_copy_quad(&start, &actor->character->position);
        sh3_copy_quad(&end, &actor->character->position);
        start.v[1] -= 100.0f;
        end.v[1] += 5500.0f;
        collision_ray_test(&hit, 0, &start, &end, 0x108);
        if (!(hit.point.v[1] - actor->character->position.v[1] <= 150.0f)) {
            hpb_play_animation((char *)actor, 0x14db, 1);
            character_set_animation_speed(actor->character, 0x2000);
            state->fall_speed = 0.0f;
            sh3_vu_sub4(&delta, &actor->character->position, &actor->character->previous_position);
            sh3_spatial_normalize3(&delta, &actor->fall_direction);
            enemy_set_action(actor, 0x35);
            enemy_set_state(actor, 1);
            return;
        }
    }
    applyContact(&hit.normal, &hit.point.v[1], actor);
}

 void hpb_action_start(void *a) {
     enemy_set_action(a,0x5); }

void hpb_action_wait_then_wander(Actor_2c6320 *actor, Context *context)
{
    extern void hpb_update_height(Actor_2c6320 *, Context *);
    Timeline *timeline = &actor->phase_timer;
    Animation_2c6320 *animation = actor->character;

    switch (actor->action_step) {
    case 0:
        timeline->elapsed = 0.0f;
        hpb_play_animation((char *)actor, 0x14c3, 1);
        enemy_set_state(actor, 0);
        enemy_set_flags(animation, 0x8000);
        ++actor->action_step;
        break;
    case 1:
        if (!(timeline->elapsed <= 3.0f))
            enemy_set_action(actor, 5);
        break;
    }
    timeline->elapsed += frame_get_seconds();
    hpb_update_height(actor, context);
    hpb_update_collision((Actor *)actor);
}

void hpb_action_counter_wait(Entity2 *p,const float *context)
{
    extern void hpb_update_height(Entity2 *,const float *);
    Frame *frame=&p->frame;
    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,0x14c3,1);
        enemy_set_state(p,0);
        frame->action_timer=0.0f;
        ++p->action_step;
        break;
    case 1:
        if(!(frame->action_timer<=context[0x180/4])) enemy_set_action(p,0x1a);
        frame->action_timer+=frame_get_seconds();
        break;
    }
    hpb_update_height(p,context);
    hpb_update_collision((Actor *)p);
}

static inline float wrap(float a)
{
    if(a>0){
        a=fmodf(a,6.2831855f);
        if(a>3.1415927f) a-=6.2831855f;
    }else{
        a=fmodf(a,-6.2831855f);
        if(a< -3.1415927f) a+=6.2831855f;
    }
    return a;
}
void hpb_action_watch(State_2c64d0 *s,float *cfg)
{
    extern void hpb_update_height(State_2c64d0 *,float *);
    Action_2c64d0 *a=&s->action;
    float *p=s->character;
    switch(s->action_step){
    case 0:
        hpb_play_animation((char *)s,0x14c3,1);
        enemy_set_state(s,0);
        a->action_timer=0;
        s->action_step++;
        break;
    case 1:
        if(a->action_timer>cfg[95]){
            enemy_set_action(s,5);
        }else{
            float distance,range,front,left,right,side,arc;
            front=wrap(p[13]);
            distance=cfg[66];
            range=cfg[67];
            left=wrap(p[13]+cfg[71]);
            right=wrap(p[13]-cfg[71]);
            side=cfg[69];
            arc=cfg[70];
            if(enemy_can_see_player_unobstructed(p,p+8,front,distance,range)){
                enemy_set_action(s,21);
                break;
            }
            if(enemy_can_see_player_unobstructed(p,p+8,left,side,arc)){
                enemy_set_action(s,23);
                break;
            }
            if(enemy_can_see_player_unobstructed(p,p+8,right,side,arc)){
                enemy_set_action(s,24);
                break;
            }
        }
        a->action_timer+=frame_get_seconds();
        break;
    }
    hpb_update_height(s,cfg);
    hpb_update_collision((Actor *)s);
}

void hpb_action_enter_stance2(Entity3 *p,Context_2c9250 *context)
{
    extern void hpb_update_height(Entity3 *,Context_2c9250 *);
    Frame_2c9250 *f=&p->frame;
    float *a=p->character;
    float base=1000.0f*frame_get_seconds();
    float amount=base*frame_get_seconds();

    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,0x14c8,1);
        enemy_set_state(p,8);
        enemy_clear_flags(a,0x8000);
        f->current_animation=0x14c8;
        ++p->action_step;
        break;
    case 1:
        if(!(character_get_animation_frame(a)<21)){
            hpb_stop_loop_sound((char *)p);
            hpb_play_sound(0x42c5, 1.0f, (a+8));
            ++p->action_step;
        }
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(character_is_animation_finished(a)){
            f->knockdown_damage=0.0f;
            f->stagger_damage=0.0f;
            if(f->behaviour_flags&0x10){
                f->behaviour_flags&=~0x10u;
                enemy_set_action(p,4);
            } else enemy_set_action(p,6);
        }
        break;
    }
    hpb_update_height(p,context);
    hpb_update_collision((Actor *)p);
}

void hpb_action_leave_stance2(Entity3 *p,Context_2c9250 *context)
{
    extern void hpb_update_height(Entity3 *,Context_2c9250 *);
    Frame_2c9250 *f=&p->frame;
    float *a=p->character;
    float amount=1000.0f*frame_get_seconds();
    amount*=frame_get_seconds();

    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,0x14cb,1);
        enemy_set_state(p,0);
        enemy_clear_flags(a,0x8000);
        f->current_animation=0x14cb;
        hpb_stop_loop_sound((char *)p);
        hpb_play_sound(0x42c4, 0.6f, a+8);
        ++p->action_step;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(character_is_animation_finished(a)){
            f->knockdown_damage=0.0f;
            f->stagger_damage=0.0f;
            enemy_set_action(p,5);
        }
        break;
    }
    hpb_update_height(p,context);
    hpb_update_collision((Actor *)p);
}

void hpb_action_stance2_charge(Obj_2c9510 *a0, Arg_2c9510 *a1) {
    extern void hpb_update_height(Obj_2c9510 *, Arg_2c9510 *);
    Sub_2c9510 *s = &a0->s;
    Ent_2c9510 *ent = a0->character;
    float max_spd = a1->fc4 * frame_get_seconds();
    float rot_spd = a1->fc0 * frame_get_seconds();
    float acc = a1->fc8 * frame_get_seconds() * frame_get_seconds();
    switch (a0->action_step) {
    case 0:
        if (s->f10 != 0x14ca) {
            hpb_play_animation((char *)a0, 0x14ca, 1);
            s->f10 = 0x14ca;
        }
        enemy_set_flags(ent, 0x8000);
        player_get_position(&a0->target_position);
        ent->speed = 0.0f;
        a0->action_step++;
    case 1: {
        Vector diff;
        float out;
        sceVu0SubVector(&diff, &a0->target_position, &ent->position);
        if (enemy_turn_toward_angle(&out, ent->f34, math_vector_heading(&diff), rot_spd)) {
            a0->action_step++;
        }
        ent->f34 = out;
        break;
    }
    case 2: {
        acc += 4.0f;
        if (!((ent->speed += acc) <= max_spd))
            ent->speed = max_spd;
        if (sh3_distance3(ent->position.v,a0->target_position.v) <= a1->fd8) {
            enemy_set_action(a0, 0x2b);
        }
        if (!enemy_test_shared_flags(0x9e) &&
            enemy_can_see_player_past_open_walls(ent, &ent->position, ent->f34, a1->fa8, a1->fac)) {
            enemy_set_action(a0, 0x16);
        }
        break;
    }
    }
    ent->move_angle = ent->f34;
    hpb_apply_velocity((char *)a0);
    hpb_update_height(a0, a1);
    hpb_update_collision((Actor *)a0);
}

void hpb_action_none_3(void) {}

void hpb_action_swing_right_1(Object_2c9750 *object, Input *input)
{
    extern void hpb_update_height(Object_2c9750 *object, Input *input);
    State_2c9750 *state = &object->state;
    Character *actor = object->character;
    float scaledTime = 1000.0f * frame_get_seconds();
    float step = scaledTime * frame_get_seconds();
    switch (object->action_step) {
    case 0:
        hpb_play_animation((char *)object, 0x14cc, 1);
        enemy_set_state(object, 0);
        state->action = 0x14cc;
        character_set_animation_speed(actor, input->angle);
        enemy_set_flags(actor, 0x80);
        enemy_clear_flags(actor, 0x8000);
        battle_clear_hit(actor);
        hpb_stop_loop_sound((char *)object);
        hpb_play_sound(0x42c6, 1.0f, actor->position.v);
        ++object->action_step;
        break;
    case 1:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if (character_get_animation_frame(actor) < 23) {
            battle_attack_clear(actor, 0);
            battle_queue_attack(actor, 0, 0x70, 0);
        }
        if (character_is_animation_finished(actor)) {
            hpb_choose_action_after_attack((Controller_2c40c0 *)object, input);
            actor->speed = 0.0f;
        }
        break;
    }
    hpb_update_height(object, input);
    hpb_update_collision((Actor *)object);
}

void hpb_action_swing_left_1(Object_2c9750 *object, Input *input)
{
    extern void hpb_update_height(Object_2c9750 *object, Input *input);
    State_2c9750 *state = &object->state;
    Character *actor = object->character;
    float scaledTime = 1000.0f * frame_get_seconds();
    float step = scaledTime * frame_get_seconds();
    switch (object->action_step) {
    case 0:
        hpb_play_animation((char *)object, 0x14cd, 1);
        enemy_set_state(object, 0);
        state->action = 0x14cd;
        character_set_animation_speed(actor, input->angle_154);
        enemy_set_flags(actor, 0x80);
        enemy_clear_flags(actor, 0x8000);
        battle_clear_hit(actor);
        hpb_stop_loop_sound((char *)object);
        hpb_play_sound(0x42c6, 1.0f, actor->position.v);
        ++object->action_step;
        break;
    case 1:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if (character_get_animation_frame(actor) < 13) {
            battle_attack_clear(actor, 0);
            battle_queue_attack(actor, 0, 0x6f, 0);
        }
        if (character_is_animation_finished(actor)) {
            hpb_choose_action_after_attack((Controller_2c40c0 *)object, input);
            actor->speed = 0.0f;
        }
        break;
    }
    hpb_update_height(object, input);
    hpb_update_collision((Actor *)object);
}

void hpb_action_swing_right_2(Object_2c9750 *object, Input *input)
{
    extern void hpb_update_height(Object_2c9750 *object, Input *input);
    State_2c9750 *state = &object->state;
    Character *actor = object->character;
    float scaledTime = 1000.0f * frame_get_seconds();
    float step = scaledTime * frame_get_seconds();
    switch (object->action_step) {
    case 0:
        hpb_play_animation((char *)object, 0x14ce, 1);
        enemy_set_state(object, 0);
        state->action = 0x14ce;
        character_set_animation_speed(actor, input->angle_158);
        enemy_set_flags(actor, 0x80);
        enemy_clear_flags(actor, 0x8000);
        battle_clear_hit(actor);
        hpb_stop_loop_sound((char *)object);
        hpb_play_sound(0x42c6, 1.0f, actor->position.v);
        ++object->action_step;
        break;
    case 1:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if (character_get_animation_frame(actor) < 24) {
            battle_attack_clear(actor, 0);
            battle_queue_attack(actor, 0, 0x70, 0);
        }
        if (character_is_animation_finished(actor)) {
            hpb_choose_action_after_attack((Controller_2c40c0 *)object, input);
            actor->speed = 0.0f;
        }
        break;
    }
    hpb_update_height(object, input);
    hpb_update_collision((Actor *)object);
}

void hpb_action_swing_left_2(Object_2c9750 *object, Input *input)
{
    extern void hpb_update_height(Object_2c9750 *object, Input *input);
    State_2c9750 *state = &object->state;
    Character *actor = object->character;
    float scaledTime = 1000.0f * frame_get_seconds();
    float step = scaledTime * frame_get_seconds();
    switch (object->action_step) {
    case 0:
        hpb_play_animation((char *)object, 0x14cf, 1);
        enemy_set_state(object, 0);
        state->action = 0x14cf;
        character_set_animation_speed(actor, input->angle_158);
        enemy_set_flags(actor, 0x80);
        enemy_clear_flags(actor, 0x8000);
        battle_clear_hit(actor);
        hpb_stop_loop_sound((char *)object);
        hpb_play_sound(0x42c6, 1.0f, actor->position.v);
        ++object->action_step;
        break;
    case 1:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if (character_get_animation_frame(actor) < 12) {
            battle_attack_clear(actor, 0);
            battle_queue_attack(actor, 0, 0x6f, 0);
        }
        if (character_is_animation_finished(actor)) {
            hpb_choose_action_after_attack((Controller_2c40c0 *)object, input);
            actor->speed = 0.0f;
        }
        break;
    }
    hpb_update_height(object, input);
    hpb_update_collision((Actor *)object);
}

void hpb_action_swing_right_3(Object_2c9750 *object, Input *input)
{
    extern void hpb_update_height(Object_2c9750 *object, Input *input);
    State_2c9750 *state = &object->state;
    Character *actor = object->character;
    float scaledTime = 1000.0f * frame_get_seconds();
    float step = scaledTime * frame_get_seconds();
    switch (object->action_step) {
    case 0:
        hpb_play_animation((char *)object, 0x14d0, 1);
        enemy_set_state(object, 0);
        state->action = 0x14d0;
        character_set_animation_speed(actor, input->angle_15c);
        enemy_set_flags(actor, 0x80);
        enemy_clear_flags(actor, 0x8000);
        battle_clear_hit(actor);
        hpb_stop_loop_sound((char *)object);
        hpb_play_sound(0x42c6, 1.0f, actor->position.v);
        ++object->action_step;
        break;
    case 1:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if (character_get_animation_frame(actor) < 23) {
            battle_attack_clear(actor, 0);
            battle_queue_attack(actor, 0, 0x70, 0);
        }
        if (character_is_animation_finished(actor)) {
            hpb_choose_action_after_attack((Controller_2c40c0 *)object, input);
            actor->speed = 0.0f;
        }
        break;
    }
    hpb_update_height(object, input);
    hpb_update_collision((Actor *)object);
}

void hpb_action_swing_left_3(Object_2c9750 *object, Input *input)
{
    extern void hpb_update_height(Object_2c9750 *object, Input *input);
    State_2c9750 *state = &object->state;
    Character *actor = object->character;
    float scaledTime = 1000.0f * frame_get_seconds();
    float step = scaledTime * frame_get_seconds();
    switch (object->action_step) {
    case 0:
        hpb_play_animation((char *)object, 0x14d1, 1);
        enemy_set_state(object, 0);
        state->action = 0x14d1;
        character_set_animation_speed(actor, input->angle_15c);
        enemy_set_flags(actor, 0x80);
        enemy_clear_flags(actor, 0x8000);
        battle_clear_hit(actor);
        hpb_stop_loop_sound((char *)object);
        hpb_play_sound(0x42c6, 1.0f, actor->position.v);
        ++object->action_step;
        break;
    case 1:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if (character_get_animation_frame(actor) < 12) {
            battle_attack_clear(actor, 0);
            battle_queue_attack(actor, 0, 0x6f, 0);
        }
        if (character_is_animation_finished(actor)) {
            hpb_choose_action_after_attack((Controller_2c40c0 *)object, input);
            actor->speed = 0.0f;
        }
        break;
    }
    hpb_update_height(object, input);
    hpb_update_collision((Actor *)object);
}

void hpb_action_double_swing(Entity_2ca050 *p, Input *ctx)
{
    extern void hpb_update_height(Entity_2ca050 *,void *);
    Frame_2ca050 *frame=&p->frame;
    float *a=p->character;
    float base=1000.0f*frame_get_seconds();
    float amount=base*frame_get_seconds();
    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,0x14d2,1);
        enemy_set_state(p,0);
        frame->current_animation=0x14d2;
        character_set_animation_speed(a,ctx->angle_160);
        enemy_set_flags(a,0x80);
        enemy_clear_flags(a,0x8000);
        battle_clear_hit(a);
        hpb_stop_loop_sound((char *)p);
        hpb_play_sound(0x42c6, 1.0f, (a+8));
        ++p->action_step;
        break;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(26 < character_get_animation_frame(a) && character_get_animation_frame(a)<39){
            battle_attack_clear(a,0);
            battle_queue_attack(a, 0, 0x6f, 0);
        }
        if(character_get_animation_frame(a)<23){
            battle_attack_clear(a,0);
            battle_queue_attack(a, 0, 0x70, 0);
        }
        if(character_is_animation_finished(a)){
            frame->behaviour_flags|=0x20;
            hpb_choose_action_after_attack((Controller_2c40c0 *)p,ctx);
            a[0x104/4]=0.0f;
        }
        break;
    }
    hpb_update_height(p,ctx);
    hpb_update_collision((Actor *)p);
}

void hpb_action_stance2_swing(Entity_2ca050 *p,char *ctx)
{
    extern void hpb_update_height(Entity_2ca050 *,void *);
    Frame_2ca050 *frame=&p->frame;
    float *a=p->character;
    float base=1000.0f*frame_get_seconds();
    float amount=base*frame_get_seconds();
    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,0x14d3,1);
        enemy_set_state(p,4);
        frame->current_animation=0x14d3;
        character_set_animation_speed(a,*(short *)(ctx+0x164));
        enemy_set_flags(a,0x80);
        enemy_clear_flags(a,0x8000);
        battle_clear_hit(a);
        hpb_stop_loop_sound((char *)p);
        hpb_play_sound(0x42c0, 1.0f, (a+8));
        ++p->action_step;
        break;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(character_get_animation_frame(a)<0x1b){
            battle_attack_clear(a,0);
            battle_queue_attack(a, 0, 0x70, 0);
        }
        if(character_is_animation_finished(a)){
            frame->knockdown_damage=0.0f;
            frame->stagger_damage=0.0f;
            a[0x104/4]=0.0f;
            hpb_choose_action_after_attack((Controller_2c40c0 *)p,(const Input *)ctx);
        }
        break;
    }
    hpb_update_height(p,ctx);
    hpb_update_collision((Actor *)p);
}

void hpb_action_side_swing_right(Entity_2ca050 *p,char *ctx)
{
    extern void hpb_update_height(Entity_2ca050 *,void *);
    Frame_2ca050 *frame=&p->frame;
    float *a=p->character;
    float base=1000.0f*frame_get_seconds();
    float amount=base*frame_get_seconds();
    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,0x14e5,1);
        enemy_set_state(p,0);
        frame->current_animation=0x14e5;
        character_set_animation_speed(a,*(short *)(ctx+0x168));
        enemy_set_flags(a,0x80);
        enemy_clear_flags(a,0x8000);
        battle_clear_hit(a);
        hpb_stop_loop_sound((char *)p);
        hpb_play_sound(0x42c6, 1.0f, (a+8));
        ++p->action_step;
        break;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(character_get_animation_frame(a)<0x21){
            battle_attack_clear(a,0);
            battle_queue_attack(a, 0, 0x70, 0);
        }
        if(character_is_animation_finished(a)){
            frame->behaviour_flags|=0x20;
            hpb_choose_action_after_attack((Controller_2c40c0 *)p,(const Input *)ctx);
            a[0x104/4]=0.0f;
        }
        break;
    }
    hpb_update_height(p,ctx);
    hpb_update_collision((Actor *)p);
}

void hpb_action_side_swing_left(Entity_2ca050 *p,char *ctx)
{
    extern void hpb_update_height(Entity_2ca050 *,void *);
    Frame_2ca050 *frame=&p->frame;
    float *a=p->character;
    float base=1000.0f*frame_get_seconds();
    float amount=base*frame_get_seconds();
    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,0x14e6,1);
        enemy_set_state(p,0);
        frame->current_animation=0x14e6;
        character_set_animation_speed(a,*(short *)(ctx+0x168));
        enemy_set_flags(a,0x80);
        enemy_clear_flags(a,0x8000);
        battle_clear_hit(a);
        hpb_stop_loop_sound((char *)p);
        hpb_play_sound(0x42c6, 1.0f, (a+8));
        ++p->action_step;
        break;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(character_get_animation_frame(a)<0x1e){
            battle_attack_clear(a,0);
            battle_queue_attack(a, 0, 0x6f, 0);
        }
        if(character_is_animation_finished(a)){
            frame->behaviour_flags|=0x20;
            hpb_choose_action_after_attack((Controller_2c40c0 *)p,(const Input *)ctx);
            a[0x104/4]=0.0f;
        }
        break;
    }
    hpb_update_height(p,ctx);
    hpb_update_collision((Actor *)p);
}

void hpb_action_two_hand_wait(Actor *p,const float *context)
{
    extern void hpb_update_height(Actor *,const float *);
    ShapeConfig *frame=&p->config;
    float elapsed, timer;
    frame_get_seconds();
    frame_get_seconds();
    frame->behaviour_flags|=0x80;
    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,0x14c3,1);
        enemy_set_state(p,0);
        frame->current_animation=0x14c3;
        frame->action_timer=0.0f;
        ++p->action_step;
        break;
    case 1:
        elapsed=frame_get_seconds();
        timer=frame->action_timer+elapsed;
        frame->action_timer=timer;
        if(!(timer<context[0x178/4])) enemy_set_action(p,0x1a);
        break;
    }
    hpb_update_height(p,context);
    hpb_update_collision(p);
}

void hpb_action_two_hand_attack(Controller_2ca7d0 *c, Config_2ca7d0 *cfg)
{
    extern void hpb_update_height(Controller_2ca7d0 *,Config_2ca7d0 *);
    State_2ca7d0 *s;
    Character *a=c->character;
    float amount;
    s=&c->state;
    amount=1000.0f*frame_get_seconds()*frame_get_seconds();
    s->flags |= 0x80;
    switch(c->action_step) {
    case 0:
        hpb_play_animation((char *)c,0x14e7,1);
        enemy_set_state(c,0);
        s->animation=0x14e7;
        character_set_animation_speed(a,-cfg->base);
        enemy_set_flags(a,128);
        enemy_clear_flags(a,0x8000);
        c->action_step++;
        break;
    case 1:
        if ((a->speed-=amount)<0.0f) a->speed=0.0f;
        if(character_get_animation_frame(a)>=20) {
            character_set_animation_speed(a,cfg->base+cfg->offset);
            hpb_stop_loop_sound((char *)c);
            hpb_play_sound(0x42c1, 1.0f, a->position.v);
            c->action_step++;
        }
        break;
    case 2:
        if ((a->speed-=amount)<0.0f) a->speed=0.0f;
        if(character_get_animation_frame(a)>=32) {
            battle_clear_hit(a);
            battle_attack_clear(a,0);
            battle_queue_attack(a, 0, 113, 0);
            battle_queue_attack(a, 0, 114, 1);
            battle_queue_attack(a, 0, 115, 2);
        }
        if(character_is_animation_finished(a)) {
            enemy_set_action(c,4);
            s->step=0;
            a->speed=0.0f;
            hpb_stop_loop_sound((char *)c);
            hpb_play_sound(0x42c4, 1.0f, a->position.v);
        }
        break;
    }
    hpb_update_height(c,cfg);
    hpb_update_collision((Actor *)c);
}

void hpb_action_swing_right_4(Object_2c9750 *object, Input *input)
{
    extern void hpb_update_height(Object_2c9750 *object, Input *input);
    State_2c9750 *state = &object->state;
    Character *actor = object->character;
    float scaledTime = 1000.0f * frame_get_seconds();
    float step = scaledTime * frame_get_seconds();
    switch (object->action_step) {
    case 0:
        hpb_play_animation((char *)object, 0x14e8, 1);
        enemy_set_state(object, 0);
        state->action = 0x14e8;
        character_set_animation_speed(actor, input->angle_174);
        enemy_set_flags(actor, 0x80);
        enemy_clear_flags(actor, 0x8000);
        battle_clear_hit(actor);
        hpb_stop_loop_sound((char *)object);
        hpb_play_sound(0x42c6, 1.0f, actor->position.v);
        ++object->action_step;
        break;
    case 1:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if (character_get_animation_frame(actor) < 37) {
            battle_attack_clear(actor, 0);
            battle_queue_attack(actor, 0, 0x70, 0);
        }
        if (character_is_animation_finished(actor)) {
            hpb_choose_action_after_attack((Controller_2c40c0 *)object, input);
            actor->speed = 0.0f;
        }
        break;
    }
    hpb_update_height(object, input);
    hpb_update_collision((Actor *)object);
}

void hpb_action_flinch_front(Object_2caba0 *object, Input_2caba0 *input)
{
    extern void hpb_update_height(Object_2caba0 *object, Input_2caba0 *input);
    State_2caba0 *state = &object->state;
    Character *actor = object->character;
    float scaledTime = 1000.0f * frame_get_seconds();
    float step = scaledTime * frame_get_seconds();
    switch (object->action_step) {
    case 0:
        hpb_play_animation((char *)object, 0x14d4, 1);
        enemy_set_state(object, 1);
        character_set_animation_speed(actor, input->angle);
        enemy_clear_flags(actor, 0x8000);
        ++object->action_step;
        break;
    case 1:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if (character_get_animation_frame(actor) >= input->limit)
            ++object->action_step;
        break;
    case 2:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        character_set_animation_speed(actor, state->flinch_speed_offset);
        if (character_is_animation_finished(actor)) {
            if (actor->damage.health <= 0.0f || !(state->knockdown_damage < input->threshold)) {
                enemy_set_action(object, 0x26);
            } else {
                enemy_set_action(object, 7);
                state->flinch_speed_offset = 0;
            }
        }
        break;
    }
    hpb_update_height(object, input);
    hpb_update_collision((Actor *)object);
}

void hpb_action_flinch_back(Object_2caba0 *object, Input_2caba0 *input)
{
    extern void hpb_update_height(Object_2caba0 *object, Input_2caba0 *input);
    State_2caba0 *state = &object->state;
    Character *actor = object->character;
    float scaledTime = 1000.0f * frame_get_seconds();
    float step = scaledTime * frame_get_seconds();
    switch (object->action_step) {
    case 0:
        hpb_play_animation((char *)object, 0x14d5, 1);
        enemy_set_state(object, 1);
        character_set_animation_speed(actor, input->angle);
        enemy_clear_flags(actor, 0x8000);
        ++object->action_step;
        break;
    case 1:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if (character_get_animation_frame(actor) >= input->limit)
            ++object->action_step;
        break;
    case 2:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        character_set_animation_speed(actor, state->flinch_speed_offset);
        if (character_is_animation_finished(actor)) {
            if (actor->damage.health <= 0.0f || !(state->knockdown_damage < input->threshold)) {
                enemy_set_action(object, 0x26);
            } else {
                enemy_set_action(object, 7);
                state->flinch_speed_offset = 0;
            }
        }
        break;
    }
    hpb_update_height(object, input);
    hpb_update_collision((Actor *)object);
}

void hpb_action_flinch_shotgun_front(Entity3 *p,Context_2c9250 *context)
{
    extern void hpb_update_height(Entity3 *,Context_2c9250 *);
    Frame_2c9250 *f=&p->frame;
    float *a=p->character;
    float base=1000.0f*frame_get_seconds();
    float amount=base*frame_get_seconds();

    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,5334,1);
        enemy_set_state(p,1);
        character_set_animation_speed(a,context->blend);
        enemy_clear_flags(a,0x8000);
        ++p->action_step;
        break;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(!(character_get_animation_frame(a)<context->frames)) ++p->action_step;
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,f->flinch_speed_offset);
        if(character_is_animation_finished(a)){
            enemy_set_action(p,7);
            f->flinch_speed_offset=0;
        }
        break;
    }
    hpb_update_height(p,context);
    hpb_update_collision((Actor *)p);
}

void hpb_action_flinch_shotgun_back(Entity3 *p,Context_2c9250 *context)
{
    extern void hpb_update_height(Entity3 *,Context_2c9250 *);
    Frame_2c9250 *f=&p->frame;
    float *a=p->character;
    float base=1000.0f*frame_get_seconds();
    float amount=base*frame_get_seconds();

    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,5335,1);
        enemy_set_state(p,1);
        character_set_animation_speed(a,context->blend);
        enemy_clear_flags(a,0x8000);
        ++p->action_step;
        break;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(!(character_get_animation_frame(a)<context->frames)) ++p->action_step;
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,f->flinch_speed_offset);
        if(character_is_animation_finished(a)){
            enemy_set_action(p,7);
            f->flinch_speed_offset=0;
        }
        break;
    }
    hpb_update_height(p,context);
    hpb_update_collision((Actor *)p);
}

void hpb_action_flinch_side_plus(Object_2caba0 *object, Input_2caba0 *input)
{
    extern void hpb_update_height(Object_2caba0 *object, Input_2caba0 *input);
    State_2caba0 *state = &object->state;
    Character *actor = object->character;
    float scaledTime = 1000.0f * frame_get_seconds();
    float step = scaledTime * frame_get_seconds();
    switch (object->action_step) {
    case 0:
        hpb_play_animation((char *)object, 0x14d8, 1);
        enemy_set_state(object, 1);
        character_set_animation_speed(actor, input->angle);
        enemy_clear_flags(actor, 0x8000);
        ++object->action_step;
        break;
    case 1:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if (character_get_animation_frame(actor) >= input->limit)
            ++object->action_step;
        break;
    case 2:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        character_set_animation_speed(actor, state->flinch_speed_offset);
        if (character_is_animation_finished(actor)) {
            if (actor->damage.health <= 0.0f || !(state->knockdown_damage < input->threshold)) {
                enemy_set_action(object, 0x26);
            } else {
                enemy_set_action(object, 7);
                state->flinch_speed_offset = 0;
            }
        }
        break;
    }
    hpb_update_height(object, input);
    hpb_update_collision((Actor *)object);
}

void hpb_action_flinch_side_minus(Object_2caba0 *object, Input_2caba0 *input)
{
    extern void hpb_update_height(Object_2caba0 *object, Input_2caba0 *input);
    State_2caba0 *state = &object->state;
    Character *actor = object->character;
    float scaledTime = 1000.0f * frame_get_seconds();
    float step = scaledTime * frame_get_seconds();
    switch (object->action_step) {
    case 0:
        hpb_play_animation((char *)object, 0x14d9, 1);
        enemy_set_state(object, 1);
        character_set_animation_speed(actor, input->angle);
        enemy_clear_flags(actor, 0x8000);
        ++object->action_step;
        break;
    case 1:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if (character_get_animation_frame(actor) >= input->limit)
            ++object->action_step;
        break;
    case 2:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        character_set_animation_speed(actor, state->flinch_speed_offset);
        if (character_is_animation_finished(actor)) {
            if (actor->damage.health <= 0.0f || !(state->knockdown_damage < input->threshold)) {
                enemy_set_action(object, 0x26);
            } else {
                enemy_set_action(object, 7);
                state->flinch_speed_offset = 0;
            }
        }
        break;
    }
    hpb_update_height(object, input);
    hpb_update_collision((Actor *)object);
}

void hpb_action_flinch_heavy(Object_2caba0 *object, Input_2caba0 *input)
{
    extern void hpb_update_height(Object_2caba0 *object, Input_2caba0 *input);
    State_2caba0 *state = &object->state;
    Character *actor = object->character;
    float scaledTime = 1000.0f * frame_get_seconds();
    float step = scaledTime * frame_get_seconds();
    switch (object->action_step) {
    case 0:
        hpb_play_animation((char *)object, 0x14da, 1);
        enemy_set_state(object, 1);
        character_set_animation_speed(actor, input->angle);
        enemy_clear_flags(actor, 0x8000);
        ++object->action_step;
        break;
    case 1:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if (character_get_animation_frame(actor) >= input->limit)
            ++object->action_step;
        break;
    case 2:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        character_set_animation_speed(actor, state->flinch_speed_offset);
        if (character_is_animation_finished(actor)) {
            if (actor->damage.health <= 0.0f || !(state->knockdown_damage < input->threshold)) {
                enemy_set_action(object, 0x29);
            } else {
                enemy_set_action(object, 7);
                state->flinch_speed_offset = 0;
            }
        }
        break;
    }
    hpb_update_height(object, input);
    hpb_update_collision((Actor *)object);
}

void hpb_action_flinch_rapid_front(Entity3 *p,Context_2c9250 *context)
{
    extern void hpb_update_height(Entity3 *,Context_2c9250 *);
    Frame_2c9250 *f=&p->frame;
    float *a=p->character;
    float amount=1000.0f*frame_get_seconds();
    amount*=frame_get_seconds();
    f->action_timer+=frame_get_seconds();
    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,5332,0);
        enemy_set_state(p,3);
        enemy_clear_flags(a,0x8000);
        f->action_timer=0.0f;
        ++p->action_step;
        break;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(!(f->action_timer<=0.005f)){
            enemy_set_state(p,0);
            ++p->action_step;
        }
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;

        if(character_is_animation_finished(a)){
            if(a[0x19c/4]<=0.0f || !(f->knockdown_damage<context->limit)) enemy_set_action(p,0x26);
            else {
                enemy_set_action(p,7);
                f->flinch_speed_offset=0;
            }
        }
        break;
    }
    hpb_update_height(p,context);
    hpb_update_collision((Actor *)p);
}

void hpb_action_flinch_rapid_back(Entity3 *p,Context_2c9250 *context)
{
    extern void hpb_update_height(Entity3 *,Context_2c9250 *);
    Frame_2c9250 *f=&p->frame;
    float *a=p->character;
    float amount=1000.0f*frame_get_seconds();
    amount*=frame_get_seconds();
    f->action_timer+=frame_get_seconds();
    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,5334,0);
        enemy_set_state(p,3);
        enemy_clear_flags(a,0x8000);
        f->action_timer=0.0f;
        ++p->action_step;
        break;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(!(f->action_timer<=0.005f)){
            enemy_set_state(p,0);
            ++p->action_step;
        }
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,0x400);
        if(character_is_animation_finished(a)){
            if(a[0x19c/4]<=0.0f || !(f->knockdown_damage<context->limit)) enemy_set_action(p,0x26);
            else {
                enemy_set_action(p,7);
                f->flinch_speed_offset=0;
            }
        }
        break;
    }
    hpb_update_height(p,context);
    hpb_update_collision((Actor *)p);
}

void hpb_action_stance2_fall(Entity3 *p,Context_2c9250 *context)
{
    extern void hpb_update_height(Entity3 *,Context_2c9250 *);
    float base=1000.0f*frame_get_seconds();
    float delta=frame_get_seconds();
    float *a=p->character;
    float amount=base*delta;

    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,0x14e4,1);
        enemy_set_state(p,5);
        ++p->action_step;
        break;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(character_is_animation_finished(a)){
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p,0x34);
                enemy_set_state(p,0xf);
            } else enemy_set_action(p,4);
        }
        break;
    }
    hpb_update_height(p,context);
    hpb_update_collision((Actor *)p);
}

void hpb_action_fall(Entity3 *p,void *ctx)
{
    extern void hpb_update_height(Entity3 *,void *);
    float *a=p->character;
    float base=1000.0f*frame_get_seconds();
    float amount=base*frame_get_seconds();
    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,0x14db,1);
        enemy_set_state(p,8);
        enemy_clear_flags(a,0x8000);
        ++p->action_step;
        break;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(!((unsigned short)character_get_animation_frame(a)<18)){
            hpb_stop_loop_sound((char *)p);
            hpb_play_sound(0x42ca, 1.0f, (a+8));
            ++p->action_step;
        }
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(character_is_animation_finished(a)){
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p,0x34);
                enemy_set_state(p,0xf);
            } else {
                if(rand()%2) enemy_set_action(p,4);
                else enemy_set_action(p,0x2f);
            }
            enemy_set_state(p,11);
        }
        break;
    }
    hpb_update_height(p,ctx);
    hpb_update_collision((Actor *)p);
}

void hpb_action_fall_shotgun_front(Entity3 *p,void *ctx)
{
    extern void hpb_update_height(Entity3 *,void *);
    float *a=p->character;
    float base=1000.0f*frame_get_seconds();
    float amount=base*frame_get_seconds();
    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,0x14dc,1);
        enemy_set_state(p,8);
        enemy_clear_flags(a,0x8000);
        hpb_stop_loop_sound((char *)p);
        hpb_play_sound(0x42ca, 1.0f, (a+8));
        ++p->action_step;
        break;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(!(character_get_animation_frame(a)<15)){
            hpb_stop_loop_sound((char *)p);
            hpb_play_sound(0x42ca, 1.0f, (a+8));
            ++p->action_step;
        }
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(character_is_animation_finished(a)){
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p,0x34);
                enemy_set_state(p,0xf);
            } else {
                if(rand()%2) enemy_set_action(p,4);
                else enemy_set_action(p,0x2e);
            }
            enemy_set_state(p,9);
        }
        break;
    }
    hpb_update_height(p,ctx);
    hpb_update_collision((Actor *)p);
}

void hpb_action_fall_shotgun_back(Entity3 *p,void *ctx)
{
    extern void hpb_update_height(Entity3 *,void *);
    float *a=p->character;
    float base=1000.0f*frame_get_seconds();
    float amount=base*frame_get_seconds();
    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,0x14dd,1);
        enemy_set_state(p,8);
        enemy_clear_flags(a,0x8000);
        hpb_stop_loop_sound((char *)p);
        hpb_play_sound(0x42ca, 1.0f, (a+8));
        ++p->action_step;
        break;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(!(character_get_animation_frame(a)<22)){
            hpb_stop_loop_sound((char *)p);
            hpb_play_sound(0x42ca, 1.0f, (a+8));
            ++p->action_step;
        }
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(character_is_animation_finished(a)){
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p,0x34);
                enemy_set_state(p,0xf);
            } else {
                if(rand()%2) enemy_set_action(p,4);
                else enemy_set_action(p,0x2f);
            }
            enemy_set_state(p,11);
        }
        break;
    }
    hpb_update_height(p,ctx);
    hpb_update_collision((Actor *)p);
}

void hpb_action_fall_heavy(Entity3 *p,void *ctx)
{
    extern void hpb_update_height(Entity3 *,void *);
    float *a=p->character;
    float base=1000.0f*frame_get_seconds();
    float amount=base*frame_get_seconds();
    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,0x14de,1);
        enemy_set_state(p,8);
        enemy_clear_flags(a,0x8000);
        hpb_stop_loop_sound((char *)p);
        hpb_play_sound(0x42ca, 1.0f, (a+8));
        ++p->action_step;
        break;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(!(character_get_animation_frame(a)<24)){
            hpb_stop_loop_sound((char *)p);
            hpb_play_sound(0x42ca, 1.0f, (a+8));
            ++p->action_step;
        }
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(character_is_animation_finished(a)){
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p,0x34);
                enemy_set_state(p,0xf);
            } else {
                if(rand()%2) enemy_set_action(p,4);
                else enemy_set_action(p,0x2f);
            }
            enemy_set_state(p,11);
        }
        break;
    }
    hpb_update_height(p,ctx);
    hpb_update_collision((Actor *)p);
}

void hpb_action_lie_1(Entity2 *p,float *ctx)
{
    extern void hpb_update_height(Entity2 *,void *);
    Frame *frame=&p->frame;
    float *a=p->character;
    float base, amount, min;
    min=75.0f*frame_get_seconds();
    base=1000.0f*frame_get_seconds();
    amount=base*frame_get_seconds();
    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,0x14e1,1);
        frame->action_timer=0.0f;
        enemy_set_flags(a,8);
        hpb_stop_loop_sound((char *)p);
        hpb_start_loop_sound_down((S_2cd570 *)p);
        ++p->action_step;
        break;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<min) a[0x104/4]=min;
        a[0x110/4]=hpb_get_lying_heading((const Object_2cc7f0 *)a);
        frame->action_timer+=frame_get_seconds();
        if(!(frame->action_timer <= ctx[0x28/4]*ctx[0x1a8/4]) &&
           enemy_can_see_player_past_open_walls(a,a+8,a[0x34/4],ctx[0xa8/4],ctx[0xac/4])){
            enemy_set_action(p,0x16);
        } else if(!(frame->action_timer<ctx[0x28/4])){
            if(rand()%2) enemy_set_action(p,4);
            else {
                enemy_set_action(p,0x2c);
                enemy_set_state(p,0xd);
            }
            enemy_clear_flags(a,8);
        }
        break;
    }
    if(hpb_is_path_blocked((Object_2cc880 *)a)) a[0x104/4]=0.0f;
    else hpb_apply_velocity((char *)p);
    hpb_update_height(p,ctx);
    hpb_update_collision((Actor *)p);
}

void hpb_action_lie_2(Entity2 *p,float *ctx)
{
    extern void hpb_update_height(Entity2 *,void *);
    Frame *frame=&p->frame;
    float *a=p->character;
    float base, amount, min;
    min=75.0f*frame_get_seconds();
    base=1000.0f*frame_get_seconds();
    amount=base*frame_get_seconds();
    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,0x14e2,1);
        frame->action_timer=0.0f;
        enemy_set_flags(a,8);
        hpb_stop_loop_sound((char *)p);
        hpb_start_loop_sound_down((S_2cd570 *)p);
        ++p->action_step;
        break;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<min) a[0x104/4]=min;
        a[0x110/4]=hpb_get_lying_heading((const Object_2cc7f0 *)a);
        frame->action_timer+=frame_get_seconds();
        if(!(frame->action_timer <= ctx[0x28/4]*ctx[0x1a8/4]) &&
           enemy_can_see_player_past_open_walls(a,a+8,a[0x34/4],ctx[0xa8/4],ctx[0xac/4])){
            enemy_set_action(p,0x16);
        } else if(!(frame->action_timer<ctx[0x28/4])){
            if(rand()%2) enemy_set_action(p,4);
            else {
                enemy_set_action(p,0x2d);
                enemy_set_state(p,0xd);
            }
            enemy_clear_flags(a,8);
        }
        break;
    }
    if(hpb_is_path_blocked((Object_2cc880 *)a)) a[0x104/4]=0.0f;
    else hpb_apply_velocity((char *)p);
    hpb_update_height(p,ctx);
    hpb_update_collision((Actor *)p);
}

float hpb_get_lying_heading(const Object_2cc7f0 *object)
{
    Vector position, relative;
    Matrix ownMatrix, nodeMatrix;
    const Node_2cc7f0 *node;
    sceVu0CopyMatrix(&ownMatrix, &object->world_matrix);
    node = object->first_joint;
    sceVu0CopyMatrix(&nodeMatrix, &node->transform);
    sh3_copy_quad(&position, &node->transform.row[3]);
    nodeMatrix.row[3].v[3] = 1.0f;
    nodeMatrix.row[3].v[2] = 0.0f;
    nodeMatrix.row[3].v[1] = 0.0f;
    nodeMatrix.row[3].v[0] = 0.0f;
    sceVu0ApplyMatrix(&position, &ownMatrix, &position);
    sh3_vec_direction(&object->position, &position, &relative);
    return math_vector_heading(&relative);
}

/* Probe from a lowered position, then use a vertical follow-up query. */
int hpb_is_path_blocked(Object_2cc880 *object)
{
    Hit_2cc880 hit;
    Vector base, end, elevated;
    int clear;
    sh3_copy_quad(&base, &object->position);
    base.v[1] -= 50.0f;
    math_heading_to_scaled_vector(&end, object->move_angle, 750.0f);
    sh3_vu_add4(&end, &base, &end);
    enemy_trace_line(&hit, object, &base, &end);
    if (hit.kind == 0) {
        sh3_copy_quad(&elevated, &end);
        elevated.v[1] += 100.0f;
        collision_ray_test_floor(&hit, object, &end, &elevated);
        clear = hit.kind == 0;
    } else {
        clear = 1;
    }
    return clear;
}

void hpb_action_get_up_1(Entity3 *p,Context_2c9250 *context)
{
    extern void hpb_update_height(Entity3 *,Context_2c9250 *);
    Frame_2c9250 *f=&p->frame;
    float *a=p->character;
    float base=1000.0f*frame_get_seconds();
    float amount=base*frame_get_seconds();

    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,5343,1);
        hpb_stop_loop_sound((char *)p);
        hpb_play_sound(0x42c4, 1.0f, (a+8));
        ++p->action_step;
        break;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,f->get_up_speed_offset);
        ++p->action_step;
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,f->get_up_speed_offset);
        if(character_is_animation_finished(a)){
            enemy_set_action(p,7);
            enemy_set_state(p,0);
            f->knockdown_damage=0.0f;
            f->flinch_speed_offset=0;
            f->get_up_speed_offset=0;
        }
        break;
    }
    hpb_update_height(p,context);
    hpb_update_collision((Actor *)p);
}

void hpb_action_get_up_2(Entity3 *p,Context_2c9250 *context)
{
    extern void hpb_update_height(Entity3 *,Context_2c9250 *);
    Frame_2c9250 *f=&p->frame;
    float *a=p->character;
    float base=1000.0f*frame_get_seconds();
    float amount=base*frame_get_seconds();

    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,5344,1);
        hpb_stop_loop_sound((char *)p);
        hpb_play_sound(0x42c4, 1.0f, (a+8));
        ++p->action_step;
        break;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,f->get_up_speed_offset);
        ++p->action_step;
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,f->get_up_speed_offset);
        if(character_is_animation_finished(a)){
            enemy_set_action(p,7);
            enemy_set_state(p,0);
            f->knockdown_damage=0.0f;
            f->flinch_speed_offset=0;
            f->get_up_speed_offset=0;
        }
        break;
    }
    hpb_update_height(p,context);
    hpb_update_collision((Actor *)p);
}

void hpb_action_lying_hit_1(Actor *object, void *ctx)
{
    extern void hpb_update_height(Actor *, void *);
    Character *actor = object->character;
    switch (object->action_step) {
    case 0:
        hpb_play_animation((char *)object, 0x14e3, 1);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->damage.health <= 0.0f) {
                enemy_set_action(object, 0x34);
                enemy_set_state(object, 15);
            } else {
                enemy_set_action(object, 0x2e);
            }
            enemy_set_state(object, 9);
        }
        break;
    }
    hpb_update_height(object, ctx);
    hpb_update_collision(object);
}

void hpb_action_lying_hit_1_repeat(Entity3 *p,void *config)
{
    extern void hpb_update_height(Entity3 *,void *);
    float *a=p->character;
    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,0x14e3,0);
        ++p->action_step;
    case 1:
        character_set_animation_speed(a,0x400);
        ++p->action_step;
        break;
    case 2:
        character_set_animation_speed(a,0x400);
        if (character_is_animation_finished(a)) {
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p,0x34);
                enemy_set_state(p,0xf);
            } else enemy_set_action(p,0x2e);
            enemy_set_state(p,9);
        }
        break;
    }
    hpb_update_height(p,config);
    hpb_update_collision((Actor *)p);
}

void hpb_action_lying_hit_2(Actor *object, void *ctx)
{
    extern void hpb_update_height(Actor *, void *);
    Character *actor = object->character;
    switch (object->action_step) {
    case 0:
        hpb_play_animation((char *)object, 0x14e4, 1);
        ++object->action_step;
        /* Fall through. */
    case 1:
        ++object->action_step;
        break;
    case 2:
        if (character_is_animation_finished(actor)) {
            if (actor->damage.health <= 0.0f) {
                enemy_set_action(object, 0x34);
                enemy_set_state(object, 15);
            } else {
                enemy_set_action(object, 0x2f);
            }
            enemy_set_state(object, 11);
        }
        break;
    }
    hpb_update_height(object, ctx);
    hpb_update_collision(object);
}

void hpb_action_lying_hit_2_repeat(Entity3 *p,void *config)
{
    extern void hpb_update_height(Entity3 *,void *);
    float *a=p->character;
    switch(p->action_step){
    case 0:
        hpb_play_animation((char *)p,0x14e4,0);
        ++p->action_step;
    case 1:
        character_set_animation_speed(a,0x400);
        ++p->action_step;
        break;
    case 2:
        character_set_animation_speed(a,0x400);
        if (character_is_animation_finished(a)) {
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p,0x34);
                enemy_set_state(p,0xf);
            } else enemy_set_action(p,0x2f);
            enemy_set_state(p,11);
        }
        break;
    }
    hpb_update_height(p,config);
    hpb_update_collision((Actor *)p);
}

void hpb_action_die(Obj_2cd050 *a0, void *a1) {
    extern void hpb_update_height(Obj_2cd050 *, void *);
    Sub_2cd050 *s;
    Character *ent;
    ent=a0->character;
    s=&a0->s;
    switch (a0->action_step) {
    case 0:
        switch (a0->state) {
        case 9:
            hpb_play_animation((char *)a0, 0x14e3, 1);
            break;
        case 0xb:
            hpb_play_animation((char *)a0, 0x14e4, 1);
            break;
        default:
            hpb_play_animation((char *)a0, 0x14e4, 1);
            break;
        }
        hpb_stop_loop_sound((char *)a0);
        hpb_play_sound(0x42c7, 1.0f, ent->position.v);
        a0->action_step++;
        break;
    case 1:
        if (character_is_animation_finished(a0->character)) {
            enemy_set_boss_defeated(3);
            game_data_count_enemy_kill(0x213, s->f94);
            a0->action_step++;
        }
        break;
    case 2:
        break;
    }
    hpb_update_height(a0, a1);
    hpb_update_collision((Actor *)a0);
}

static inline void apply_motion(float *vertical, Vector *delta, Actor_2cd180 *actor, float rise)
{
    *vertical = rise;
    sh3_vu_add4(&actor->character->position, &actor->character->position, delta);
    actor->character->ground_height = *vertical;
}
void hpb_action_drop(Actor_2cd180 *actor)
{
    extern void character_set_animation_speed(Character *, int);
    State_2cd180 *state = &actor->state;

    switch (actor->action_step) {
    case 0: {
        Vector delta;
        Hit hit;
        Vector below;
        Vector above;
        float rate;

        state->fall_speed += (4900.0f * frame_get_seconds()) / 2.0f;
        sh3_copy_quad(&delta, &actor->fall_direction);
        rate = 1000.0f;
        sh3_vu_scale4(&delta, &delta, rate * frame_get_seconds());
        apply_motion(&delta.v[1], &delta, actor, state->fall_speed);
        sh3_copy_quad(&below, &actor->character->position);
        sh3_copy_quad(&above, &actor->character->position);
        below.v[1] -= rate;
        collision_ray_test(&hit, 0, &below, &above, 0x108);
        if (hit.kind == 1) {
            float *height = &hit.point.v[1];
            ++actor->action_step;
            actor->character->position.v[1] = *height;
            actor->character->ground_height = *height;
        }
        break;
    }
    case 1:
        if (character_is_animation_finished(actor->character))
            ++actor->action_step;
        break;
    case 2:
        hpb_play_animation((char *)actor, 0x14e0, 1);
        character_set_animation_speed(actor->character, state->get_up_speed_offset);
        ++actor->action_step;
        break;
    case 3:
        character_set_animation_speed(actor->character, state->get_up_speed_offset);
        if (character_is_animation_finished(actor->character)) {
            enemy_set_action(actor, 7);
            enemy_set_state(actor, 0);
            state->get_up_speed_offset = 0;
        }
        break;
    }
}

void hpb_action_none_1(void) {}

void hpb_action_none_2(void) {}

void hpb_apply_velocity(char *p)
{
    float *a=*(float **)(p+4);
    float s=sinf(a[0x110/4]);
    a[8]+=a[0x104/4]*s;
    s=cosf(a[0x110/4]);
    a[10]+=a[0x104/4]*s;
}

void hpb_play_animation(char *p,int id,int repeat)
{
    void *result;
    Entry *entry=&enemy_animation_table[id-5000];
    char *state=p+80;
    result=character_get_animation_data(*(void **)(p+4));
    character_start_animation(*(void **)(p+4),0,repeat?4:2,entry,result);
    *(int *)(state+16)=id;
}

int hpb_debug_is_button_on(int arg0)
{
    return pad_is_button_on(1, 0, arg0);
}

/* The horizontal distance and squared vertical distance use different limits. */
int hpb_is_player_nearby(const Object_2cd4a0 *object)
{
    Vector delta;
    float distance;
    player_get_position(&delta);
    sh3_vu_sub4(&delta, &object->character->position, &delta);
    sh3_geo_square4(&delta, &delta);
    distance = __sqrt(delta.v[0] + delta.v[2], 0.0f);
    if (distance < object->radius) {
        if (delta.v[1] < 1000000.0f)
            return 1;
    }
    return 0;
}

int hpb_play_sound(int sound, float volume, const void *position)
{
    return sound_se_play_at(sound, (void *)position, 0, 0, volume, 10000.0f);
}

void hpb_start_loop_sound_stance2(S_2cd570 *p) { Inner *q=&p->data; if (p->data.loop_sound_state != 1) q->loop_sound_state=0; }

void hpb_start_loop_sound_down(S_2cd570 *p) { Inner *q=&p->data; if (p->data.loop_sound_state != 3) q->loop_sound_state=2; }

void hpb_update_wander_footsteps(Obj_2cd5b0 *a0) {
    char *s0 = (char *)a0 + 0x50;
    int v = character_get_animation_frame(a0->character);
    if (*(int *)(s0 + 0x98) != 0) {
        if (v >= 0x16 && v < 0x1a) {
            hpb_play_sound(0x42c2, 1.0f, a0->character + 0x20);
            *(int *)(s0 + 0x98) = 0;
        }
    } else if (v >= 0x33 && v < 0x3c) {
        hpb_play_sound(0x42c2, 1.0f, a0->character + 0x20);
        *(int *)(s0 + 0x98) = 1;
    }
}

void hpb_update_chase_footsteps(Obj_2cd5b0 *a0) {
    char *s0 = (char *)a0 + 0x50;
    int v = character_get_animation_frame(a0->character);
    if (*(int *)(s0 + 0x98) != 0) {
        if (v >= 0x0b && v < 0x12) {
            hpb_play_sound(0x42c2, 1.0f, a0->character + 0x20);
            *(int *)(s0 + 0x98) = 0;
        }
    } else if (v >= 0x20 && v < 0x27) {
        hpb_play_sound(0x42c2, 1.0f, a0->character + 0x20);
        *(int *)(s0 + 0x98) = 1;
    }
}

static inline unsigned short startSound(float *position, float volume, int id)
{
    return hpb_play_sound(id, volume, position);
}
static inline void updateSound(float volume, unsigned short sound, float range, float *position, int id)
{
    sound_se_update_at(id, volume, position, 0, 0, sound, range);
}
void hpb_update_loop_sound(Obj_2cd710 *obj)
{
    Work_2cd710 *work;
    unsigned phase;
    float volume, range;

    phase = obj->work.loop_sound_state;
    work = &obj->work;
    switch (phase) {
    case 0:
        work->loop_sound_handle = startSound(obj->character->position, volume = 1.0f, 0x42c8);
        if (work->loop_sound_handle != -1)
            work->loop_sound_state = 1;
        break;
    case 1:
        updateSound(volume = 0.3f, work->loop_sound_handle, range = 10000.0f, obj->character->position, 0x42c8);
        break;
    case 2:
        work->loop_sound_handle = startSound(obj->character->position, volume = 1.0f, 0x42cb);
        if (work->loop_sound_handle != -1)
            work->loop_sound_state = 3;
        break;
    case 3:
        sound_se_update_at(0x42cb, 1.0f, obj->character->position, 0, 0, work->loop_sound_handle, 10000.0f);
        break;
    case 4:
        break;
    }
}

void hpb_stop_loop_sound(char *p)
{
    char *t=p+80;

    switch (*(unsigned short *)(p+208)) {
    case 1: sound_se_stop(0x42c8,*(unsigned short *)(t+130)); break;
    case 3: sound_se_stop(0x42cb,*(unsigned short *)(t+130)); break;
    }
    *(unsigned short *)(t+128)=4;
}

#define true 1
#define false 0
static inline void set_state(S22_Sub *sub, u16 v) {
    sub->loop_sound_state = v;
}
void hpb_resume_loop_sound(S22 *a0) {
    S22_Sub *sub = &a0->sub;
    switch (a0->sub.loop_sound_state) {
        case 1:
            set_state(sub, 0);
            break;
        case 3:
            set_state(sub, 2);
            break;
    }
}
#undef true
#undef false

void hpb_suspend_loop_sound(char *p)
{
    char *t=p+80;

    switch (*(unsigned short *)(p+208)) {
    case 1: sound_se_stop(0x42c8,*(unsigned short *)(t+130)); break;
    case 3: sound_se_stop(0x42cb,*(unsigned short *)(t+130)); break;
    }
}
