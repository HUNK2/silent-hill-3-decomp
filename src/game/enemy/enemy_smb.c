/* enemy/enemy_smb: 0x00225af0 to 0x0022e970. The grouping is well supported. */

#include "character.h"
#include "hit.h"
#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-spatial-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-transform-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/enemy/enemy_smb.h"
#include "game/character/character_core.h"
#include "game/combat/battle_interface.h"
#include "game/effect/effect_requests.h"
#include "game/effect/water_drops.h"
#include "game/effect/water_surface.h"
#include "game/enemy/enemy_manager.h"
#include "game/main/frame_time.h"
#include "game/main/result_statistics.h"
#include "game/save/game_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct Params Params;
typedef struct Arg Arg;

typedef struct Entity2 Entity2;
typedef struct Entity3 Entity3;

typedef struct {
    char pad[0x19c];
    float health;
    float max_health;
} Ent;
typedef struct {
    char pad[0xc];
    float body_height;
    char pad1[0x10];
    float f20;
    float width_scale;
    float height_scale;
} Sub;
typedef struct {
    char update_callback[4];
    Ent *character;
    char pad1[0x48];
    Sub s;
    char pad2[0xd4];
    int f150;
} Obj;
/* The two offsets are initialized from the pose defaults before applying the part selection. */
/* Field roles are inferred from the state transitions and call sites. */

typedef struct JointView JointView;
struct JointView { int index; JointView *next; char pad[8]; Matrix transform; };
typedef struct { char pad[0x40]; Matrix world_matrix; JointView *first_joint; } Pose;
/* Field meaning and linked declarations are provisional. */
typedef struct { int unknown[2]; int phase; } Object;
typedef struct {
    unsigned char pad0[0xC];
    unsigned short kind;
    unsigned short id;
} Sub_2261a0;
struct Params {
    unsigned char pad0[12];
    float fc;
    float f10;
    char reserved14[0xd8];
    float window;
    unsigned int limit;
    unsigned int work[5];
    unsigned int special;
};
typedef struct {
    unsigned char pad0[0x14];
    int f14;
    unsigned char pad18[0xC];
    float f24;
    float f28;
    unsigned char pad2c[0x34];
    float f60;
    int f64;
    int f68;
} State;
typedef void (*StateFn)(void *, Params *);
/* The timing and action field names are provisional. */
typedef struct {
    char prefix[0x30];
    float alert_timer;
    unsigned flags;
    char beforeTimer[0x40];
    float timer;
    unsigned transitions;
    char beforeCounter[0x20];
    unsigned short counter;
} State_226290;
typedef struct {
    char prefix[0x50];
    State_226290 data;
    char trailing[0x68];
    unsigned short action_step, alert_level;
} Controller;
/* Layout provisional. */ struct S { char a[128]; int x; char b[218]; short state; };
/* Inferred hit reactions, health and combo timer. */

typedef struct {
    int work[5];
    unsigned behaviour_flags;
    u16 flinch_speed_offset,rapid_hit_count;
    int pad[9];
    float combo_timer,combo_hit_count,seconds_since_attack,other[4];
    unsigned last_hit_type;
    int data[28],combo_hit_is_counted;
    unsigned combo_hit_limit;
} Action;
typedef struct {
    int update_callback;
    Character *character;
    int pad[2];
    float target_position[4],data[12];
    Action action;
    char work[46];
    u16 state;
} State_226370;
typedef struct Joint_226800 {
    int index;
    struct Joint_226800 *next;
    unsigned char fields[0x38];
    Vector position;
} Joint_226800;
typedef struct { unsigned char fields[0x80]; Joint_226800 *root; } Skeleton;
typedef struct { unsigned char fields[0xc]; float height; } HeightState;
typedef struct {
    int update_callback;
    Skeleton *character;
    unsigned char fields[0x48];
    HeightState state;
} Actor;
typedef struct Joint_2268a0 {
    int index;
    struct Joint_2268a0 *next;
    unsigned char fields[0x38];
    Vector position;
    Vector *output;
} Joint_2268a0;
typedef struct {
    unsigned char fields[0x40];
    Matrix world_matrix;
    Joint_2268a0 *first_joint;
    unsigned char unknown[0xc];
    Vector body_center;
    Vector *update_callback;
} Pose_2268a0;
typedef struct Node {
    unsigned char beforeNext[4];
    struct Node *next;
    unsigned char beforePosition[0x38];
    Vector position;
} Node;
typedef struct {
    unsigned char beforePosition[0x20];
    Vector position;
    float pitch;
    float yaw;
    unsigned char beforeTransform[8];
    Matrix world_matrix;
    Node *first_joint;
} Motion;
typedef struct {
    unsigned char beforeFlags[0x14];
    unsigned int behaviour_flags;
    unsigned char beforeReach[0xc];
    float width_scale;
} Work;
typedef struct {
    unsigned char update_callback[4];
    Motion *character;
    unsigned char beforeWork[0x48];
    Work work;
    unsigned char beforeFacing[0xde];
    unsigned short state;
    unsigned short state_step;
    unsigned short action;
} Actor_226940;
struct Arg {
    char reserved00[0x34];
    float f34;
    float f38;
    char pad1[4];
    float f40;
    char pad2[8];
    float f4c;
    char pad3[8];
    float f58;
    char reserved5c[0x8];
    float angle;
    float distance;
    float sideAngle;
    float a;
    float b;
    float c;
    float d;
    char reserved80[0x4];
    unsigned int limit;
    unsigned int limit_88;
    char reserved8c[0x4];
    float f90;
    float f94;
    float f98;
    float f9c;
    float speed;
    int threshold;
    float gain;
    short animation;
    float speed_b0;
    int step_threshold;
    float displacement;
    short animation_frame;
    float fc0;
    float fc4;
    float scale;
    int frame;
    float duration;
    char reservedd4[0x8];
    short angle_dc;
    char reservedde[0x2];
    short fe0;
    char reservede2[0x2];
    short animation_e4;
    char reservede6[0x1a];
    float f100;
    float f104;
};
typedef struct {
    unsigned char kind, shape;
    unsigned short reserved;
    int group, mask;
    unsigned int flags;
    Vector center;
    Vector extent;
} Shape;
typedef void (*CollisionCallback)(void);
typedef struct { float phase_timer; char reserved[12]; int current_animation; char gap[28]; float alert_timer; } Frame;
typedef struct { int update_callback; float *character; char pad[0x48]; Frame frame; char gap[0xd8]; unsigned short action_step; } Entity;
typedef struct { float phase_timer; char pad1[0x18]; short current_spot; } Frame_227a10;
typedef struct { int update_callback; float *character; char beforeFrame[0x48]; Frame_227a10 frame; char pad2[0xec]; unsigned short action_step; } Entity_227a10;
/* Inferred actor probes in four angular bands. The middle two bands are
   evaluated but unused by this state. The random divisor is unsigned and
   the original uses divu with a zero-divisor trap. */
typedef struct {
    int fields[5],behaviour_flags,extra;
    unsigned short current_spot,destination_spot;
    float data[6],action_timer,work[9],seconds_since_area_attack;
    int other[42];
} Action_227b60;
typedef struct {
    int update_callback;
    float *character;
    int fields[18];
    Action_227b60 action;
    unsigned short action_step;
} State_227b60;
typedef union { float f[64]; unsigned u[64]; } Config;
typedef struct Sub_2283c0 {
    char pad0[0x1c];
    unsigned short f1c;
} Sub_2283c0;
typedef struct Obj_2283c0 {
    char pad0[0x50];
    Sub_2283c0 s;
} Obj_2283c0;

typedef struct Ent_2288f0 {
    char pad0[0x20];
    Vec4 position;
    char pad1[0x4];
    float f34;
    char pad2[0xcc];
    float speed;
    char pad3[0x8];
    float move_angle;
} Ent_2288f0;
typedef struct Sub_2288f0 {
    float phase_timer;
    char pad0[0xc];
    int current_animation;
} Sub_2288f0;
typedef struct Obj_2288f0 {
    char update_callback[4];
    Ent_2288f0 *character;
    char pad1[0x8];
    Vec4 target_position;
    char pad2[0x20];
    Vec4 action_start_position;
    Sub_2288f0 s;
    char pad3[0xf8];
    unsigned short action_step;
} Obj_2288f0;
typedef struct Sub_228ab0 {
    char pad0[0x10];
    int current_animation;
    int behaviour_flags;
} Sub_228ab0;
typedef struct Obj_228ab0 {
    char update_callback[4];
    void *character;
    char pad1[8];
    float target_position[4];
    char pad2[0x30];
    Sub_228ab0 s;
    char pad3[0xf4];
    unsigned short action_step;
} Obj_228ab0;
typedef struct Obj_228d30 {
    char update_callback[4];
    Ent_2288f0 *character;
    char pad1[0x38];
    Vec4 action_start_position;
    Sub_2288f0 s;
    char pad2[0xf8];
    unsigned short action_step;
} Obj_228d30;

typedef struct {
    float phase_timer;
    char unknown04[12];
    int current_animation;
    char unknown14[8];
    volatile unsigned short current_spot, destination_spot;
    char unknown20[0x1c];
    float cross_direction;
    char unknown40[16];
    float cross_distance;
} State_229080;
typedef struct {
    int update_callback; Character *character;
    char unknown08[0x38];
    Vector action_start_position;
    State_229080 state;
    char unknowna4[0xb8];
    unsigned short action_step;
} Object_229080;

typedef struct {
    float phase_timer;
    unsigned char pad04[0xc];
    int current_animation;
    unsigned char pad14[8];
    unsigned short current_spot, destination_spot;
    unsigned char pad20[0x1c];
    float cross_direction;
    unsigned char pad40[0x10];
    float cross_distance;
} MoveState;
typedef struct {
    unsigned char update_callback[4];
    Character *character;
    unsigned char pad08[0x38];
    Vector action_start_position;
    MoveState state;
    unsigned char padA4[0xb8];
    unsigned short action_step;
} Actor_229540;
/* Inferred action states and angular probes. The intermediate angle
   probes have calls but no uses of the normalized results here. */
typedef struct {
    int data[4],current_animation,behaviour_flags,slot;
    unsigned short current_spot,destination_spot;
    float fields[6],action_timer;
} Action_22a310;
typedef struct {
    int update_callback;
    float *character;
    int misc[2];
    float origin[16];
    Action_22a310 action;
    int opaque[52];
    unsigned short action_step;
} State_22a310;
typedef struct { char pad[0x54]; int loop_sound_state; } Inner;
struct Entity3 {
    int update_callback;
    void *character;
    char reserved08[0x48];
    Inner data;
    char reserveda8[0xb4];
    unsigned short action_step;
};
typedef struct Sub_22ac20 {
    char pad0[0x10];
    int f10;
} Sub_22ac20;
typedef struct Obj_22ac20 {
    char update_callback[4];
    char *character;
    char pad1[8];
    float target_position[4];
    char pad2[0x30];
    Sub_22ac20 s;
    char pad3[0xf8];
    unsigned short action_step;
} Obj_22ac20;

typedef struct Sub_22b8b0 {
    char pad0[0x10];
    int current_animation;
    unsigned int behaviour_flags;
    char pad1[0x50];
    int sound_action_is_shaking;
} Sub_22b8b0;
typedef struct Obj_22b8b0 {
    char update_callback[4];
    Character *character;
    char pad1[0x8];
    Vec4 target_position;
    char pad2[0x30];
    Sub_22b8b0 s;
    char pad4[0xa0];
    unsigned short action_step;
} Obj_22b8b0;
struct Bone22 {
    int f00;
    struct Bone22 *next;
    char pad08[0x38];
    float f40[4];
};
struct Sub22B {
    char pad0[0x40];
    float f40[4];
    char pad50[0x30];
    struct Bone22 *bone;
};
struct Obj22B {
    char pad0[0x4];
    struct Sub22B *sub;
    char pad8[0x48];
    float matrices[13][4];
};

/* Layout, argument roles, and callee declarations are provisional. */
/* Timing and animation state fields inferred. */
/* Field roles, layout, and linked declarations are provisional. */
/* Animation and event fields inferred. mall_b_02 provides a one-word stage setter. */

typedef struct Obj_22bc50 {
    char update_callback[0x4];
    Character *character;
    char pad1[0x48];
    char f50[0xd0];
} Obj_22bc50;
typedef struct Idx3 {
    int a[3];
} Idx3;
typedef struct Obj_22c030 {
    char update_callback[0x4];
    Character *character;
    char pad1[0x48];
    char f50[0x10a];
    unsigned short action;
} Obj_22c030;
typedef struct Idx5 {
    int a[5];
} Idx5;
typedef struct Obj_22c200 {
    char update_callback[4];
    void *character;
    char pad1[8];
    float target_position[4];
    char pad2[0x30];
    Sub_22ac20 s;
    char pad3[0xf8];
    unsigned short action_step;
} Obj_22c200;
typedef struct { char reserved[0x10]; int action; } State_22c410;
typedef struct {
    int update_callback;
    Character *character;
    float reserved[2];
    float target_position[4];
    char padding[0x30];
    State_22c410 state;
    char rest[0xf8];
    unsigned short action_step;
} Object_22c410;
typedef struct {
    int data[4], current_animation, behaviour_flags, spare[8]; float action_timer;
    int state[9], counter, area_attack_is_shaking;
} Work_22ce70;
typedef struct {
    int update_callback; Character *character;
    int header[2], params[16];
    Work_22ce70 work;
    char extra[0x15c-0x50-sizeof(Work_22ce70)];
    unsigned short action_step;
} Event;
typedef struct {
    char reserved[0x14];
    unsigned int behaviour_flags;
    short flinch_speed_offset;
    char padding[0x52];
    float elapsed;
} State_22d430;
typedef struct {
    int update_callback;
    Character *character;
    char reserved[0x48];
    State_22d430 state;
    char padding[0x9c];
    unsigned short action_step;
} Object_22d430;

typedef struct Work_22ddf0 {
    char pad0[0x14];
    int behaviour_flags;
    short flinch_speed_offset;
    char pad1[0x52];
    float f6c;
} Work_22ddf0;
typedef struct Obj_22ddf0 {
    int update_callback;
    Character *character;
    char pad0[0x48];
    Work_22ddf0 f50;
    char pad1[0x9c];
    unsigned short action_step;
} Obj_22ddf0;
typedef struct {
    char beforeBase[8];
    float base;
    int unused,motion;
    unsigned flags;
    union { int state; short blend; } effect;
    char beforeExtra[0x2c];
    float extra;
    char beforeTimer[0x20];
    float timer;
    char beforeEnd[0x20];
    float end;
} Frame_22df70;
typedef struct {
    int update_callback;
    float *character;
    char pad[0x48];
    Frame_22df70 frame;
    char gap[0x78];
    unsigned short action_step;
} Entity_22df70;
typedef struct { char data[20]; unsigned behaviour_flags; char fields[68]; unsigned short id; } Work_22e270;
typedef struct {
    int update_callback;
    Character *character;
    char data[72];
    Work_22e270 work;
    unsigned char reservedState[262 - sizeof(Work_22e270)];
    unsigned short state, reserved[2], action_step;
} State_22e270;

typedef struct {
    unsigned char fields[0x2c];
    float rise;
} Trajectory;
typedef struct {
    int update_callback;
    Character *character;
    unsigned char reserved08[0x18];
    Vector destination;
    unsigned char reserved30[0x20];
    Trajectory trajectory;
    unsigned char reserved80[0xdc];
    unsigned short action_step;
} Actor_22e450;

typedef struct { int fields[3]; } Entry;
struct Entity2 {
    char pad[180];
    int area_attack_is_shaking;
    int sound_action_is_shaking;
    char reservedbc[0x9e];
    unsigned short action;
};
typedef struct {
    char pad0[0x54];
    int f54;
    int f58;
} Sub_22e840;
typedef struct {
    int f0;
    char *f4;
    char pad8[0x48];
    Sub_22e840 f50;
} Obj_22e840;
typedef struct { char pad[0x54]; int state; void *channel; } Entity_22e8f0;
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: smb_resume_loop_sound @ 0x0022e940 (40 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): 1b19fe1a0046ab126f50395ddb72e3aadda1168ff5add8cbb16c6f51c9e60a33
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
typedef struct { u8 pad[0x54]; u32 loop_sound_state; } Sub_22e940;
typedef struct { u8 pad[0x50]; Sub_22e940 sub; } S_22e940;
typedef struct { char pad[0x54]; int loop_sound_state; int loop_sound_handle; } Inner_22e970;
 typedef struct { char pad[0x50]; Inner_22e970 data; } S_22e970;

extern int rand(void);
extern void sceVu0ApplyMatrix(void *, const void *, const void *);
extern void sceVu0AddVector(Vector *, const Vector *, const Vector *);
extern void sceVu0CopyVector(void *, const void *);
extern void sceVu0CopyMatrix(Matrix *, const Matrix *);
extern float cosf(float);
extern float sinf(float);
extern float fmodf(float, float);
extern int sound_se_play_at(int, void *, int, int, float, float);
extern int sound_se_update_at(int, float, void *, int, int, int, float);
extern void player_get_position(void *);
extern int player_get_weapon(void);
extern void math_matrix_rotate_y(Matrix *, const Matrix *, float);
extern float math_random_float(void);
extern int collision_add_body(const Shape *, const Shape *, void *, void (*)(void), int);
extern void collision_ray_test(Hit *, void *, const Vector *, const Vector *, unsigned);
extern void *character_get_animation_data(void *);
extern void character_set_update_callback(Ent *, void *);
extern void character_start_animation(void *, int, int, const void *, void *);
extern void character_set_animation_speed(void *, short angle);
extern void character_pause_animation(Character *);
extern void character_resume_animation(Character *);
extern int character_is_animation_finished(void *);
extern unsigned short character_get_animation_frame(void *);
extern void battle_clear_hit(void *);
extern int battle_queue_attack_directed(Character *, void *, void *, int);
extern void battle_collect_hits(Character *);
extern void enemy_clear_hit_result(Damage *);
extern void enemy_save_previous_transform(Sub_2261a0 *);
extern int enemy_can_see_player_unobstructed(void *, const void *, float, float, float);
static void enemy_set_state(Obj_22b8b0 *obj, int arg);
static void enemy_set_action(Obj_22b8b0 *obj, int arg);
extern int smb_start_animation_callback_alt;
extern int smb_update_alt;
extern void smb_update_alert(Controller *ctrl);
extern void smb_set_alert(struct S *p);
extern void smb_update_damage(State_226370 *s,Params *cfg);
extern void smb_update_height(Actor *actor, void *unused2);
extern void smb_update_center_point(Pose_2268a0 *pose, float height);
extern void smb_update_collision(Actor_226940 *actor, const Arg *tuning);
extern void smb_choose_leave_action(Obj_2283c0 *a0, void *unused2);
extern void smb_choose_next_action(unsigned char *p, void *unused2);
extern void smb_update_attack_points(struct Obj22B *a0, Params *config);
extern void smb_queue_contact_attacks(Obj_22bc50 *a0, Arg *a1);
extern void smb_queue_follow_up_attacks(Obj_22bc50 *a0, Arg *a1);
extern void smb_queue_body_attacks(Obj_22c030 *a0, Arg *a1);
extern void smb_start_loop_sound(Entity3 *p);
extern void smb_update_loop_sound(Obj_22e840 *o);
extern void smb_stop_loop_sound(Entity_22e8f0 *p);
extern Entity2 *enemy_find_by_kind(int,int);
extern void enemy_set_update_callback(Obj *, void *);
extern void effect_request_hit_impact(Damage *,float *,int);
extern Entry enemy_animation_table[];
extern const char smb_start_animation_clip[];
extern unsigned char smb_low_action_level_params[];
extern unsigned char smb_action_level_two_params[];
extern unsigned char smb_action_level_three_params[];
extern unsigned char smb_action_level_four_params[];
extern int smb_attack_107_ray_joint_index;
extern int smb_attack_108_ray_joint_index;
extern const Vector smb_attack_ray_end_offset;
extern const Vector smb_attack_ray_side_shift;
extern float smb_attack_ray_end_spread;
extern int smb_attack_109_ray_joint_index;
extern float smb_attack_ray_height_shift;
extern StateFn smb_action_handlers[];
extern int smb_height_joint_index;
extern const float smb_position_body_height;
extern const int smb_first_collision_joint_index;
extern const int smb_second_collision_joint_index;
extern const int smb_third_collision_joint_index;
extern const int smb_fourth_collision_joint_index;
extern const float smb_fourth_collision_body_height;
extern const int smb_fifth_collision_joint_index;
extern const float smb_fifth_collision_body_height;
extern const int smb_sixth_collision_joint_index;
extern const float smb_sixth_collision_body_height;
extern const int smb_seventh_collision_joint_index;
extern const float smb_seventh_collision_body_height;
extern const int smb_eighth_collision_joint_index;
extern Idx3 smb_contact_attack_joint_table;
extern float smb_contact_attack_radius_table[3];
extern Idx3 smb_follow_up_attack_joint_table;
extern float smb_follow_up_attack_radius_table[3];
extern Idx5 smb_body_attack_joint_table;
extern float smb_body_attack_radius_table[5];
extern short smb_death_animation_speed;
extern int smb_animation_pause_is_requested;
extern int smb_animation_resume_is_requested;
extern int smb_frame_pause_is_armed;
extern int smb_animation_current_frame;
extern int smb_animation_pause_frame;
extern int smb_attack_105_ray_joint_index;
extern float smb_attack_101_ray_end_shift;
extern float smb_attack_107_ray_end_shift;
extern float smb_cross_two_rows_b_past_end_count;
extern float smb_cross_two_rows_b_z_length;
extern float smb_cross_two_rows_b_z_moved;
extern float smb_cross_one_row_b_past_end_count;
extern float smb_cross_one_row_b_z_length;
extern float smb_cross_one_row_b_z_moved;
extern float smb_cross_two_rows_a_past_end_count;
extern float smb_cross_two_rows_a_z_length;
extern float smb_cross_two_rows_a_z_moved;
extern float smb_cross_one_row_a_past_end_count;
extern float smb_cross_one_row_a_z_length;
extern float smb_cross_one_row_a_z_moved;
extern void OVL_01f6ddb0(int);

void smb_update_loop_sound(Obj_22e840 *o) {
    Sub_22e840 *s = &o->f50;
    switch (s->f54) {
    case 0:
        s->f58 = smb_play_sound(0x42B8, 1.0f, o->f4 + 0x20);
        if (s->f58 != -1) {
            s->f54 = 1;
        }
        break;
    case 1:
        sound_se_update_at(0x42B8, 1.0f, o->f4 + 0x20, 0, 0, s->f58, 10000.0f);
        break;
    case 2:
        break;
    }
}

void smb_update_animation_pause(int arg0) {
    smb_animation_current_frame = character_get_animation_frame((void *)arg0);
    if (smb_frame_pause_is_armed != 0 && smb_animation_current_frame == smb_animation_pause_frame) {
        smb_frame_pause_is_armed = 0;
        smb_animation_pause_is_requested = 1;
    }
    if (smb_animation_pause_is_requested != 0) {
        character_pause_animation((Character *)arg0);
        smb_animation_pause_is_requested = 0;
    }
    if (smb_animation_resume_is_requested != 0) {
        character_resume_animation((Character *)arg0);
        smb_animation_resume_is_requested = 0;
    }
}

const void *smb_get_level_params(void)
{
    unsigned mode = (unsigned char)game_data_get_action_level();
    switch (mode) {
    case 0: case 1: return smb_low_action_level_params;
    case 4: return smb_action_level_four_params;
    case 2: return smb_action_level_two_params;
    case 3: default: return smb_action_level_three_params;
    }
}

void smb_init(Obj *a0) {
    const unsigned int *s2 = smb_get_level_params();
    Sub *s0 = &a0->s;
    float f20 = 1.0f;
    if (rand() % 2 != 0) {
        f20 = -1.0f;
    }
    enemy_set_update_callback(a0, &smb_update_alt);
    enemy_set_action((Obj_22b8b0 *)a0, 1);
    a0->character->health = a0->character->max_health = (float)(*s2) + 150.0f * f20 * math_random_float();
    a0->f150 = 0;
    character_set_update_callback(a0->character, &smb_start_animation_callback_alt);
    smb_clear_alert((unsigned char *)a0);
    s0->width_scale = 1.0f;
    s0->height_scale = 1.0f;
    s0->body_height = 600.0f * s0->height_scale;
    s0->f20 = 750.0f;
}

/* SH3_RODATA 0x003c4880 */
void smb_get_attack_ray(Vector *origin, Vector *direction, Pose *pose, int part)
{
    Vector from, to, delta;
    Matrix actor, local;
    Vector spacing, shift;
    int index, count;
    JointView *joint;
    spacing = smb_attack_ray_end_offset;
    shift = smb_attack_ray_side_shift;
    sceVu0CopyMatrix(&actor, &pose->world_matrix);
    joint = pose->first_joint;
    switch (part) {
    case 101: case 102:
        shift.v[0] *= -1.0f;
    case 105: case 106:
        count = smb_attack_105_ray_joint_index;
        break;
    case 103:
        shift.v[0] *= -1.0f;
    case 107:
        count = smb_attack_107_ray_joint_index;
        break;
    case 104:
        shift.v[0] *= -1.0f;
    case 108:
        count = smb_attack_108_ray_joint_index;
        break;
    case 109:
        count = smb_attack_109_ray_joint_index;
        spacing.v[2] = 600.0f;
        spacing.v[0] = 0.0f;
        shift.v[0] = 500.0f;
        shift.v[2] = 300.0f;
        break;
    case 90: case 94:
        spacing.v[0] = 0.0f;
        count = 14;
        shift.v[0] = 0.0f;
        spacing.v[2] = 600.0f;
        shift.v[2] = 0.0f;
        break;
    case 91: case 95:
        spacing.v[0] = 0.0f;
        count = 14;
        shift.v[0] = 0.0f;
        spacing.v[2] = -600.0f;
        shift.v[2] = 0.0f;
        break;
    case 92: case 96:
        spacing.v[0] = 0.0f;
        count = 14;
        shift.v[0] = 0.0f;
        spacing.v[2] = 600.0f;
        shift.v[2] = 0.0f;
        shift.v[1] = smb_attack_ray_height_shift;
        break;
    case 93: case 97:
        spacing.v[0] = 0.0f;
        count = 14;
        shift.v[0] = 0.0f;
        spacing.v[2] = -600.0f;
        shift.v[2] = 0.0f;
        shift.v[1] = smb_attack_ray_height_shift;
        break;
    default:
        count = smb_attack_109_ray_joint_index;
        break;
    }
    for (index = 0; index < count; ++index)
        joint = joint->next;
    sceVu0CopyMatrix(&local, &joint->transform);
    sh3_copy_quad(&from, &joint->transform.row[3]);
    sceVu0AddVector(&from, &from, &shift);
    local.row[3].v[3] = 1.0f;
    local.row[3].v[2] = 0.0f;
    local.row[3].v[1] = 0.0f;
    local.row[3].v[0] = 0.0f;
    sceVu0ApplyMatrix(&from, &actor, &from);
    sh3_copy_quad(origin, &from);
    sceVu0ApplyMatrix(&to, &local, &spacing);
    to.v[0] += joint->transform.row[3].v[0];
    to.v[1] += joint->transform.row[3].v[1];
    to.v[2] += joint->transform.row[3].v[2];
    to.v[3] = joint->transform.row[3].v[3];
    switch (part) {
    case 101:
        shift.v[0] += smb_attack_101_ray_end_shift;
        break;
    case 107:
        shift.v[0] += smb_attack_107_ray_end_shift;
        break;
    case 104:
        shift.v[0] += smb_attack_ray_end_spread;
        break;
    case 108:
        shift.v[0] -= smb_attack_ray_end_spread;
        break;
    }
    sceVu0AddVector(&to, &to, &shift);
    sceVu0ApplyMatrix(&to, &actor, &to);
    from.v[1] = 500.0f;
    to.v[1] = 500.0f;
    sh3_vec_direction(&from, &to, &delta);
    sh3_vu_normalize3(direction, &delta);
}

void smb_start_animation_callback(Object *object)
{
    switch (object->phase) {
    case 0:
        character_start_animation(object, 0, 0, smb_start_animation_clip, character_get_animation_data(object));
        ++object->phase;
        break;
    case 1:
        break;
    }
}

void smb_update(unsigned char *arg0) {
    Params *ctx = (Params *)smb_get_level_params();
    State *st = (State *)(arg0 + 0x50);
    Sub_2261a0 *sub;
    game_data_add_time(0);
    enemy_save_previous_transform(*(Sub_2261a0 **)(arg0 + 4));
    st->f64 = 0;
    st->f68 = 0;
    st->f14 &= ~0x10;
    smb_update_attack_points((struct Obj22B *)arg0, ctx);
    smb_update_damage((State_226370 *)arg0, ctx);
    sub = *(Sub_2261a0 **)(arg0 + 4);
    character_set_scale_by_id(sub->kind, sub->id, st->f24, st->f28, st->f24);
    smb_action_handlers[*(unsigned short *)(arg0 + 0x15A)](arg0, ctx);
    st->f60 += frame_get_seconds();
    smb_update_center_point((Pose_2268a0 *)(*(Sub_2261a0 **)(arg0 + 4)), ctx->f10 * ctx->fc);
    smb_update_loop_sound((Obj_22e840 *)arg0);
}

void smb_update_alert(Controller *ctrl)
{
    State_226290 *s = &ctrl->data;
    if (ctrl->alert_level == 2) {
        float dt = frame_get_seconds();
        s->alert_timer += dt;
        if (!(s->alert_timer < 20.0f)) smb_set_alert((struct S *)ctrl);
    } else if (ctrl->alert_level == 1) {
        float dt = frame_get_seconds();
        s->alert_timer += dt;
        if (!(s->alert_timer < 20.0f)) smb_clear_alert((unsigned char *)ctrl);
    }
}

/* Field types and callback signatures are inferred from register use. */

void smb_clear_alert(unsigned char * object0)
{
    *(short *)(object0 + 0x15e) = 0;
    *(int *)(object0 + 0x80) = 0;
}

 void smb_set_alert(struct S *p) { p->state = 1; p->x = 0; }

/* SH3_RODATA 0x003c48d0 */
/* SH3_RODATA 0x003c4900 */
/* SH3_RODATA 0x003c4930 */
void smb_update_damage(State_226370 *s,Params *cfg)
{
    extern void enemy_set_action(State_226370 *,u16);
    extern void smb_choose_next_action(State_226370 *,Params *);
    Action *a=&s->action;
    Character *body=s->character;
    Damage *h=&body->damage;
    int kind;
    float scale=1.0f;
    int light=39,ignore=0,blocked=0,heavy=42,special=45,action=39,skip=0;
    battle_collect_hits(body);
    kind=battle_attack_get_hit_type(h->attack);
    switch(s->state){
    case 3: case 4:
        ignore=1;
        break;
    case 5: blocked=1;
    case 0: case 8:
        light=39; heavy=42; special=45;
        break;
    case 6: blocked=1;
    case 1: case 9:
        light=41; heavy=44; special=46;
        break;
    case 7: blocked=1;
    case 2: case 10:
        light=40; heavy=43; special=47;
        break;
    case 11: default:
        light=39; heavy=42;
        break;
    }
    switch(kind){
    case 0:
        a->combo_hit_is_counted=0;
        skip=1;
        break;
    case 1: case 2:
        action=light;
        break;
    case 3: case 4: case 5: case 6: case 7:
        action=heavy;
        break;
    case 8:
        switch(s->state){
        case 0: case 1: case 2: action=special; break;
        default: ignore=1;
        }
        break;
    default: skip=1;
    }
    switch(kind){
    case 8:
        a->combo_hit_limit=cfg->special;
        break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    default:
        a->combo_hit_limit=cfg->limit;
    }
    if(blocked && player_get_weapon()==9) blocked=0;
    if(!blocked && !skip){
        if(a->behaviour_flags&8){
            ignore=1;
            scale=0.1f;
            if(h->health-h->amount*scale>0) h->health-=h->amount*scale;
        }else{
            switch(kind){
            case 8:
                a->rapid_hit_count++;
                if(a->rapid_hit_count%2==0) a->rapid_hit_count=0;
                break;
            }
            if(a->behaviour_flags&4) ignore=1;
            else{
                if(a->combo_timer<cfg->window){
                    if(!a->combo_hit_is_counted){
                        a->combo_hit_count+=1;
                        a->combo_hit_is_counted=1;
                        a->combo_timer=0;
                    }
                }else{
                    a->combo_hit_count=0;
                    a->combo_timer=0;
                }
                h->health-=h->amount*scale;
            }
        }
        smb_clear_shared_flag_6(s);
        if(h->health<=0){
            h->health=-1;
            enemy_set_action(s,48);
        }else{
            if(!ignore) enemy_set_action(s,action);
            if(a->combo_hit_count>=a->combo_hit_limit){
                a->behaviour_flags|=1;
                a->combo_hit_count=0;
                if(!ignore) smb_choose_next_action(s,cfg);
            }
            a->flinch_speed_offset=0;
            player_get_position(s->target_position);
            if(player_get_weapon()==8) effect_request_hit_impact(h,h->direction.v,0);
            effect_request_blood_hit(h,h->direction.v,body,0);
        }
    }
    a->combo_timer+=frame_get_seconds();
    a->seconds_since_attack+=frame_get_seconds();
    if(kind) a->last_hit_type=h->attack;
    enemy_clear_hit_result(h);
    if(h->hit_state==2 || h->hit_state==3) h->hit_state=0;
}

 void smb_clear_shared_flag_6(void *object) { enemy_clear_shared_flag_6(object); }

/* Position of the joint whose depth below the root is set globally. */
static inline void jointPosition(Vector *out, Skeleton *skeleton)
{
    Joint_226800 *joint = skeleton->root;
    int i;

    for (i = 0; i < smb_height_joint_index; i++)
        joint = joint->next;
    sh3_copy_quad(out, &joint->position);
}
void smb_update_height(Actor *actor, void *unused2)
{
    HeightState *state = &actor->state;
    Vector position;

    jointPosition(&position, actor->character);
    state->height = -position.v[1];
}

static inline void transform(const Joint_2268a0 *joint, const Matrix *matrix, Vector *output)
{
    sceVu0ApplyMatrix(output, matrix, &joint->position);
}
void smb_update_center_point(Pose_2268a0 *pose, float height)
{
    Matrix matrix;
    Vector position;
    int i;
    Joint_2268a0 *joint;
    sceVu0CopyMatrix(&matrix, &pose->world_matrix);
    for (i = 0, joint = pose->first_joint; i < 16; ++i)
        joint = joint->next;
    transform(joint, &matrix, &position);
    sh3_copy_quad(&pose->body_center, &position);
    pose->body_center.v[1] -= height;
}

/* SH3_RODATA 0x003c4960 */
static inline float wrap_heading(float heading)
{
    const float pi = 3.1415927f;
    const float circle = 6.2831855f;
    if (!(heading <= 0.0f)) {
        heading = fmodf(heading, circle);
        if (!(heading <= pi))
            heading -= circle;
    } else {
        heading = fmodf(heading, -circle);
        if (heading < -pi)
            heading += circle;
    }
    return heading;
}
static inline Node *find_node(Node *node, int count)
{
    int i;
    for (i = 0; i < count; ++i)
        node = node->next;
    return node;
}
void smb_update_collision(Actor_226940 *actor, const Arg *tuning)
{
    Shape first, second;
    Matrix rotation;
    Vector offset;
    /* Independent stores and declarations below are ordered to match the
       original register choice; the order has no other meaning. */
    Work *work = &actor->work;
    int handle;
    int group = 0;
    Motion *motion = actor->character;
    int sweep = 0;
    int front = 0;
    int rear = 0;

    sh3_vu_identity4(&rotation);
    math_matrix_rotate_y(&rotation, &rotation, actor->character->yaw);
    first.kind = 1;
    first.shape = 3;
    second.shape = 3;
    first.group = 4;
    second.group = 4;
    first.mask = 0x1000;
    second.mask = 0x1000;
    second.kind = 1;
    work->behaviour_flags &= ~8U;
    switch (actor->action) {
    case 0: case 1: case 2: case 5: case 9: case 10: case 11: case 12: case 13: case 14:
        break;
    case 6: case 7: case 8:
        front = 1;
        break;
    case 0x30:
        group = 1;
        /* Fall through. */
    default:
        if (!(work->behaviour_flags & 4U))
            front = 1;
        break;
    }

    if (front) {
        float angle = tuning->angle;
        float distance = tuning->distance;
        float heading;
        switch (actor->state) {
        case 0: case 5: case 8:
            heading = wrap_heading(motion->yaw);
            break;
        case 1: case 6: case 9:
            heading = wrap_heading(motion->yaw - tuning->sideAngle);
            break;
        case 2: case 7: case 10:
            heading = wrap_heading(motion->yaw + tuning->sideAngle);
            break;
        default:
            heading = wrap_heading(motion->yaw);
            break;
        }
        if (!group) {
            if (enemy_can_see_player_unobstructed(motion, &motion->position, heading, angle, distance)) {
                sweep = 1;
            } else {
                rear = 1;
                work->behaviour_flags |= 8U;
            }
        }
    } else {
        rear = sweep = 1;
        work->behaviour_flags |= 8U;
    }

    /* Only the Y and W lanes of the extents are defined by this function. */
    offset.v[0] = 0.0f;
    offset.v[2] = -100.0f * work->width_scale;
    offset.v[3] = 1.0f;
    offset.v[1] = -200.0f;
    sh3_transform_vector(&offset, &rotation, &offset);
    sh3_vec_add(&offset, &actor->character->position, &first.center);
    first.extent.v[1] = first.center.v[1] - smb_position_body_height;
    first.extent.v[3] = 0.0f;
    sh3_copy_quad(&second.center, &actor->character->position);
    second.extent.v[1] = second.center.v[1] - smb_position_body_height;
    second.extent.v[3] = 0.0f;
    handle = collision_add_body(&first, &second, actor->character, smb_collision_callback, 0);

    if (!(work->behaviour_flags & 0x10U)) {
        front = 0;
        smb_queue_body_attacks((Obj_22c030 *)actor, (Arg *)tuning);
    }

    {
        Matrix matrix;
        Vector point;
        sceVu0CopyMatrix(&matrix, &motion->world_matrix);
        sceVu0ApplyMatrix(&point, &matrix, &find_node(motion->first_joint, smb_first_collision_joint_index)->position);
        sh3_copy_quad(&first.center, &point);
        sh3_copy_quad(&second.center, &point);
        first.center.v[1] = actor->character->position.v[1];
        first.extent.v[1] -= 500.0f;
        if (front)
            first.extent.v[3] = 300.0f;
        else
            first.extent.v[3] = 0.0f;
        second.center.v[1] = actor->character->position.v[1];
        second.extent.v[1] -= 500.0f;
        if (sweep)
            second.extent.v[3] = 450.0f;
        else
            second.extent.v[3] = 0.0f;
        collision_add_body(&first, &second, actor->character, smb_collision_callback, handle);
    }

    {
        Matrix matrix;
        Vector point;
        sceVu0CopyMatrix(&matrix, &motion->world_matrix);
        sceVu0ApplyMatrix(&point, &matrix, &find_node(motion->first_joint, smb_second_collision_joint_index)->position);
        sh3_copy_quad(&first.center, &point);
        sh3_copy_quad(&second.center, &point);
        first.center.v[1] = actor->character->position.v[1];
        if (front)
            first.extent.v[3] = 350.0f;
        else
            first.extent.v[3] = 0.0f;
        second.center.v[1] = actor->character->position.v[1];
        if (sweep)
            second.extent.v[3] = 300.0f;
        else
            second.extent.v[3] = 0.0f;
        collision_add_body(&first, &second, actor->character, smb_collision_callback, handle);
    }

    {
        Matrix matrix;
        Vector point;
        sceVu0CopyMatrix(&matrix, &motion->world_matrix);
        sceVu0ApplyMatrix(&point, &matrix, &find_node(motion->first_joint, smb_third_collision_joint_index)->position);
        sh3_copy_quad(&first.center, &point);
        sh3_copy_quad(&second.center, &point);
        first.center.v[1] = actor->character->position.v[1];
        if (front)
            first.extent.v[3] = 350.0f;
        else
            first.extent.v[3] = 0.0f;
        second.center.v[1] = actor->character->position.v[1];
        if (sweep)
            second.extent.v[3] = 300.0f;
        else
            second.extent.v[3] = 0.0f;
        collision_add_body(&first, &second, actor->character, smb_collision_callback, handle);
    }

    {
        Matrix matrix;
        Vector point;
        float height;
        sceVu0CopyMatrix(&matrix, &motion->world_matrix);
        sceVu0ApplyMatrix(&point, &matrix, &find_node(motion->first_joint, smb_fourth_collision_joint_index)->position);
        sh3_copy_quad(&first.center, &point);
        sh3_copy_quad(&second.center, &point);
        height = smb_fourth_collision_body_height;
        first.extent.v[1] = first.center.v[1] - height;
        if (front)
            first.extent.v[3] = 400.0f;
        else
            first.extent.v[3] = 0.0f;
        second.extent.v[1] = second.center.v[1] - height;
        if (rear)
            second.extent.v[3] = 400.0f;
        else
            second.extent.v[3] = 0.0f;
        collision_add_body(&first, &second, actor->character, smb_collision_callback, handle);
    }

    {
        Matrix matrix;
        Vector point;
        float height;
        sceVu0CopyMatrix(&matrix, &motion->world_matrix);
        sceVu0ApplyMatrix(&point, &matrix, &find_node(motion->first_joint, smb_fifth_collision_joint_index)->position);
        sh3_copy_quad(&first.center, &point);
        sh3_copy_quad(&second.center, &point);
        height = smb_fifth_collision_body_height;
        first.extent.v[1] = first.center.v[1] - height;
        if (front)
            first.extent.v[3] = 500.0f;
        else
            first.extent.v[3] = 0.0f;
        second.extent.v[1] = second.center.v[1] - height;
        if (rear)
            second.extent.v[3] = 500.0f;
        else
            second.extent.v[3] = 0.0f;
        collision_add_body(&first, &second, actor->character, smb_collision_callback, handle);
    }

    {
        Matrix matrix;
        Vector point;
        float height;
        sceVu0CopyMatrix(&matrix, &motion->world_matrix);
        sceVu0ApplyMatrix(&point, &matrix, &find_node(motion->first_joint, smb_sixth_collision_joint_index)->position);
        sh3_copy_quad(&first.center, &point);
        sh3_copy_quad(&second.center, &point);
        first.center.v[1] += 250.0f;
        first.extent.v[1] = first.center.v[1] - (height = smb_sixth_collision_body_height);
        if (front)
            first.extent.v[3] = 700.0f;
        else
            first.extent.v[3] = 0.0f;
        second.center.v[1] += 250.0f;
        second.extent.v[1] = second.center.v[1] - height;
        if (rear)
            second.extent.v[3] = 700.0f;
        else
            second.extent.v[3] = 0.0f;
        collision_add_body(&first, &second, actor->character, smb_collision_callback, handle);
    }

    {
        Matrix matrix;
        Vector point;
        float height;
        sceVu0CopyMatrix(&matrix, &motion->world_matrix);
        sceVu0ApplyMatrix(&point, &matrix, &find_node(motion->first_joint, smb_seventh_collision_joint_index)->position);
        sh3_copy_quad(&first.center, &point);
        sh3_copy_quad(&second.center, &point);
        first.center.v[1] += 375.0f;
        first.extent.v[1] = first.center.v[1] - (height = smb_seventh_collision_body_height);
        if (front)
            first.extent.v[3] = 600.0f;
        else
            first.extent.v[3] = 0.0f;
        second.center.v[1] += 375.0f;
        second.extent.v[1] = second.center.v[1] - height;
        if (rear)
            second.extent.v[3] = 600.0f;
        else
            second.extent.v[3] = 0.0f;
        collision_add_body(&first, &second, actor->character, smb_collision_callback, handle);
    }

    {
        Matrix matrix;
        Vector point;
        sceVu0CopyMatrix(&matrix, &motion->world_matrix);
        sceVu0ApplyMatrix(&point, &matrix, &find_node(motion->first_joint, smb_eighth_collision_joint_index)->position);
        sh3_copy_quad(&first.center, &point);
        sh3_copy_quad(&second.center, &point);
        first.center.v[1] = actor->character->position.v[1];
        first.extent.v[1] += 500.0f;
        if (front)
            first.extent.v[3] = 500.0f;
        else
            first.extent.v[3] = 0.0f;
        second.center.v[1] = actor->character->position.v[1];
        second.extent.v[1] += 500.0f;
        if (rear)
            second.extent.v[3] = 500.0f;
        else
            second.extent.v[3] = 0.0f;
        collision_add_body(&first, &second, actor->character, smb_collision_callback, handle);
    }
}

void smb_collision_callback(void) {}

void smb_action_start(void *p) {
     OVL_01f6ddb0(1); enemy_set_action(p,1); }

void smb_action_prepare_appear(Entity *p,void *context)
{
    extern void smb_update_height(Entity *,void *);
    Frame *frame=&p->frame;
    float delta;
    switch(p->action_step){
    case 0:
        frame->phase_timer=0.0f;
        smb_play_animation((char *)p,0x1479,1);
        p->character[0x104/4]=0.0f;
        ++p->action_step;
    case 1:
        enemy_set_action((Obj_22b8b0 *)p,2);
        break;
    }
    delta=frame_get_seconds();
    frame->phase_timer=frame->phase_timer+delta;
    smb_update_height(p,context);
    smb_update_collision((Actor_226940 *)p,(const Arg *)context);
}

void smb_action_wait_to_appear(Entity_227a10 *p,void *context)
{
    extern unsigned rand(void);
    extern float smb_arena_positions[][4];
    extern void smb_update_height(Entity_227a10 *,void *);
    Frame_227a10 *f=&p->frame;
    float *a=p->character;
    switch(p->action_step){
    case 0:
        f->phase_timer=0.0f;
        smb_play_animation((char *)p,0x1477,1);
        battle_release_player();
        ++p->action_step;
        break;
    case 1:
        if(!enemy_test_shared_flags(0x1a) && !(f->phase_timer<=0.5f)){
            int i=rand()%6;
            sceVu0CopyVector(a+8,smb_arena_positions[i]);
            if(i>2) a[13]=1.5707964f;
            else a[13]=-1.5707964f;
            enemy_set_action((Obj_22b8b0 *)p,9);
            f->current_spot=(short)i;
        }
        break;
    }
    f->phase_timer+=frame_get_seconds();
    smb_update_height(p,context);
    smb_update_collision((Actor_226940 *)p,(const Arg *)context);
}

#pragma divbyzerocheck on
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
void smb_action_idle_center(State_227b60 *s,Config *cfg)
{
    extern void smb_choose_leave_action(State_227b60 *,Config *);
    extern void smb_update_height(State_227b60 *,Config *);
    Action_227b60 *a=&s->action;
    float *p=s->character;
    smb_update_alert((Controller *)s);
    a->behaviour_flags|=16;
    switch(s->action_step){
    case 0:
        smb_play_animation((char *)s,0x1479,1);
        enemy_set_state((Obj_22b8b0 *)s,0);
        a->action_timer=0;
        smb_stop_loop_sound((Entity_22e8f0 *)s);
        s->action_step++;
        if(a->behaviour_flags&4) enemy_set_action((Obj_22b8b0 *)s,8);
        break;
    case 1: {
        int left,right;
        float distance,range,l,r,wideL,side,arc,wideR;
        if(enemy_test_shared_flags(26)){
            smb_choose_leave_action(s,cfg);
            break;
        }
        left=0;
        right=0;
        l=wrap(p[13]+cfg->f[15]);
        r=wrap(p[13]-cfg->f[15]);
        distance=cfg->f[13];
        range=cfg->f[14];
        wrap(p[13]+cfg->f[18]);
        wrap(p[13]-cfg->f[18]);
        wrap(p[13]+cfg->f[21]);
        wrap(p[13]-cfg->f[21]);
        wideL=wrap(p[13]+cfg->f[24]);
        wideR=wrap(p[13]-cfg->f[24]);
        side=cfg->f[22];
        arc=cfg->f[23];
        if(a->current_spot==0 || a->current_spot==5) right=1;
        else if(a->current_spot==2 || a->current_spot==3) left=1;
        else left=right=1;
        if(enemy_can_see_player_unobstructed(p,p+8,r,distance,range)){
            enemy_set_action((Obj_22b8b0 *)s,33);
            break;
        }
        if(enemy_can_see_player_unobstructed(p,p+8,wideR,side,arc) && right){
            enemy_set_action((Obj_22b8b0 *)s,31);
            break;
        }
        if(enemy_can_see_player_unobstructed(p,p+8,l,distance,range)){
            enemy_set_action((Obj_22b8b0 *)s,29);
            break;
        }
        if(enemy_can_see_player_unobstructed(p,p+8,wideL,side,arc) && left){
            enemy_set_action((Obj_22b8b0 *)s,27);
            break;
        }
        if(a->seconds_since_area_attack>cfg->f[63] && enemy_can_see_player_unobstructed(p,p+8,p[13],cfg->f[28],cfg->f[29])
            && rand()%cfg->u[54]==0){
            enemy_set_action((Obj_22b8b0 *)s,34);
            break;
        }
        if(enemy_can_see_player_unobstructed(p,p+8,p[13],cfg->f[11],cfg->f[12])){
            enemy_set_action((Obj_22b8b0 *)s,36);
            break;
        }
        if(a->action_timer>cfg->f[53]){
            if(rand()%2) enemy_set_action((Obj_22b8b0 *)s,23);
            else smb_choose_leave_action(s,cfg);
        }
        break;
    }
    }
    a->action_timer+=frame_get_seconds();
    smb_update_height(s,cfg);
    smb_update_collision((Actor_226940 *)s,(const Arg *)cfg);
}
#pragma divbyzerocheck reset

/* SH3_RODATA 0x003c4990 */
void smb_choose_leave_action(Obj_2283c0 *a0, void *unused2) {
    Sub_2283c0 *s = &a0->s;
    int r2, r1;
    int a, b, c;
    r1 = rand() % 2;
    r2 = rand() % 3;
    battle_set_player_held();
    if (enemy_test_shared_flags(0x1a) != 0 || r1 != 0) {
        enemy_set_action((Obj_22b8b0 *)a0, 5);
        return;
    }
    switch (s->f1c) {
    case 0:
    case 5:
        a = 0xa;
        b = 0xd;
        c = 0xe;
        break;
    case 1:
    case 4:
        a = 0xd;
        b = 0xa;
        c = 0xb;
        break;
    case 2:
    case 3:
        a = 0xa;
        b = 0xb;
        c = 0xc;
        break;
    }
    switch (r2) {
    case 0:
        enemy_set_action((Obj_22b8b0 *)a0, (unsigned short)a);
        break;
    case 1:
        enemy_set_action((Obj_22b8b0 *)a0, (unsigned short)b);
        break;
    case 2:
        enemy_set_action((Obj_22b8b0 *)a0, (unsigned short)c);
        break;
    }
}

/* SH3_RODATA 0x003c49b0 */
/* SH3_RODATA 0x003c49e0 */
void smb_choose_next_action(unsigned char *p, void *unused2)
{
    unsigned flags=*(unsigned *)(p+0x64);
    unsigned char *work=p+0x50;
    if (flags&1) {
        *(unsigned *)(work+0x14)=flags & ~1u;
        *(unsigned *)(work+0x14)|=4;
        switch(*(unsigned short *)(p+0x156)) {
        case 1: case 6: case 9:
            enemy_set_action((Obj_22b8b0 *)p,0x10);
            enemy_set_state((Obj_22b8b0 *)p,1);
            return;
        case 2: case 7: case 10:
            enemy_set_action((Obj_22b8b0 *)p,0x13);
            enemy_set_state((Obj_22b8b0 *)p,2);
            break;
        case 0: case 3: case 4: case 5: case 8: case 11:
        default:
            enemy_set_action((Obj_22b8b0 *)p,3);
            enemy_set_state((Obj_22b8b0 *)p,0);
            break;
        }
    } else {
        switch(*(unsigned short *)(p+0x156)) {
        case 1: case 6: case 9:
            enemy_set_action((Obj_22b8b0 *)p,0xf);
            enemy_set_state((Obj_22b8b0 *)p,1);
            break;
        case 2: case 7: case 10:
            enemy_set_action((Obj_22b8b0 *)p,0x12);
            enemy_set_state((Obj_22b8b0 *)p,2);
            break;
        case 0: case 3: case 4: case 5: case 8: case 11:
        default:
            enemy_set_action((Obj_22b8b0 *)p,3);
            enemy_set_state((Obj_22b8b0 *)p,0);
            break;
        }
    }
}

/* SH3_RODATA 0x003c4a10 */
/* SH3_RODATA 0x003c4a40 */
void smb_choose_action_after_attack(unsigned char *p,unsigned char *settings)
{
    unsigned char *work=p+0x50;
    unsigned flags=*(unsigned *)(p+0x64);
    float progress;
    if (flags&2) {
        *(unsigned *)(work+0x14)=flags & ~2u;
        *(unsigned *)(work+0x14)|=4;
        switch(*(unsigned short *)(p+0x156)) {
        case 1: case 6: case 9:
            enemy_set_action((Obj_22b8b0 *)p,0x10);
            enemy_set_state((Obj_22b8b0 *)p,1);
            goto update;
        case 2: case 7: case 10:
            enemy_set_action((Obj_22b8b0 *)p,0x13);
            enemy_set_state((Obj_22b8b0 *)p,2);
            break;
        case 0: case 3: case 4: case 5: case 8: case 11:
        default:
            enemy_set_action((Obj_22b8b0 *)p,3);
            enemy_set_state((Obj_22b8b0 *)p,0);
            break;
        }
    } else {
        switch(*(unsigned short *)(p+0x156)) {
        case 1: case 6: case 9:
            enemy_set_action((Obj_22b8b0 *)p,0xf);
            enemy_set_state((Obj_22b8b0 *)p,1);
            break;
        case 2: case 7: case 10:
            enemy_set_action((Obj_22b8b0 *)p,0x12);
            enemy_set_state((Obj_22b8b0 *)p,2);
            break;
        case 0: case 3: case 4: case 5: case 8: case 11:
        default:
            enemy_set_action((Obj_22b8b0 *)p,3);
            enemy_set_state((Obj_22b8b0 *)p,0);
            break;
        }
    }
update:
    progress=*(float *)(work+0x48);
    if (progress<*(float *)(settings+0xf4)) *(float *)(work+0x4c)+=1.0f;
    else *(float *)(work+0x4c)=0.0f;
    if (!(*(float *)(work+0x4c)<(float)*(int *)(settings+0xf8))) {
        *(unsigned *)(work+0x14)|=2;
        *(float *)(work+0x4c)=0.0f;
    }
    *(float *)(work+0x48)=0.0f;
}

void smb_action_pause_then_idle(Entity *p,void *context)
{
    extern void smb_update_height(Entity *,void *);
    Frame *frame=&p->frame;
    float delta;
    switch(p->action_step){
    case 0:
        frame->phase_timer=0.0f;
        smb_play_animation((char *)p,0x1477,1);
        ++p->action_step;
        break;
    case 1:
        if(!(frame->phase_timer<=3.0f)) enemy_set_action((Obj_22b8b0 *)p,3);
        break;
    }
    delta=frame_get_seconds();
    frame->phase_timer=frame->phase_timer+delta;
    smb_update_height(p,context);
    smb_update_collision((Actor_226940 *)p,(const Arg *)context);
}

void smb_action_withdraw(Obj_2288f0 *a0, Arg *a1) {
    extern void smb_update_height(Obj_2288f0 *, Arg *);
    Sub_2288f0 *s = &a0->s;
    Ent_2288f0 *ent = a0->character;
    float delta = frame_get_seconds();
    float firstStep = a1->fc0 * delta;
    float step = firstStep * frame_get_seconds();
    switch (a0->action_step) {
    case 0:
        smb_play_animation((char *)a0, 0x148c, 1);
        enemy_set_state((Obj_22b8b0 *)a0, 0);
        s->current_animation = 0x148c;
        sceVu0CopyVector(&a0->action_start_position, &ent->position);
        ent->speed = 0.0f;
        ent->move_angle = ent->f34;
        s->phase_timer = 0.0f;
        smb_start_loop_sound((Entity3 *)a0);
        a0->action_step++;
        break;
    case 1: {
        ent->speed += step;
        if (sh3_distance3(&ent->position.x, &a0->action_start_position.x) < a1->fc4) {
            smb_move_forward((char *)a0);
        } else {
            ent->speed = 0.0f;
            a0->action_step++;
        }
        break;
    }
    case 2:
        if (!(s->phase_timer <= 3.0f)) {
            enemy_set_action((Obj_22b8b0 *)a0, 2);
            player_get_position(&a0->target_position);
            smb_stop_loop_sound((Entity_22e8f0 *)a0);
        }
        s->phase_timer += frame_get_seconds();
        break;
    }
    smb_update_height(a0, a1);
    smb_update_collision((Actor_226940 *)a0, a1);
}

void smb_action_settle(Obj_228ab0 *a0, void *a1) {
    extern void smb_update_height(Obj_228ab0 *, void *);
    void *ent = a0->character;
    Sub_228ab0 *s = &a0->s;
    s->behaviour_flags |= 0x10;
    switch (a0->action_step) {
    case 0:
        smb_play_animation((char *)a0, 0x1478, 1);
        enemy_set_state((Obj_22b8b0 *)a0, 0);
        s->current_animation = 0x1478;
        a0->action_step++;
        break;
    case 1:
        if (character_is_animation_finished(ent)) {
            enemy_set_action((Obj_22b8b0 *)a0, 3);
            player_get_position(a0->target_position);
        }
        break;
    }
    smb_update_height(a0, a1);
    smb_update_collision((Actor_226940 *)a0, (const Arg *)a1);
}

void smb_action_play_idle_once(Obj_228ab0 *a0, void *a1) {
    extern void smb_update_height(Obj_228ab0 *, void *);
    void *ent = a0->character;
    Sub_228ab0 *s = &a0->s;
    s->behaviour_flags |= 0x10;
    switch (a0->action_step) {
    case 0:
        smb_play_animation((char *)a0, 0x1479, 1);
        enemy_set_state((Obj_22b8b0 *)a0, 0);
        s->current_animation = 0x1479;
        a0->action_step++;
        break;
    case 1:
        if (character_is_animation_finished(ent)) {
            enemy_set_action((Obj_22b8b0 *)a0, 3);
            player_get_position(a0->target_position);
        }
        break;
    }
    smb_update_height(a0, a1);
    smb_update_collision((Actor_226940 *)a0, (const Arg *)a1);
}

void smb_action_leave_after_hits(Obj_228ab0 *a0, void *a1) {
    extern void smb_choose_leave_action(Obj_228ab0 *, void *);
    extern void smb_update_height(Obj_228ab0 *, void *);
    void *ent = a0->character;
    Sub_228ab0 *s = &a0->s;
    s->behaviour_flags |= 0x10;
    switch (a0->action_step) {
    case 0:
        smb_play_animation((char *)a0, 0x147a, 1);
        enemy_set_state((Obj_22b8b0 *)a0, 0);
        s->current_animation = 0x147a;
        a0->action_step++;
        break;
    case 1:
        if (character_is_animation_finished(ent)) {
            smb_choose_leave_action(a0, a1);
            player_get_position(a0->target_position);
            if (s->behaviour_flags & 4) {
                s->behaviour_flags &= ~4;
            }
        }
        break;
    }
    smb_update_height(a0, a1);
    smb_update_collision((Actor_226940 *)a0, (const Arg *)a1);
}

void smb_action_appear_advance(Obj_228d30 *a0, Arg *a1) {
    extern void smb_update_height(Obj_228d30 *, Arg *);
    Sub_2288f0 *s = &a0->s;
    Ent_2288f0 *ent = a0->character;
    float delta = frame_get_seconds();
    float firstStep = a1->f90 * delta;
    float step = firstStep * frame_get_seconds();
    switch (a0->action_step) {
    case 0:
        smb_play_animation((char *)a0, 0x1470, 1);
        enemy_set_state((Obj_22b8b0 *)a0, 0);
        s->current_animation = 0x1470;
        sceVu0CopyVector(&a0->action_start_position, &ent->position);
        ent->move_angle = ent->f34;
        s->phase_timer = 0.0f;
        ent->speed = 0.0f;
        smb_start_loop_sound((Entity3 *)a0);
        a0->action_step++;
        break;
    case 1: {
        if ((ent->speed += step) < 0.0f) {
            ent->speed = 0.0f;
        }
        if (sh3_distance3(&ent->position.x, &a0->action_start_position.x) < a1->f94) {
            smb_move_forward((char *)a0);
        } else {
            enemy_set_action((Obj_22b8b0 *)a0, 6);
            smb_stop_loop_sound((Entity_22e8f0 *)a0);
        }
        break;
    }
    }
    smb_update_height(a0, a1);
    smb_update_collision((Actor_226940 *)a0, a1);
}

void smb_action_cross_straight(Obj_228d30 *a0, Arg *a1) {
    extern void smb_update_height(Obj_228d30 *, Arg *);
    Sub_2288f0 *s = &a0->s;
    Ent_2288f0 *ent = a0->character;
    float delta = frame_get_seconds();
    float firstStep = a1->f98 * delta;
    float step = firstStep * frame_get_seconds();
    switch (a0->action_step) {
    case 0:
        smb_play_animation((char *)a0, 0x1470, 1);
        enemy_set_state((Obj_22b8b0 *)a0, 0);
        s->current_animation = 0x1470;
        sceVu0CopyVector(&a0->action_start_position, &ent->position);
        ent->move_angle = ent->f34;
        s->phase_timer = 0.0f;
        ent->speed = 0.0f;
        smb_start_loop_sound((Entity3 *)a0);
        a0->action_step++;
        break;
    case 1: {
        if ((ent->speed += step) < 0.0f) {
            ent->speed = 0.0f;
        }
        if (sh3_distance3(&ent->position.x, &a0->action_start_position.x) < a1->f9c) {
            smb_move_forward((char *)a0);
        } else {
            a0->action_step++;
        }
        break;
    }
    case 2:
        if (!(s->phase_timer <= 3.0f)) {
            enemy_set_action((Obj_22b8b0 *)a0, 2);
            smb_stop_loop_sound((Entity_22e8f0 *)a0);
        }
        s->phase_timer += frame_get_seconds();
        break;
    }
    smb_update_height(a0, a1);
    smb_update_collision((Actor_226940 *)a0, a1);
}

void smb_action_cross_one_row_a(Object_229080 *object, Arg *params)
{
    extern const Vector smb_arena_positions[];
    extern void smb_update_height(Object_229080 *, Arg *);
    State_229080 *state;
    Character *actor;
    float elapsed, scaled, increment;
    actor = object->character;
    state = &object->state;
    elapsed = frame_get_seconds();
    scaled = params->speed * elapsed;
    increment = scaled * frame_get_seconds();

    switch (object->action_step) {
    case 0: {
        Vector start, end;
        unsigned short index;
        smb_play_animation((char *)object, 0x1471, 1);
        enemy_set_state((Obj_22b8b0 *)object, 0);
        character_set_animation_speed(actor, params->animation);
        state->current_animation = 0x1471;
        sceVu0CopyVector(&object->action_start_position, &actor->position);
        index = state->current_spot;
        if (index == 1 || index == 2)
            state->destination_spot = index + 2;
        index = state->current_spot;
        if (index == 3 || index == 4)
            state->destination_spot = index - 2;
        sceVu0CopyVector(&end, &smb_arena_positions[state->destination_spot]);
        sceVu0CopyVector(&start, &smb_arena_positions[state->current_spot]);
        end.v[2] = start.v[2];
        state->cross_distance = sh3_spatial_distance(start.v, end.v);
        index = state->current_spot;
        if (index == 1 || index == 2)
            state->cross_direction = 1.0f;
        else
            state->cross_direction = -1.0f;
        object->action_start_position.v[2] = smb_arena_positions[state->destination_spot].v[2];
        actor->move_angle = actor->rotation.v[1];
        state->phase_timer = 0;
        actor->speed = 0;
        smb_start_loop_sound((Entity3 *)object);
        ++object->action_step;
        break;
    }
    case 1: {
        Vector current;
        if ((actor->speed += increment) < 0.0f)
            actor->speed = 0.0f;
        if (character_is_animation_finished(actor)) {
            smb_play_animation((char *)object, 0x1470, 1);
            state->current_animation = 0x1470;
        }
        sceVu0CopyVector(&current, &actor->position);
        current.v[2] = object->action_start_position.v[2];
        /* The original computes a squared displacement and discards it.
           The result is overwritten by the stored distance below. */
        (void)sh3_spatial_distance(object->action_start_position.v, current.v);
        if (sh3_spatial_distance(object->action_start_position.v, current.v) < state->cross_distance) {
            Vector start, end;
            int advance;
            smb_move_forward((char *)object);
            sceVu0CopyVector((advance = 0, &end), &smb_arena_positions[state->destination_spot]);
            sceVu0CopyVector(&start, &smb_arena_positions[state->current_spot]);
            end.v[0] = start.v[0];
            sceVu0CopyVector(&current, &actor->position);
            current.v[0] = object->action_start_position.v[0];
            smb_cross_one_row_a_z_length = sh3_spatial_distance(start.v, end.v);
            current.v[0] = start.v[0];
            smb_cross_one_row_a_z_moved = sh3_spatial_distance(start.v, current.v);
            if (state->current_animation == 0x1471) {
                int frame = character_get_animation_frame(actor);
                if (params->threshold < frame)
                    advance = 1;
            } else {
                advance = 1;
            }
            if (advance) {
                if (smb_cross_one_row_a_z_moved < smb_cross_one_row_a_z_length)
                    actor->position.v[2] += params->gain * (actor->speed * state->cross_direction);
                else
                    smb_cross_one_row_a_past_end_count += 1.0f;
            }
        } else {
            ++object->action_step;
        }
        break;
    }
    case 2:
        enemy_set_action((Obj_22b8b0 *)object, 2);
        smb_stop_loop_sound((Entity_22e8f0 *)object);
        state->phase_timer += frame_get_seconds();
        break;
    }
    smb_update_height(object, params);
    smb_update_collision((Actor_226940 *)object, params);
}

void smb_action_cross_two_rows_a(Actor_229540 *actor, const Arg *config)
{
    extern void smb_update_height(Actor_229540 *, const Arg *);
    extern const Vector smb_arena_positions[];
    MoveState *state = &actor->state;
    Character *motion = actor->character;
    float rate = config->speed_b0 * frame_get_seconds();
    float increment = rate * frame_get_seconds();

    switch (actor->action_step) {
    case 0: {
        Vector current, destination;

        smb_play_animation((char *)actor, 0x1472, 1);
        enemy_set_state((Obj_22b8b0 *)actor, 0);
        character_set_animation_speed(motion, config->animation_frame);
        state->current_animation = 0x1472;
        sceVu0CopyVector(&actor->action_start_position, &motion->position);
        if (state->current_spot == 2)
            state->destination_spot = state->current_spot + 1;
        if (state->current_spot == 3)
            state->destination_spot = state->current_spot - 1;

        sceVu0CopyVector(&destination, &smb_arena_positions[state->destination_spot]);
        sceVu0CopyVector(&current, &smb_arena_positions[state->current_spot]);
        destination.v[2] = current.v[2];
        state->cross_distance = sh3_spatial_distance(current.v, destination.v);
        if (state->current_spot == 2)
            state->cross_direction = 1.0f;
        else
            state->cross_direction = -1.0f;
        actor->action_start_position.v[2] = smb_arena_positions[state->destination_spot].v[2];
        motion->move_angle = motion->rotation.v[1];
        state->phase_timer = 0.0f;
        motion->speed = 0.0f;
        smb_start_loop_sound((Entity3 *)actor);
        ++actor->action_step;
        break;
    }
    case 1: {
        Vector position, current, destination;

        motion->speed += increment;
        if (motion->speed < 0.0f)
            motion->speed = 0.0f;
        if (character_is_animation_finished(motion)) {
            smb_play_animation((char *)actor, 0x1470, 1);
            state->current_animation = 0x1470;
        }
        sceVu0CopyVector(&position, &motion->position);
        position.v[2] = actor->action_start_position.v[2];

        (void)sh3_spatial_distance(actor->action_start_position.v, position.v);
        if (sh3_spatial_distance(actor->action_start_position.v, position.v) < state->cross_distance) {
            int can_advance;
            smb_move_forward((char *)actor);
            sceVu0CopyVector((can_advance = 0, &destination), &smb_arena_positions[state->destination_spot]);
            sceVu0CopyVector(&current, &smb_arena_positions[state->current_spot]);
            destination.v[0] = current.v[0];
            sceVu0CopyVector(&position, &motion->position);
            position.v[0] = actor->action_start_position.v[0];
            smb_cross_two_rows_a_z_length = sh3_spatial_distance(current.v, destination.v);
            position.v[0] = current.v[0];
            smb_cross_two_rows_a_z_moved = sh3_spatial_distance(current.v, position.v);

            if (state->current_animation == 0x1472) {
                int frame = (unsigned short)character_get_animation_frame(motion);
                if (config->step_threshold < frame)
                    can_advance = 1;
            } else {
                can_advance = 1;
            }
            if (can_advance) {
                if (smb_cross_two_rows_a_z_moved < smb_cross_two_rows_a_z_length)
                    motion->position.v[2] +=
                        config->displacement * (motion->speed * state->cross_direction);
                else
                    smb_cross_two_rows_a_past_end_count += 1.0f;
            }
        } else {
            ++actor->action_step;
        }
        break;
    }
    case 2:
        enemy_set_action((Obj_22b8b0 *)actor, 2);
        smb_stop_loop_sound((Entity_22e8f0 *)actor);
        state->phase_timer += frame_get_seconds();
        break;
    }

    smb_update_height(actor, config);
    smb_update_collision((Actor_226940 *)actor, config);
}

void smb_action_cross_one_row_b(Object_229080 *object, Arg *params)
{
    extern const Vector smb_arena_positions[];
    extern void smb_update_height(Object_229080 *, Arg *);
    State_229080 *state;
    Character *actor;
    float elapsed, scaled, increment;
    actor = object->character;
    state = &object->state;
    elapsed = frame_get_seconds();
    scaled = params->speed * elapsed;
    increment = scaled * frame_get_seconds();

    switch (object->action_step) {
    case 0: {
        Vector start, end;
        unsigned short index;
        smb_play_animation((char *)object, 0x1473, 1);
        enemy_set_state((Obj_22b8b0 *)object, 0);
        character_set_animation_speed(actor, params->animation);
        state->current_animation = 0x1473;
        sceVu0CopyVector(&object->action_start_position, &actor->position);
        index = state->current_spot;
        if (index == 0 || index == 1)
            state->destination_spot = index + 4;
        index = state->current_spot;
        if (index == 4 || index == 5)
            state->destination_spot = index - 4;
        sceVu0CopyVector(&end, &smb_arena_positions[state->destination_spot]);
        sceVu0CopyVector(&start, &smb_arena_positions[state->current_spot]);
        end.v[2] = start.v[2];
        state->cross_distance = sh3_spatial_distance(start.v, end.v);
        index = state->current_spot;
        if (index == 0 || index == 1)
            state->cross_direction = -1.0f;
        else
            state->cross_direction = 1.0f;
        object->action_start_position.v[2] = smb_arena_positions[state->destination_spot].v[2];
        actor->move_angle = actor->rotation.v[1];
        state->phase_timer = 0;
        actor->speed = 0;
        smb_start_loop_sound((Entity3 *)object);
        ++object->action_step;
        break;
    }
    case 1: {
        Vector current;
        if ((actor->speed += increment) < 0.0f)
            actor->speed = 0.0f;
        if (character_is_animation_finished(actor)) {
            smb_play_animation((char *)object, 0x1470, 1);
            state->current_animation = 0x1470;
        }
        sceVu0CopyVector(&current, &actor->position);
        current.v[2] = object->action_start_position.v[2];
        /* The original computes a squared displacement and discards it.
           The result is overwritten by the stored distance below. */
        (void)sh3_spatial_distance(object->action_start_position.v, current.v);
        if (sh3_spatial_distance(object->action_start_position.v, current.v) < state->cross_distance) {
            Vector start, end;
            int advance;
            smb_move_forward((char *)object);
            sceVu0CopyVector((advance = 0, &end), &smb_arena_positions[state->destination_spot]);
            sceVu0CopyVector(&start, &smb_arena_positions[state->current_spot]);
            end.v[0] = start.v[0];
            sceVu0CopyVector(&current, &actor->position);
            current.v[0] = object->action_start_position.v[0];
            smb_cross_one_row_b_z_length = sh3_spatial_distance(start.v, end.v);
            current.v[0] = start.v[0];
            smb_cross_one_row_b_z_moved = sh3_spatial_distance(start.v, current.v);
            if (state->current_animation == 0x1473) {
                int frame = character_get_animation_frame(actor);
                if (params->threshold < frame)
                    advance = 1;
            } else {
                advance = 1;
            }
            if (advance) {
                if (smb_cross_one_row_b_z_moved < smb_cross_one_row_b_z_length)
                    actor->position.v[2] += params->gain * (actor->speed * state->cross_direction);
                else
                    smb_cross_one_row_b_past_end_count += 1.0f;
            }
        } else {
            ++object->action_step;
        }
        break;
    }
    case 2:
        enemy_set_action((Obj_22b8b0 *)object, 2);
        smb_stop_loop_sound((Entity_22e8f0 *)object);
        state->phase_timer += frame_get_seconds();
        break;
    }
    smb_update_height(object, params);
    smb_update_collision((Actor_226940 *)object, params);
}

void smb_action_cross_two_rows_b(Object_229080 *object, Arg *params)
{
    extern const Vector smb_arena_positions[];
    extern void smb_update_height(Object_229080 *, Arg *);
    State_229080 *state;
    Character *actor;
    float elapsed, scaled, increment;
    actor = object->character;
    state = &object->state;
    elapsed = frame_get_seconds();
    scaled = params->speed_b0 * elapsed;
    increment = scaled * frame_get_seconds();

    switch (object->action_step) {
    case 0: {
        Vector start, end;
        unsigned short index;
        smb_play_animation((char *)object, 0x1474, 1);
        enemy_set_state((Obj_22b8b0 *)object, 0);
        character_set_animation_speed(actor, params->animation_frame);
        state->current_animation = 0x1474;
        sceVu0CopyVector(&object->action_start_position, &actor->position);
        index = state->current_spot;
        if (index == 0)
            state->destination_spot = index + 5;
        index = state->current_spot;
        if (index == 5)
            state->destination_spot = index - 5;
        sceVu0CopyVector(&end, &smb_arena_positions[state->destination_spot]);
        sceVu0CopyVector(&start, &smb_arena_positions[state->current_spot]);
        end.v[2] = start.v[2];
        state->cross_distance = sh3_spatial_distance(start.v, end.v);
        if (state->current_spot == 0)
            state->cross_direction = -1.0f;
        else
            state->cross_direction = 1.0f;
        object->action_start_position.v[2] = smb_arena_positions[state->destination_spot].v[2];
        actor->move_angle = actor->rotation.v[1];
        state->phase_timer = 0;
        actor->speed = 0;
        smb_start_loop_sound((Entity3 *)object);
        ++object->action_step;
        break;
    }
    case 1: {
        Vector current;
        if ((actor->speed += increment) < 0.0f)
            actor->speed = 0.0f;
        if (character_is_animation_finished(actor)) {
            smb_play_animation((char *)object, 0x1470, 1);
            state->current_animation = 0x1470;
        }
        sceVu0CopyVector(&current, &actor->position);
        current.v[2] = object->action_start_position.v[2];
        /* The original computes a squared displacement and discards it.
           The result is overwritten by the stored distance below. */
        (void)sh3_spatial_distance(object->action_start_position.v, current.v);
        if (sh3_spatial_distance(object->action_start_position.v, current.v) < state->cross_distance) {
            Vector start, end;
            int advance;
            smb_move_forward((char *)object);
            sceVu0CopyVector((advance = 0, &end), &smb_arena_positions[state->destination_spot]);
            sceVu0CopyVector(&start, &smb_arena_positions[state->current_spot]);
            end.v[0] = start.v[0];
            sceVu0CopyVector(&current, &actor->position);
            current.v[0] = object->action_start_position.v[0];
            smb_cross_two_rows_b_z_length = sh3_spatial_distance(start.v, end.v);
            current.v[0] = start.v[0];
            smb_cross_two_rows_b_z_moved = sh3_spatial_distance(start.v, current.v);
            if (state->current_animation == 0x1474) {
                int frame = character_get_animation_frame(actor);
                if (params->step_threshold < frame)
                    advance = 1;
            } else {
                advance = 1;
            }
            if (advance) {
                if (smb_cross_two_rows_b_z_moved < smb_cross_two_rows_b_z_length)
                    actor->position.v[2] += params->displacement * (actor->speed * state->cross_direction);
                else
                    smb_cross_two_rows_b_past_end_count += 1.0f;
            }
        } else {
            ++object->action_step;
        }
        break;
    }
    case 2:
        enemy_set_action((Obj_22b8b0 *)object, 2);
        smb_stop_loop_sound((Entity_22e8f0 *)object);
        state->phase_timer += frame_get_seconds();
        break;
    }
    smb_update_height(object, params);
    smb_update_collision((Actor_226940 *)object, params);
}

void smb_action_idle_left(State_22a310 *s,float *cfg)
{
    extern void smb_update_height(State_22a310 *,float *);
    Action_22a310 *a=&s->action;
    float *p=s->character;
    a->behaviour_flags|=16;
    switch(s->action_step){
    case 0:
        smb_play_animation((char *)s,0x1481,1);
        enemy_set_state((Obj_22b8b0 *)s,1);
        a->current_animation=0x1481;
        a->action_timer=0;
        smb_stop_loop_sound((Entity_22e8f0 *)s);
        s->action_step++;
        break;
    case 1:
        if(a->action_timer>cfg[58]) s->action_step++;
        break;
    case 2:{
        int left,right;
        float nearA,nearB,plus,minus,outerPlus,farA,farB,outerMinus;
        if(enemy_test_shared_flags(26)){
            enemy_set_action((Obj_22b8b0 *)s,16);
            break;
        }
        left=0; right=0;
        plus=wrap(p[13]+cfg[15]);
        minus=wrap(p[13]-cfg[15]);
        nearA=cfg[13]; nearB=cfg[14];
        wrap(p[13]+cfg[18]);
        wrap(p[13]-cfg[18]);
        wrap(p[13]+cfg[21]);
        wrap(p[13]-cfg[21]);
        outerPlus=wrap(p[13]+cfg[24]);
        outerMinus=wrap(p[13]-cfg[24]);
        farA=cfg[22]; farB=cfg[23];
        if(a->current_spot==0 || a->current_spot==5) right=1;
        else if(a->current_spot==2 || a->current_spot==3) left=1;
        else left=right=1;
        if(enemy_can_see_player_unobstructed(p,p+8,minus,nearA,nearB)) enemy_set_action((Obj_22b8b0 *)s,33);
        else if(enemy_can_see_player_unobstructed(p,p+8,outerMinus,farA,farB) && right) enemy_set_action((Obj_22b8b0 *)s,31);
        else if(enemy_can_see_player_unobstructed(p,p+8,plus,nearA,nearB)) enemy_set_action((Obj_22b8b0 *)s,29);
        else if(enemy_can_see_player_unobstructed(p,p+8,outerPlus,farA,farB) && left) enemy_set_action((Obj_22b8b0 *)s,27);
        else if(enemy_can_see_player_unobstructed(p,p+8,p[13],cfg[11],cfg[12])) enemy_set_action((Obj_22b8b0 *)s,17);
        else if(a->action_timer>cfg[53]){
            s->action_step++;
            enemy_set_action((Obj_22b8b0 *)s,16);
            player_get_position(s->origin);
        }
        break;
    }
    case 3:
        if(a->action_timer>1){
            enemy_set_action((Obj_22b8b0 *)s,16);
            player_get_position(s->origin);
        }
        if(character_is_animation_finished(p)){
            enemy_set_action((Obj_22b8b0 *)s,16);
            player_get_position(s->origin);
        }
        break;
    }
    a->action_timer+=frame_get_seconds();
    smb_update_height(s,cfg);
    smb_update_collision((Actor_226940 *)s,(const Arg *)cfg);
}

void smb_action_return_from_left(Entity3 *p,void *ctx)
{
    extern void smb_update_height(void *,void *);
    char *sub=(char *)p+80;
    void *anim=p->character;
    switch(p->action_step){
    case 0:
        smb_play_animation((char *)p,0x1496,1);
        enemy_set_state((Obj_22b8b0 *)p,1);
        *(int *)(sub+16)=0x1496;
        smb_start_loop_sound(p);
        ++p->action_step;
        break;
    case 1:
        if(character_is_animation_finished(anim)){
            enemy_set_action((Obj_22b8b0 *)p,0x3);
            smb_stop_loop_sound((Entity_22e8f0 *)p);
            player_get_position((char *)p+16);
        }
        break;
    }
    smb_update_height(p,ctx);
    smb_update_collision((Actor_226940 *)p,(const Arg *)ctx);
}

void smb_action_attack_close_left(Obj_22ac20 *a0, void *a1) {
    extern void smb_update_height(Obj_22ac20 *, void *);
    Sub_22ac20 *s = &a0->s;
    char *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        smb_play_animation((char *)a0, 0x1483, 1);
        enemy_set_state((Obj_22b8b0 *)a0, 1);
        s->f10 = 0x1483;
        battle_clear_hit(ent);
        smb_stop_loop_sound((Entity_22e8f0 *)a0);
        smb_play_sound(0x42bb, 1.0f, ent + 0x20);
        a0->action_step++;
        break;
    case 1:
        smb_queue_contact_attacks((Obj_22bc50 *)a0, (Arg *)a1);
        if (character_is_animation_finished(ent)) {
            enemy_set_action((Obj_22b8b0 *)a0, 3);
            player_get_position(a0->target_position);
        }
        break;
    }
    smb_update_height(a0, a1);
    smb_update_collision((Actor_226940 *)a0, (const Arg *)a1);
}

void smb_action_idle_right(State_22a310 *s,float *cfg)
{
    extern void smb_update_height(State_22a310 *,float *);
    Action_22a310 *a=&s->action;
    float *p=s->character;
    a->behaviour_flags|=16;
    switch(s->action_step){
    case 0:
        smb_play_animation((char *)s,0x147d,1);
        enemy_set_state((Obj_22b8b0 *)s,2);
        a->current_animation=0x147d;
        a->action_timer=0;
        smb_stop_loop_sound((Entity_22e8f0 *)s);
        s->action_step++;
        break;
    case 1:
        if(a->action_timer>cfg[58]) s->action_step++;
        break;
    case 2:{
        int left,right;
        float nearA,nearB,plus,minus,outerPlus,farA,farB,outerMinus;
        if(enemy_test_shared_flags(26)){
            enemy_set_action((Obj_22b8b0 *)s,19);
            break;
        }
        left=0; right=0;
        plus=wrap(p[13]+cfg[15]);
        minus=wrap(p[13]-cfg[15]);
        nearA=cfg[13]; nearB=cfg[14];
        wrap(p[13]+cfg[18]);
        wrap(p[13]-cfg[18]);
        wrap(p[13]+cfg[21]);
        wrap(p[13]-cfg[21]);
        outerPlus=wrap(p[13]+cfg[24]);
        outerMinus=wrap(p[13]-cfg[24]);
        farA=cfg[22]; farB=cfg[23];
        if(a->current_spot==0 || a->current_spot==5) right=1;
        else if(a->current_spot==2 || a->current_spot==3) left=1;
        else left=right=1;
        if(enemy_can_see_player_unobstructed(p,p+8,minus,nearA,nearB)) enemy_set_action((Obj_22b8b0 *)s,33);
        else if(enemy_can_see_player_unobstructed(p,p+8,outerMinus,farA,farB) && right) enemy_set_action((Obj_22b8b0 *)s,31);
        else if(enemy_can_see_player_unobstructed(p,p+8,plus,nearA,nearB)) enemy_set_action((Obj_22b8b0 *)s,29);
        else if(enemy_can_see_player_unobstructed(p,p+8,outerPlus,farA,farB) && left) enemy_set_action((Obj_22b8b0 *)s,27);
        else if(enemy_can_see_player_unobstructed(p,p+8,p[13],cfg[11],cfg[12])) enemy_set_action((Obj_22b8b0 *)s,20);
        else if(a->action_timer>cfg[53]){
            s->action_step++;
            enemy_set_action((Obj_22b8b0 *)s,19);
            player_get_position(s->origin);
        }
        break;
    }
    case 3:
        if(a->action_timer>1){
            enemy_set_action((Obj_22b8b0 *)s,19);
            player_get_position(s->origin);
        }
        if(character_is_animation_finished(p)){
            enemy_set_action((Obj_22b8b0 *)s,19);
            player_get_position(s->origin);
        }
        break;
    }
    a->action_timer+=frame_get_seconds();
    smb_update_height(s,cfg);
    smb_update_collision((Actor_226940 *)s,(const Arg *)cfg);
}

void smb_action_return_from_right(Entity3 *p,void *ctx)
{
    extern void smb_update_height(void *,void *);
    char *sub=(char *)p+80;
    void *anim=p->character;
    switch(p->action_step){
    case 0:
        smb_play_animation((char *)p,0x1497,1);
        enemy_set_state((Obj_22b8b0 *)p,2);
        *(int *)(sub+16)=0x1497;
        smb_start_loop_sound(p);
        ++p->action_step;
        break;
    case 1:
        if(character_is_animation_finished(anim)){
            enemy_set_action((Obj_22b8b0 *)p,0x3);
            smb_stop_loop_sound((Entity_22e8f0 *)p);
            player_get_position((char *)p+16);
        }
        break;
    }
    smb_update_height(p,ctx);
    smb_update_collision((Actor_226940 *)p,(const Arg *)ctx);
}

void smb_action_attack_close_right(Obj_22ac20 *a0, void *a1) {
    extern void smb_update_height(Obj_22ac20 *, void *);
    Sub_22ac20 *s = &a0->s;
    char *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        smb_play_animation((char *)a0, 0x147f, 1);
        enemy_set_state((Obj_22b8b0 *)a0, 2);
        s->f10 = 0x147f;
        battle_clear_hit(ent);
        smb_stop_loop_sound((Entity_22e8f0 *)a0);
        smb_play_sound(0x42bb, 1.0f, ent + 0x20);
        a0->action_step++;
        break;
    case 1:
        smb_queue_contact_attacks((Obj_22bc50 *)a0, (Arg *)a1);
        if (character_is_animation_finished(ent)) {
            enemy_set_action((Obj_22b8b0 *)a0, 3);
            player_get_position(a0->target_position);
        }
        break;
    }
    smb_update_height(a0, a1);
    smb_update_collision((Actor_226940 *)a0, (const Arg *)a1);
}

void smb_action_turn_left_to_right(Entity3 *p,void *ctx)
{
    extern void smb_update_height(void *,void *);
    char *sub=(char *)p+80;
    void *anim=p->character;
    switch(p->action_step){
    case 0:
        smb_play_animation((char *)p,0x1484,1);
        enemy_set_state((Obj_22b8b0 *)p,1);
        *(int *)(sub+16)=0x1484;
        smb_start_loop_sound(p);
        ++p->action_step;
        break;
    case 1:
        if(character_is_animation_finished(anim)){
            enemy_set_action((Obj_22b8b0 *)p,0x12);
            smb_stop_loop_sound((Entity_22e8f0 *)p);
            player_get_position((char *)p+16);
        }
        break;
    }
    smb_update_height(p,ctx);
    smb_update_collision((Actor_226940 *)p,(const Arg *)ctx);
}

void smb_action_turn_right_to_left(Entity3 *p,void *ctx)
{
    extern void smb_update_height(void *,void *);
    char *sub=(char *)p+80;
    void *anim=p->character;
    switch(p->action_step){
    case 0:
        smb_play_animation((char *)p,0x1485,1);
        enemy_set_state((Obj_22b8b0 *)p,2);
        *(int *)(sub+16)=0x1485;
        smb_start_loop_sound(p);
        ++p->action_step;
        break;
    case 1:
        if(character_is_animation_finished(anim)){
            enemy_set_action((Obj_22b8b0 *)p,0xf);
            smb_stop_loop_sound((Entity_22e8f0 *)p);
            player_get_position((char *)p+16);
        }
        break;
    }
    smb_update_height(p,ctx);
    smb_update_collision((Actor_226940 *)p,(const Arg *)ctx);
}

static void enemy_set_state(Obj_22b8b0 *obj, int arg)
{
    unsigned char *bytes = (unsigned char *)obj;
    *(short *)(bytes + 0x156) = arg;
    *(short *)(bytes + 0x158) = 0;
}
static void enemy_set_action(Obj_22b8b0 *obj, int arg)
{
    unsigned char *bytes = (unsigned char *)obj;
    *(short *)(bytes + 0x15a) = arg;
    *(short *)(bytes + 0x15c) = 0;
}
static inline float sweep_margin(float inner, float adjacent, float outer)
{
    return outer + (inner + adjacent);
}
void smb_action_sound_and_shake(Obj_22b8b0 *a0, Arg *a1) {
    extern void smb_choose_leave_action(Obj_22b8b0 *, Arg *);
    extern void smb_update_height(Obj_22b8b0 *, Arg *);
    Sub_22b8b0 *s = &a0->s;
    Character *ent = a0->character;
    s->behaviour_flags |= 0x10;
    switch (a0->action_step) {
    case 0:
        smb_play_animation((char *)a0, 0x147a, 1);
        enemy_set_state(a0, 0);
        s->current_animation = 0x148d;
        a0->action_step++;
        break;
    case 1:
        if (character_is_animation_finished(ent)) {
            smb_play_animation((char *)a0, 0x148d, 1);
            a0->action_step++;
        }
        break;
    case 2:
        if ((unsigned short)character_get_animation_frame(ent) >= 0xb) {
            smb_stop_loop_sound((Entity_22e8f0 *)a0);
            smb_play_sound(0x42bd, 1.0f, &ent->position);
            s->sound_action_is_shaking = 1;
            a0->action_step++;
        }
        break;
    case 3:
        s->sound_action_is_shaking = 1;
        if (character_is_animation_finished(ent)) {
            if (enemy_test_shared_flags(0x1a)) {
                smb_choose_leave_action(a0, a1);
            } else {
                float width;
                float margin = sweep_margin(a1->f34, a1->f40, a1->f4c);
                width = a1->f58 + margin;
                width *= 2.0f;
                if (enemy_can_see_player_unobstructed(ent, &(*(Vec4 *)&ent->position), ent->rotation.v[1], width, 1.3f * a1->f38)) {
                    enemy_set_action(a0, 6);
                } else {
                    a0->action_step++;
                    smb_choose_leave_action(a0, a1);
                    player_get_position(&a0->target_position);
                }
            }
        }
        break;
    }
    smb_update_height(a0, a1);
    smb_update_collision((Actor_226940 *)a0, a1);
}

void smb_update_attack_points(struct Obj22B *a0, Params *config) {
    float (*p)[4] = a0->matrices;
    struct Sub22B *s1 = a0->sub;
    struct Bone22 *s2;
    int i;
    s2 = s1->bone;
    for (i = 0; i < 17; i++) {
        s2 = s2->next;
    }
    sceVu0CopyVector(p[7], p[8]);
    sceVu0ApplyMatrix(p[8], s1->f40, s2->f40);
    s2 = s1->bone;
    for (i = 0; i < 11; i++) {
        s2 = s2->next;
    }
    sceVu0CopyVector(p[9], p[10]);
    sceVu0ApplyMatrix(p[10], s1->f40, s2->f40);
    s2 = s1->bone;
    for (i = 0; i < 12; i++) {
        s2 = s2->next;
    }
    sceVu0CopyVector(p[11], p[12]);
    sceVu0ApplyMatrix(p[12], s1->f40, s2->f40);
}

static inline Joint *get_node(Character *sub, unsigned int k) {
    unsigned int j;
    Joint *n = sub->first_joint;
    for (j = 0; j < k; j++) {
        n = n->next;
    }
    return n;
}
void smb_queue_contact_attacks(Obj_22bc50 *a0, Arg *a1) {
    char *s = a0->f50;
    Character *sub;
    Idx3 idx;
    unsigned int i;
    if (enemy_test_shared_flags(0x1a) != 0) {
        return;
    }
    {
        Vec4 v1, v2;
        sceVu0CopyVector(&v1, (Vec4 *)(s + 0x70));
        sceVu0CopyVector(&v2, (Vec4 *)(s + 0x80));
        v2.w = a1->f100;
        battle_queue_attack_directed(a0->character, &v1, &v2, 0x62);
        sceVu0CopyVector(&v1, (Vec4 *)(s + 0x90));
        sceVu0CopyVector(&v2, (Vec4 *)(s + 0xa0));
        v2.w = a1->f104;
        battle_queue_attack_directed(a0->character, &v1, &v2, 0x62);
        sceVu0CopyVector(&v1, (Vec4 *)(s + 0xb0));
        sceVu0CopyVector(&v2, (Vec4 *)(s + 0xc0));
        v2.w = a1->f104;
        battle_queue_attack_directed(a0->character, &v1, &v2, 0x62);
    }
    sub = a0->character;
    idx = smb_contact_attack_joint_table;
    for (i = 0; i < 3; i++) {
        Vec4 v1, v2;
        sceVu0ApplyMatrix(&v1, ((float *)&sub->world_matrix), ((float *)&get_node(sub, idx.a[i])->world.row[3]));
        sceVu0CopyVector(&v2, &v1);
        v2.w = smb_contact_attack_radius_table[i];
        battle_queue_attack_directed(a0->character, &v1, &v2, 0x6e);
    }
}

void smb_queue_follow_up_attacks(Obj_22bc50 *a0, Arg *a1) {
    char *s = a0->f50;
    Character *sub;
    Idx3 idx;
    unsigned int i;
    if (enemy_test_shared_flags(0x1a) != 0) {
        return;
    }
    {
        Vec4 v1, v2;
        sceVu0CopyVector(&v1, (Vec4 *)(s + 0x70));
        sceVu0CopyVector(&v2, (Vec4 *)(s + 0x80));
        v2.w = a1->f100;
        battle_queue_attack_directed(a0->character, &v1, &v2, 0x63);
        sceVu0CopyVector(&v1, (Vec4 *)(s + 0x90));
        sceVu0CopyVector(&v2, (Vec4 *)(s + 0xa0));
        v2.w = a1->f104;
        battle_queue_attack_directed(a0->character, &v1, &v2, 0x63);
        sceVu0CopyVector(&v1, (Vec4 *)(s + 0xb0));
        sceVu0CopyVector(&v2, (Vec4 *)(s + 0xc0));
        v2.w = a1->f104;
        battle_queue_attack_directed(a0->character, &v1, &v2, 0x63);
    }
    sub = a0->character;
    idx = smb_follow_up_attack_joint_table;
    for (i = 0; i < 3; i++) {
        Vec4 v1, v2;
        sceVu0ApplyMatrix(&v1, ((float *)&sub->world_matrix), ((float *)&get_node(sub, idx.a[i])->world.row[3]));
        sceVu0CopyVector(&v2, &v1);
        v2.w = smb_follow_up_attack_radius_table[i];
        battle_queue_attack_directed(a0->character, &v1, &v2, 0x6e);
    }
}

/* SH3_RODATA 0x003c4a70 */
void smb_queue_body_attacks(Obj_22c030 *a0, Arg *a1) {
    char *s = a0->f50;
    Character *sub = a0->character;
    Vec4 v1, v2;
    Idx5 idx;
    unsigned int i;
    idx = smb_body_attack_joint_table;
    if (enemy_test_shared_flags(0x1a) != 0) {
        return;
    }
    battle_clear_hit(sub);
    for (i = 0; i < 5; i++) {
        sceVu0ApplyMatrix(&v1, ((float *)&sub->world_matrix), ((float *)&get_node(sub, idx.a[i])->world.row[3]));
        sceVu0CopyVector(&v2, &v1);
        v2.w = smb_body_attack_radius_table[i];
        battle_queue_attack_directed(a0->character, &v1, &v2, 0x6e);
    }
    switch (a0->action) {
    case 17: case 20: case 24: case 25: case 26: case 27: case 28: case 29:
    case 30: case 31: case 32: case 33: case 36: case 37: case 38:
        break;
    case 18: case 19: case 21: case 22: case 23: case 34: case 35:
    default:
        sceVu0CopyVector(&v2, (Vec4 *)(s + 0x80));
        sceVu0CopyVector(&v2, &v1);
        v2.w = a1->f100;
        battle_queue_attack_directed(a0->character, &v1, &v2, 0x6e);
        break;
    }
}

void smb_action_attack_double_first(Obj_22c200 *a0, Arg *a1) {
    extern void smb_update_height(Obj_22c200 *, Arg *);
    Sub_22ac20 *s = &a0->s;
    void *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        smb_play_animation((char *)a0, 0x1475, 1);
        enemy_set_state((Obj_22b8b0 *)a0, 0);
        character_set_animation_speed(ent, a1->angle_dc);
        s->f10 = 0x1475;
        battle_clear_hit(ent);
        smb_stop_loop_sound((Entity_22e8f0 *)a0);
        a0->action_step++;
        break;
    case 1:
        smb_queue_contact_attacks((Obj_22bc50 *)a0, (Arg *)a1);
        if (character_is_animation_finished(ent)) {
            enemy_set_action((Obj_22b8b0 *)a0, 0x19);
            player_get_position(a0->target_position);
        }
        break;
    }
    smb_update_height(a0, a1);
    smb_update_collision((Actor_226940 *)a0, a1);
}

void smb_action_attack_double_second(Obj_22ac20 *a0, Arg *a1) {
    extern void smb_update_height(Obj_22ac20 *, Arg *);
    Sub_22ac20 *s = &a0->s;
    char *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        smb_play_animation((char *)a0, 0x1476, 1);
        enemy_set_state((Obj_22b8b0 *)a0, 0);
        character_set_animation_speed(ent, a1->angle_dc);
        s->f10 = 0x1476;
        battle_clear_hit(ent);
        smb_play_sound(0x42bb, 1.0f, ent + 0x20);
        a0->action_step++;
        break;
    case 1:
        smb_update_animation_pause((int)ent);
        if (character_get_animation_frame(ent) < 0xe) {
            smb_queue_contact_attacks((Obj_22bc50 *)a0, a1);
        }
        if (character_is_animation_finished(ent)) {
            smb_choose_action_after_attack((unsigned char *)a0, (unsigned char *)a1);
            player_get_position(a0->target_position);
        }
        break;
    }
    smb_update_height(a0, a1);
    smb_update_collision((Actor_226940 *)a0, a1);
}

void smb_action_attack_side_right_alt(Object_22c410 *object, Arg *input)
{
    extern void smb_update_height(Object_22c410 *object, Arg *input);
    State_22c410 *state = &object->state;
    Character *actor = object->character;
    switch (object->action_step) {
    case 0:
        smb_play_animation((char *)object, 0x147e, 1);
        enemy_set_state((Obj_22b8b0 *)object, 2);
        character_set_animation_speed(actor, input->angle_dc);
        state->action = 0x147e;
        battle_clear_hit(actor);
        smb_stop_loop_sound((Entity_22e8f0 *)object);
        smb_play_sound(0x42bb, 1.0f, actor->position.v);
        ++object->action_step;
        break;
    case 1:
        smb_update_animation_pause((int)actor);
        if (character_get_animation_frame(actor) < 14)
            smb_queue_contact_attacks((Obj_22bc50 *)object, input);
        if (character_is_animation_finished(actor)) {
            smb_choose_action_after_attack((unsigned char *)object, (unsigned char *)input);
            player_get_position(object->target_position);
        }
        break;
    }
    smb_update_height(object, input);
    smb_update_collision((Actor_226940 *)object, input);
}

void smb_action_attack_side_right(Object_22c410 *object, Arg *input)
{
    extern void smb_update_height(Object_22c410 *object, Arg *input);
    State_22c410 *state = &object->state;
    Character *actor = object->character;
    switch (object->action_step) {
    case 0:
        smb_play_animation((char *)object, 0x1492, 1);
        enemy_set_state((Obj_22b8b0 *)object, 2);
        character_set_animation_speed(actor, input->angle_dc);
        state->action = 0x1492;
        battle_clear_hit(actor);
        smb_stop_loop_sound((Entity_22e8f0 *)object);
        smb_play_sound(0x42bb, 1.0f, actor->position.v);
        ++object->action_step;
        break;
    case 1:
        smb_update_animation_pause((int)actor);
        if (character_get_animation_frame(actor) < 14)
            smb_queue_contact_attacks((Obj_22bc50 *)object, input);
        if (character_is_animation_finished(actor)) {
            smb_choose_action_after_attack((unsigned char *)object, (unsigned char *)input);
            player_get_position(object->target_position);
        }
        break;
    }
    smb_update_height(object, input);
    smb_update_collision((Actor_226940 *)object, input);
}

void smb_action_attack_side_left_alt(Object_22c410 *object, Arg *input)
{
    extern void smb_update_height(Object_22c410 *object, Arg *input);
    State_22c410 *state = &object->state;
    Character *actor = object->character;
    switch (object->action_step) {
    case 0:
        smb_play_animation((char *)object, 0x1482, 1);
        enemy_set_state((Obj_22b8b0 *)object, 1);
        character_set_animation_speed(actor, input->angle_dc);
        state->action = 0x1482;
        battle_clear_hit(actor);
        smb_stop_loop_sound((Entity_22e8f0 *)object);
        smb_play_sound(0x42bb, 1.0f, actor->position.v);
        ++object->action_step;
        break;
    case 1:
        smb_update_animation_pause((int)actor);
        if (character_get_animation_frame(actor) < 14)
            smb_queue_contact_attacks((Obj_22bc50 *)object, input);
        if (character_is_animation_finished(actor)) {
            smb_choose_action_after_attack((unsigned char *)object, (unsigned char *)input);
            player_get_position(object->target_position);
        }
        break;
    }
    smb_update_height(object, input);
    smb_update_collision((Actor_226940 *)object, input);
}

void smb_action_attack_side_left(Object_22c410 *object, Arg *input)
{
    extern void smb_update_height(Object_22c410 *object, Arg *input);
    State_22c410 *state = &object->state;
    Character *actor = object->character;
    switch (object->action_step) {
    case 0:
        smb_play_animation((char *)object, 0x1493, 1);
        enemy_set_state((Obj_22b8b0 *)object, 1);
        character_set_animation_speed(actor, input->angle_dc);
        state->action = 0x1493;
        battle_clear_hit(actor);
        smb_stop_loop_sound((Entity_22e8f0 *)object);
        smb_play_sound(0x42bb, 1.0f, actor->position.v);
        ++object->action_step;
        break;
    case 1:
        smb_update_animation_pause((int)actor);
        if (character_get_animation_frame(actor) < 14)
            smb_queue_contact_attacks((Obj_22bc50 *)object, input);
        if (character_is_animation_finished(actor)) {
            smb_choose_action_after_attack((unsigned char *)object, (unsigned char *)input);
            player_get_position(object->target_position);
        }
        break;
    }
    smb_update_height(object, input);
    smb_update_collision((Actor_226940 *)object, input);
}

void smb_action_attack_front_right_alt(Object_22c410 *object, Arg *input)
{
    extern void smb_update_height(Object_22c410 *object, Arg *input);
    State_22c410 *state = &object->state;
    Character *actor = object->character;
    switch (object->action_step) {
    case 0:
        smb_play_animation((char *)object, 0x147c, 1);
        enemy_set_state((Obj_22b8b0 *)object, 2);
        character_set_animation_speed(actor, input->angle_dc);
        state->action = 0x147c;
        battle_clear_hit(actor);
        smb_stop_loop_sound((Entity_22e8f0 *)object);
        smb_play_sound(0x42bb, 1.0f, actor->position.v);
        ++object->action_step;
        break;
    case 1:
        smb_update_animation_pause((int)actor);
        if (character_get_animation_frame(actor) < 14)
            smb_queue_contact_attacks((Obj_22bc50 *)object, input);
        if (character_is_animation_finished(actor)) {
            smb_choose_action_after_attack((unsigned char *)object, (unsigned char *)input);
            player_get_position(object->target_position);
        }
        break;
    }
    smb_update_height(object, input);
    smb_update_collision((Actor_226940 *)object, input);
}

void smb_action_attack_front_right(Object_22c410 *object, Arg *input)
{
    extern void smb_update_height(Object_22c410 *object, Arg *input);
    State_22c410 *state = &object->state;
    Character *actor = object->character;
    switch (object->action_step) {
    case 0:
        smb_play_animation((char *)object, 0x1494, 1);
        enemy_set_state((Obj_22b8b0 *)object, 2);
        character_set_animation_speed(actor, input->angle_dc);
        state->action = 0x147c;
        battle_clear_hit(actor);
        smb_stop_loop_sound((Entity_22e8f0 *)object);
        smb_play_sound(0x42bb, 1.0f, actor->position.v);
        ++object->action_step;
        break;
    case 1:
        smb_update_animation_pause((int)actor);
        if (character_get_animation_frame(actor) < 14)
            smb_queue_contact_attacks((Obj_22bc50 *)object, input);
        if (character_is_animation_finished(actor)) {
            smb_choose_action_after_attack((unsigned char *)object, (unsigned char *)input);
            player_get_position(object->target_position);
        }
        break;
    }
    smb_update_height(object, input);
    smb_update_collision((Actor_226940 *)object, input);
}

void smb_action_attack_front_left_alt(Object_22c410 *object, Arg *input)
{
    extern void smb_update_height(Object_22c410 *object, Arg *input);
    State_22c410 *state = &object->state;
    Character *actor = object->character;
    switch (object->action_step) {
    case 0:
        smb_play_animation((char *)object, 0x1480, 1);
        enemy_set_state((Obj_22b8b0 *)object, 1);
        character_set_animation_speed(actor, input->angle_dc);
        state->action = 0x1480;
        battle_clear_hit(actor);
        smb_stop_loop_sound((Entity_22e8f0 *)object);
        smb_play_sound(0x42bb, 1.0f, actor->position.v);
        ++object->action_step;
        break;
    case 1:
        smb_update_animation_pause((int)actor);
        if (character_get_animation_frame(actor) < 14)
            smb_queue_contact_attacks((Obj_22bc50 *)object, input);
        if (character_is_animation_finished(actor)) {
            smb_choose_action_after_attack((unsigned char *)object, (unsigned char *)input);
            player_get_position(object->target_position);
        }
        break;
    }
    smb_update_height(object, input);
    smb_update_collision((Actor_226940 *)object, input);
}

void smb_action_attack_front_left(Object_22c410 *object, Arg *input)
{
    extern void smb_update_height(Object_22c410 *object, Arg *input);
    State_22c410 *state = &object->state;
    Character *actor = object->character;
    switch (object->action_step) {
    case 0:
        smb_play_animation((char *)object, 0x1495, 1);
        enemy_set_state((Obj_22b8b0 *)object, 1);
        character_set_animation_speed(actor, input->angle_dc);
        state->action = 0x1495;
        battle_clear_hit(actor);
        smb_stop_loop_sound((Entity_22e8f0 *)object);
        smb_play_sound(0x42bb, 1.0f, actor->position.v);
        ++object->action_step;
        break;
    case 1:
        smb_update_animation_pause((int)actor);
        if (character_get_animation_frame(actor) < 14)
            smb_queue_contact_attacks((Obj_22bc50 *)object, input);
        if (character_is_animation_finished(actor)) {
            smb_choose_action_after_attack((unsigned char *)object, (unsigned char *)input);
            player_get_position(object->target_position);
        }
        break;
    }
    smb_update_height(object, input);
    smb_update_collision((Actor_226940 *)object, input);
}

void smb_action_area_attack_start(Obj_228ab0 *a0, Arg *a1) {
    extern void smb_update_height(Obj_228ab0 *, Arg *);
    Sub_228ab0 *s = &a0->s;
    void *ent = a0->character;
    s->behaviour_flags |= 0x10;
    switch (a0->action_step) {
    case 0:
        smb_play_animation((char *)a0, 0x148e, 1);
        enemy_set_state((Obj_22b8b0 *)a0, 4);
        character_set_animation_speed(ent, a1->animation_e4);
        s->current_animation = 0x148e;
        a0->action_step++;
        break;
    case 1:
        if (character_is_animation_finished(ent)) {
            enemy_set_action((Obj_22b8b0 *)a0, 0x23);
            player_get_position(a0->target_position);
        }
        break;
    }
    smb_update_height(a0, a1);
    smb_update_collision((Actor_226940 *)a0, a1);
}

void smb_action_area_attack(Event *e, Arg *s)
{
    extern void smb_update_height(Event *,Arg *);
    Work_22ce70 *w = &e->work;
    Character *a = e->character;
    float point[4];
    w->behaviour_flags |= 16;
    switch (e->action_step) {
    case 0:
        smb_play_animation((char *)e, 0x148f, 1);
        enemy_set_state((Obj_22b8b0 *)e, 4);
        character_set_animation_speed(a, s->animation_e4);
        w->current_animation = 0x148f;
        w->counter = 0;
        ++e->action_step;
        break;
    case 1:
        if (character_get_animation_frame(a) >= s->frame) {
            if (enemy_can_see_player_unobstructed(a, a->position.v, a->rotation.v[1], s->a, s->b)) {
                sceVu0CopyVector(point, a->position.v);
                point[3] = s->scale;
                battle_clear_hit(e->character);
                battle_queue_attack_directed(e->character, a->position.v, point, 100);
                w->area_attack_is_shaking = 1;
            }
            water_mist_create();
            water_drops_create();
            w->action_timer = 0.0f;
            character_pause_animation(a);
            smb_play_sound(0x42ba, 1.0f, a->position.v);
            ++e->action_step;
        }
        break;
    case 2:
        w->area_attack_is_shaking = 1;
        if (w->action_timer >= s->duration) {
            character_resume_animation(a);
            ++e->action_step;
        }
        w->action_timer += frame_get_seconds();
        break;
    case 3:
        if (character_is_animation_finished(a)) ++e->action_step;
        break;
    case 4:
        if (enemy_can_see_player_unobstructed(a, a->position.v, a->rotation.v[1], s->c, s->d)) enemy_set_action((Obj_22b8b0 *)e, 37);
        else smb_choose_action_after_attack((unsigned char *)e, (unsigned char *)s);
        player_get_position(e->params);
        break;
    }
    smb_update_height(e, s);
    smb_update_collision((Actor_226940 *)e, s);
}

void smb_action_attack_close_front(Obj_22ac20 *a0, Arg *a1) {
    extern void smb_update_height(Obj_22ac20 *, Arg *);
    Sub_22ac20 *s = &a0->s;
    char *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        smb_play_animation((char *)a0, 0x147b, 1);
        enemy_set_state((Obj_22b8b0 *)a0, 0);
        character_set_animation_speed(ent, a1->angle_dc);
        s->f10 = 0x147b;
        battle_clear_hit(ent);
        smb_stop_loop_sound((Entity_22e8f0 *)a0);
        smb_play_sound(0x42bb, 1.0f, ent + 0x20);
        a0->action_step++;
        break;
    case 1:
        smb_update_animation_pause((int)ent);
        if (character_get_animation_frame(ent) < 0x10) {
            smb_queue_contact_attacks((Obj_22bc50 *)a0, a1);
        }
        if (character_is_animation_finished(ent)) {
            smb_choose_action_after_attack((unsigned char *)a0, (unsigned char *)a1);
            player_get_position(a0->target_position);
        }
        break;
    }
    smb_update_height(a0, a1);
    smb_update_collision((Actor_226940 *)a0, a1);
}

void smb_action_follow_up_start(Obj_22ac20 *a0, Arg *a1) {
    extern void smb_update_height(Obj_22ac20 *, Arg *);
    Sub_22ac20 *s = &a0->s;
    char *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        smb_play_animation((char *)a0, 0x147a, 1);
        enemy_set_state((Obj_22b8b0 *)a0, 3);
        character_set_animation_speed(ent, a1->fe0);
        s->f10 = 0x147a;
        a0->action_step++;
        break;
    case 1:
        if (character_is_animation_finished(ent)) {
            smb_play_animation((char *)a0, 0x1490, 1);
            s->f10 = 0x1490;
            smb_stop_loop_sound((Entity_22e8f0 *)a0);
            smb_play_sound(0x42bd, 1.0f, ent + 0x20);
            a0->action_step++;
        }
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action((Obj_22b8b0 *)a0, 0x26);
            player_get_position(a0->target_position);
        }
        break;
    }
    smb_update_height(a0, a1);
    smb_update_collision((Actor_226940 *)a0, a1);
}

void smb_action_follow_up_attack(Obj_22ac20 *a0, Arg *a1) {
    extern void smb_update_height(Obj_22ac20 *, Arg *);
    Sub_22ac20 *s = &a0->s;
    char *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        smb_play_animation((char *)a0, 0x1491, 1);
        enemy_set_state((Obj_22b8b0 *)a0, 3);
        character_set_animation_speed(ent, a1->fe0);
        s->f10 = 0x1491;
        battle_clear_hit(ent);
        smb_stop_loop_sound((Entity_22e8f0 *)a0);
        smb_play_sound(0x42bb, 1.0f, ent + 0x20);
        a0->action_step++;
        break;
    case 1:
        if (character_get_animation_frame(ent) < 0xe) {
            smb_queue_follow_up_attacks((Obj_22bc50 *)a0, a1);
        }
        if (character_is_animation_finished(ent)) {
            smb_choose_action_after_attack((unsigned char *)a0, (unsigned char *)a1);
            player_get_position(a0->target_position);
        }
        break;
    }
    smb_update_height(a0, a1);
    smb_update_collision((Actor_226940 *)a0, a1);
}

void smb_action_flinch_light_center(Object_22d430 *object, Arg *input)
{
    extern void smb_choose_next_action(Object_22d430 *object, Arg *input);
    extern void smb_update_height(Object_22d430 *object, Arg *input);
    State_22d430 *state = &object->state;
    Character *actor = object->character;
    float step = 1000.0f * frame_get_seconds();
    step *= frame_get_seconds();
    state->elapsed += frame_get_seconds();
    state->behaviour_flags |= 0x10;
    switch (object->action_step) {
    case 0:
        smb_play_animation((char *)object, 0x1486, 1);
        enemy_set_state((Obj_22b8b0 *)object, 5);
        smb_play_sound(0x42b9, 1.0f, actor->position.v);
        state->elapsed = 0.0f;
        ++object->action_step;
        break;
    case 1:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if (character_get_animation_frame(actor) >= input->limit) {
            enemy_set_state((Obj_22b8b0 *)object, 0);
            ++object->action_step;
        }
        break;
    case 2:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        character_set_animation_speed(actor, state->flinch_speed_offset);
        if (character_is_animation_finished(actor)) {
            smb_choose_next_action(object, input);
            state->flinch_speed_offset = 0;
        }
        break;
    }
    smb_update_height(object, input);
    smb_update_collision((Actor_226940 *)object, input);
}

void smb_action_flinch_light_right(Object_22d430 *object, Arg *input)
{
    extern void smb_choose_next_action(Object_22d430 *object, Arg *input);
    extern void smb_update_height(Object_22d430 *object, Arg *input);
    State_22d430 *state = &object->state;
    Character *actor = object->character;
    float step = 1000.0f * frame_get_seconds();
    step *= frame_get_seconds();
    state->elapsed += frame_get_seconds();
    state->behaviour_flags |= 0x10;
    switch (object->action_step) {
    case 0:
        smb_play_animation((char *)object, 0x1488, 1);
        enemy_set_state((Obj_22b8b0 *)object, 7);
        smb_play_sound(0x42b9, 1.0f, actor->position.v);
        state->elapsed = 0.0f;
        ++object->action_step;
        break;
    case 1:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if (character_get_animation_frame(actor) >= input->limit) {
            enemy_set_state((Obj_22b8b0 *)object, 0);
            ++object->action_step;
        }
        break;
    case 2:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        character_set_animation_speed(actor, state->flinch_speed_offset);
        if (character_is_animation_finished(actor)) {
            smb_choose_next_action(object, input);
            state->flinch_speed_offset = 0;
        }
        break;
    }
    smb_update_height(object, input);
    smb_update_collision((Actor_226940 *)object, input);
}

void smb_action_flinch_light_left(Object_22d430 *object, Arg *input)
{
    extern void smb_choose_next_action(Object_22d430 *object, Arg *input);
    extern void smb_update_height(Object_22d430 *object, Arg *input);
    State_22d430 *state = &object->state;
    Character *actor = object->character;
    float step = 1000.0f * frame_get_seconds();
    step *= frame_get_seconds();
    state->elapsed += frame_get_seconds();
    state->behaviour_flags |= 0x10;
    switch (object->action_step) {
    case 0:
        smb_play_animation((char *)object, 0x148a, 1);
        enemy_set_state((Obj_22b8b0 *)object, 6);
        smb_play_sound(0x42b9, 1.0f, actor->position.v);
        state->elapsed = 0.0f;
        ++object->action_step;
        break;
    case 1:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if (character_get_animation_frame(actor) >= input->limit) {
            enemy_set_state((Obj_22b8b0 *)object, 0);
            ++object->action_step;
        }
        break;
    case 2:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        character_set_animation_speed(actor, state->flinch_speed_offset);
        if (character_is_animation_finished(actor)) {
            smb_choose_next_action(object, input);
            state->flinch_speed_offset = 0;
        }
        break;
    }
    smb_update_height(object, input);
    smb_update_collision((Actor_226940 *)object, input);
}

void smb_action_flinch_heavy_center(Object_22d430 *object, Arg *input)
{
    extern void smb_choose_next_action(Object_22d430 *object, Arg *input);
    extern void smb_update_height(Object_22d430 *object, Arg *input);
    State_22d430 *state = &object->state;
    Character *actor = object->character;
    float step = 1000.0f * frame_get_seconds();
    step *= frame_get_seconds();
    state->elapsed += frame_get_seconds();
    state->behaviour_flags |= 0x10;
    switch (object->action_step) {
    case 0:
        smb_play_animation((char *)object, 0x1487, 1);
        enemy_set_state((Obj_22b8b0 *)object, 5);
        smb_play_sound(0x42b9, 1.0f, actor->position.v);
        state->elapsed = 0.0f;
        ++object->action_step;
        break;
    case 1:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if (character_get_animation_frame(actor) >= input->limit_88) {
            enemy_set_state((Obj_22b8b0 *)object, 0);
            ++object->action_step;
        }
        break;
    case 2:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        character_set_animation_speed(actor, state->flinch_speed_offset);
        if (character_is_animation_finished(actor)) {
            smb_choose_next_action(object, input);
            state->flinch_speed_offset = 0;
        }
        break;
    }
    smb_update_height(object, input);
    smb_update_collision((Actor_226940 *)object, input);
}

void smb_action_flinch_heavy_right(Object_22d430 *object, Arg *input)
{
    extern void smb_choose_next_action(Object_22d430 *object, Arg *input);
    extern void smb_update_height(Object_22d430 *object, Arg *input);
    State_22d430 *state = &object->state;
    Character *actor = object->character;
    float step = 1000.0f * frame_get_seconds();
    step *= frame_get_seconds();
    state->elapsed += frame_get_seconds();
    state->behaviour_flags |= 0x10;
    switch (object->action_step) {
    case 0:
        smb_play_animation((char *)object, 0x1489, 1);
        enemy_set_state((Obj_22b8b0 *)object, 7);
        smb_play_sound(0x42b9, 1.0f, actor->position.v);
        state->elapsed = 0.0f;
        ++object->action_step;
        break;
    case 1:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if (character_get_animation_frame(actor) >= input->limit_88) {
            enemy_set_state((Obj_22b8b0 *)object, 0);
            ++object->action_step;
        }
        break;
    case 2:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        character_set_animation_speed(actor, state->flinch_speed_offset);
        if (character_is_animation_finished(actor)) {
            smb_choose_next_action(object, input);
            state->flinch_speed_offset = 0;
        }
        break;
    }
    smb_update_height(object, input);
    smb_update_collision((Actor_226940 *)object, input);
}

void smb_action_flinch_heavy_left(Object_22d430 *object, Arg *input)
{
    extern void smb_choose_next_action(Object_22d430 *object, Arg *input);
    extern void smb_update_height(Object_22d430 *object, Arg *input);
    State_22d430 *state = &object->state;
    Character *actor = object->character;
    float step = 1000.0f * frame_get_seconds();
    step *= frame_get_seconds();
    state->elapsed += frame_get_seconds();
    state->behaviour_flags |= 0x10;
    switch (object->action_step) {
    case 0:
        smb_play_animation((char *)object, 0x148b, 1);
        enemy_set_state((Obj_22b8b0 *)object, 6);
        smb_play_sound(0x42b9, 1.0f, actor->position.v);
        state->elapsed = 0.0f;
        ++object->action_step;
        break;
    case 1:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if (character_get_animation_frame(actor) >= input->limit_88) {
            enemy_set_state((Obj_22b8b0 *)object, 0);
            ++object->action_step;
        }
        break;
    case 2:
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        character_set_animation_speed(actor, state->flinch_speed_offset);
        if (character_is_animation_finished(actor)) {
            smb_choose_next_action(object, input);
            state->flinch_speed_offset = 0;
        }
        break;
    }
    smb_update_height(object, input);
    smb_update_collision((Actor_226940 *)object, input);
}

void smb_action_flinch_rapid_center(Obj_22ddf0 *a0, void *a1) {
    extern void smb_choose_next_action(Obj_22ddf0 *, void *);
    extern void smb_update_height(Obj_22ddf0 *, void *);
    Work_22ddf0 *w = &a0->f50;
    Character *s = a0->character;
    float dt = 1000.0f * frame_get_seconds();
    dt *= frame_get_seconds();
    w->f6c += frame_get_seconds();
    w->behaviour_flags |= 0x10;
    switch (a0->action_step) {
    case 0:
        smb_play_animation((char *)a0, 0x1486, 0);
        enemy_set_state((Obj_22b8b0 *)a0, 8);
        character_set_animation_speed(s, 0x1000);
        w->f6c = 0.0f;
        a0->action_step++;
        break;
    case 1:
        if (w->f6c > 0.01f) {
            enemy_set_state((Obj_22b8b0 *)a0, 0);
            a0->action_step++;
        }
        break;
    case 2:
        s->speed -= dt;
        if (s->speed < 0.0f) {
            s->speed = 0.0f;
        }
        character_set_animation_speed(s, 0x400);
        if (character_is_animation_finished(s) != 0) {
            smb_choose_next_action(a0, a1);
            w->flinch_speed_offset = 0;
        }
        break;
    }
    smb_update_height(a0, a1);
    smb_update_collision((Actor_226940 *)a0, (const Arg *)a1);
}

void smb_action_flinch_rapid_left(Entity_22df70 *p,void *context)
{
    extern void smb_choose_next_action(Entity_22df70 *,void *);
    extern void smb_update_height(Entity_22df70 *,void *);
    Frame_22df70 *f=&p->frame;
    float *a=p->character;
    float amount=1000.0f*frame_get_seconds();
    amount*=frame_get_seconds();
    f->timer+=frame_get_seconds();
    f->flags|=0x10;
    switch(p->action_step){
    case 0:
        smb_play_animation((char *)p,5258,0);
        enemy_set_state((Obj_22b8b0 *)p,9);
        f->timer=0.0f;
        ++p->action_step;
        break;
    case 1:
        if(!(f->timer<=0.01f)){
            enemy_set_state((Obj_22b8b0 *)p,0);
            ++p->action_step;
        }
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,0x400);
        if(character_is_animation_finished(a)){
            smb_choose_next_action(p,context);
            f->effect.blend=0;
        }
        break;
    }
    smb_update_height(p,context);
    smb_update_collision((Actor_226940 *)p,(const Arg *)context);
}

void smb_action_flinch_rapid_right(Entity_22df70 *p,void *context)
{
    extern void smb_choose_next_action(Entity_22df70 *,void *);
    extern void smb_update_height(Entity_22df70 *,void *);
    Frame_22df70 *f=&p->frame;
    float *a=p->character;
    float amount=1000.0f*frame_get_seconds();
    amount*=frame_get_seconds();
    f->timer+=frame_get_seconds();
    f->flags|=0x10;
    switch(p->action_step){
    case 0:
        smb_play_animation((char *)p,5256,0);
        enemy_set_state((Obj_22b8b0 *)p,10);
        f->timer=0.0f;
        ++p->action_step;
        break;
    case 1:
        if(!(f->timer<=0.01f)){
            enemy_set_state((Obj_22b8b0 *)p,0);
            ++p->action_step;
        }
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,0x400);
        if(character_is_animation_finished(a)){
            smb_choose_next_action(p,context);
            f->effect.blend=0;
        }
        break;
    }
    smb_update_height(p,context);
    smb_update_collision((Actor_226940 *)p,(const Arg *)context);
}

/* SH3_RODATA 0x003c4ad0 */
void smb_action_die(State_22e270 *s, void *arg)
{
    extern void smb_update_height(State_22e270 *, void *);
    Work_22e270 *w = &s->work;
    Character *b = s->character;
    w->behaviour_flags |= 16;
    switch (s->action_step) {
    case 0:
        switch (s->state) {
        case 1: case 6: case 9:
            smb_play_animation((char *)s, 5273, 0);
            break;
        case 2: case 7: case 10:
            smb_play_animation((char *)s, 5274, 0);
            break;
        case 0: case 3: case 4: case 5: case 8: default:
            smb_play_animation((char *)s, 5272, 0);
            break;
        }
        character_set_animation_speed(b, smb_death_animation_speed);
        OVL_01f6ddb0(2);
        smb_play_sound(0x42bc, 1.0f, b->position.v);
        ++s->action_step;
        break;
    case 1:
        if (character_get_animation_frame(s->character) >= 42) {
            water_mist_create();
            ++s->action_step;
        }
        break;
    case 2:
        if (character_is_animation_finished(s->character)) {
            enemy_set_state((Obj_22b8b0 *)s, 12);
            ++s->action_step;
        }
        break;
    case 3:
        OVL_01f6ddb0(3);
        enemy_set_boss_defeated(1);
        game_data_count_enemy_kill(0x210, w->id);
        if (battle_is_player_grabbed())
            battle_release_player();
        ++s->action_step;
    case 4:
        break;
    }
    smb_update_height(s, arg);
    smb_update_collision((Actor_226940 *)s, (const Arg *)arg);
}

static inline void apply_motion(float *vertical, Vector *delta, Actor_22e450 *actor, float rise)
{
    *vertical = rise;
    sh3_vu_add4(&actor->character->position, &actor->character->position, delta);
    actor->character->ground_height = *vertical;
}
void smb_action_fall_to_floor(Actor_22e450 *actor)
{
    extern void enemy_set_action(Actor_22e450 *, int);
    Trajectory *trajectory = &actor->trajectory;
    switch (actor->action_step) {
    case 0:
    {
        Vector delta;
        Hit hit;
        Vector below, above;

        trajectory->rise += (4900.0f * frame_get_seconds()) / 2.0f;
        sh3_copy_quad(&delta, &actor->destination);
        sh3_vu_scale4(&delta, &delta, 1000.0f * frame_get_seconds());
        apply_motion(&delta.v[1], &delta, actor, trajectory->rise);
        sh3_copy_quad(&below, &actor->character->position);
        sh3_copy_quad(&above, &actor->character->position);
        below.v[1] -= 1000.0f;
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
        ++actor->action_step;
        break;
    case 3:
        if (character_is_animation_finished(actor->character)) {
            enemy_set_action(actor, 3);
            enemy_set_state((Obj_22b8b0 *)actor, 0);
        }
        break;
    }
}

void smb_move_forward(char *p)
{
    float *a=*(float **)(p+4);
    float s=sinf(a[0x110/4]);
    a[8]+=a[0x104/4]*s;
    s=cosf(a[0x110/4]);
    a[10]+=a[0x104/4]*s;
}

void smb_play_animation(char *p,int id,int repeat)
{
    void *result;
    Entry *entry=&enemy_animation_table[id-5000];
    char *state=p+80;
    result=character_get_animation_data(*(void **)(p+4));
    character_start_animation(*(void **)(p+4),0,repeat?4:2,entry,result);
    *(int *)(state+16)=id;
}

int smb_get_action(void)
{
    int state=-1;
    if(enemy_count_by_kind(0x210)) state=enemy_find_by_kind(0x210,1)->action;
    return state;
}

int smb_get_sound_action_shake(void)
{
    int state=-1;
    if(enemy_count_by_kind(0x210)) state=enemy_find_by_kind(0x210,1)->sound_action_is_shaking;
    return state;
}

int smb_get_area_attack_shake(void)
{
    int state=-1;
    if(enemy_count_by_kind(0x210)) state=enemy_find_by_kind(0x210,1)->area_attack_is_shaking;
    return state;
}

int smb_play_sound(int id, float volume, void *position)
{
    return sound_se_play_at(id, position, 0, 0, volume, 10000.0f);
}

void smb_start_loop_sound(Entity3 *p) { Inner *q=&p->data; if (p->data.loop_sound_state != 1) q->loop_sound_state=0; }

void smb_stop_loop_sound(Entity_22e8f0 *p)
{
    Entity_22e8f0 *state=(Entity_22e8f0 *)((char *)p+0x50);
    switch(state->state) {
    case 1:
        sound_se_stop(0x42b8,(int)state->channel);
        break;
    }
    state->state=2;
}

#define true 1
#define false 0
void smb_resume_loop_sound(S_22e940 *a0) {
    Sub_22e940 *a1 = &a0->sub;
    switch (a1->loop_sound_state) {
    case 1:
        a1->loop_sound_state = 0;
        break;
    }
}
#undef true
#undef false

void smb_suspend_loop_sound(S_22e970 *p) {
     Inner_22e970 *q=&p->data; switch(p->data.loop_sound_state) { case 1: sound_se_stop(0x42b8,q->loop_sound_handle); break; } }
