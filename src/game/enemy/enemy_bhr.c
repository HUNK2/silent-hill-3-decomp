/* enemy/enemy_bhr: 0x002e0700 to 0x002eafe0. The grouping is well supported. */

#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-geometry-v1.h"
#include "ps2-helpers/vu-offset-v1.h"
#include "ps2-helpers/vu-vector-v1.h"

typedef struct Node2 Node2;

typedef struct Animation Animation;
typedef struct Entity Entity;

/* Object fields, handler signatures and settings provisional. */
#define FIELD(p, offset, type) (*(type *)((char *)(p) + (offset)))
#define F(p, offset) FIELD(p, offset, float)
#define H(p, offset) FIELD(p, offset, unsigned short)
typedef void (*Callback)(void *);
#define B(p, offset) FIELD(p, offset, unsigned char)
typedef struct { Callback update_callback; void *character; float fields[82]; } Object;
/* Provisional movement and animation field names. */
/* Field names and the actor operation prototypes are inferred from usage. */

typedef struct Node Node;
struct Node {
    int reserved;
    Node *parent;
    unsigned char reserved8[8];
    Vector transform[4];
};
typedef struct {
    unsigned first, second;
} Pair;
typedef union {
    Vector row[4];
    Pair pair[8];
} MatrixView;
typedef struct {
    unsigned char pad[0x40];
    MatrixView world_matrix;
    Node *first_joint;
} Pose;
/* Field meaning and linked declarations are provisional. */
typedef struct { int unknown[2]; int phase; } Object_2e0e40;
typedef struct Sub2e0f80 {
    char pad00[0xc];
    volatile unsigned short kind;
    volatile short id;
} Sub2e0f80;
typedef struct S2e0f80 {
    char pad00[4];
    Sub2e0f80 *f04;
    char pad08[0x54];
    float f5c;
    char pad60[0x24];
    float f84;
    char pad88[0x60];
    float fe8;
    char padec[0x49];
    unsigned char f135;
    char pad136[0x24];
    unsigned short f15a;
} S2e0f80;
/* Object layout and callee declarations are provisional. */
struct Entity {
    int update_callback;
    Animation *character;
    char pad08[8];
    Vector target_position;
    char destination[0x10];
    float offset[3];
    char reserved3c[0x14];
    float phase_timer;
    float target_yaw;
    float accumulated_damage;
    float body_height;
    int current_animation;
    int requested_animation;
    float body_radius;
    float alert_timer;
    char reserved70[0x10];
    float radius;
    float sight_scale;
    float walk_speed;
    char unused8c[12];
    float cooldown;
    float delay;
    float progress;
    float targetYaw_a4;
    float damage_threshold;
    char reservedac[0x8];
    float run_speed;
    float cooldown_b8;
    float timer_bc;
    char beforePreviousHeading[4];
    float previousHeading;
    float tolerance;
    float scale;
    float stagger_damage;
    float stagger_threshold;
    float recovery;
    float reach;
    float scale_e0;
    char reservede4[0x4];
    float hearing_threshold_scale;
    char reservedec[0x8];
    int sound;
    char reservedf8[0x4];
    float cooldown_fc;
    char reserved100[0x10];
    short animation_110;
    short activity;
    char pad114[28];
    unsigned char active;
    unsigned char adjust_angle;
    unsigned char turning;
    unsigned char delay_133;
    char pad134;
    unsigned char form;
    unsigned char attempts;
    char reserved137[0x1];
    unsigned char soundPlayed;
    unsigned char active_139;
    char beforeState[34];
    unsigned short action_step;
    unsigned short alert_level;
};
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: bhr_set_alert @ 0x002e1220 (32 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): d0d8bf9befddb79bdfcafc0d0528ed06308a3ae9dee708922b95586c734c70a7
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
/* Layout provisional. */ struct S { char a[108]; int x; char b[238]; short state; };
struct Node2 {
    int unknown;
    Node2 *next;
    char unused08[56];
    Vector position;
};
struct Animation {
    char reserved00[0xc];
    unsigned short kind;
    unsigned short id;
    char pad10[16];
    Vector position;
    float reserved;
    float angle;
    char beforeRoot[72];
    Node2 *first_joint;
    char beforePhase[128];
    float speed;
    char reserved108[0x8];
    float move_angle;
    char reserved114[0x88];
    float health;
    float max_health;
};

typedef struct {
    char beforePosition[0x20];
    Vec4 position;
    char beforeAdjusted[0x60];
    Vec4 adjusted;
} State;
typedef struct {
    int reserved;
    State *volatile state;
} Owner;

typedef struct {
    unsigned char kind, flags;
    unsigned short unknown;
    int type, group, reserved;
    Vector start, end;
} Shape;
typedef struct {
    int update_callback;
    Animation *character;
    unsigned char reserved08[0x28];
    float position[3];
    unsigned char reserved3c[0x2c];
    float body_radius;
} Object_2e3080;
typedef struct {
    unsigned short reserved[3];
    unsigned short start, end;
} Range;
typedef struct {
    Vec4 row[4];
} Matrix_2e3490;
typedef struct Sub {
    char pad0[0x20];
    int f20;
    char pad1[0x10];
    float f34;
} Sub;
typedef struct Obj {
    char update_callback[0x4];
    Sub *character;
    char pad1[0x84];
    float f8c;
    float f90;
    float f94;
    char pad2[0xc6];
    short alert_level;
} Obj;
typedef struct Ent {
    char pad0[0x20];
    float position[4];
    char pad1[0x4];
    float f34;
} Ent;
typedef struct Obj_2e5090 {
    char update_callback[4];
    Ent *character;
    char pad1[0x84];
    float f8c;
    float f90;
    float f94;
    char pad2[0x20];
    float fb8;
    char pad3[0x8];
    float fc4;
    char pad4[0x6b];
    unsigned char f133;
    char pad5[0x1];
    unsigned char form;
    char pad6[0x28];
    unsigned short alert_level;
} Obj_2e5090;
typedef struct Joint Joint;
struct Joint {
    int id;
    Joint *parent;
    unsigned char pad8[8];
    Vector matrix[4];
};
typedef struct {
    unsigned char pad0[0x20];
    Vector position;
    float rotation[4];
    Vector world_matrix[4];
    Joint *first_joint;
} Actor_2e57c0;
typedef struct {
    unsigned char update_callback[4];
    Actor_2e57c0 *character;
    unsigned char pad8[8];
    Vector target_position;
    unsigned char pad20[0x30];
    float phase_timer;
    unsigned char beforeHeight[8];
    float body_height;
    unsigned char beforePrevious[0x30];
    float previous;
    float current;
    float delta;
    unsigned char pad9c[0x44];
    float weight;
    unsigned char pade4[0x4c];
    unsigned char finished;
    unsigned char pad131[2];
    unsigned char life;
    unsigned char strike;
    unsigned char form;
    unsigned char strikeCount;
    unsigned char pad137[0x25];
    unsigned short action_step;
} State_2e57c0;
typedef struct {
    unsigned char pad0[0x20];
    float position[4];
    float rotation[4];
    unsigned char pad40[0xc4];
    float speed;
} Actor_2e5b50;
typedef struct {
    unsigned char update_callback[4];
    Actor_2e5b50 *character;
    unsigned char pad8[8];
    float target_position[4];
    unsigned char pad20[0x70];
    float previous;
    float current;
    float delta;
    unsigned char pad9c[0x3c];
    float rate;
    unsigned char paddc[4];
    float weight;
    unsigned char pade4[0x4c];
    unsigned char finished;
    unsigned char adjustAngle;
    unsigned char pad132[0x2a];
    unsigned short action_step;
} State_2e5b50;
typedef struct {
    unsigned char update_callback[4];
    Actor_2e57c0 *character;
    unsigned char pad8[8];
    Vector target_position;
    unsigned char pad20[0x30];
    float phase_timer;
    unsigned char pad54[0x3c];
    float previous;
    float current;
    float delta;
    unsigned char pad9c[0x44];
    float weight;
    unsigned char pade4[0x4c];
    unsigned char finished;
    unsigned char pad131[2];
    unsigned char life;
    unsigned char strike;
    unsigned char form;
    unsigned char strikeCount;
    unsigned char pad137[0x25];
    unsigned short action_step;
} State_2e5e00;
typedef struct Ent_2e66c0 {
    char pad0[0x104];
    int f104;
} Ent_2e66c0;
typedef struct Obj_2e66c0 {
    char update_callback[4];
    Ent_2e66c0 *character;
    char pad1[8];
    float target_position[4];
    char pad2[0x113];
    unsigned char f133;
    char pad3[4];
    unsigned char f138;
    char pad4[0x23];
    unsigned short action_step;
} Obj_2e66c0;
typedef struct {
    unsigned char pad0[0x20];
    Vector position;
    float rotation[4];
} Actor_2e6ab0;
typedef struct {
    unsigned char update_callback[4];
    Actor_2e6ab0 *character;
    unsigned char pad8[8];
    Vector target_position;
    unsigned char pad20[0x84];
    float direction;
    unsigned char pada8[0x10];
    float recovery;
    float delay;
    unsigned char padc0[4];
    float heading;
    float drift;
    unsigned char padcc[0x67];
    unsigned char active;
    unsigned char pad134[2];
    unsigned char latch;
    unsigned char pad137[0x25];
    unsigned short action_step;
} State_2e6ab0;
struct Sub2E6 {
    char pad0[0x20];
    int f20;
    char pad24[0xe0];
    int f104;
};
struct Obj2E6 {
    char update_callback[0x4];
    struct Sub2E6 *character;
    char pad8[0x8];
    int f10;
    char pad14[0x11f];
    unsigned char f133;
    char pad134[0x4];
    unsigned char f138;
    char pad139[0x23];
    unsigned short action_step;
};
typedef struct Ent_2e7000 {
    char pad0[0x20];
    float position[4];
    char pad1[0xd4];
    float speed;
    char pad2[0x94];
    float health;
} Ent_2e7000;
typedef struct Obj_2e7000 {
    char update_callback[4];
    Ent_2e7000 *character;
    char pad1[0x50];
    float accumulated_damage;
    char pad2[0x4c];
    float damage_threshold;
    char pad3[0x2c];
    int fd8;
    char pad4[0x34];
    short f110;
    char pad5[0x1e];
    unsigned char f130;
    char pad6[0x4];
    unsigned char form;
    char pad7[0x26];
    unsigned short action_step;
} Obj_2e7000;
typedef struct Obj_2e7ea0 {
    char update_callback[4];
    Ent_2e7000 *character;
    char pad1[0x50];
    float accumulated_damage;
    char body_height[0x4];
    int current_animation;
    char pad2[0x44];
    float damage_threshold;
    char pad3[0x2c];
    int fd8;
    char pad4[0x34];
    short f110;
    char pad5[0x1e];
    unsigned char f130;
    char pad6[0x4];
    unsigned char form;
    char pad7[0x26];
    unsigned short action_step;
} Obj_2e7ea0;
/* Inferred controller layout. 002e2f20 likely uses a0 preserved by 002e2eb0 as in 002e9da0. */
typedef struct { int header[3]; unsigned short kind,id; int data[4]; float position[4],rotation[4]; int fields[49]; float speed; int more[37]; float health; } Entity_2e8c80;
typedef struct { int update_callback; Entity_2e8c80 *character; int fields[18]; float phase_timer; int misc[23]; float down_seconds; int words[6]; float scale; int slots[10]; int handle; unsigned char unknown[57],form,other[38]; unsigned short action_step; } Controller;
typedef struct Ent_2e8f60 {
    char pad0[0xc];
    unsigned short kind;
    unsigned short id;
    char pad1[0x10];
    float f20;
    float f24;
    char pad2[0xc];
    float f34;
    char beforeRoot[0x48];
    Node2 *first_joint;
    char beforeOffset[0x80];
    float speed;
    char pad4[0x94];
    float health;
} Ent_2e8f60;
typedef struct Obj_2e8f60 {
    char update_callback[4];
    Ent_2e8f60 *character;
    char pad1[0x48];
    float phase_timer;
    char beforeHeight[8];
    float body_height;
    char beforeTimer[0x50];
    float down_seconds;
    char pad3[0x18];
    float fcc;
    char pad4[0x28];
    int ff8;
    char pad5[0x39];
    unsigned char form;
    char pad6[0x26];
    unsigned short action_step;
} Obj_2e8f60;
typedef struct Ent_2e9230 {
    char pad0[0x20];
    float position[4];
    char pad1[0xd4];
    float speed;
} Ent_2e9230;
typedef struct Obj_2e9230 {
    char pad0[4];
    Ent_2e9230 *f04;
    char pad1[0x50];
    int f58;
    char pad2[0x3c];
    int f98;
    char pad3[0x3c];
    float fd8;
    float fdc;
    char pad4[0x14];
    int ff4;
    char pad5[0x18];
    short f110;
    short f112;
    char pad6[0x1c];
    unsigned char f130;
    char pad7[0x7];
    unsigned char f138;
    unsigned char f139;
    char pad8[0x22];
    unsigned short f15c;
} Obj_2e9230;
typedef struct {
    int update_callback;
    Animation *character;
    char pad08[8];
    Vector target_position;
    char pad20[0x30];
    float phase_timer, target_yaw, accumulated_damage, body_height;
    char pad60[0x38];
    int field98;
    char pad9c[8];
    float angle;
    char pada8[0x30];
    float fieldd8, threshold, pade0, cooldown;
    char pade8[0x28];
    short field110, field112;
    char pad114[0x1c];
    unsigned char field130;
    char pad131[4];
    unsigned char form;
    char pad136[0x26];
    unsigned short action_step;
} Entity_2e9820;
typedef struct Obj_2e9b10 {
    char pad0[0x4];
    void *f04;
    char pad1[0x50];
    int f58;
    char pad2[0x3c];
    int f98;
    char pad3[0x3c];
    float fd8;
    char pad4[0x34];
    short f110;
    short f112;
    char pad5[0x1c];
    unsigned char f130;
    char pad6[0x2b];
    unsigned short f15c;
} Obj_2e9b10;
struct Sub2E {
    char pad0[0x24];
    float f24;
};
struct Obj2E {
    char pad0[0x4];
    struct Sub2E *sub;
    char pad8[0x50];
    int f58;
    char pad5c[0x3c];
    int f98;
    char pad9c[0x3c];
    float fd8;
    char paddc[0x34];
    short f110;
    short f112;
    char pad114[0x1c];
    signed char f130;
    char pad131[0x2b];
    unsigned short f15c;
};
typedef struct { int update_callback; float *character; char pad[0x48]; float phase_timer; char gap[0x108]; unsigned short action_step; } Entity_2e9da0;
/* Names, field roles, and callee declarations are provisional. */
typedef struct {
    char reserved[0x20];
    float position[3];
    char unknown[0xd8];
    float speed;
    char padding[8];
    float move_angle;
} Actor_2ea7a0;
typedef struct { int update_callback; Actor_2ea7a0 *character; } Object_2ea7a0;
typedef struct { int words[3]; } Entry;
/* Layout and callee declarations are provisional. */
typedef struct Actor_2ea9d0 Actor_2ea9d0;
typedef struct { char reserved[0xc0]; float amount; } State_2ea9d0;
/* The fields at d0 and d4 are the remaining amount and step. */
typedef struct {
    unsigned char reserved0[0x58];
    float accumulated_damage;
    unsigned char reserved1[0x4c];
    float damage_threshold;
    unsigned char reserved2[0x24];
    float stagger_damage, stagger_threshold;
} State_2eaa30;
typedef struct {
    unsigned char pad0[0x20];
    unsigned char f20[0xe4];
    float speed;
    unsigned char pad108[0x8];
    float move_angle;
} SubObj;
typedef struct {
    unsigned char pad0[0x4];
    SubObj *sub;
    unsigned char pad8[0x48];
    float f50;
    unsigned char pad54[0xc4];
    unsigned short f118;
    unsigned char pad11a[0x42];
    unsigned short f15c;
} Obj_2eaa80;
typedef struct {
    int update_callback;
    Animation *character;
    char beforeDistance[0xd4];
    float distance, timer;
    char beforeAction[0x72];
    unsigned short state;
    unsigned short state_step, mode;
} Actor_2ead90;
typedef struct Ent_2eafe0 {
    char pad0[0x20];
    float position[4];
} Ent_2eafe0;
typedef struct Obj_2eafe0 {
    char pad0[4];
    Ent_2eafe0 *f04;
    char pad1[0xe8];
    float ff0;
    int ff4;
    char pad2[0x41];
    unsigned char f139;
} Obj_2eafe0;
/* Inferred hit response state and field names. */

typedef struct {
    Vector hit_position, hit_direction;
    unsigned short hit_attack, hit_type;
    int flags;
    float damage_amount, hit_force;
    int status, data[6];
    float health, max_health;
} Hit;
typedef struct {
    int data[8];
    Vector position, rotation;
    int data40[68];
    Hit hit;
} Entity_2e1260;
typedef struct {
    int update_callback;
    Entity_2e1260 * character;
    unsigned char unknown8[8];
    Vector target_position;
    unsigned char unknown20[48];
    float phase_timer;
    unsigned char target_yaw[4];
    float accumulated_damage;
    unsigned char unknown5c[52];
    int counter;
    unsigned char unknown94[24];
    float damage_decay_rate;
    unsigned char unknownb0[16];
    float time;
    unsigned char unknownc4[12];
    float stagger_damage;
    unsigned char unknownd4[8];
    float reserve;
    float timer;
    float response;
    unsigned char hearing_threshold_scale[4];
    float interval;
    unsigned char unknownf0[32];
    short dx;
    short dz;
    unsigned short count;
    unsigned char unknown116[2];
    unsigned short last;
    unsigned char unknown11a[27];
    unsigned char form;
    unsigned char unknown136[32];
    unsigned short state;
} Controller_2e1260;
extern void battle_collect_hits(Entity_2e1260 *);
extern int battle_attack_get_hit_type(unsigned short);
extern void effect_request_hit_impact(Hit *,Vector *,int);
extern void enemy_clear_hit_result(Hit *);
extern void bhr_clear_shared_flag_6(void *object);
extern void bhr_set_alert_hurt(struct S *p);
extern int bhr_check_stagger(State_2eaa30 *state);
extern void bhr_request_blood_hit(State_2ea9d0 *state, Actor_2ea9d0 *actor, void *first, void *second, int third);
extern int bhr_check_guard(Actor_2ead90 *actor);

extern float cosf(float angle);
extern float sinf(float angle);
extern int effect_count_clipped_points(const Matrix_2e3490 *, const Vec4 *, int);
extern int effect_get_clip_matrix(Matrix_2e3490 *);
extern int sound_se_play_at(int, const void *, int, int, float, float);
extern void sound_se_stop(int,int);
extern int inventory_has_light(void);
extern int map_get_room(void);
extern int map_is_player_lit(void);
extern int map_room_get_area_class(int);
extern int map_room_is_in_lit_check_list(int);
extern int shadow_hide_parts_begin(unsigned short, short);
extern int shadow_hide_part(unsigned short, short, short);
extern void player_get_position(void *);
extern void game_data_count_enemy_kill(int, unsigned short);
extern unsigned char game_data_get_action_level(void);
extern void game_data_add_time(int);
extern float frame_get_seconds(void);
extern float math_wrap_angle(float);
extern float math_vector_heading(const Vector *);
extern void math_heading_to_scaled_vector(Vector *,float,float);
extern void math_matrix_rotate_y(void *, const void *, float);
extern int math_random_int(void);
extern float math_random_float(void);
extern float angle_difference(float, float);
extern int collision_add_body(Shape *, Shape *, Animation *, void (*)(void), int);
extern int collision_room_allows_body_offsets(void);
extern float math_normalize_angle(float);
extern void camera_get_eye_position(Vector *);
extern long long model_set_visible_parts(Animation *, int, int, int, int);
extern void character_set_scale_by_id(int,int,float,float,float);
extern void *character_get_animation_data(void *);
extern void character_set_update_callback(void *, void (*)(void *));
extern void character_start_animation(void *, int, int, const void *, void *);
extern void character_set_animation_speed(void *, int);
extern int character_is_animation_finished(Animation *);
extern int character_get_animation_frame(Animation *);
extern Range *character_get_animation_entry(Animation *);
extern void battle_clear_hit(Actor_2e57c0 *);
extern void battle_attack_clear(Animation *, int);
extern int battle_queue_attack(void *, int, int, int);
extern int battle_get_player_weapon(void);
extern void effect_request_shell_casing_points(const Vector *, const Vector *);
extern void effect_request_blood_hit(Actor_2ea9d0 *, void *, void *, int);
extern void enemy_set_flags(Entity_2e8c80 *,int);
extern void enemy_clear_flags(Entity_2e8c80 *,int);
extern int enemy_turn_toward_angle(float *, float, float, float);
extern void enemy_save_previous_transform(Sub2e0f80 *);
extern float enemy_get_distance_to_player(const Vector *);
extern float enemy_get_distance_to_player_xz(const Vector *);
extern float enemy_get_angle_to_player(const Vector *);
extern int enemy_can_see_player_past_open_walls(Animation *, const Vector *, float, float, float);
extern int enemy_can_see_player_unobstructed(Sub *, int *, float, float, float);
extern void enemy_set_state(Entity *, int);
extern void enemy_set_action(Entity *, int);
extern float enemy_get_trace_distance(void *, Vector *, Vector *);
extern int enemy_offset_target_from_walls(Vector *,Animation *,const Vector *,const Vector *,float);
extern int enemy_find_detour_by_angle(Vector *,Animation *,const Vector *,const Vector *,float,float,float);
extern int enemy_find_detour_along_wall(Vector *,Animation *,const Vector *,const Vector *,float,float);
extern int enemy_find_detour_eight_way(Vector *,Animation *,const Vector *,const Vector *,float);
extern float enemy_get_sense_scale(Sub2e0f80 *);
extern int enemy_notices_flashlight(Animation *, float);
extern void enemy_set_update_callback(void *, void (*)(void *));
extern int enemy_test_shared_flags(int);
extern void enemy_clear_shared_flag_6(void *);
extern void enemy_set_boss_defeated(int);
extern int enemy_get_heard_sound(Vector *, float *);
extern void bhr_model_update(Object_2e0e40 *object);
extern int bhr_is_area_lit(void);
extern void bhr_update(S2e0f80 *a0);
extern void bhr_update_alert(Entity *object);
extern void bhr_clear_alert(unsigned char * object0);
extern void bhr_set_alert(u8 *a0);
extern void bhr_set_alert_noticed(struct S *p);
extern void bhr_handle_damage(Controller_2e1260 *ctrl);
static void bhr_update_height(Entity *entity);
extern void bhr_update_center_point(Owner *owner, float offset);
extern void bhr_update_collision(Entity *object);
extern void bhr_update_collision_offset(Object_2e3080 *object, int animation);
extern void bhr_body_callback(void);
extern int bhr_is_player_close(const Entity *object);
extern int bhr_is_on_screen(const Vec4 *center);
extern int bhr_can_hear_sound(Vector *result, const Entity *object);
extern void bhr_choose_attack_short_reach(Obj *a0);
extern void bhr_choose_attack_long_reach(Obj *a0);
extern void bhr_choose_attack_gun_form(Obj_2e5090 *a0);
extern void bhr_apply_velocity(Object_2ea7a0 *object);
extern void bhr_play_animation(char *p,int id,int loop);
extern void bhr_set_walk_animation_speed(char *p,float rate);
extern void bhr_move_local(Animation *object, Vector *movement);
extern int bhr_is_player_weapon_ranged(void);
extern float bhr_trace_shot_line(Animation *object, const Vector *start, const Vector *end);
extern void bhr_init_health(Entity *obj);
extern void bhr_update_sounds(Obj_2eafe0 *a0);
extern void effect_request_blood_pool(float *,Entity_2e8c80 *,int);
extern void bhr_red_puffs_start(float *,float);
extern Entry enemy_animation_table[];
extern const char bhr_initial_animation_clip[];
extern void (*bhr_action_handlers[])(S2e0f80 *);
extern const Vector bhr_body_collision_offsets[];
extern const Vector bhr_gun_front_casing_point;
extern const Vector bhr_gun_rear_casing_point;
extern const Vector bhr_burst_gun_front_casing_point;
extern const Vector bhr_burst_gun_rear_casing_point;

static void bhr_update_height(Entity *entity)
{
    Node2 *node = entity->character->first_joint;
    Vector position;
    node = node->next->next->next->next->next->next;
    sh3_copy_quad(&position, &node->position);
    entity->body_height = 100.0f - position.v[1];
}

void bhr_action_stagger_right(Entity *state)
{
    extern void character_set_animation_speed(Animation *, int);
    extern int character_get_animation_frame(Animation *);
    extern int character_is_animation_finished(Animation *);
    extern int sound_se_play_at(int, Vector *, int, int, float, float);
    extern void enemy_set_action(Entity *, int);
    extern void enemy_set_state(Entity *, int);
    Animation *actor = state->character;
    float rate = 1000.0f * frame_get_seconds();
    Vector first, second;

    switch (state->action_step) {
    case 0:
        actor->speed = 0.0f;
        bhr_play_animation((char *)state, 0x150f, 1);
        state->soundPlayed = 0;
        ++state->action_step;
        /* fall through */
    case 1:
        actor->speed -= rate;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        character_set_animation_speed(actor, state->animation_110);
        if ((unsigned short)character_get_animation_frame(actor) >= 7)
            ++state->action_step;
        break;
    case 2:
        actor->speed -= rate;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if ((unsigned short)character_get_animation_frame(actor) == 6 && state->soundPlayed == 0) {
            sound_se_play_at(0x42d6, &actor->position, 0, 0, 1.0f, 10000.0f);
            ++state->soundPlayed;
        }
        if (character_is_animation_finished(actor)) {
            state->active = 1;
            enemy_set_action(state, 3);
            enemy_set_state(state, 0);
            state->recovery = 0.0f;
        }
        if (!(actor->health <= 0.0f)) {
            if (state->accumulated_damage < state->damage_threshold)
                break;
            if (state->form != 5)
                break;
        }
        sound_se_play_at(0x42de, &actor->position, 0, 0, 1.0f, 10000.0f);
        enemy_set_action(state, 25);
        enemy_set_state(state, 6);
        break;
    }

    if ((unsigned short)character_get_animation_frame(actor) > 0) {
        if ((unsigned short)character_get_animation_frame(actor) < 7) {
            sh3_vu_origin(&first);
            first.v[0] = 250.0f * frame_get_seconds();
            bhr_move_local(actor, &first);
        }
    }
    if ((unsigned short)character_get_animation_frame(actor) < 5) {
        sh3_vu_origin(&second);
        second.v[2] = -250.0f * frame_get_seconds();
        bhr_move_local(actor, &second);
    }
    bhr_update_height(state);
    bhr_update_collision(state);
}

void bhr_action_stagger_heavy(Obj_2e7ea0 *a0) {
    extern void character_set_animation_speed(Ent_2e7000 *, int);
    extern int character_get_animation_frame(Ent_2e7000 *);
    extern int character_is_animation_finished(Ent_2e7000 *);
    extern void enemy_set_action(Obj_2e7ea0 *, int);
    extern void enemy_set_state(Obj_2e7ea0 *, int);
    extern void bhr_update_collision(Entity *);
    Ent_2e7000 *ent = a0->character;
    float dec = 1000.0f * frame_get_seconds();
    switch (a0->action_step) {
    case 0:
        ent->speed = 0.0f;
        if (a0->current_animation != 0x1510) {
            bhr_play_animation((char *)a0, 0x1510, 1);
        }
        a0->action_step++;
    case 1:
        ent->speed -= dec;
        if (ent->speed < 0.0f) {
            ent->speed = 0.0f;
        }
        character_set_animation_speed(ent, a0->f110);
        if ((unsigned short)character_get_animation_frame(ent) >= 5) {
            a0->action_step++;
        }
        break;
    case 2:
        ent->speed -= dec;
        if (ent->speed < 0.0f) {
            ent->speed = 0.0f;
        }
        if (character_is_animation_finished(ent)) {
            a0->f130 = 1;
            enemy_set_action(a0, 3);
            enemy_set_state(a0, 0);
            a0->f110 = 0;
            a0->fd8 = 0;
        }
        if (ent->health <= 0.0f || (a0->accumulated_damage >= a0->damage_threshold && a0->form == 5)) {
            sound_se_play_at(0x42de, ent->position, 0, 0, 1.0f, 10000.0f);
            enemy_set_action(a0, 0x1e);
            enemy_set_state(a0, 6);
        }
        break;
    }
    bhr_update_height((Entity *)a0);
    bhr_update_collision((Entity *)a0);
}

/* SH3_RODATA 0x003c7a30 */
static inline int probe_forward(float range, Animation *motion, const Vector *point, float yaw, float arc)
{
    return enemy_can_see_player_past_open_walls(motion, point, yaw, arc, range);
}
static inline int probe_cone(float outer, float inner, Vector *hit, Animation *motion,
                             const Vector *start, const Vector *end, float range)
{
    extern int enemy_find_detour_by_angle(Vector *, Animation *, const Vector *, const Vector *, float, float, float);
    return enemy_find_detour_by_angle(hit, motion, start, end, outer, inner, range);
}
static inline float steer_gain(float near, float far, float distance)
{
    if (!(distance <= far))
        return 0.7f;
    if (distance < near)
        return 1.0f;
    distance -= near;
    return 0.7f + 0.3f * (1.0f - distance / 1500.0f);
}
static inline float orbit_turn(float offset, float reference, float heading)
{
    return math_normalize_angle((offset + reference) - heading);
}
void bhr_action_pursue(Entity *actor)
{
    extern void player_get_position(Vector *);
    extern int enemy_find_detour_eight_way(Vector *, Animation *, const Vector *, const Vector *, float);
    extern int enemy_find_detour_by_angle(Vector *, Animation *, const Vector *, const Vector *, float, float, float);
    extern void enemy_set_action(Entity *, int);
    Animation *motion;
    int running;
    Vector delta, hit, start, end, saved, orbitPoint, orbitCenter, matrix[4], fallback;
    float cap, turn, acceleration, playerAngle, yaw, distance, gain;

    running = 0;
    motion = actor->character;
    distance = enemy_get_distance_to_player(&motion->position);
    if (!(distance < 2000.0f) && actor->current_animation == 0x14fd && actor->action_step != 5 &&
        actor->form != 1 && actor->form != 5) {
        running = 1;
        actor->action_step = 0;
    } else if (distance <= 500.0f && actor->current_animation == 0x14fe && actor->action_step != 5) {
        actor->action_step = 0;
        running = 0;
    } else if (actor->current_animation == 0x14fe || actor->action_step == 5) {
        running = 1;
    }

    if (running) {
        cap = actor->run_speed;
        acceleration = 400.0f * frame_get_seconds();
    } else {
        cap = actor->walk_speed;
        acceleration = 200.0f * frame_get_seconds();
    }
    switch (game_data_get_action_level()) {
    case 0: case 1: cap *= 1.2f; break;
    case 2: cap *= 1.01f; break;
    default: cap *= 1.01f; break;
    }
    turn = 3.2f * frame_get_seconds();
    if (!bhr_is_on_screen((const Vec4 *)&motion->position)) {
        switch (game_data_get_action_level()) {
        case 0: case 1: cap *= 1.4f; break;
        case 2: cap *= 1.3f; break;
        default: cap *= 1.4f; break;
        }
    }
    motion->speed = cap;
    if (actor->action_step < 4) {
        if (bhr_can_hear_sound((Vector *)&hit, actor)) {
            sh3_copy_quad(&actor->target_position, &hit);
            actor->delay = 5.0f;
        } else if (probe_forward(3500.0f * actor->sight_scale, motion, &motion->position,
                                 motion->angle, 1.2566371f) ||
                   bhr_is_player_close(actor) || enemy_notices_flashlight(motion, 2500.0f)) {
            player_get_position(&actor->target_position);
            actor->delay = 5.0f;
        }
    }

    gain = steer_gain(500.0f, 2000.0f, sh3_fpu_distance_xz(motion->position.v, actor->target_position.v));
    turn *= gain;
    switch (actor->action_step) {
    case 0:
        if (running) {
            if (actor->current_animation != 0x14fe)
                bhr_play_animation((char *)actor, 0x14fe, 1);
        } else {
            if (actor->current_animation != 0x14fd)
                bhr_play_animation((char *)actor, 0x14fd, 1);
        }
        ++actor->action_step;
        break;
    case 1:
        motion->speed += acceleration;
        if (!(motion->speed <= cap))
            motion->speed = cap;
        if (actor->active) {
            actor->active = 0;
            actor->progress = 0;
        }
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 50.0f;
        sh3_copy_quad(&end, &actor->target_position);
        end.v[1] -= 50.0f;
        if (actor->progress <= 0.0f || actor->delay == 5.0f) {
            actor->progress = 1.0f;
            if (enemy_find_detour_eight_way(&hit, motion, &start, &end, 1500.0f * actor->sight_scale)) {
                sh3_copy_quad(&saved, &hit);
                if (!enemy_find_detour_by_angle(&hit, motion, &start, &end, 0.7853982f, 0.3926991f,
                                1500.0f * actor->sight_scale))
                    sh3_transfer_quad(&saved, &hit);
                sh3_vec_direction(&motion->position, &hit, &delta);
                actor->targetYaw_a4 = math_vector_heading(&delta);
                enemy_turn_toward_angle(&yaw, motion->angle, actor->targetYaw_a4, turn);
                motion->angle = yaw;
            } else {
                enemy_set_action(actor, 2);
                actor->active = 1;
                actor->cooldown = 2.0f;
            }
        }
        if (sh3_distance3(motion->position.v, actor->target_position.v) <= 500.0f) {
            enemy_set_action(actor, 3);
            actor->action_step = 2;
            actor->turning = 2;
            actor->recovery = 4.0f;
        }
        if (actor->recovery <= 0.0f) {
            if (!bhr_is_player_weapon_ranged() && (actor->form == 1 || actor->form == 5) &&
                !(enemy_get_distance_to_player_xz(&motion->position) <= 1750.0f)) {
                enemy_set_action(actor, 3);
                actor->action_step = 3;
                actor->recovery = 7.0f;
            } else {
                if (bhr_is_player_weapon_ranged() == 1 && !(enemy_get_distance_to_player_xz(&motion->position) <= 900.0f) &&
                    (actor->form == 2 || actor->form == 3))
                    goto orbit_from_walk;
                if (!(math_random_float() <= 0.4f) && (actor->form == 2 || actor->form == 3))
                    goto orbit_from_walk;
                if (!bhr_is_player_weapon_ranged() && enemy_get_distance_to_player_xz(&motion->position) < 1500.0f &&
                    (actor->form == 1 || actor->form == 5)) {
                orbit_from_walk:
                    enemy_set_action(actor, 3);
                    actor->action_step = 4;
                    actor->recovery = 4.0f;
                } else {
                    actor->recovery = 0.5f;
                }
            }
        }
        actor->progress -= frame_get_seconds();
        enemy_turn_toward_angle(&yaw, motion->angle, actor->targetYaw_a4, turn);
        motion->angle = yaw;
        break;
    case 2: {
        float difference;
        motion->speed = 0.0f;
        player_get_position(&actor->target_position);
        sh3_vec_direction(&motion->position, &actor->target_position, &delta);
        actor->targetYaw_a4 = math_vector_heading(&delta);
        enemy_turn_toward_angle(&yaw, motion->angle, actor->targetYaw_a4, turn);
        difference = angle_difference(yaw, motion->angle);
        motion->angle = yaw;
        if ((!(difference <= 0.01f) || difference < -0.01f) && actor->turning != 1) {
            if (actor->current_animation != 0x14fd)
                bhr_play_animation((char *)actor, 0x14fd, 1);
            actor->turning = 1;
        } else if (difference < 0.001f && !(difference <= -0.001f) && actor->turning) {
            if (actor->current_animation != 0x14fc)
                bhr_play_animation((char *)actor, 0x14fc, 1);
            actor->turning = 0;
        }
        if (!(sh3_distance3(motion->position.v, actor->target_position.v) <= 500.0f)) {
            enemy_set_action(actor, 2);
            bhr_set_alert((u8 *)actor);
            actor->active = 1;
            actor->cooldown = 2.0f;
            actor->progress = 0;
        }
        if (actor->recovery <= 0.0f) {
            if (bhr_is_player_weapon_ranged() == 1 && !(enemy_get_distance_to_player_xz(&motion->position) <= 900.0f) &&
                (actor->form == 2 || actor->form == 3))
                goto orbit_from_wait;
            if (!(math_random_float() <= 0.2f) && (actor->form == 2 || actor->form == 3))
                goto orbit_from_wait;
            if (!bhr_is_player_weapon_ranged() && enemy_get_distance_to_player_xz(&motion->position) < 1500.0f &&
                (actor->form == 1 || actor->form == 5)) {
            orbit_from_wait:
                enemy_set_action(actor, 3);
                actor->action_step = 4;
                actor->recovery = 4.0f;
            } else {
                actor->recovery = 0.5f;
            }
        }
        break;
    }
    case 3: {
        float difference, limit;
        motion->speed = 0.0f;
        player_get_position(&actor->target_position);
        sh3_vec_direction(&motion->position, &actor->target_position, &delta);
        actor->targetYaw_a4 = math_vector_heading(&delta);
        enemy_turn_toward_angle(&yaw, motion->angle, actor->targetYaw_a4, turn);
        difference = angle_difference(yaw, motion->angle);
        motion->angle = yaw;
        if (!(difference <= 0.01f) || difference < -0.01f) {
            bhr_play_animation((char *)actor, 0x14fd, 1);
            actor->turning = 1;
        } else if (difference < 0.001f && !(difference <= -0.001f)) {
            bhr_play_animation((char *)actor, 0x14fc, 1);
            actor->turning = 0;
        }
        actor->recovery -= frame_get_seconds();
        if (actor->form == 3 || actor->form == 2)
            limit = 1000.0f;
        else
            limit = 3000.0f;
        if (actor->recovery <= 0.0f || bhr_is_player_weapon_ranged() ||
            enemy_get_distance_to_player_xz(&motion->position) < limit)
            actor->action_step = 0;
        break;
    }
    case 4: {
        float angle, rotation;
        player_get_position(&orbitPoint);
        orbitCenter.v[1] = 0.0f;
        orbitCenter.v[0] = 20000.0f;
        orbitCenter.v[2] = -100000.0f;
        orbitCenter.v[3] = 1.0f;
        sh3_vu_sub4(&orbitPoint, &orbitPoint, &orbitCenter);
        playerAngle = math_vector_heading(&orbitPoint);
        sh3_vec_direction(&orbitCenter, &motion->position, &orbitPoint);
        angle = math_vector_heading(&orbitPoint);
        if (!(playerAngle <= angle))
            rotation = orbit_turn(-2.0943952f, playerAngle, angle);
        else
            rotation = orbit_turn(2.0943952f, playerAngle, angle);
        sh3_vu_identity4(matrix);
        math_matrix_rotate_y(matrix, matrix, rotation);
        sh3_vec_direction(&orbitCenter, &motion->position, &orbitPoint);
        sh3_vu_transform4(&orbitPoint, matrix, &orbitPoint);
        sh3_vu_add4(&actor->target_position, &orbitPoint, &orbitCenter);
        actor->active = 1;
        actor->cooldown = 2.0f;
        actor->progress = 0;
        if (actor->current_animation != 0x14fe)
            bhr_play_animation((char *)actor, 0x14fe, 1);
        ++actor->action_step;
        /* Fall through. */
    }
    case 5: {
        float innerAngle, outerAngle;
        motion->speed += acceleration;
        if (!(motion->speed <= cap))
            motion->speed = cap;
        if (actor->active)
            actor->active = 0;
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 50.0f;
        sh3_copy_quad(&end, &actor->target_position);
        end.v[1] -= 50.0f;
        if (enemy_find_detour_eight_way(&hit, motion, &start, &end, 1500.0f * actor->sight_scale)) {
            sh3_copy_quad(&fallback, &hit);
            if (!probe_cone(outerAngle = 0.7853982f, innerAngle = 0.3926991f, &hit, motion, &start, &end,
                            1500.0f * actor->sight_scale))
                sh3_transfer_quad(&fallback, &hit);
            sh3_vec_direction(&motion->position, &hit, &delta);
            actor->targetYaw_a4 = math_vector_heading(&delta);
            enemy_turn_toward_angle(&yaw, motion->angle, actor->targetYaw_a4, 3.0f * turn);
            motion->angle = yaw;
        }
        if ((actor->recovery -= frame_get_seconds()) <= 0.0f) {
            player_get_position(&actor->target_position);
            actor->action_step = 0;
        }
        break;
    }
    }

    actor->recovery -= frame_get_seconds();
    if ((actor->delay -= frame_get_seconds()) <= 0.0f)
        enemy_set_action(actor, 2);
    if (running) {
        bhr_set_walk_animation_speed((char *)motion, 1800.0f);
        motion->move_angle = motion->angle;
        bhr_apply_velocity((Object_2ea7a0 *)actor);
    } else if (actor->action_step == 2) {
        motion->speed = 200.0f;
        bhr_set_walk_animation_speed((char *)motion, 600.0f);
        motion->speed = 0.0f;
        motion->move_angle = motion->angle;
        bhr_apply_velocity((Object_2ea7a0 *)actor);
    } else {
        bhr_set_walk_animation_speed((char *)motion, 800.0f);
        motion->move_angle = motion->angle;
        bhr_apply_velocity((Object_2ea7a0 *)actor);
    }
    if (actor->action_step == 0)
        goto finish;
    if (actor->action_step < 3)
        goto style;
    if (5 >= actor->action_step)
        goto update;
style:
    {
        switch (actor->form) {
        case 3: bhr_choose_attack_short_reach((Obj *)actor); break;
        case 2: bhr_choose_attack_long_reach((Obj *)actor); break;
        default: bhr_choose_attack_gun_form((Obj_2e5090 *)actor); break;
        }
    }
update:
finish:
    bhr_update_height(actor);
    bhr_update_collision(actor);
}

void bhr_choose_attack_gun_form(Obj_2e5090 *a0) {
    extern int enemy_can_see_player_unobstructed(Ent *, float *, float, float, float);
    extern void enemy_set_action(Obj_2e5090 *, int);
    extern float enemy_get_distance_to_player(float *);
    Ent *ent = a0->character;
    if (a0->f90 <= 0.0f) {
        if (math_random_float() > a0->f8c) {
            a0->f90 = a0->f94;
            return;
        }
        if (!enemy_test_shared_flags(0x9e)) {
            if (enemy_can_see_player_unobstructed(ent, ent->position, ent->f34, 0.7853982f, 550.0f)) {
                enemy_set_action(a0, 8);
                a0->alert_level = 2;
            } else if (enemy_can_see_player_unobstructed(ent, ent->position, ent->f34, 0.09424778f, 2500.0f) &&
                       a0->f133 != 0 && a0->fb8 <= 0.0f &&
                       enemy_get_distance_to_player(ent->position) >= 1100.0f) {
                if (a0->form == 1) {
                    enemy_set_action(a0, 10);
                } else {
                    enemy_set_action(a0, 0xe);
                }
                a0->fc4 = 3.1415927f + ent->f34;
                a0->alert_level = 2;
            }
        }
    }
    if (a0->f90 > 0.0f) {
        a0->f90 -= frame_get_seconds();
    }
    if (a0->fb8 > 0.0f) {
        a0->fb8 -= frame_get_seconds();
    }
}

void bhr_action_draw_burst_gun(Entity *entity)
{
    extern void character_set_animation_speed(Animation *, int);
    extern int character_is_animation_finished(Animation *);
    extern void enemy_set_action(Entity *, int);
    extern int character_get_animation_frame(Animation *);
    Animation *anim = entity->character;
    Vector movement;
    int frame;

    frame_get_seconds();
    switch (entity->action_step) {
    case 0:
        bhr_play_animation((char *)entity, 0x1506, 1);
        anim->speed = 0.0f;
        {
            float gain;
            sound_se_play_at(0x42a1, &anim->position, 0, 0, gain = 1.0f, 10000.0f);
        }
        ++entity->action_step;
        break;
    case 1:
        character_set_animation_speed(anim, 0x100);
        ++entity->action_step;
        /* Fall through. */
    case 2:
        if (character_is_animation_finished(anim)) {
            sound_se_play_at(0x42a2, &anim->position, 0, 0, 1.0f, 10000.0f);
            enemy_set_action(entity, 15);
            player_get_position(&entity->target_position);
        }
        break;
    }

    frame = (unsigned short)character_get_animation_frame(anim);
    if (frame > 0 && (unsigned short)character_get_animation_frame(anim) < 11) {
        sh3_vu_origin(&movement);
        movement.v[2] = 200.0f * frame_get_seconds();
        bhr_move_local(anim, &movement);
    }
    bhr_apply_velocity((Object_2ea7a0 *)entity);
    bhr_update_height(entity);
    bhr_update_collision(entity);
}

void bhr_init(Object *o)
{
    extern void enemy_set_action(void *, int);
    extern void bhr_update(void *);
    extern void bhr_model_update(void *);
    enemy_set_update_callback(o, bhr_update);
    enemy_set_action(o, 0);
    o->fields[82] = 0;
    character_set_update_callback(o->character, bhr_model_update);
    bhr_clear_alert((unsigned char *)o);
    F(o->character, 0x24) = 0;
    B(o, 0x135) = 3;
    bhr_init_health((Entity *)o);
    F(o->character, 0x104) = 0;
    F(o->character, 0x100) = 0;
    o->fields[21] = 800.0f;
    o->fields[24] = 125.0f;
    o->fields[30] = 2.5f * o->fields[24];
    o->fields[10] = 0;
    o->fields[11] = 0;
    o->fields[12] = 0;
    o->fields[13] = 1.0f;
    B(o, 0x130) = 0;
    o->fields[34] = 0;
    o->fields[40] = 120.0f - 30.0f * math_random_float();
    o->fields[20] = 0;
    o->fields[50] = 0;
    o->fields[42] = 3.0f + 2.0f * math_random_float();
    o->fields[46] = 1.0f;
    o->fields[53] = 200.0f;
    o->fields[54] = 0;
    o->fields[55] = 0;
    o->fields[57] = 3.0f;
    o->fields[58] = 3.0f;
    switch (game_data_get_action_level()) {
    case 0:
        o->fields[32] = 500.0f + 150.0f * math_random_float() - 50.0f;
        o->fields[43] = 1000.0f + 200.0f * math_random_float() - 100.0f;
        o->fields[33] = 0.7f;
        B(o, 0x131) = 0;
        o->fields[35] = 1.5f;
        o->fields[40] *= 0.6f;
        o->fields[41] = 0.5f;
        o->fields[42] *= 1.5f;
        o->fields[51] = 10.0f;
        break;
    case 1:
        o->fields[32] = 500.0f + 150.0f * math_random_float() - 50.0f;
        o->fields[43] = 1000.0f + 200.0f * math_random_float() - 100.0f;
        o->fields[33] = 0.85f;
        B(o, 0x131) = 0;
        o->fields[35] = 1.0f;
        o->fields[40] *= 0.8f;
        o->fields[41] = 1.0f;
        o->fields[42] *= 1.2f;
        o->fields[51] = 15.0f;
        break;
    case 2:
        o->fields[32] = 500.0f + 150.0f * math_random_float() - 50.0f;
        o->fields[43] = 1000.0f + 200.0f * math_random_float() - 100.0f;
        o->fields[33] = 0.92f;
        B(o, 0x131) = 0;
        o->fields[35] = 0.5f;
        o->fields[41] = 1.5f;
        o->fields[51] = 20.0f;
        break;
    default:
        o->fields[32] = 500.0f + 150.0f * math_random_float() - 50.0f;
        o->fields[43] = 1000.0f + 200.0f * math_random_float() - 100.0f;
        o->fields[33] = 0.98f;
        B(o, 0x131) = 0;
        o->fields[35] = 0.3f;
        o->fields[40] *= 1.2f;
        o->fields[41] = 4.0f;
        o->fields[42] *= 0.7f;
        o->fields[51] = 25.0f;
        break;
    }
}

void bhr_get_attack_ray(Vector *out, Vector *direction, const Pose *pose, int action)
{
    Vector origin, end, delta;
    MatrixView world, joint;
    Node *node;
    int i;
    register unsigned second, first;
    register int remaining;
    register Pair *output;
    register const volatile Pair *input;
    input = pose->world_matrix.pair;
    output = world.pair;
    remaining = 8;

    do {
        first = input->first;
        --remaining;
        second = input->second;
        output->first = first;
        ++input;
        output->second = second;
        ++output;
    } while (remaining > 0);

    node = pose->first_joint;
    for (i = 0; i < 34; ++i)
        node = node->parent;

    switch (action) {
    case 0xbd:
        origin.v[3] = 0.0f;
        end.v[3] = 0.0f;
        origin.v[0] = 147.43f;
        origin.v[1] = 35.385f;
        origin.v[2] = -19.45f;
        end.v[0] = 35.545f;
        end.v[1] = 48.225f;
        end.v[2] = 1.22f;
        break;
    case 0xbf:
        origin.v[3] = 0.0f;
        end.v[3] = 0.0f;
        origin.v[0] = 208.0f;
        origin.v[1] = 24.385f;
        origin.v[2] = -30.55f;
        end.v[0] = 12.545f;
        end.v[1] = 45.225f;
        end.v[2] = 9.22f;
        break;
    default:
        origin.v[3] = 0.0f;
        end.v[3] = 0.0f;
        origin.v[0] = 35.545f;
        origin.v[1] = 5.225f;
        origin.v[2] = -11.78f;
        end.v[0] = 150.43f;
        end.v[1] = 398.385f;
        end.v[2] = 74.55f;
        break;
    }

    sh3_copy_matrix4(joint.row, node->transform);
    sh3_vu_origin(&joint.row[3]);
    sh3_vu_transform4(&origin, joint.row, &origin);
    sh3_vu_add4(&origin, &origin, &node->transform[3]);
    sh3_vu_transform4(&origin, world.row, &origin);
    sh3_copy_quad(out, &origin);

    sh3_vu_transform4(&end, joint.row, &end);
    sh3_vu_add4(&end, &end, &node->transform[3]);
    sh3_vu_transform4(&end, world.row, &end);

    if (action == 0xbd || action == 0xbf)
        sh3_vec_direction(&end, &origin, &delta);
    else
        sh3_vu_sub4(&delta, &end, &origin);
    sh3_vu_normalize3(direction, &delta);
}

void bhr_model_update(Object_2e0e40 *object)
{
    switch (object->phase) {
    case 0:
        character_start_animation(object, 0, 0, bhr_initial_animation_clip, character_get_animation_data(object));
        ++object->phase;
        break;
    case 1:
        break;
    }
}

/* Signature provisional. */ void bhr_resume_none(unsigned char *unused1, unsigned short unused2) {  }

 void bhr_suspend_loop_sound(char *p){ if ((unsigned char)p[0x139]==2){ sound_se_stop(0x42df,*(int*)(p+0xf4)); p[0x139]=1; }}

int bhr_is_area_lit(void)
{
    int room = map_get_room();
    if (map_room_is_in_lit_check_list(room) && map_room_get_area_class(room) != 3) return 1;
    if (map_is_player_lit()) return 1;
    return 0;
}

static inline void setAttribute(const Sub2e0f80 *sub, int attribute)
{
    short part = sub->id;
    unsigned short id = sub->kind;
    shadow_hide_part(id, part, attribute);
}
void bhr_update(S2e0f80 *a0) {
    unsigned short id;
    short part;
    a0->f84 = enemy_get_sense_scale(a0->f04);
    a0->fe8 = a0->f84;
    if (bhr_is_area_lit() == 0) {
        if (inventory_has_light() != 0) {
            a0->f84 *= 0.5f;
        } else {
            a0->f84 *= 0.3f;
        }
    }
    enemy_save_previous_transform(a0->f04);
    bhr_handle_damage((Controller_2e1260 *)a0);
    bhr_action_handlers[a0->f15a](a0);
    bhr_update_center_point((Owner *)a0, 0.8f * a0->f5c);
    id = a0->f04->kind;
    part = a0->f04->id;
    shadow_hide_parts_begin(id, part);
    switch (a0->f135) {
    case 3:
        setAttribute(a0->f04, 0x24);
        setAttribute(a0->f04, 0x26);
        break;
    case 2:
        setAttribute(a0->f04, 0x24);
        setAttribute(a0->f04, 0x25);
        break;
    case 1:
        setAttribute(a0->f04, 0x25);
        setAttribute(a0->f04, 0x26);
        break;
    case 5:
        setAttribute(a0->f04, 0x25);
        setAttribute(a0->f04, 0x26);
        break;
    }
    game_data_add_time(3);
    bhr_update_sounds((Obj_2eafe0 *)a0);
}

void bhr_update_alert(Entity *object)
{
    if (object->alert_level == 2) {
        object->alert_timer += frame_get_seconds();
        if (!(object->alert_timer < 20.000000f))
            bhr_set_alert_noticed((struct S *)object);
    } else if (object->alert_level == 1) {
        object->alert_timer += frame_get_seconds();
        if (!(object->alert_timer < 20.000000f))
            bhr_clear_alert((unsigned char *)object);
    }
}

/* Field types and callback signatures are inferred from register use. */

void bhr_clear_alert(unsigned char * object0)
{
    *(short *)(object0 + 0x15e) = 0;
    *(int *)(object0 + 0x6c) = 0;
}

#define true 1
#define false 0
void bhr_set_alert(u8 *a0) {
    if (*(u16 *)(a0 + 0x15e) != 2) {
        *(u16 *)(a0 + 0x15e) = 1;
        *(u32 *)(a0 + 0x6c) = 0;
    }
}
#undef true
#undef false

 void bhr_set_alert_noticed(struct S *p) { p->state = 1; p->x = 0; }

 void bhr_set_alert_hurt(struct S *p) { p->state = 2; p->x = 0; }

 void bhr_clear_shared_flag_6(void *object) { enemy_clear_shared_flag_6(object); }

/* The state pointer is read again after copying the aligned vector. */
void bhr_update_center_point(Owner *owner, float offset)
{
    State *state = owner->state;
    sh3_copy_quad(&state->adjusted, &state->position);
    owner->state->adjusted.y -= offset;
}

/* Shape fields and callback signature are provisional. Only the second and
   fourth components of the end vector are initialized at this call site. */
void bhr_update_collision(Entity *object)
{
    Shape left, right;
    Matrix rotation;
    Vector offset;
    void (*callback)(void);

    sh3_vu_identity4(&rotation);
    math_matrix_rotate_y(&rotation, &rotation, object->character->angle);
    right.kind = left.kind = 1;
    right.flags = left.flags = 3;
    right.type = left.type = 2;
    right.group = left.group = 0x1000;
    offset.v[0] = object->offset[0];
    offset.v[1] = object->offset[1];
    offset.v[2] = object->offset[2];
    offset.v[3] = 1.0f;
    sh3_vu_transform4(&offset, &rotation, &offset);
    sh3_vu_add4(&left.start, &offset, &object->character->position);
    left.end.v[1] = left.start.v[1] - object->body_height;
    left.end.v[3] = object->body_radius;
    sh3_copy_quad(&right.start, &left.start);
    sh3_transfer_quad(&left.end, &right.end);
    right.end.v[3] *= 0.7f;
    collision_add_body(&left, &right, object->character, bhr_body_callback, 0);
}

void bhr_update_collision_offset(Object_2e3080 *object, int animation)
{
    extern unsigned character_get_animation_frame(Animation *);
    int from, to;
    Range *range;
    int first, last;
    float frame, weight;
    Vector position;

    last = 0;
    first = 0;
    if (!collision_room_allows_body_offsets()) {
        object->position[0] = bhr_body_collision_offsets[0].v[0];
        object->position[1] = bhr_body_collision_offsets[0].v[1];
        object->position[2] = bhr_body_collision_offsets[0].v[2];
        object->body_radius = bhr_body_collision_offsets[0].v[3];
        return;
    }
    switch (animation) {
    case 0x1513:
    case 0x1515:
    case 0x1517:
    case 0x1518:
        from = 0;
        to = 1;
        break;
    case 0x1514:
    case 0x1516:
        from = 0;
        to = 2;
        break;
    case 0x151a:
        from = 2;
        to = 0;
        break;
    case 0x1519:
        from = 1;
        to = 0;
        break;
    case 0x1501:
        if ((unsigned short)character_get_animation_frame(object->character) < 14) {
            from = 0;
            to = 3;
            last = 14;
        } else {
            from = 3;
            to = 0;
            first = 14;
        }
        break;
    case 0x1502:
        if ((unsigned short)character_get_animation_frame(object->character) < 9) {
            from = 0;
            to = 4;
            last = 9;
        } else {
            from = 4;
            to = 0;
            first = 9;
        }
        break;
    case 0x1503:
    case 0x1505:
        if ((unsigned short)character_get_animation_frame(object->character) < 35) {
            from = 0;
            to = 4;
            first = 0;
            last = 35;
        } else {
            from = 4;
            to = 0;
            first = 35;
            last = 0;
        }
        break;
    default:
        object->position[0] = bhr_body_collision_offsets[0].v[0];
        object->position[1] = bhr_body_collision_offsets[0].v[1];
        object->position[2] = bhr_body_collision_offsets[0].v[2];
        object->body_radius = bhr_body_collision_offsets[0].v[3];
        return;
    }

    range = character_get_animation_entry(object->character);
    frame = (float)character_get_animation_frame(object->character);
    if (last == 0)
        last = range->end - range->start;
    if (frame < (float)first)
        weight = 0.0f;
    else if (!(frame < (float)last))
        weight = 1.0f;
    else
        weight = (frame - (float)first) / (float)(last - first);

    sh3_vec_direction(&bhr_body_collision_offsets[from], &bhr_body_collision_offsets[to], &position);
    sh3_vu_scale4(&position, &position, weight);
    sh3_vu_add4(&position, &position, &bhr_body_collision_offsets[from]);
    object->position[0] = position.v[0];
    object->position[1] = position.v[1];
    object->position[2] = position.v[2];
    object->body_radius = position.v[3];
}

void bhr_body_callback(void) {}

/* The horizontal distance and squared vertical distance use different limits. */
int bhr_is_player_close(const Entity *object)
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

/* The caller supplies an aligned center vector. */
int bhr_is_on_screen(const Vec4 *center)
{
    Matrix_2e3490 matrix;
    Vec4 points[6];
    int i;

    for (i = 0; i < 6; ++i)
        sh3_copy_quad(&points[i], center);

    points[0].x += 300.0f;
    points[1].x -= 300.0f;
    points[2].z += 300.0f;
    points[3].z -= 300.0f;
    points[4].y -= 1000.0f;
    effect_get_clip_matrix(&matrix);
    return (effect_count_clipped_points(&matrix, points, 6) == 6) ^ 1;
}

int bhr_can_hear_sound(Vector *result, const Entity *object)
{
    Vector point;
    float amount;
    if (enemy_get_heard_sound(&point, &amount)) {
        float distance = sh3_distance3(object->character->position.v, point.v);
        float scaled = amount * 50000.0f / distance;
        if (!(scaled < object->hearing_threshold_scale * 30.0f)) {
            sh3_copy_quad(result, &point);
            return 1;
        }
    }
    return 0;
}

 void bhr_action_init(Entity *p){
    model_set_visible_parts(p->character,3,0,0,0);enemy_set_action(p,1);}

void bhr_action_start(void *p) {
    extern void enemy_set_action(void *,int);
    enemy_set_action(p,2); bhr_update_height((Entity *)p); bhr_update_collision((Entity *)p); }

static inline int probeArc(Vector *hit,Animation *motion,const Vector *start,const Vector *end,
                           float range,float angle,float step)
{
    return enemy_find_detour_by_angle(hit,motion,start,end,angle,step,range);
}
void bhr_action_wander(Entity *actor)
{
    extern void enemy_set_action(Entity *,int);
    Animation *motion;
    Vector difference,hit,start,end;
    float turn,minSpeed,searchTurn,accelerate,decelerate,yaw;

    bhr_update_alert(actor);
    motion=actor->character;
    turn=3.0f*frame_get_seconds();
    minSpeed=30.0f*frame_get_seconds();
    searchTurn=2.0f*frame_get_seconds();
    accelerate=200.0f*frame_get_seconds();
    decelerate=1000.0f*frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        if (actor->current_animation!=0x14fd)
            bhr_play_animation((char *)actor,0x14fd,1);
        actor->phase_timer=0.0f;
        ++actor->action_step;
    case 1:
        if (!((motion->speed+=accelerate)<=300.0f))
            motion->speed=300.0f;
        sh3_copy_quad(&start,&motion->position);
        start.v[1]-=50.0f;
        if (!((actor->phase_timer+=frame_get_seconds())<5.0f)) {
            float side,range;
            if ((math_random_int()>>10)&1) {
                side=1.5707964f+motion->angle;
                if (!(side<=3.1415927f))
                    side-=6.2831855f;
            } else {
                side=motion->angle-1.5707964f;
                if (side<=-3.1415927f)
                    side+=6.2831855f;
            }
            math_heading_to_scaled_vector(&end,side,2000.0f);
            sh3_vec_add(&start,&end,&end);
            if (probeArc(&hit,motion,&start,&end,range=2000.0f,0.31415927f,0.15707964f)) {
                sh3_copy_quad(&end,&hit);
                enemy_offset_target_from_walls(&hit,motion,&start,&end,actor->body_radius);
                sh3_vec_direction(&start,&hit,&difference);
                actor->target_yaw=yaw=math_vector_heading(&difference);
                if (!enemy_turn_toward_angle(&yaw, motion->angle, yaw, searchTurn))
                    actor->action_step=2;
                motion->angle=yaw;
            }
            actor->phase_timer=0.0f;
        } else {
            float near,far;
            math_heading_to_scaled_vector(&end,motion->angle,2000.0f);
            sh3_vec_add(&start,&end,&end);
            switch (enemy_find_detour_along_wall(&hit,motion,&start,&end,near=500.0f,far=1500.0f)) {
            case 0:
                actor->phase_timer=0.0f;
                actor->target_yaw=math_wrap_angle(motion->angle+3.1415927f*(0.9f+0.2f*math_random_float()));
                enemy_turn_toward_angle(&yaw, motion->angle, actor->target_yaw, turn);
                motion->angle=yaw;
                actor->action_step=2;
                break;
            case 1:
                sh3_copy_quad(&actor->target_position,&hit);
                actor->target_position.v[1]=motion->position.v[1];
                actor->action_step=3;
                break;
            case 2:
                sh3_vec_direction(&start,&hit,&difference);
                actor->target_yaw=yaw=math_vector_heading(&difference);
                enemy_turn_toward_angle(&yaw, motion->angle, yaw, turn);
                motion->angle=yaw;
                break;
            }
        }
        break;
    case 2:
        if ((motion->speed-=decelerate)<minSpeed)
            motion->speed=minSpeed;
        if (enemy_turn_toward_angle(&yaw, motion->angle, actor->target_yaw, searchTurn))
            actor->action_step=1;
        motion->angle=yaw;
        break;
    case 3:
        if (!((motion->speed+=accelerate)<=300.0f))
            motion->speed=300.0f;
        sh3_copy_quad(&start,&motion->position);
        start.v[1]-=50.0f;
        sh3_copy_quad(&end,&actor->target_position);
        end.v[1]-=50.0f;
        switch (enemy_find_detour_eight_way(&hit,motion,&start,&end,2000.0f*actor->sight_scale)) {
        case 0:
            actor->phase_timer=0.0f;
            actor->target_yaw=math_wrap_angle(motion->angle+3.1415927f*(0.9f+0.2f*math_random_float()));
            enemy_turn_toward_angle(&yaw, motion->angle, actor->target_yaw, turn);
            motion->angle=yaw;
            actor->action_step=2;
            break;
        case 1:
            sh3_vec_direction(&start,&hit,&difference);
            enemy_turn_toward_angle(&yaw, motion->angle, math_vector_heading(&difference), turn);
            motion->angle=yaw;
            break;
        case 2:
            sh3_vec_direction(&start,&hit,&difference);
            actor->target_yaw=math_vector_heading(&difference);
            enemy_turn_toward_angle(&yaw, motion->angle, actor->target_yaw, turn);
            motion->angle=yaw;
            if (sh3_distance3(motion->position.v,actor->target_position.v)<=500.0f)
                actor->action_step=1;
            break;
        }
        break;
    }
    bhr_set_walk_animation_speed((char *)motion,800.0f);
    motion->move_angle=motion->angle;
    bhr_apply_velocity((Object_2ea7a0 *)actor);
    switch (actor->form) {
    case 3: bhr_choose_attack_short_reach((Obj *)actor); break;
    case 2: bhr_choose_attack_long_reach((Obj *)actor); break;
    default: bhr_choose_attack_gun_form((Obj_2e5090 *)actor); break;
    }
    if (actor->active) {
        if ((actor->cooldown-=frame_get_seconds())<=0.0f)
            actor->active=0;
    }
    enemy_set_action(actor,3);
    bhr_set_alert((u8 *)actor);
    player_get_position(&actor->target_position);
    actor->delay=5.0f;
    actor->progress=0.0f;
    actor->recovery=4.0f;
    bhr_update_height(actor);
    bhr_update_collision(actor);
}

void bhr_choose_attack_short_reach(Obj *a0) {
    extern void enemy_set_action(Obj *, int);
    Sub *s = a0->character;
    if (a0->f90 <= 0.0f) {
        if (math_random_float() > a0->f8c) {
            a0->f90 = a0->f94;
            return;
        }
        if (enemy_test_shared_flags(0x9e) == 0 && enemy_can_see_player_unobstructed(s, &s->f20, s->f34, 0.7853981852531433f, 500.0f) != 0) {
            enemy_set_action(a0, 6);
            a0->alert_level = 2;
        }
    }
    if (a0->f90 > 0.0f) {
        a0->f90 -= frame_get_seconds();
    }
}

void bhr_choose_attack_long_reach(Obj *a0) {
    extern void enemy_set_action(Obj *, int);
    Sub *s = a0->character;
    if (a0->f90 <= 0.0f) {
        if (math_random_float() > a0->f8c) {
            a0->f90 = a0->f94;
            return;
        }
        if (enemy_test_shared_flags(0x9e) == 0 && enemy_can_see_player_unobstructed(s, &s->f20, s->f34, 0.7853981852531433f, 900.0f) != 0) {
            enemy_set_action(a0, 5);
            a0->alert_level = 2;
        }
    }
    if (a0->f90 > 0.0f) {
        a0->f90 -= frame_get_seconds();
    }
}

void bhr_action_attack_long_reach(Entity *behavior)
{
    extern void battle_clear_hit(Animation *);
    extern int sound_se_play_at(int, Vector *, int, int, float, float);
    extern void character_set_animation_speed(Animation *, int);
    extern float enemy_get_angle_to_player(Vector *);
    extern int enemy_turn_toward_angle(float *, float, float, float);
    extern unsigned short character_get_animation_frame(Animation *);
    extern int character_is_animation_finished(Animation *);
    extern void enemy_set_action(Entity *, int);
    Animation *actor = behavior->character;
    float desired;
    float step = 1000.0f * frame_get_seconds();

    step = 4.0f * step;

    switch (behavior->action_step) {
    case 0:
        bhr_play_animation((char *)behavior, 0x1501, 1);
        battle_clear_hit(actor);
        ++behavior->action_step;
        break;
    case 1:
        sound_se_play_at(0x42d9, &actor->position, 0, 0, 1.0f, 10000.0f);
        character_set_animation_speed(actor, -0x200);
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        ++behavior->action_step;
        break;
    case 2:
        battle_attack_clear(actor, 0);
        battle_queue_attack(actor, 0, 0xbb, 0);
        if (behavior->adjust_angle) {
            float angle;
            float speed;

            desired = enemy_get_angle_to_player(&actor->position);
            speed = 3.2f * frame_get_seconds();

            enemy_turn_toward_angle(&angle, actor->angle, desired, speed);
            actor->angle = angle;
        }
        if (character_get_animation_frame(actor) > 0 && character_get_animation_frame(actor) < 7) {
            Vector shift;
            sh3_vu_origin(&shift);
            shift.v[2] = -250.0f * frame_get_seconds();
            bhr_move_local(actor, &shift);
        }
        if (character_get_animation_frame(actor) >= 27 && character_get_animation_frame(actor) < 34) {
            Vector shift;
            sh3_vu_origin(&shift);
            shift.v[2] = 250.0f * frame_get_seconds();
            bhr_move_local(actor, &shift);
        }
        bhr_update_collision_offset((Object_2e3080 *)behavior, 0x1501);
        actor->speed -= step;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if (character_is_animation_finished(actor)) {
            behavior->cooldown_fc = 1.5f;
            enemy_set_action(behavior, 4);
            behavior->phase_timer = 5.0f;
            behavior->recovery = 4.0f;
        }
        break;
    }
    bhr_apply_velocity((Object_2ea7a0 *)behavior);
    bhr_update_height(behavior);
    bhr_update_collision(behavior);
}

void bhr_action_attack_short_reach(Entity *entity)
{
    float gain;
    extern void character_set_animation_speed(Animation *, int);
    extern int character_is_animation_finished(Animation *);
    extern void enemy_set_action(Entity *, int);
    extern int character_get_animation_frame(Animation *);
    extern void battle_clear_hit(Animation *);
    extern void battle_attack_clear(Animation *, int);
    extern float enemy_get_angle_to_player(const Vector *);
    Animation *anim = entity->character;
    Vector backward, forward;
    float targetYaw, step;
    float yaw;
    float elapsed = 4.0f * (1000.0f * frame_get_seconds());

    switch (entity->action_step) {
    case 0:
        bhr_play_animation((char *)entity, 0x1502, 1);
        battle_clear_hit(anim);
        ++entity->action_step;
        break;
    case 1:
        sound_se_play_at(0x42d8, &anim->position, 0, 0, gain = 1.0f, 10000.0f);
        character_set_animation_speed(anim, -0x200);
        anim->speed -= elapsed;
        if (anim->speed < 0.0f)
            anim->speed = 0.0f;
        ++entity->action_step;
        break;
    case 2:
    {
        int frame;
        battle_attack_clear(anim, 0);
        battle_queue_attack(anim, 0, 0xbc, 0);
        if (entity->adjust_angle) {
            targetYaw = enemy_get_angle_to_player(&anim->position);
            step = 3.2f * frame_get_seconds();
            enemy_turn_toward_angle(&yaw, anim->angle, targetYaw, step);
            anim->angle = yaw;
        }

        frame = (unsigned short)character_get_animation_frame(anim);
        if (frame > 0 && (unsigned short)character_get_animation_frame(anim) < 7) {
            sh3_vu_origin(&backward);
            backward.v[2] = -250.0f * frame_get_seconds();
            bhr_move_local(anim, &backward);
        }
        frame = (unsigned short)character_get_animation_frame(anim);
        if (frame >= 27 && (unsigned short)character_get_animation_frame(anim) < 34) {
            sh3_vu_origin(&forward);
            forward.v[2] = 160.0f * frame_get_seconds();
            bhr_move_local(anim, &forward);
        }
        bhr_update_collision_offset((Object_2e3080 *)entity, 0x1502);
        anim->speed -= elapsed;
        if (anim->speed < 0.0f)
            anim->speed = 0.0f;
        if (character_is_animation_finished(anim)) {
            entity->cooldown_fc = 1.5f;
            enemy_set_action(entity, 4);
            entity->phase_timer = 5.0f;
            entity->recovery = 4.0f;
        }
        break;
    }
    }

    bhr_update_height(entity);
    bhr_update_collision(entity);
}

void bhr_action_fire_shot(State_2e57c0 *state)
{
    extern void character_set_animation_speed(Actor_2e57c0 *, int);
    extern int enemy_turn_toward_angle(float *, float, float, float);
    extern int sound_se_play_at(int, const Vector *, int, int, float, float);
    extern void enemy_set_action(State_2e57c0 *, int);
    extern int character_get_animation_frame(Actor_2e57c0 *);
    extern int character_is_animation_finished(Actor_2e57c0 *);
    Actor_2e57c0 *actor = state->character;
    frame_get_seconds();

    switch (state->action_step) {
    case 0:
        bhr_play_animation((char *)state, 0x1504, 1);
        battle_clear_hit(actor);
        state->strike = 1;
        ++state->action_step;
        break;
    case 1:
        character_set_animation_speed(actor, 0);
        ++state->action_step;
        /* fall through */
    case 2:
        {
            int frame;
            float orientation;
            float heading = enemy_get_angle_to_player(&actor->position);
            float increment = 3.2f * frame_get_seconds() / 2.0f;
            enemy_turn_toward_angle(&orientation, actor->rotation[1], heading, increment);
            actor->rotation[1] = orientation;
            frame = (unsigned short)character_get_animation_frame(actor);
            if (frame >= 0 && state->strike) {
                Vector first;
                Vector second;
                Joint *joint;
                Vector basis[4];
                Vector worldCopy[4];
                Vector jointCopy[4];
                int i;

                float gain;
                battle_queue_attack(actor, 0, 189, 0);
                state->strike = 0;
                sound_se_play_at(0x42da, &actor->position, 0, 0, gain = 1.0f, 10000.0f);
                first = bhr_gun_front_casing_point;
                second = bhr_gun_rear_casing_point;

                joint = state->character->first_joint;
                for (i = 0; i < 34; ++i)
                    joint = joint->parent;

                sh3_copy_matrix4(jointCopy, joint->matrix);
                sh3_copy_matrix4(worldCopy, state->character->world_matrix);
                sh3_copy_matrix4(basis, joint->matrix);
                sh3_vu_origin(&basis[3]);

                sh3_vu_transform4(&first, basis, &first);
                sh3_vu_add4(&first, &first, &joint->matrix[3]);
                sh3_vu_transform4(&first, worldCopy, &first);
                sh3_vu_transform4(&second, basis, &second);
                sh3_vu_add4(&second, &second, &joint->matrix[3]);
                sh3_vu_transform4(&second, worldCopy, &second);
                effect_request_shell_casing_points(&second, &first);
            }
            if (character_is_animation_finished(actor)) {
                enemy_set_action(state, 11);
                player_get_position(&state->target_position);
                state->previous = state->current;
                state->finished = 1;
                state->delta = 0.0f;
                --state->life;
                state->weight = 0.5f;
            }
        }
        break;
    }

    bhr_update_collision_offset((Object_2e3080 *)state, 0x1503);
    bhr_update_height((Entity *)state);
    bhr_update_collision((Entity *)state);
}

void bhr_action_attack_gun_close(State_2e5b50 *state)
{
    extern void battle_clear_hit(Actor_2e5b50 *);
    extern int sound_se_play_at(int, const float *, int, int, float, float);
    extern void character_set_animation_speed(Actor_2e5b50 *, int);
    extern void battle_attack_clear(Actor_2e5b50 *, int);
    extern float enemy_get_angle_to_player(const float *);
    extern int enemy_turn_toward_angle(float *, float, float, float);
    extern int character_get_animation_frame(Actor_2e5b50 *);
    extern int character_is_animation_finished(Actor_2e5b50 *);
    extern void enemy_set_action(State_2e5b50 *, int);
    Actor_2e5b50 *actor = state->character;
    register float target;
    float elapsed = 1000.0f * frame_get_seconds();
    float decrease = 4.0f * elapsed;

    switch (state->action_step) {
    case 0:
        bhr_play_animation((char *)state, 0x1502, 1);
        battle_clear_hit(actor);
        ++state->action_step;
        break;
    case 1:
        sound_se_play_at(0x42d8, actor->position, 0, 0, 1.0f, 10000.0f);
        character_set_animation_speed(actor, -512);
        actor->speed -= decrease;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        ++state->action_step;
        break;
    case 2:
        battle_attack_clear(actor, 0);
        battle_queue_attack(actor, 0, 190, 0);
        if (state->adjustAngle != 0) {
            float angle;
            float increment;
            target = enemy_get_angle_to_player(actor->position);
            increment = 3.2f * frame_get_seconds();
            enemy_turn_toward_angle(&angle, actor->rotation[1], target, increment);
            actor->rotation[1] = angle;
        }
        if ((unsigned short)character_get_animation_frame(actor) > 0 &&
            (unsigned short)character_get_animation_frame(actor) < 7) {
            Vector impulse;
            sh3_vu_origin(&impulse);
            impulse.v[2] = -250.0f * frame_get_seconds();
            bhr_move_local((Animation *)actor, &impulse);
        }
        if ((unsigned short)character_get_animation_frame(actor) >= 27 &&
            (unsigned short)character_get_animation_frame(actor) < 34) {
            Vector impulse;
            sh3_vu_origin(&impulse);
            impulse.v[2] = 160.0f * frame_get_seconds();
            bhr_move_local((Animation *)actor, &impulse);
        }
        bhr_update_collision_offset((Object_2e3080 *)state, 0x1502);
        actor->speed -= decrease;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if (character_is_animation_finished(actor)) {
            enemy_set_action(state, 3);
            player_get_position(state->target_position);
            state->previous = state->current;
            state->finished = 1;
            state->delta = 0.0f;
            state->weight = 0.5f;
            state->rate = 4.0f;
        }
        break;
    }
    bhr_update_height((Entity *)state);
    bhr_update_collision((Entity *)state);
}

static inline int play_strike(float range, float volume, const Vector *position, unsigned char *strike)
{
    extern int sound_se_play_at(int, const Vector *, int, int, float, float);
    *strike = 0;
    return sound_se_play_at(0x2b3f, position, 0, 0, volume, range);
}
void bhr_action_fire_burst(State_2e5e00 *state)
{
    extern void character_set_animation_speed(Actor_2e57c0 *, int);
    extern int enemy_turn_toward_angle(float *, float, float, float);
    extern void enemy_set_action(State_2e5e00 *, int);
    Actor_2e57c0 *actor = state->character;
    frame_get_seconds();

    switch (state->action_step) {
    case 0:
        bhr_play_animation((char *)state, 0x1507, 1);
        battle_clear_hit(actor);
        state->strike = 1;
        ++state->action_step;
        break;
    case 1:
        character_set_animation_speed(actor, 4096);
        state->phase_timer = 0.03f;
        ++state->action_step;
        /* fall through */
    case 2:
        {
            Vector reference;
            float orientation;
            float heading = enemy_get_angle_to_player(&actor->position);
            float increment = 3.2f * frame_get_seconds() / 2.0f;
            enemy_turn_toward_angle(&orientation, actor->rotation[1], heading, increment);
            actor->rotation[1] = orientation;
            if (state->strike) {
                Vector first;
                Vector second;
                Joint *joint;
                Vector basis[4];
                Vector worldCopy[4];
                Vector jointCopy[4];
                int i;

                ++state->strikeCount;
                battle_queue_attack(actor, 0, 191, 0);
                {
                    float range;
                    play_strike(range = 10000.0f, 1.0f, &actor->position, &state->strike);
                }
                first = bhr_burst_gun_front_casing_point;
                second = bhr_burst_gun_rear_casing_point;

                joint = state->character->first_joint;
                for (i = 0; i < 34; ++i)
                    joint = joint->parent;

                sh3_copy_matrix4(jointCopy, joint->matrix);
                sh3_copy_matrix4(worldCopy, state->character->world_matrix);
                sh3_copy_matrix4(basis, joint->matrix);
                sh3_vu_origin(&basis[3]);

                sh3_vu_transform4(&first, basis, &first);
                sh3_vu_add4(&first, &first, &joint->matrix[3]);
                sh3_vu_transform4(&first, worldCopy, &first);
                sh3_vu_transform4(&second, basis, &second);
                sh3_vu_add4(&second, &second, &joint->matrix[3]);
                sh3_vu_transform4(&second, worldCopy, &second);
                effect_request_shell_casing_points(&second, &first);
            }
            state->phase_timer -= frame_get_seconds();
            player_get_position(&reference);
            if (!state->strike) {
                --state->life;
                if (state->life <= 0 || (enemy_test_shared_flags(158) && state->strikeCount >= 8)) {
                    enemy_set_action(state, 15);
                    player_get_position(&state->target_position);
                    state->previous = state->current;
                    state->finished = 1;
                    state->delta = 0.0f;
                    state->weight = 0.5f;
                } else {
                    state->action_step = 0;
                }
            }
        }
        break;
    }

    bhr_update_collision_offset((Object_2e3080 *)state, 0x1507);
    bhr_update_height((Entity *)state);
    bhr_update_collision((Entity *)state);
}

static inline void playTransition(float range, int sound, const Vector *position)
{
    sound_se_play_at(sound, position, 0, 0, 1.0f, range);
}
void bhr_action_draw_gun(Entity *entity)
{
    extern void character_set_animation_speed(Animation *, int);
    extern int character_is_animation_finished(Animation *);
    extern void enemy_set_action(Entity *, int);
    extern int character_get_animation_frame(Animation *);
    Animation *anim = entity->character;
    Vector movement;
    int frame;

    frame_get_seconds();
    switch (entity->action_step) {
    case 0:
        bhr_play_animation((char *)entity, 0x1503, 1);
        {
            float gain;
            sound_se_play_at(0x42a1, &anim->position, 0, 0, gain = 1.0f, 10000.0f);
        }
        anim->speed = 0.0f;
        ++entity->action_step;
        break;
    case 1:
        character_set_animation_speed(anim, 0x200);
        ++entity->action_step;
        /* Fall through. */
    case 2:
        if (character_is_animation_finished(anim)) {
            float range;
            playTransition(range = 10000.0f, 0x42a2, &anim->position);
            enemy_set_action(entity, 11);
            player_get_position(&entity->target_position);
        }
        break;
    }

    frame = (unsigned short)character_get_animation_frame(anim);
    if (frame > 0 && (unsigned short)character_get_animation_frame(anim) < 11) {
        sh3_vu_origin(&movement);
        movement.v[2] = 200.0f * frame_get_seconds();
        bhr_move_local(anim, &movement);
    }
    bhr_apply_velocity((Object_2ea7a0 *)entity);
    bhr_update_height(entity);
    bhr_update_collision(entity);
}

void bhr_action_aim_gun(Entity *entity)
{
    extern void character_set_animation_speed(Animation *, int);
    extern void enemy_set_action(Entity *, int);
    extern float enemy_get_distance_to_player(const Vector *);
    extern int enemy_can_see_player_unobstructed(Animation *, const Vector *, float, float, float);
    extern float bhr_trace_shot_line(Animation *, const Vector *, const Vector *);
    Animation *anim = entity->character;
    Vector delta;
    float yaw;
    float step = (3.2f * frame_get_seconds()) / 1.5f;

    switch (entity->action_step) {
    case 0:
        if (!entity->delay_133) {
            enemy_set_action(entity, 12);
        } else if (!(entity->cooldown_b8 <= 0.0f) || !(enemy_get_distance_to_player(&anim->position) < 3000.0f)) {
            enemy_set_action(entity, 13);
            bhr_set_alert((u8 *)entity);
        } else {
            ++entity->action_step;
        }
        entity->timer_bc = 1.0f;
        entity->tolerance = 0.17453292f;
        entity->attempts = 0;
        bhr_play_animation((char *)entity, 0x151f, 1);
        break;
    case 1:
        character_set_animation_speed(anim, 0x200);
        player_get_position(&entity->target_position);
        sh3_vec_direction(&anim->position, &entity->target_position, &delta);
        entity->targetYaw_a4 = math_vector_heading(&delta);
        enemy_turn_toward_angle(&yaw, anim->angle, entity->targetYaw_a4, step);
        anim->angle = yaw;
        if (!enemy_test_shared_flags(0x9e)
            && enemy_can_see_player_unobstructed(anim, &anim->position, anim->angle, 0.09424778f, 2500.0f)
            && entity->attempts < 3
            && !(sh3_unary_abs(angle_difference(anim->angle, entity->previousHeading)) <= entity->tolerance)) {
            entity->timer_bc = 1.5f;
            entity->previousHeading = anim->angle;
            ++entity->attempts;
            ++entity->action_step;
        } else if (!entity->delay_133 || entity->timer_bc <= 0.0f || entity->attempts >= 3
                   || !(enemy_get_distance_to_player(&anim->position) < 2500.0f)
                   || !(bhr_trace_shot_line(anim, &anim->position, &entity->target_position) < 0.0f)
                   || enemy_test_shared_flags(0x9e)) {
            enemy_set_action(entity, 13);
            bhr_set_alert((u8 *)entity);
            entity->cooldown_b8 = 2.0f;
        }
        entity->tolerance -= 0.00087266462f;
        if (!(entity->timer_bc <= 0.0f))
            entity->timer_bc -= frame_get_seconds();
        break;
    case 2:
        enemy_set_action(entity, 7);
        break;
    }
    bhr_apply_velocity((Object_2ea7a0 *)entity);
    bhr_update_height(entity);
    bhr_update_collision((Entity *)entity);
}

static inline void playCue(int id, void *position, float range, float gain)
{
    extern int sound_se_play_at(int, void *, int, int, float, float);
    sound_se_play_at(id, position, 0, 0, gain, range);
}
void bhr_action_reload_gun(Obj_2e66c0 *a0) {
    extern void character_set_animation_speed(Ent_2e66c0 *, int);
    extern unsigned short character_get_animation_frame(Ent_2e66c0 *);
    extern int character_is_animation_finished(Ent_2e66c0 *);
    extern void enemy_set_action(Obj_2e66c0 *, int);
    Ent_2e66c0 *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        bhr_play_animation((char *)a0, 0x151d, 1);
        ent->f104 = 0;
        a0->f133 = 10;
        a0->f138 = 0;
        a0->action_step++;
        break;
    case 1:
        character_set_animation_speed(ent, -0x200);
        a0->action_step++;
        break;
    case 2:
        if (character_get_animation_frame(ent) >= 0x23 && !a0->f138) {
            float range;
            float gain = 1.0f;
            a0->f138 = 1;
            playCue(0x2b15, (char *)ent + 0x20, range = 10000.0f, gain);
        }
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 0xb);
            player_get_position(a0->target_position);
        }
        break;
    }
    bhr_apply_velocity((Object_2ea7a0 *)a0);
    bhr_update_height((Entity *)a0);
    bhr_update_collision((Entity *)a0);
}

void bhr_action_lower_gun(Entity *entity)
{
    extern void character_set_animation_speed(Animation *, int);
    extern int character_is_animation_finished(Animation *);
    extern void enemy_set_action(Entity *, int);
    extern int character_get_animation_frame(Animation *);
    Animation *anim = entity->character;
    Vector movement;
    int frame;

    frame_get_seconds();
    switch (entity->action_step) {
    case 0:
        bhr_play_animation((char *)entity, 0x1505, 1);
        anim->speed = 0.0f;
        ++entity->action_step;
        break;
    case 1:
        character_set_animation_speed(anim, 0);
        ++entity->action_step;
        break;
    case 2:
        if (character_is_animation_finished(anim)) {
            enemy_set_action(entity, 2);
            bhr_set_alert((u8 *)entity);
            entity->active = 1;
            entity->cooldown = 2.0f;
            entity->progress = 0.0f;
            entity->scale_e0 = 0.5f;
        }
        break;
    }

    frame = (unsigned short)character_get_animation_frame(anim);
    if (frame >= 0 && (unsigned short)character_get_animation_frame(anim) < 17) {
        sh3_vu_origin(&movement);
        movement.v[2] = 150.0f * frame_get_seconds();
        bhr_move_local((Animation *)anim, (Vector *)&movement);
    }
    bhr_apply_velocity((Object_2ea7a0 *)entity);
    bhr_update_height((Entity *)entity);
    bhr_update_collision((Entity *)entity);
}

static inline void takeDamage(Hit *hit)
{
    hit->health -= hit->damage_amount;
}

static inline void emit(Entity_2e1260 *actor, int id)
{
    extern int sound_se_play_at(int,Vector *,int,int,float,float);
    float range = 10000.0f;
    sound_se_play_at(id,&actor->position,0,0,1.0f,range);
}

/* SH3_RODATA 0x003c7960 */
/* SH3_RODATA 0x003c7990 */
/* SH3_RODATA 0x003c79c0 */
/* SH3_RODATA 0x003c79f0 */
void bhr_handle_damage(Controller_2e1260 *ctrl)
{
    extern void enemy_set_state(Controller_2e1260 *,int);
    extern void enemy_set_action(Controller_2e1260 *,int);
    extern void player_get_position(Vector *);
    extern int sound_se_play_at(int,Vector *,int,int,float,float);
    extern void bhr_clear_shared_flag_6(Controller_2e1260 *);
    extern void bhr_set_alert_hurt(Controller_2e1260 *);
    extern int bhr_check_stagger(Controller_2e1260 *);
    extern void bhr_request_blood_hit(Controller_2e1260 *,Hit *,Vector *,Entity_2e1260 *,int);
    extern void bhr_update_collision_offset(Controller_2e1260 *,int);
    extern int bhr_check_guard(Controller_2e1260 *);
    Entity_2e1260 *actor;
    Hit *hit;
    float value;
    int result, type;
    actor = ctrl->character;
    battle_collect_hits(actor);
    hit = &actor->hit;
    ctrl->interval += frame_get_seconds();
    switch (ctrl->state) {
    case 0:
        value = frame_get_seconds();
        value = ctrl->damage_decay_rate * value;
        if (ctrl->accumulated_damage > value) {
            ctrl->accumulated_damage -= value;
        }
        else {
            ctrl->accumulated_damage = 0;
        }
        /* fall through */
    case 1:
    case 2:
    case 3:
    case 4:
    case 0xc:
        result = battle_attack_get_hit_type(hit->hit_attack);
        switch (result) {
        case 1:
            result = bhr_check_guard(ctrl);
            if (result == 2) {
                ctrl->reserve -= hit->hit_force;
                ctrl->response = 0.15f;
            }
            else if (result == 1) {
                sound_se_play_at(0x42dd,&actor->position,0,0,1.0f,10000.0f);
                enemy_set_action(ctrl,0x28);
                enemy_set_state(ctrl,0xc);
                ctrl->response = 0.15f;
                ctrl->counter = 0;
            }
            else {
                ctrl->accumulated_damage += hit->hit_force;
                takeDamage(hit);
                ctrl->last = hit->hit_attack;
                ctrl->stagger_damage += hit->hit_force;
                type = bhr_check_stagger(ctrl);
                if (type != 0) {
                    bhr_clear_shared_flag_6(ctrl);
                    enemy_set_action(ctrl,0x12);
                    enemy_set_state(ctrl,1);
                    bhr_update_collision_offset(ctrl,-1);
                    bhr_set_alert_hurt(ctrl);
                    ctrl->dx = 0x200;
                    ctrl->dz = -512;
                    player_get_position(&ctrl->target_position);
                }
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x42d7,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
                if (hit->hit_attack == 0x25) {
                    effect_request_hit_impact(hit,&hit->hit_direction,0);
                }
                else {
                    bhr_request_blood_hit(ctrl,hit,&hit->hit_direction,actor,0);
                }
            }
            break;
        case 2:
            if (ctrl->state != 4) {
                result = bhr_check_guard(ctrl);
                if (result == 2) {
                    ctrl->reserve -= hit->hit_force;
                    ctrl->response = 0.05f;
                }
                else if (result == 1) {
                    sound_se_play_at(0x42dd,&actor->position,0,0,1.0f,10000.0f);
                    enemy_set_action(ctrl,0x28);
                    enemy_set_state(ctrl,0xc);
                    ctrl->response = 0.05f;
                    ctrl->counter = 0;
                }
                else {
                    takeDamage(hit);
                    ctrl->accumulated_damage += hit->hit_force;
                    ctrl->stagger_damage += hit->hit_force;
                    ctrl->last = hit->hit_attack;
                    type = bhr_check_stagger(ctrl);
                    if (type != 0) {
                        bhr_clear_shared_flag_6(ctrl);
                        enemy_set_action(ctrl,0x12);
                        enemy_set_state(ctrl,4);
                        bhr_update_collision_offset(ctrl,-1);
                        bhr_set_alert_hurt(ctrl);
                        ctrl->dz = -512;
                        ctrl->dx = 0x200;
                        player_get_position(&ctrl->target_position);
                    }
                    if (ctrl->interval > 0.5f) {
                        emit(actor, 0x42d7);
                        ctrl->interval = 0.0f;
                    }
                    bhr_request_blood_hit(ctrl,hit,&hit->hit_direction,actor,0);
                }
            }
            break;
        case 3:
            result = bhr_check_guard(ctrl);
            if (result == 2) {
                ctrl->reserve -= hit->hit_force;
                ctrl->response = 0.25f;
            }
            else if (result == 1) {
                sound_se_play_at(0x42dd,&actor->position,0,0,1.0f,10000.0f);
                enemy_set_action(ctrl,0x28);
                enemy_set_state(ctrl,0xc);
                ctrl->response = 0.25f;
                ctrl->counter = 0;
            }
            else {
                bhr_clear_shared_flag_6(ctrl);
                takeDamage(hit);
                ctrl->accumulated_damage += hit->hit_force;
                ctrl->stagger_damage += hit->hit_force;
                ctrl->last = hit->hit_attack;
                type = bhr_check_stagger(ctrl);
                if (type != 0) {
                    value = math_vector_heading((const Vector *)&hit->hit_direction);
                    value = math_wrap_angle(value - actor->rotation.v[1]);
                    enemy_set_state(ctrl,1);
                    bhr_update_collision_offset(ctrl,-1);
                    ctrl->dz = -512;
                    value = cosf(value);
                    if (value <= 0.0f) {
                        enemy_set_action(ctrl,0x14);
                        ctrl->dx = 0x200;
                    }
                    else {
                        enemy_set_action(ctrl,0x15);
                        ctrl->dx = 0x200;
                    }
                    bhr_set_alert_hurt(ctrl);
                    player_get_position(&ctrl->target_position);
                }
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x42dc,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
                bhr_request_blood_hit(ctrl,hit,&hit->hit_direction,actor,0);
            }
            break;
        case 4:
            result = bhr_check_guard(ctrl);
            if (result == 2) {
                ctrl->reserve -= hit->hit_force;
                ctrl->response = 0.25f;
            }
            else if (result == 1) {
                sound_se_play_at(0x42dd,&actor->position,0,0,1.0f,10000.0f);
                enemy_set_action(ctrl,0x28);
                enemy_set_state(ctrl,0xc);
                ctrl->response = 0.25f;
                ctrl->counter = 0;
            }
            else {
                bhr_clear_shared_flag_6(ctrl);
                takeDamage(hit);
                ctrl->accumulated_damage += hit->hit_force;
                ctrl->stagger_damage += hit->hit_force;
                ctrl->last = hit->hit_attack;
                type = bhr_check_stagger(ctrl);
                if (type != 0) {
                    value = math_vector_heading((const Vector *)&hit->hit_direction);
                    value = math_wrap_angle(value - actor->rotation.v[1]);
                    if ((hit->hit_attack == 0x22) || (hit->hit_attack == 0x23)) {
                        if (ctrl->state != 1) {
                            if (value >= 0.0f) {
                                enemy_set_action(ctrl,0x17);
                            }
                            else {
                                enemy_set_action(ctrl,0x16);
                            }
                        }
                    }
                    else {
                        enemy_set_action(ctrl,0x12);
                    }
                    enemy_set_state(ctrl,1);
                    bhr_update_collision_offset(ctrl,-1);
                    bhr_set_alert_hurt(ctrl);
                    ctrl->dz = -512;
                    ctrl->dx = 0x200;
                    player_get_position(&ctrl->target_position);
                }
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x42dc,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
                bhr_request_blood_hit(ctrl,hit,&hit->hit_direction,actor,0);
            }
            break;
        case 5:
            result = bhr_check_guard(ctrl);
            if (result == 2) {
                ctrl->reserve -= hit->hit_force;
                ctrl->response = 0.1f;
            }
            else if (result == 1) {
                emit(actor, 0x42dd);
                enemy_set_action(ctrl,0x28);
                enemy_set_state(ctrl,0xc);
                ctrl->response = 0.1f;
                ctrl->counter = 0;
            }
            else {
                bhr_clear_shared_flag_6(ctrl);
                takeDamage(hit);
                ctrl->accumulated_damage += hit->hit_force;
                ctrl->stagger_damage += hit->hit_force;
                ctrl->last = hit->hit_attack;
                type = bhr_check_stagger(ctrl);
                if (type != 0) {
                    value = math_vector_heading((const Vector *)&hit->hit_direction);
                    value = math_wrap_angle(value - actor->rotation.v[1]);
                    if (value >= 0.0f && ctrl->state != 2) {
                        enemy_set_action(ctrl,0x17);
                        enemy_set_state(ctrl,2);
                    }
                    else {
                        if ((value >= 0.0f) || (ctrl->state == 3)) break;
                        enemy_set_action(ctrl,0x16);
                        enemy_set_state(ctrl,3);
                    }
                    bhr_update_collision_offset(ctrl,-1);
                    bhr_set_alert_hurt(ctrl);
                    ctrl->dz = -512;
                    ctrl->dx = 0x100;
                    player_get_position(&ctrl->target_position);
                }
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x42dc,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
                bhr_request_blood_hit(ctrl,hit,&hit->hit_direction,actor,0);
            }
            break;
        case 6:
            result = bhr_check_guard(ctrl);
            if (result == 2) {
                ctrl->reserve -= hit->hit_force;
                ctrl->response = 0.15f;
            }
            else if (result == 1) {
                sound_se_play_at(0x42dd,&actor->position,0,0,1.0f,10000.0f);
                enemy_set_action(ctrl,0x28);
                enemy_set_state(ctrl,0xc);
                ctrl->response = 0.15f;
                ctrl->counter = 0;
            }
            else {
                bhr_clear_shared_flag_6(ctrl);
                takeDamage(hit);
                ctrl->accumulated_damage += hit->hit_force;
                ctrl->stagger_damage += hit->hit_force;
                ctrl->last = hit->hit_attack;
                type = bhr_check_stagger(ctrl);
                if (type != 0) {
                    enemy_set_action(ctrl,0x18);
                    enemy_set_state(ctrl,1);
                    bhr_update_collision_offset(ctrl,-1);
                    bhr_set_alert_hurt(ctrl);
                    ctrl->dz = -512;
                    if (hit->hit_attack == 0x24) {
                        ctrl->dx = 0x100;
                    }
                    else {
                        ctrl->dx = 0x200;
                    }
                    player_get_position(&ctrl->target_position);
                }
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x42dc,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
                bhr_request_blood_hit(ctrl,hit,&hit->hit_direction,actor,0);
            }
            break;
        case 7:
            if (ctrl->state != 4) {
                result = bhr_check_guard(ctrl);
                if (result == 2) {
                    ctrl->reserve -= hit->hit_force * 0.1f;
                    ctrl->response = 0.1f;
                }
                else if (result == 1) {
                    emit(actor, 0x42dd);
                    enemy_set_action(ctrl,0x28);
                    enemy_set_state(ctrl,0xc);
                    ctrl->response = 0.1f;
                    ctrl->counter = 0;
                }
                else {
                    bhr_clear_shared_flag_6(ctrl);
                    takeDamage(hit);
                    ctrl->accumulated_damage += hit->hit_force;
                    ctrl->stagger_damage += hit->hit_force;
                    ctrl->last = hit->hit_attack;
                    type = bhr_check_stagger(ctrl);
                    if (type != 0) {
                        enemy_set_action(ctrl,0x18);
                        enemy_set_state(ctrl,4);
                        bhr_update_collision_offset(ctrl,-1);
                        bhr_set_alert_hurt(ctrl);
                        ctrl->dz = -512;
                        ctrl->dx = 0x100;
                        player_get_position(&ctrl->target_position);
                    }
                    if (ctrl->interval > 0.5f) {
                        sound_se_play_at(0x42dc,&actor->position,0,0,1.0f,10000.0f);
                        ctrl->interval = 0.0f;
                    }
                    bhr_request_blood_hit(ctrl,hit,&hit->hit_direction,actor,0);
                }
            }
            break;
        case 8:
            result = bhr_check_guard(ctrl);
            if (result == 2) {
                ctrl->reserve -= hit->hit_force;
                ctrl->response = 0.005f;
            }
            else if (result == 1) {
                sound_se_play_at(0x42dd,&actor->position,0,0,1.0f,10000.0f);
                enemy_set_action(ctrl,0x28);
                enemy_set_state(ctrl,0xc);
                ctrl->response = 0.005f;
                ctrl->counter = 0;
            }
            else {
                bhr_clear_shared_flag_6(ctrl);
                takeDamage(hit);
                ctrl->accumulated_damage += hit->hit_force;
                ctrl->last = hit->hit_attack;
                enemy_set_action(ctrl,0x13);
                enemy_set_state(ctrl,5);
                bhr_update_collision_offset(ctrl,-1);
                bhr_set_alert_hurt(ctrl);
                ctrl->dz = -512;
                player_get_position(&ctrl->target_position);
                bhr_request_blood_hit(ctrl,hit,&hit->hit_direction,actor,0);
                ctrl->count++;
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x42d7,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
            }
        }
        break;
    case 5:
        if (hit->hit_attack == 6 || hit->hit_attack == 0x32 || hit->hit_attack == 0x33 || hit->hit_attack == 0x34 ||
            hit->hit_attack == 0x35 || hit->hit_attack == 0x49 || hit->hit_attack == 0x4b || hit->hit_attack == 0x4c ||
            hit->hit_attack == 0x30 || hit->hit_attack == 0x31) {
            result = bhr_check_guard(ctrl);
            if (result == 2) {
                ctrl->reserve -= hit->hit_force;
                ctrl->response = 0.005f;
            }
            else if (result == 1) {
                sound_se_play_at(0x42dd,&actor->position,0,0,1.0f,10000.0f);
                enemy_set_action(ctrl,0x28);
                enemy_set_state(ctrl,0xc);
                ctrl->response = 0.005f;
                ctrl->counter = 0;
            }
            else {
                bhr_clear_shared_flag_6(ctrl);
                takeDamage(hit);
                ctrl->accumulated_damage += hit->hit_force;
                ctrl->last = hit->hit_attack;
                ctrl->count++;
                if (ctrl->count >= 3) {
                    ctrl->count = 0;
                    enemy_set_action(ctrl,0x13);
                    bhr_set_alert_hurt(ctrl);
                    ctrl->dz = -512;
                    player_get_position(&ctrl->target_position);
                    bhr_request_blood_hit(ctrl,hit,&hit->hit_direction,actor,0);
                    if (ctrl->interval > 0.5f) {
                        sound_se_play_at(0x42d7,&actor->position,0,0,1.0f,10000.0f);
                        ctrl->interval = 0.0f;
                    }
                }
            }
        }
        break;
    case 6:
    case 0xb:
        break;
    case 7:
        if (ctrl->form == 5) {
            result = battle_attack_get_hit_type(hit->hit_attack);
            switch (result) {
            case 1:
            case 2:
                takeDamage(hit);
                ctrl->last = hit->hit_attack;
                ctrl->phase_timer *= 2.0f;
                bhr_clear_shared_flag_6(ctrl);
                enemy_set_action(ctrl,0x21);
                player_get_position(&ctrl->target_position);
                if (hit->hit_attack == 0x25) {
                    effect_request_hit_impact(hit,&hit->hit_direction,0);
                }
                else {
                    bhr_request_blood_hit(ctrl,hit,&hit->hit_direction,actor,0);
                }
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x42d7,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
                break;
            case 3:
            case 4:
            case 6:
                takeDamage(hit);
                ctrl->last = hit->hit_attack;
                ctrl->phase_timer *= 2.0f;
                bhr_clear_shared_flag_6(ctrl);
                enemy_set_action(ctrl,0x21);
                player_get_position(&ctrl->target_position);
                if (hit->hit_attack == 0x25) {
                    effect_request_hit_impact(hit,&hit->hit_direction,0);
                }
                else {
                    bhr_request_blood_hit(ctrl,hit,&hit->hit_direction,actor,0);
                }
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x42dc,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
                break;
            case 9:
                takeDamage(hit);
                ctrl->last = hit->hit_attack;
                ctrl->phase_timer *= 2.0f;
                bhr_clear_shared_flag_6(ctrl);
                enemy_set_action(ctrl,0x21);
                player_get_position(&ctrl->target_position);
                bhr_request_blood_hit(ctrl,hit,&hit->hit_direction,actor,0);
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x42d7,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
                break;
            case 5:
            case 7:
                bhr_clear_shared_flag_6(ctrl);
                takeDamage(hit);
                ctrl->last = hit->hit_attack;
                ctrl->phase_timer *= 2.0f;
                enemy_set_action(ctrl,0x21);
                player_get_position(&ctrl->target_position);
                bhr_request_blood_hit(ctrl,hit,&hit->hit_direction,actor,0);
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x42dc,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
                break;
            case 8:
                bhr_clear_shared_flag_6(ctrl);
                takeDamage(hit);
                ctrl->phase_timer *= 1.2f;
                ctrl->last = hit->hit_attack;
                ctrl->count++;
                if (ctrl->count >= 3) {
                    ctrl->count = 0;
                    enemy_set_action(ctrl,0x21);
                    enemy_set_state(ctrl,8);
                    bhr_set_alert_hurt(ctrl);
                    ctrl->dz = -512;
                    player_get_position(&ctrl->target_position);
                    bhr_request_blood_hit(ctrl,hit,&hit->hit_direction,actor,0);
                    if (ctrl->interval > 0.5f) {
                        sound_se_play_at(0x42d7,&actor->position,0,0,1.0f,10000.0f);
                        ctrl->interval = 0.0f;
                    }
                }
                break;
            }
        }
        break;
    case 8:
        if (ctrl->form == 5 && (hit->hit_attack == 6 || hit->hit_attack == 0x32 || hit->hit_attack == 0x33 ||
            hit->hit_attack == 0x34 || hit->hit_attack == 0x35 || hit->hit_attack == 0x49 || hit->hit_attack == 0x4b ||
            hit->hit_attack == 0x4c || hit->hit_attack == 0x30 || hit->hit_attack == 0x31)) {
            bhr_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            ctrl->phase_timer *= 1.2f;
            ctrl->last = hit->hit_attack;
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x23);
                bhr_set_alert_hurt(ctrl);
                ctrl->dz = -512;
                player_get_position(&ctrl->target_position);
                bhr_request_blood_hit(ctrl,hit,&hit->hit_direction,actor,0);
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x42d7,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
            }
        }
        break;
    case 9:
        if (ctrl->form == 5) {
            result = battle_attack_get_hit_type(hit->hit_attack);
            switch (result) {
            case 1:
            case 2:
                ctrl->phase_timer *= 2.0f;
                ctrl->last = hit->hit_attack;
                takeDamage(hit);
                bhr_clear_shared_flag_6(ctrl);
                enemy_set_action(ctrl,0x22);
                player_get_position(&ctrl->target_position);
                if (hit->hit_attack == 0x25) {
                    effect_request_hit_impact(hit,&hit->hit_direction,0);
                }
                else {
                    bhr_request_blood_hit(ctrl,hit,&hit->hit_direction,actor,0);
                }
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x42d7,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
                break;
            case 3:
            case 4:
            case 6:
                ctrl->phase_timer *= 2.0f;
                ctrl->last = hit->hit_attack;
                takeDamage(hit);
                bhr_clear_shared_flag_6(ctrl);
                enemy_set_action(ctrl,0x22);
                player_get_position(&ctrl->target_position);
                if (hit->hit_attack == 0x25) {
                    effect_request_hit_impact(hit,&hit->hit_direction,0);
                }
                else {
                    bhr_request_blood_hit(ctrl,hit,&hit->hit_direction,actor,0);
                }
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x42dc,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
                break;
            case 9:
                ctrl->phase_timer *= 2.0f;
                ctrl->last = hit->hit_attack;
                takeDamage(hit);
                bhr_clear_shared_flag_6(ctrl);
                enemy_set_action(ctrl,0x22);
                player_get_position(&ctrl->target_position);
                bhr_request_blood_hit(ctrl,hit,&hit->hit_direction,actor,0);
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x42d7,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
                break;
            case 5:
            case 7:
                bhr_clear_shared_flag_6(ctrl);
                takeDamage(hit);
                ctrl->last = hit->hit_attack;
                ctrl->phase_timer *= 2.0f;
                enemy_set_action(ctrl,0x22);
                player_get_position(&ctrl->target_position);
                bhr_request_blood_hit(ctrl,hit,&hit->hit_direction,actor,0);
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x42dc,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
                break;
            case 8:
                bhr_clear_shared_flag_6(ctrl);
                takeDamage(hit);
                ctrl->phase_timer *= 1.2f;
                ctrl->last = hit->hit_attack;
                ctrl->count++;
                if (ctrl->count >= 3) {
                    ctrl->count = 0;
                    enemy_set_action(ctrl,0x22);
                    enemy_set_state(ctrl,10);
                    bhr_set_alert_hurt(ctrl);
                    ctrl->dz = -512;
                    player_get_position(&ctrl->target_position);
                    bhr_request_blood_hit(ctrl,hit,&hit->hit_direction,actor,0);
                    if (ctrl->interval > 0.5f) {
                        sound_se_play_at(0x42d7,&actor->position,0,0,1.0f,10000.0f);
                        ctrl->interval = 0.0f;
                    }
                }
                break;
            }
        }
        break;
    case 10:
        if (ctrl->form == 5 && (hit->hit_attack == 6 || hit->hit_attack == 0x32 || hit->hit_attack == 0x33 ||
            hit->hit_attack == 0x34 || hit->hit_attack == 0x35 || hit->hit_attack == 0x49 || hit->hit_attack == 0x4b ||
            hit->hit_attack == 0x4c || hit->hit_attack == 0x30 || hit->hit_attack == 0x31)) {
            bhr_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            ctrl->phase_timer *= 1.2f;
            ctrl->last = hit->hit_attack;
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x24);
                bhr_set_alert_hurt(ctrl);
                ctrl->dz = -512;
                player_get_position(&ctrl->target_position);
                bhr_request_blood_hit(ctrl,hit,&hit->hit_direction,actor,0);
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x42d7,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
            }
        }
        break;
    }
    enemy_clear_hit_result(hit);
    if (battle_attack_get_hit_type(hit->hit_attack) == 0) {
        ctrl->reserve += 10.0f * frame_get_seconds();
        if (ctrl->reserve > 200.0f) ctrl->reserve = 200.0f;
    }
    if (ctrl->timer > -0.0f) ctrl->timer -= frame_get_seconds();
    ctrl->time += frame_get_seconds();
    hit->status = 0;
}

void bhr_action_aim_burst_gun(State_2e6ab0 *state)
{
    extern void enemy_set_action(State_2e6ab0 *, int);
    extern float enemy_get_distance_to_player(const Vector *);
    extern void character_set_animation_speed(Actor_2e6ab0 *, int);
    extern float math_vector_heading(const Vector *);
    extern int enemy_turn_toward_angle(float *, float, float, float);
    extern int enemy_can_see_player_unobstructed(Actor_2e6ab0 *, const Vector *, float, float, float);
    Actor_2e6ab0 *actor = state->character;
    float speed = 3.2f * frame_get_seconds() / 1.5f;

    switch (state->action_step) {
    case 0:
        if (!state->active) {
            enemy_set_action(state, 16);
        } else if (!(state->recovery <= 0.0f) || !(enemy_get_distance_to_player(&actor->position) < 3000.0f)) {
            enemy_set_action(state, 17);
            bhr_set_alert((u8 *)state);
        } else {
            ++state->action_step;
        }
        state->delay = 3.0f;
        bhr_play_animation((char *)state, 0x1520, 1);
        break;
    case 1:
        {
            Vector difference;
            float heading;
            character_set_animation_speed(actor, 512);
            player_get_position(&state->target_position);
            sh3_vec_direction(&actor->position, &state->target_position, &difference);
            state->direction = math_vector_heading(&difference);
            enemy_turn_toward_angle(&heading, actor->rotation[1], state->direction, speed);
            actor->rotation[1] = heading;
            if (!enemy_test_shared_flags(154) &&
                enemy_can_see_player_unobstructed(actor, &actor->position, actor->rotation[1], 0.376991123f, 2500.0f)) {
                state->delay = 1.5f;
                state->heading = actor->rotation[1];
                state->latch = 0;
                ++state->action_step;
            } else if (!state->active || state->delay <= 0.0f ||
                       !(enemy_get_distance_to_player(&actor->position) < 2500.0f) || enemy_test_shared_flags(154)) {
                enemy_set_action(state, 17);
                bhr_set_alert((u8 *)state);
                state->recovery = 2.0f;
            }
            state->drift -= 0.000872664619f;
            if (!(state->delay <= 0.0f))
                state->delay -= frame_get_seconds();
        }
        break;
    case 2:
        enemy_set_action(state, 9);
        break;
    }
    bhr_apply_velocity((Object_2ea7a0 *)state);
    bhr_update_height((Entity *)state);
    bhr_update_collision((Entity *)state);
}

void bhr_action_reload_burst_gun(struct Obj2E6 *a0) {
    extern void character_set_animation_speed(struct Sub2E6 *, int);
    extern unsigned short character_get_animation_frame(struct Sub2E6 *);
    extern int sound_se_play_at(int, int *, int, int, float, float);
    extern int character_is_animation_finished(struct Sub2E6 *);
    extern void enemy_set_action(struct Obj2E6 *, int);
    extern void player_get_position(int *);
    struct Sub2E6 *sub = a0->character;
    switch (a0->action_step) {
    case 0:
        bhr_play_animation((char *)a0, 0x151e, 1);
        sub->f104 = 0;
        a0->f133 = 0x1e;
        a0->f138 = 0;
        a0->action_step++;
        break;
    case 1:
        character_set_animation_speed(sub, -0x200);
        a0->action_step++;
        /* fallthrough */
    case 2:
        if (character_get_animation_frame(sub) >= 0x23 && a0->f138 == 0) {
            a0->f138 = 1;
            sound_se_play_at(0x2b40, &sub->f20, 0, 0, 1.0f, 10000.0f);
        }
        if (character_is_animation_finished(sub) != 0) {
            enemy_set_action(a0, 0xf);
            player_get_position(&a0->f10);
        }
        break;
    }
    bhr_apply_velocity((Object_2ea7a0 *)a0);
    bhr_update_height((Entity *)a0);
    bhr_update_collision((Entity *)a0);
}

void bhr_action_lower_burst_gun(Entity *entity)
{
    extern void character_set_animation_speed(Animation *, int);
    extern int character_is_animation_finished(Animation *);
    extern void enemy_set_action(Entity *, int);
    extern int character_get_animation_frame(Animation *);
    Animation *anim = entity->character;
    Vector movement;
    int frame;

    frame_get_seconds();
    switch (entity->action_step) {
    case 0:
        bhr_play_animation((char *)entity, 0x1508, 1);
        anim->speed = 0.0f;
        ++entity->action_step;
        break;
    case 1:
        character_set_animation_speed(anim, -0x100);
        ++entity->action_step;
        /* Fall through. */
    case 2:
        if (character_is_animation_finished(anim)) {
            enemy_set_action(entity, 2);
            bhr_set_alert((u8 *)entity);
            entity->active = 1;
            entity->cooldown = 2.0f;
            entity->progress = 0.0f;
            entity->scale_e0 = 0.5f;
        }
        break;
    }

    frame = (unsigned short)character_get_animation_frame(anim);
    if (frame >= 0 && (unsigned short)character_get_animation_frame(anim) < 17) {
        sh3_vu_origin(&movement);
        movement.v[2] = 150.0f * frame_get_seconds();
        bhr_move_local((Animation *)anim, (Vector *)&movement);
    }
    bhr_apply_velocity((Object_2ea7a0 *)entity);
    bhr_update_height((Entity *)entity);
    bhr_update_collision((Entity *)entity);
}

void bhr_action_flinch(Obj_2e7000 *a0) {
    float gain, range;
    extern int character_get_animation_frame(Ent_2e7000 *);
    extern void character_set_animation_speed(Ent_2e7000 *, int);
    extern int character_is_animation_finished(Ent_2e7000 *);
    extern void enemy_set_action(Obj_2e7000 *, int);
    extern void enemy_set_state(Obj_2e7000 *, int);
    extern void bhr_update_collision(Entity *);
    Ent_2e7000 *ent = a0->character;
    float dec = 1000.0f * frame_get_seconds();
    switch (a0->action_step) {
    case 0:
        bhr_play_animation((char *)a0, 0x150d, 1);
        ent->speed = 0.0f;
        a0->action_step++;
    case 1:
        ent->speed -= dec;
        if (ent->speed < 0.0f) {
            ent->speed = 0.0f;
        }
        if ((unsigned short)character_get_animation_frame(ent) >= 7) {
            a0->action_step++;
        }
        break;
    case 2:
        ent->speed -= dec;
        if (ent->speed < 0.0f) {
            ent->speed = 0.0f;
        }
        character_set_animation_speed(ent, a0->f110);
        if (character_is_animation_finished(ent)) {
            a0->f130 = 1;
            enemy_set_action(a0, 3);
            enemy_set_state(a0, 0);
            a0->f110 = 0;
            a0->fd8 = 0;
        }
        if (ent->health <= 0.0f || (a0->accumulated_damage >= a0->damage_threshold && a0->form == 5)) {
            sound_se_play_at(0x42de, ent->position, 0, 0, gain = 1.0f, range = 10000.0f);
            enemy_set_action(a0, 0x19);
            enemy_set_state(a0, 6);
        }
        break;
    }
    bhr_update_height((Entity *)a0);
    bhr_update_collision((Entity *)a0);
}

void bhr_action_flinch_step_back(Entity *entity)
{
    extern void enemy_set_action(Entity *, int);
    extern void enemy_set_state(Entity *, int);
    Animation *anim = entity->character;
    Vector movement;
    float elapsed = 1000.0f * frame_get_seconds();

    switch (entity->action_step) {
    case 0:
        bhr_play_animation((char *)entity, 0x150d, 0);
        anim->speed = 0.0f;
        ++entity->action_step;
        /* Fall through. */
    case 1:
        anim->speed -= elapsed;
        if (anim->speed < 0.0f)
            anim->speed = 0.0f;
        character_set_animation_speed(anim, 0x400);
        ++entity->action_step;
        break;
    case 2:
        anim->speed -= elapsed;
        if (anim->speed < 0.0f)
            anim->speed = 0.0f;
        character_set_animation_speed(anim, 0x400);
        if (character_is_animation_finished(anim)) {
            entity->active = 1;
            enemy_set_action(entity, 3);
            enemy_set_state(entity, 0);
            entity->animation_110 = 0;
            entity->recovery = 0.0f;
        }
        if (anim->health <= 0.0f || (!(entity->accumulated_damage < entity->damage_threshold) && entity->form == 5)) {
            sound_se_play_at(0x42de, &anim->position, 0, 0, 1.0f, 10000.0f);
            enemy_set_action(entity, 0x19);
            enemy_set_state(entity, 6);
        }
        break;
    }

    if ((unsigned short)character_get_animation_frame(anim) < 4) {
        sh3_vu_origin(&movement);
        movement.v[2] = -400.0f * frame_get_seconds();
        bhr_move_local((Animation *)anim, (Vector *)&movement);
    }
    bhr_update_height((Entity *)entity);
    bhr_update_collision((Entity *)entity);
}

void bhr_action_stagger_backward(Entity *entity)
{
    float gain, range;
    extern void enemy_set_action(Entity *, int);
    extern void enemy_set_state(Entity *, int);
    Animation *anim = entity->character;
    Vector movement;
    float elapsed = 1000.0f * frame_get_seconds();
    int frame;

    switch (entity->action_step) {
    case 0:
        anim->speed = 0.0f;
        if (anim->health <= 0.0f || (!(entity->accumulated_damage < entity->damage_threshold) && entity->form == 5)) {
            sound_se_play_at(0x42de, &anim->position, 0, 0, gain = 1.0f, 10000.0f);
            enemy_set_action(entity, 0x1a);
            enemy_set_state(entity, 6);
            break;
        }
        bhr_play_animation((char *)entity, 0x1511, 1);
        entity->soundPlayed = 0;
        ++entity->action_step;
        /* Fall through. */
    case 1:
        anim->speed -= elapsed;
        if (anim->speed < 0.0f)
            anim->speed = 0.0f;
        character_set_animation_speed(anim, entity->animation_110);
        ++entity->action_step;
        break;
    case 2:
        anim->speed -= elapsed;
        if (anim->speed < 0.0f)
            anim->speed = 0.0f;
        frame = (unsigned short)character_get_animation_frame(anim);
        if (frame >= 6 && (unsigned short)character_get_animation_frame(anim) < 12) {
            sh3_vu_origin(&movement);
            movement.v[2] = -(500.0f * frame_get_seconds());
            bhr_move_local((Animation *)anim, (Vector *)&movement);
        }
        if ((unsigned short)character_get_animation_frame(anim) == 6 && entity->soundPlayed == 0) {
            sound_se_play_at(0x42d6, &anim->position, 0, 0, 1.0f, range = 10000.0f);
            ++entity->soundPlayed;
        }
        if (character_is_animation_finished(anim)) {
            entity->active = 1;
            enemy_set_action(entity, 3);
            enemy_set_state(entity, 0);
            entity->recovery = 0.0f;
        }
        break;
    }

    bhr_update_height((Entity *)entity);
    bhr_update_collision((Entity *)entity);
}

void bhr_action_stagger_forward(Entity *entity)
{
    extern void enemy_set_action(Entity *, int);
    extern void enemy_set_state(Entity *, int);
    Animation *anim = entity->character;
    Vector movement;
    float elapsed = 1000.0f * frame_get_seconds();
    int frame;

    switch (entity->action_step) {
    case 0:
        anim->speed = 0.0f;
        bhr_play_animation((char *)entity, 0x1512, 1);
        entity->soundPlayed = 0;
        ++entity->action_step;
        /* Fall through. */
    case 1:
        anim->speed -= elapsed;
        if (anim->speed < 0.0f)
            anim->speed = 0.0f;
        character_set_animation_speed(anim, entity->animation_110);
        ++entity->action_step;
        break;
    case 2:
        frame = (unsigned short)character_get_animation_frame(anim);
        if (frame > 0 && (unsigned short)character_get_animation_frame(anim) < 9) {
            sh3_vu_origin(&movement);
            movement.v[2] = 500.0f * frame_get_seconds();
            bhr_move_local((Animation *)anim, (Vector *)&movement);
        }
        if (((unsigned short)character_get_animation_frame(anim) == 2 && entity->soundPlayed == 0)
            || ((unsigned short)character_get_animation_frame(anim) == 30 && entity->soundPlayed == 1)) {
            sound_se_play_at(0x42d6, &anim->position, 0, 0, 1.0f, 10000.0f);
            ++entity->soundPlayed;
        }
        if (character_is_animation_finished(anim)) {
            entity->active = 1;
            enemy_set_action(entity, 3);
            enemy_set_state(entity, 0);
            entity->recovery = 0.0f;
        }
        if (anim->health <= 0.0f || (!(entity->accumulated_damage < entity->damage_threshold) && entity->form == 5)) {
            sound_se_play_at(0x42de, &anim->position, 0, 0, 1.0f, 10000.0f);
            enemy_set_action(entity, 0x1b);
            enemy_set_state(entity, 6);
        }
        break;
    }

    bhr_update_height((Entity *)entity);
    bhr_update_collision((Entity *)entity);
}

void bhr_action_stagger_left(Entity *entity)
{
    extern int character_is_animation_finished(Animation *);
    extern void enemy_set_action(Entity *, int);
    extern void enemy_set_state(Entity *, int);
    extern int character_get_animation_frame(Animation *);
    Animation *anim = entity->character;
    float elapsed = 1000.0f * frame_get_seconds();
    switch (entity->action_step) {
    case 0:
        anim->speed = 0.0f;
        bhr_play_animation((char *)entity, 0x150e, 1);
        entity->soundPlayed = 0;
        ++entity->action_step;
    case 1:
        if ((anim->speed -= elapsed) < 0.0f)
            anim->speed = 0.0f;
        character_set_animation_speed(anim, entity->animation_110);
        if ((unsigned short)character_get_animation_frame(anim) >= 4)
            ++entity->action_step;
        break;
    case 2:
        if ((anim->speed -= elapsed) < 0.0f)
            anim->speed = 0.0f;
        if (((unsigned short)character_get_animation_frame(anim) == 6 && entity->soundPlayed == 0) ||
            ((unsigned short)character_get_animation_frame(anim) == 26 && entity->soundPlayed == 1)) {
            float gain;
            sound_se_play_at(0x42d6, &anim->position, 0, 0, gain = 1.0f, 10000.0f);
            ++entity->soundPlayed;
        }
        if (character_is_animation_finished(anim)) {
            entity->active = 1;
            enemy_set_action(entity, 3);
            enemy_set_state(entity, 0);
            entity->animation_110 = 0;
            entity->recovery = 0.0f;
        }
        if (anim->health <= 0.0f || (!(entity->accumulated_damage < entity->damage_threshold) && entity->form == 5)) {
            float range;
            playTransition(range = 10000.0f, 0x42de, &anim->position);
            enemy_set_action(entity, 25);
            enemy_set_state(entity, 6);
        }
        break;
    }

    if ((unsigned short)character_get_animation_frame(anim) > 0 &&
        (unsigned short)character_get_animation_frame(anim) <= 6) {
        Vector move;
        sh3_vu_origin(&move);
        move.v[0] = -250.0f * frame_get_seconds();
        bhr_move_local((Animation *)anim, (Vector *)&move);
    }
    if ((unsigned short)character_get_animation_frame(anim) <= 4) {
        Vector move;
        sh3_vu_origin(&move);
        move.v[2] = -250.0f * frame_get_seconds();
        bhr_move_local((Animation *)anim, (Vector *)&move);
    }
    bhr_update_height((Entity *)entity);
    bhr_update_collision((Entity *)entity);
}

void bhr_action_fall_forward(Entity *entity)
{
    extern int character_is_animation_finished(Animation *);
    extern int character_get_animation_frame(Animation *);
    Animation *anim = entity->character;
    Vector movement;
    float elapsed = 1000.0f * frame_get_seconds();
    int frame;

    switch (entity->action_step) {
    case 0:
        bhr_play_animation((char *)entity, 0x1513, 1);
        ++entity->action_step;
        /* Fall through. */
    case 1:
        anim->speed -= elapsed;
        if (anim->speed < 0.0f)
            anim->speed = 0.0f;
        character_set_animation_speed(anim, -0x200);
        ++entity->action_step;
        break;
    case 2:
        anim->speed -= elapsed;
        if (anim->speed < 0.0f)
            anim->speed = 0.0f;
        if (character_is_animation_finished(anim)) {
            if (anim->health <= 0.0f && entity->form == 5) {
                enemy_set_action(entity, 0x2b);
                enemy_set_state(entity, 13);
            } else {
                enemy_set_action(entity, 0x20);
                enemy_set_state(entity, 9);
                entity->phase_timer = 0.0f;
                entity->active_139 = 1;
            }
        }
        break;
    }

    frame = (unsigned short)character_get_animation_frame(anim);
    if (frame >= 5 && (unsigned short)character_get_animation_frame(anim) < 12) {
        sh3_vu_origin(&movement);
        movement.v[2] = 250.0f * frame_get_seconds();
        bhr_move_local((Animation *)anim, (Vector *)&movement);
    }
    bhr_update_collision_offset((Object_2e3080 *)entity, 0x1513);
    bhr_update_height((Entity *)entity);
    bhr_update_collision((Entity *)entity);
}

void bhr_action_fall_backward(Entity *entity)
{
    extern int character_is_animation_finished(Animation *);
    extern int character_get_animation_frame(Animation *);
    Animation *anim = entity->character;
    Vector movement;
    float elapsed = 1000.0f * frame_get_seconds();
    int frame;

    switch (entity->action_step) {
    case 0:
        bhr_play_animation((char *)entity, 0x1514, 1);
        ++entity->action_step;
        /* Fall through. */
    case 1:
        anim->speed -= elapsed;
        if (anim->speed < 0.0f)
            anim->speed = 0.0f;
        character_set_animation_speed(anim, 0);
        ++entity->action_step;
        break;
    case 2:
        anim->speed -= elapsed;
        if (anim->speed < 0.0f)
            anim->speed = 0.0f;
        if (character_is_animation_finished(anim)) {
            if (anim->health <= 0.0f && entity->form == 5) {
                enemy_set_action(entity, 0x2b);
                enemy_set_state(entity, 13);
            } else {
                enemy_set_action(entity, 0x1f);
                enemy_set_state(entity, 7);
                entity->phase_timer = 0.0f;
                entity->active_139 = 1;
            }
        }
        break;
    }

    frame = (unsigned short)character_get_animation_frame(anim);
    if (frame > 0 && (unsigned short)character_get_animation_frame(anim) < 9) {
        sh3_vu_origin(&movement);
        movement.v[2] = -(2000.0f * frame_get_seconds());
        bhr_move_local((Animation *)anim, (Vector *)&movement);
    }
    bhr_update_collision_offset((Object_2e3080 *)entity, 0x1514);
    bhr_update_height((Entity *)entity);
    bhr_update_collision((Entity *)entity);
}

void bhr_action_fall_forward_stagger(Entity *entity)
{
    extern void enemy_set_action(Entity *, int);
    extern void enemy_set_state(Entity *, int);
    Animation *anim = entity->character;
    Vector movement;
    float elapsed = 1000.0f * frame_get_seconds();
    int frame;

    switch (entity->action_step) {
    case 0:
        bhr_play_animation((char *)entity, 0x1518, 1);
        entity->soundPlayed = 0;
        ++entity->action_step;
        /* Fall through. */
    case 1:
        anim->speed -= elapsed;
        if (anim->speed < 0.0f)
            anim->speed = 0.0f;
        character_set_animation_speed(anim, 0);
        ++entity->action_step;
        break;
    case 2:
        anim->speed -= elapsed;
        if (anim->speed < 0.0f)
            anim->speed = 0.0f;
        if ((unsigned short)character_get_animation_frame(anim) == 2 && entity->soundPlayed == 0) {
            sound_se_play_at(0x42d6, &anim->position, 0, 0, 1.0f, 10000.0f);
            ++entity->soundPlayed;
        }
        if (character_is_animation_finished(anim)) {
            if (anim->health <= 0.0f && entity->form == 5) {
                enemy_set_action(entity, 0x2b);
                enemy_set_state(entity, 13);
            } else {
                enemy_set_action(entity, 0x20);
                enemy_set_state(entity, 9);
                entity->phase_timer = 0.0f;
                entity->active_139 = 1;
            }
        }
        break;
    }

    frame = (unsigned short)character_get_animation_frame(anim);
    if (frame >= 3 && (unsigned short)character_get_animation_frame(anim) < 8) {
        sh3_vu_origin(&movement);
        movement.v[2] = 1000.0f * frame_get_seconds();
        bhr_move_local((Animation *)anim, (Vector *)&movement);
    }
    bhr_update_collision_offset((Object_2e3080 *)entity, 0x1515);
    bhr_update_height((Entity *)entity);
    bhr_update_collision((Entity *)entity);
}

void bhr_action_fall_left(Entity *entity)
{
    extern void character_set_animation_speed(Animation *, int);
    extern int character_is_animation_finished(Animation *);
    extern int character_get_animation_frame(Animation *);
    Animation *anim = entity->character;
    Vector movement;
    float elapsed = 1000.0f * frame_get_seconds();

    switch (entity->action_step) {
    case 0:
        bhr_play_animation((char *)entity, 0x1515, 1);
        ++entity->action_step;
        /* Fall through. */
    case 1:
        anim->speed -= elapsed;
        if (anim->speed < 0.0f)
            anim->speed = 0.0f;
        character_set_animation_speed(anim, 0);
        ++entity->action_step;
        break;
    case 2:
    {
        int frame;
        anim->speed -= elapsed;
        if (anim->speed < 0.0f)
            anim->speed = 0.0f;
        frame = (unsigned short)character_get_animation_frame(anim);
        if (frame >= 3 && (unsigned short)character_get_animation_frame(anim) < 21) {
            sh3_vu_origin(&movement);
            movement.v[0] = -250.0f * frame_get_seconds();
            bhr_move_local((Animation *)anim, (Vector *)&movement);
        }
        if (character_is_animation_finished(anim)) {
            if (anim->health <= 0.0f && entity->form == 5) {
                enemy_set_action(entity, 0x2b);
                enemy_set_state(entity, 13);
            } else {
                enemy_set_action(entity, 0x1f);
                enemy_set_state(entity, 7);
                entity->phase_timer = 0.0f;
                entity->active_139 = 1;
            }
        }
        break;
    }
    }

    bhr_update_collision_offset((Object_2e3080 *)entity, 0x1515);
    bhr_update_height((Entity *)entity);
    bhr_update_collision((Entity *)entity);
}

void bhr_action_fall_right(Entity *entity)
{
    float range;
    extern void enemy_set_action(Entity *, int);
    extern void enemy_set_state(Entity *, int);
    Animation *anim = entity->character;
    Vector movement;
    float elapsed = 1000.0f * frame_get_seconds();

    switch (entity->action_step) {
    case 0:
        bhr_play_animation((char *)entity, 0x1516, 1);
        entity->soundPlayed = 0;
        ++entity->action_step;
        /* Fall through. */
    case 1:
        anim->speed -= elapsed;
        if (anim->speed < 0.0f)
            anim->speed = 0.0f;
        character_set_animation_speed(anim, 0);
        ++entity->action_step;
        break;
    case 2:
    {
        int frame;
        anim->speed -= elapsed;
        if (anim->speed < 0.0f)
            anim->speed = 0.0f;
        frame = (unsigned short)character_get_animation_frame(anim);
        if (frame >= 3 && (unsigned short)character_get_animation_frame(anim) < 21) {
            sh3_vu_origin(&movement);
            movement.v[0] = 150.0f * frame_get_seconds();
            bhr_move_local((Animation *)anim, (Vector *)&movement);
        }
        if ((unsigned short)character_get_animation_frame(anim) == 4 && entity->soundPlayed == 0) {
            sound_se_play_at(0x42d6, &anim->position, 0, 0, 1.0f, range = 10000.0f);
            ++entity->soundPlayed;
        }
        if (character_is_animation_finished(anim)) {
            if (anim->health <= 0.0f && entity->form == 5) {
                enemy_set_action(entity, 0x2b);
                enemy_set_state(entity, 13);
            } else {
                enemy_set_action(entity, 0x20);
                enemy_set_state(entity, 9);
                entity->phase_timer = 0.0f;
                entity->active_139 = 1;
            }
        }
        break;
    }
    }

    bhr_update_collision_offset((Object_2e3080 *)entity, 0x1516);
    bhr_update_height((Entity *)entity);
    bhr_update_collision((Entity *)entity);
}

void bhr_action_fall_heavy(Entity *entity)
{
    extern int character_is_animation_finished(Animation *);
    extern int character_get_animation_frame(Animation *);
    Animation *anim = entity->character;
    Vector movement;
    float elapsed = 1000.0f * frame_get_seconds();
    int frame;

    switch (entity->action_step) {
    case 0:
        bhr_play_animation((char *)entity, 0x1517, 1);
        ++entity->action_step;
        /* Fall through. */
    case 1:
        anim->speed -= elapsed;
        if (anim->speed < 0.0f)
            anim->speed = 0.0f;
        character_set_animation_speed(anim, -0x200);
        ++entity->action_step;
        break;
    case 2:
        anim->speed -= elapsed;
        if (anim->speed < 0.0f)
            anim->speed = 0.0f;
        if (character_is_animation_finished(anim)) {
            if (anim->health <= 0.0f && entity->form == 5) {
                enemy_set_action(entity, 0x2b);
                enemy_set_state(entity, 13);
            } else {
                enemy_set_action(entity, 0x20);
                enemy_set_state(entity, 9);
                entity->phase_timer = 0.0f;
                entity->active_139 = 1;
            }
        }
        break;
    }

    frame = (unsigned short)character_get_animation_frame(anim);
    if (frame >= 6 && (unsigned short)character_get_animation_frame(anim) < 12) {
        sh3_vu_origin(&movement);
        movement.v[2] = 250.0f * frame_get_seconds();
        bhr_move_local((Animation *)anim, (Vector *)&movement);
    }
    bhr_update_collision_offset((Object_2e3080 *)entity, 0x1517);
    bhr_update_height((Entity *)entity);
    bhr_update_collision((Entity *)entity);
}

void bhr_action_down_face_up(Controller *p)
{
    extern int sound_se_play_at(int,float *,int,int,float,float);
    extern void enemy_set_action(Controller *,int);
    extern void enemy_set_state(Controller *,int);
    Entity_2e8c80 *a=p->character;
    frame_get_seconds();
    switch(p->action_step){
    case 0:
        bhr_play_animation((char *)p,0x151c,1);
        enemy_set_flags(a,8);
        a->speed=0.0f;
        ++p->action_step;
        p->scale=1.0f;
        bhr_update_height((Entity *)p);
        bhr_update_collision((Entity *)p);
        break;
    case 1:
        character_set_animation_speed(a,0);
        if(p->form==5 || (!(a->health<=0.0f) && p->form!=5)){
            ++p->action_step;
        } else {
            effect_request_blood_pool(a->position,a,0);
            p->handle=sound_se_play_at(0x42a3,a->position,0,0,1.0f,10000.0f);
            p->action_step+=2;
        }
        bhr_update_height((Entity *)p);
        bhr_update_collision((Entity *)p);
        break;
    case 2:
        p->phase_timer+=frame_get_seconds();
        if(!(p->phase_timer<p->down_seconds)){
            enemy_set_action(p,0x25);
            enemy_set_state(p,11);
            p->phase_timer=0.0f;
            enemy_clear_flags(a,8);
        }
        bhr_update_height((Entity *)p);
        bhr_update_collision((Entity *)p);
        break;
    case 3:
        p->phase_timer+=frame_get_seconds();
        p->scale-=0.3f*frame_get_seconds();
        if(p->scale<0.1f) p->scale=0.1f;
        p->character->position[1]+=5.0f*frame_get_seconds();
        if(p->character->position[1]<25.0f) bhr_red_puffs_start(a->position,a->rotation[1]);
        if(!(p->phase_timer<p->down_seconds)){
            enemy_set_action(p,0x27);
            enemy_set_state(p,11);
            p->phase_timer=0.0f;
            enemy_clear_flags(a,8);
            sound_se_stop(0x42a3,p->handle);
        }
        character_set_scale_by_id(p->character->kind,p->character->id,1.0f,p->scale,1.0f);
        break;
    }
}

void bhr_action_down_face_down(Obj_2e8f60 *a0) {
    extern void enemy_set_flags(Ent_2e8f60 *, int);
    extern void effect_request_blood_pool(float *, Ent_2e8f60 *, int);
    extern void enemy_set_action(Obj_2e8f60 *, int);
    extern void enemy_set_state(Obj_2e8f60 *, int);
    extern void enemy_clear_flags(Ent_2e8f60 *, int);
    extern void character_set_scale_by_id(unsigned short, unsigned short, float, float, float);
    Ent_2e8f60 *ent = a0->character;
    frame_get_seconds();
    switch (a0->action_step) {
    case 0:
        bhr_play_animation((char *)a0, 0x151b, 1);
        enemy_set_flags(ent, 8);
        ent->speed = 0.0f;
        a0->fcc = 1.0f;
        bhr_update_height((Entity *)a0);
        bhr_update_collision((Entity *)a0);
        a0->action_step++;
        break;
    case 1:
        character_set_animation_speed(ent, 0);
        /* The original repeats the byte comparison after the float test. */
        if (a0->form == 5 || (!(ent->health <= 0.0f) && a0->form != 5)) {
            a0->action_step++;
        } else {
            effect_request_blood_pool(&ent->f20, ent, 0);
            a0->ff8 = sound_se_play_at(0x42a3, &ent->f20, 0, 0, 1.0f, 10000.0f);
            a0->action_step += 2;
        }
        bhr_update_height((Entity *)a0);
        bhr_update_collision((Entity *)a0);
        break;
    case 2:
        a0->phase_timer += frame_get_seconds();
        if (a0->phase_timer >= a0->down_seconds) {
            enemy_set_action(a0, 0x26);
            enemy_set_state(a0, 0xb);
            a0->phase_timer = 0.0f;
            enemy_clear_flags(ent, 8);
        }
        bhr_update_height((Entity *)a0);
        bhr_update_collision((Entity *)a0);
        break;
    case 3:
        a0->phase_timer += frame_get_seconds();
        a0->fcc -= 0.3f * frame_get_seconds();
        if (a0->fcc < 0.1f) {
            a0->fcc = 0.1f;
        }
        a0->character->f24 += 5.0f * frame_get_seconds();
        if (a0->character->f24 < 25.0f) {
            bhr_red_puffs_start(&ent->f20, ent->f34);
        }
        if (a0->phase_timer >= a0->down_seconds) {
            enemy_set_action(a0, 0x27);
            enemy_set_state(a0, 0xb);
            a0->phase_timer = 0.0f;
            enemy_clear_flags(ent, 8);
            sound_se_stop(0x42a3, a0->ff8);
        }
        character_set_scale_by_id(a0->character->kind, a0->character->id, 1.0f, a0->fcc, 1.0f);
        break;
    }
}

void bhr_action_get_up_face_up(Obj_2e9230 *a0) {
    extern int character_get_animation_frame(Ent_2e9230 *);
    extern int character_is_animation_finished(Ent_2e9230 *);
    extern void enemy_set_action(Obj_2e9230 *, int);
    extern void enemy_set_state(Obj_2e9230 *, int);
    extern void bhr_update_collision(Entity *);
    Ent_2e9230 *ent = a0->f04;
    float dec = 1000.0f * frame_get_seconds();
    switch (a0->f15c) {
    case 0:
        bhr_play_animation((char *)a0, 0x151a, 1);
        if (a0->f139 == 2) {
            sound_se_stop(0x42df, a0->ff4);
        }
        a0->f139 = 0;
        a0->f138 = 0;
        a0->f15c++;
    case 1:
        bhr_update_collision_offset((Object_2e3080 *)a0, 0x1519);
        ent->speed -= dec;
        if (ent->speed < 0.0f) {
            ent->speed = 0.0f;
        }
        if ((unsigned short)character_get_animation_frame(ent) == 0x23 && a0->f138 == 0) {
            sound_se_play_at(0x42d6, ent->position, 0, 0, 1.0f, 10000.0f);
            a0->f138++;
        }
        character_set_animation_speed(ent, a0->f112);
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 3);
            enemy_set_state(a0, 0);
            a0->f58 = 0;
            a0->f110 = 0;
            a0->f112 = 0;
            a0->f130 = 1;
            a0->f98 = 0;
            a0->fdc = 200.0f;
            a0->fd8 = 4.0f;
        }
        break;
    }
    bhr_update_height((Entity *)a0);
    bhr_update_collision((Entity *)a0);
}

void bhr_action_get_up_face_down(Obj_2e9230 *a0) {
    extern int character_get_animation_frame(Ent_2e9230 *);
    extern int character_is_animation_finished(Ent_2e9230 *);
    extern void enemy_set_action(Obj_2e9230 *, int);
    extern void enemy_set_state(Obj_2e9230 *, int);
    extern void bhr_update_collision(Entity *);
    Ent_2e9230 *ent = a0->f04;
    float dec = 1000.0f * frame_get_seconds();
    switch (a0->f15c) {
    case 0:
        bhr_play_animation((char *)a0, 0x1519, 1);
        if (a0->f139 == 2) {
            sound_se_stop(0x42df, a0->ff4);
        }
        a0->f139 = 0;
        a0->f138 = 0;
        a0->f15c++;
    case 1:
        bhr_update_collision_offset((Object_2e3080 *)a0, 0x151a);
        ent->speed -= dec;
        if (ent->speed < 0.0f) {
            ent->speed = 0.0f;
        }
        character_set_animation_speed(ent, a0->f112);
        if (((unsigned short)character_get_animation_frame(ent) == 0x10 && a0->f138 == 0) ||
            ((unsigned short)character_get_animation_frame(ent) == 0x22 && a0->f138 == 1)) {
            sound_se_play_at(0x42d6, ent->position, 0, 0, 1.0f, 10000.0f);
            a0->f138++;
        }
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 3);
            enemy_set_state(a0, 0);
            a0->f58 = 0;
            a0->f110 = 0;
            a0->f112 = 0;
            a0->f130 = 1;
            a0->f98 = 0;
            a0->fdc = 200.0f;
            a0->fd8 = 4.0f;
        }
        break;
    }
    bhr_update_height((Entity *)a0);
    bhr_update_collision((Entity *)a0);
}

void bhr_action_next_form(Entity *state)
{
    extern float math_vector_heading(const Vector *);
    extern void math_matrix_rotate_y(Matrix *, const Matrix *, float);
    extern void enemy_set_action(Entity *, int);
    extern void enemy_set_state(Entity *, int);
    extern void character_set_scale_by_id(unsigned, unsigned, float, float, float);
    Animation *actor = state->character;
    Vector relative, origin;
    Matrix rotation;
    float facing;

    if (state->active_139 == 2)
        sound_se_stop(0x42df, state->sound);
    state->active_139 = 0;
    camera_get_eye_position(&relative);

    origin.v[0] = 20000.0f;
    origin.v[1] = 0.0f;
    origin.v[2] = -100000.0f;
    origin.v[3] = 1.0f;
    sh3_vu_sub4(&relative, &relative, &origin);
    facing = math_vector_heading(&relative);
    sh3_vec_direction(&origin, &actor->position, &relative);
    facing = math_normalize_angle((3.14159274f + facing) - math_vector_heading(&relative));
    sh3_vu_identity4(&rotation);
    math_matrix_rotate_y(&rotation, &rotation, facing);
    sh3_vec_direction(&origin, &actor->position, &relative);
    sh3_vu_transform4(&relative, &rotation, &relative);
    sh3_offset4(&origin, &relative, &actor->position);

    enemy_set_action(state, 3);
    enemy_set_state(state, 0);
    bhr_update_collision_offset((Object_2e3080 *)state, -1);
    state->accumulated_damage = 0.0f;
    state->animation_110 = 0;
    state->activity = 0;
    state->active = 1;
    state->cooldown = 0.0f;
    state->recovery = 4.0f;
    state->character->position.v[1] = 0.0f;
    state->scale = 1.0f;
    character_set_scale_by_id(state->character->kind, state->character->id, 1.0f, state->scale, 1.0f);
    state->reach = 200.0f;
    state->stagger_damage = 0.0f;

    switch (state->form) {
    case 3:
        state->form = 1;
        model_set_visible_parts(state->character, 1, 0, 0, 0);
        state->delay_133 = 10;
        break;
    case 1:
        model_set_visible_parts(state->character, 2, 4, 0, 0);
        state->form = 2;
        state->stagger_threshold *= 2.0f;
        break;
    case 2:
        model_set_visible_parts(state->character, 5, 0, 0, 0);
        state->form = 5;
        state->delay_133 = 30;
        break;
    }
    bhr_init_health((Entity *)state);
}

/* SH3_RODATA 0x003c7a50 */
static inline void play_start(float gain, const Vector *position)
{
    sound_se_play_at(0x42d6, position, 0, 0, gain, 10000.0f);
}
void bhr_action_guard(Entity_2e9820 *entity)
{
    extern int character_is_animation_finished(Animation *);
    extern void enemy_set_state(Entity_2e9820 *, int);
    extern void enemy_set_action(Entity_2e9820 *, int);
    extern float enemy_get_distance_to_player(const Vector *);
    Vector difference, offset;
    float angle, gain;
    Animation *animation = entity->character;
    float delta = 3.2f * frame_get_seconds();

    switch (entity->action_step) {
    case 0:
        bhr_play_animation((char *)entity, 0x1509, 1);
        play_start(gain = 1.0f, &entity->character->position);
        entity->phase_timer = 0.8f;
        ++entity->action_step;
    case 1:
        character_set_animation_speed(animation, 0);
        ++entity->action_step;
    case 2:
        player_get_position(&entity->target_position);
        sh3_vec_direction(&animation->position, &entity->target_position, &difference);
        entity->angle = math_vector_heading(&difference);
        enemy_turn_toward_angle(&angle, animation->angle, entity->angle, delta);
        animation->angle = angle;
        if (!(entity->phase_timer < 0.0f))
            break;
        enemy_set_state(entity, 0);
        ++entity->action_step;
        switch (entity->form) {
        case 3:
            bhr_choose_attack_short_reach((Obj *)entity);
            break;
        case 2:
            bhr_choose_attack_long_reach((Obj *)entity);
            break;
        default:
            bhr_choose_attack_gun_form((Obj_2e5090 *)entity);
            break;
        }
        break;
    case 3:
        bhr_play_animation((char *)entity, 0x150b, 1);
        ++entity->action_step;
    case 4:
        character_set_animation_speed(animation, 0x200);
        ++entity->action_step;
    case 5:
        if (character_is_animation_finished(animation)) {
            enemy_set_action(entity, 3);
            entity->accumulated_damage = 0.0f;
            entity->field110 = 0;
            entity->field112 = 0;
            entity->field130 = 1;
            entity->field98 = 0;
            entity->fieldd8 = 4.0f;
        }
        break;
    }

    if (entity->threshold < 0.0f) {
        enemy_set_action(entity, 0x29);
        enemy_set_state(entity, 0);
    }
    if (!(entity->cooldown <= 0.0f) && enemy_get_distance_to_player(&animation->position) < 1000.0f) {
        sh3_vu_origin(&offset);
        offset.v[2] = -750.0f * frame_get_seconds();
        bhr_move_local((Animation *)animation, (Vector *)&offset);
        entity->cooldown -= frame_get_seconds();
    }
    entity->phase_timer -= frame_get_seconds();
    bhr_update_height((Entity *)entity);
    bhr_update_collision((Entity *)entity);
}

/* SH3_RODATA 0x003c7a70 */
void bhr_action_guard_break(Obj_2e9b10 *a0) {
    extern int character_is_animation_finished(void *);
    extern void enemy_set_action(Obj_2e9b10 *, int);
    extern void enemy_set_state(Obj_2e9b10 *, int);
    void *s = a0->f04;
    switch (a0->f15c) {
    case 0:
        bhr_play_animation((char *)a0, 0x150c, 1);
        a0->f15c++;
    case 1:
        character_set_animation_speed(s, 0x200);
        a0->f15c++;
        break;
    case 2:
        if (character_is_animation_finished(s) != 0) {
            a0->f15c++;
        }
        break;
    case 3:
        bhr_play_animation((char *)a0, 0x150b, 1);
        a0->f15c++;
    case 4:
        character_set_animation_speed(s, 0x100);
        a0->f15c++;
        break;
    case 5:
        if (character_is_animation_finished(s) != 0) {
            enemy_set_action(a0, 3);
            enemy_set_state(a0, 0);
            a0->f58 = 0;
            a0->f110 = 0;
            a0->f112 = 0;
            a0->f130 = 1;
            a0->f98 = 0;
            a0->fd8 = 4.0f;
        }
        break;
    }
    bhr_update_height((Entity *)a0);
    bhr_update_collision((Entity *)a0);
}

void bhr_action_sink_and_rise(struct Obj2E *a0) {
    extern void bhr_update_collision(Entity *);
    extern void enemy_set_action(struct Obj2E *, int);
    extern void enemy_set_state(struct Obj2E *, int);
    struct Sub2E *sub = a0->sub;
    switch (a0->f15c) {
    case 0:
        sub->f24 += 4000.0f * frame_get_seconds();
        if (sub->f24 > 1250.0f) {
            bhr_play_animation((char *)a0, 0x14fc, 1);
            a0->f15c++;
        }
        break;
    case 1:
        sub->f24 -= 4000.0f * frame_get_seconds();
        if (sub->f24 <= 0.0f) {
            sub->f24 = 0.0f;
            a0->f15c++;
        }
        bhr_update_collision((Entity *)a0);
        break;
    case 2:
        enemy_set_action(a0, 3);
        enemy_set_state(a0, 0);
        a0->f58 = 0;
        a0->f110 = 0;
        a0->f112 = 0;
        a0->f130 = 1;
        a0->f98 = 0;
        a0->fd8 = 4.0f;
        bhr_update_height((Entity *)a0);
        bhr_update_collision((Entity *)a0);
        break;
    }
}

void bhr_action_down_hit_face_up(Entity_2e9da0 *p)
{
    extern unsigned short character_get_animation_frame(void *);
    extern void enemy_set_action(Entity_2e9da0 *,int);
    extern void enemy_set_state(Entity_2e9da0 *,int);
    float *a=p->character;
    unsigned state=p->action_step;
    switch(state) {
    case 0:
        p->action_step=state+1;
    case 1:

        ++p->action_step;
        break;
    case 2:

        p->phase_timer+=frame_get_seconds();

        if(!(character_get_animation_frame(a)<2)){
            enemy_set_action(p,31);
            enemy_set_state(p,7);
        }
        break;
    }
    bhr_update_height((Entity *)p);
    bhr_update_collision((Entity *)p);
}

void bhr_action_down_hit_face_up_again(Entity_2e9da0 *p)
{
    extern unsigned short character_get_animation_frame(void *);
    extern void enemy_set_action(Entity_2e9da0 *,int);
    extern void enemy_set_state(Entity_2e9da0 *,int);
    float *a=p->character;
    unsigned state=p->action_step;
    switch(state) {
    case 0:
        p->action_step=state+1;
    case 1:
        character_set_animation_speed(a,0x400);
        ++p->action_step;
        break;
    case 2:
        character_set_animation_speed(a,0x400);
        p->phase_timer+=frame_get_seconds();

        if(!(character_get_animation_frame(a)<2)){
            enemy_set_action(p,31);
            enemy_set_state(p,7);
        }
        break;
    }
    bhr_update_height((Entity *)p);
    bhr_update_collision((Entity *)p);
}

void bhr_action_down_hit_face_down(Entity_2e9da0 *p)
{
    extern unsigned short character_get_animation_frame(void *);
    extern void enemy_set_action(Entity_2e9da0 *,int);
    extern void enemy_set_state(Entity_2e9da0 *,int);
    float *a=p->character;
    unsigned state=p->action_step;
    switch(state) {
    case 0:
        p->action_step=state+1;
    case 1:

        ++p->action_step;
        break;
    case 2:

        p->phase_timer+=frame_get_seconds();

        if(!(character_get_animation_frame(a)<2)){
            enemy_set_action(p,32);
            enemy_set_state(p,9);
        }
        break;
    }
    bhr_update_height((Entity *)p);
    bhr_update_collision((Entity *)p);
}

void bhr_action_down_hit_face_down_again(Entity_2e9da0 *p)
{
    extern unsigned short character_get_animation_frame(void *);
    extern void enemy_set_action(Entity_2e9da0 *,int);
    extern void enemy_set_state(Entity_2e9da0 *,int);
    float *a=p->character;
    unsigned state=p->action_step;
    switch(state) {
    case 0:
        p->action_step=state+1;
    case 1:
        character_set_animation_speed(a,0x400);
        ++p->action_step;
        break;
    case 2:

        p->phase_timer+=frame_get_seconds();
        character_set_animation_speed(a,0x400);
        if(!(character_get_animation_frame(a)<2)){
            enemy_set_action(p,32);
            enemy_set_state(p,9);
        }
        break;
    }
    bhr_update_height((Entity *)p);
    bhr_update_collision((Entity *)p);
}

void bhr_action_run_about(Entity *actor)
{
    extern void enemy_set_action(Entity *,int);
    Animation *motion;
    Vector difference,hit,start,end;
    float speedLimit,turn,accelerate,decelerate,yaw;

    bhr_update_alert((Entity *)actor);
    speedLimit=*(volatile float *)&actor->run_speed;
    motion=*(Animation *volatile *)&actor->character;
    turn=3.2f*frame_get_seconds();
    accelerate=1600.0f*frame_get_seconds();
    decelerate=1000.0f*frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        if (actor->current_animation!=0x14fe)
            bhr_play_animation((char *)actor,0x14fe,1);
        actor->phase_timer=0.0f;
        ++actor->action_step;
    case 1:
        if (!((motion->speed+=accelerate)<=speedLimit))
            motion->speed=speedLimit;
        sh3_copy_quad(&start,&motion->position);
        start.v[1]-=50.0f;
        if (!((actor->phase_timer+=frame_get_seconds())<5.0f)) {
            float side,angle,step,reach;
            if ((math_random_int()>>10)&1) {
                side=1.5707964f+motion->angle;
                if (!(side<=3.1415927f))
                    side-=6.2831855f;
            } else {
                side=motion->angle-1.5707964f;
                if (side<=-3.1415927f)
                    side+=6.2831855f;
            }
            math_heading_to_scaled_vector(&end,side,2000.0f);
            sh3_vu_add4(&end,&start,&end);
            if (enemy_find_detour_by_angle(&hit,motion,&start,&end,angle=0.31415927f,step=0.15707964f,reach=2000.0f)) {
                sh3_copy_quad(&end,&hit);
                enemy_offset_target_from_walls(&hit,motion,&start,&end,actor->body_radius);
                sh3_vec_direction(&start,&hit,&difference);
                actor->target_yaw=yaw=math_vector_heading(&difference);
                if (!enemy_turn_toward_angle(&yaw, motion->angle, yaw, turn))
                    actor->action_step=2;
                motion->angle=yaw;
            }
            actor->phase_timer=0.0f;
        } else {
            float near,far;
            math_heading_to_scaled_vector(&end,motion->angle,2000.0f);
            sh3_vu_add4(&end,&start,&end);
            switch (enemy_find_detour_along_wall(&hit,motion,&start,&end,near=500.0f,far=1500.0f)) {
            case 0:
                actor->phase_timer=0.0f;
                actor->target_yaw=math_wrap_angle(motion->angle+3.1415927f*(0.9f+0.2f*math_random_float()));
                enemy_turn_toward_angle(&yaw, motion->angle, actor->target_yaw, turn);
                motion->angle=yaw;
                actor->action_step=2;
                break;
            case 1:
                sh3_copy_quad(&actor->target_position,&hit);
                actor->target_position.v[1]=motion->position.v[1];
                actor->action_step=3;
                break;
            case 2:
                sh3_vec_direction(&start,&hit,&difference);
                actor->target_yaw=yaw=math_vector_heading(&difference);
                enemy_turn_toward_angle(&yaw, motion->angle, yaw, turn);
                motion->angle=yaw;
                break;
            }
        }
        break;
    case 2:
        if ((motion->speed-=decelerate)<turn)
            motion->speed=turn;
        if (enemy_turn_toward_angle(&yaw, motion->angle, actor->target_yaw, turn))
            actor->action_step=1;
        motion->angle=yaw;
        break;
    case 3:
        if (!((motion->speed+=accelerate)<=speedLimit))
            motion->speed=speedLimit;
        sh3_copy_quad(&start,&motion->position);
        start.v[1]-=50.0f;
        sh3_copy_quad(&end,&actor->target_position);
        end.v[1]-=50.0f;
        switch (enemy_find_detour_eight_way(&hit,motion,&start,&end,2000.0f*actor->sight_scale)) {
        case 0:
            actor->phase_timer=0.0f;
            actor->target_yaw=math_wrap_angle(motion->angle+3.1415927f*(0.9f+0.2f*math_random_float()));
            enemy_turn_toward_angle(&yaw, motion->angle, actor->target_yaw, turn);
            motion->angle=yaw;
            actor->action_step=2;
            break;
        case 1:
            sh3_vec_direction(&start,&hit,&difference);
            enemy_turn_toward_angle(&yaw, motion->angle, math_vector_heading(&difference), turn);
            motion->angle=yaw;
            break;
        case 2:
            sh3_vec_direction(&start,&hit,&difference);
            actor->target_yaw=math_vector_heading(&difference);
            enemy_turn_toward_angle(&yaw, motion->angle, actor->target_yaw, turn);
            motion->angle=yaw;
            if (sh3_distance3(motion->position.v,actor->target_position.v)<=500.0f)
                actor->action_step=1;
            break;
        }
        break;
    }
    bhr_set_walk_animation_speed((char *)motion,1800.0f);
    motion->move_angle=motion->angle;
    bhr_apply_velocity((Object_2ea7a0 *)actor);
    if ((actor->cooldown_fc-=frame_get_seconds())<=0.0f) {
        enemy_set_action(actor,3);
        bhr_set_alert((u8 *)actor);
        player_get_position(&actor->target_position);
        actor->delay=5.0f;
        actor->progress=0.0f;
        actor->recovery=4.0f;
    }
    bhr_update_height((Entity *)actor);
    bhr_update_collision((Entity *)actor);
}

void bhr_apply_velocity(Object_2ea7a0 *object)
{
    Actor_2ea7a0 *actor = object->character;
    float time = frame_get_seconds();
    float distance = actor->speed * time;
    actor->position[0] += distance * sinf(actor->move_angle);
    actor->position[2] += distance * cosf(actor->move_angle);
}

void bhr_play_animation(char *p,int id,int loop)
{
    void *result;
    Entry *entry;
    *(int *)(p+0x64)=id;
    entry=&enemy_animation_table[id-5000];
    result=character_get_animation_data(*(void **)(p+4));
    character_start_animation(*(void **)(p+4),0,loop?4:2,entry,result);
    *(int *)(p+0x60)=id;
}

void bhr_set_walk_animation_speed(char *p,float rate)
{
    float base=frame_get_seconds();
    float from=*(float *)(p+0x104)*base;
    float step=frame_get_seconds();
    int amount=(int)(2048.0f*(from/(rate*step)))-1024;
    if(amount<-1023) amount=-1023;
    character_set_animation_speed(p,(short)amount);
}

/* The object position and vector argument are aligned. */
void bhr_move_local(Animation *object, Vector *movement)
{
    Matrix rotation;
    sh3_vu_identity4(&rotation);
    math_matrix_rotate_y(&rotation, &rotation, object->angle);
    sh3_vu_transform4(movement, &rotation, movement);
    sh3_vu_add4(&object->position, &object->position, movement);
}

void bhr_request_blood_hit(State_2ea9d0 *state, Actor_2ea9d0 *actor, void *first, void *second, int third)
{
    if (!(state->amount <= 0.300000012f)) {
        effect_request_blood_hit(actor, first, second, third);
        state->amount = 0.0f;
    }
}

int bhr_check_stagger(State_2eaa30 *state)
{
    int accepted;
    if (state->accumulated_damage < state->damage_threshold) {
        accepted = 0;
        if (state->stagger_damage < state->stagger_threshold)
            goto done;
    }
    state->stagger_damage -= state->stagger_threshold;
    accepted = 1;
done:
    return accepted;
}

void bhr_action_die(Obj_2eaa80 *obj) {
    extern void enemy_set_flags(SubObj *, int);
    extern void effect_request_blood_pool(void *, SubObj *, int);
    extern int sound_se_play_at(int, void *, int, int, float, float);
    SubObj *sub = obj->sub;
    switch (obj->f15c) {
    case 0:
        enemy_set_flags(sub, 8);
        enemy_set_flags(sub, 4);
        sub->speed = 0.0f;
        sub->move_angle = 0.0f;
        effect_request_blood_pool(sub->f20, sub, 0);
        game_data_count_enemy_kill(0x215, obj->f118);
        sound_se_play_at(0x42db, sub->f20, 0, 0, 1.0f, 10000.0f);
        obj->f50 = 6.0f;
        obj->f15c++;
        /* fallthrough */
    case 1:
        obj->f50 -= frame_get_seconds();
        if (obj->f50 < 0.0f) {
            enemy_set_boss_defeated(4);
            obj->f15c++;
        }
        break;
    case 2:
        break;
    }
}

/* SH3_RODATA 0x003c7a90 */
int bhr_is_player_weapon_ranged(void)
{
    switch(battle_get_player_weapon()){
    case 0x0:
    case 0x4:
    case 0x5:
    case 0x6:
    case 0x7:
    case 0x8:
    case 0x9:
    case 0xd:
    case 0xe:
        return 0;
    case 0x1:
    case 0x2:
    case 0x3:
    case 0xa:
    case 0xb:
    case 0xc:
    case 0xf:
    case 0x10:
    case 0x11:
    case 0x12:
    default:
        return 1;
    }
}

/* The incoming vectors are 16-byte aligned. */
float bhr_trace_shot_line(Animation *object, const Vector *start, const Vector *end)
{
    Vector adjustedStart;
    Vector adjustedEnd;
    sh3_copy_quad(&adjustedStart, start);
    sh3_copy_quad(&adjustedEnd, end);
    adjustedStart.v[1] -= 600.0f;
    adjustedEnd.v[1] -= 600.0f;
    return enemy_get_trace_distance(object, &adjustedStart, &adjustedEnd);
}

void bhr_init_health(Entity *obj) {
    Animation *sub = obj->character;
    sub->max_health = 2000.0f;
    sub->health = 2000.0f;
    switch (obj->form) {
    case 3:
        sub->health *= 0.7f;
        break;
    case 1:
        sub->health *= 0.8f;
        break;
    case 2:
        sub->health *= 0.9f;
        break;
    case 5:
        break;
    }
    switch (game_data_get_action_level()) {
    case 0:
        sub->max_health *= 0.6f;
        sub->health = sub->max_health;
        break;
    case 1:
        sub->max_health *= 0.8f;
        sub->health = sub->max_health;
        break;
    case 2:
        break;
    default:
        sub->max_health *= 1.2f;
        sub->health = sub->max_health;
        break;
    }
}

int bhr_check_guard(Actor_2ead90 *actor)
{
    extern int character_get_animation_frame(Animation *);
    Animation *anim = actor->character;
    Vector delta;
    float offset;

    if (game_data_get_action_level() < 2)
        return 0;
    if (actor->state == 12)
        return 2;
    if (actor->distance < 20.0f || !(actor->timer <= 0.0f))
        return 0;

    switch (actor->mode) {
    case 2:
    case 3:
    case 13:
    case 17:
    case 40:
        player_get_position(&delta);
        sh3_vec_direction(&anim->position, &delta, &delta);
        offset = angle_difference(math_vector_heading(&delta), anim->angle);
        if (offset < 1.0471976f && offset > -1.0471976f)
            return 1;
        break;
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
        if ((unsigned short)character_get_animation_frame(anim) >= 2) {
            player_get_position(&delta);
            sh3_vec_direction(&anim->position, &delta, &delta);
            offset = angle_difference(math_vector_heading(&delta), anim->angle);
            if (!(offset < 1.0471976f) || offset <= -1.0471976f)
                break;
            return 1;
        }
        /* fall through */
    default:
        return 0;
    }

    return 0;
}

static inline int playCue_2eafe0(int id, float *position, float gain, float range)
{
    extern int sound_se_play_at(int, float *, int, int, float, float);
    return sound_se_play_at(id, position, 0, 0, gain, range);
}
void bhr_update_sounds(Obj_2eafe0 *a0) {
    extern unsigned short *character_get_animation_entry(Ent_2eafe0 *);
    extern int character_get_animation_frame(Ent_2eafe0 *);
    float gain, range;
    unsigned short *info = character_get_animation_entry(a0->f04);
    a0->ff0 += frame_get_seconds();
    if (a0->ff0 > 0.1f) {
        if (*info == 0x14fd) {
            if (((unsigned short)character_get_animation_frame(a0->f04) >= 6 &&
                 (unsigned short)character_get_animation_frame(a0->f04) <= 8) ||
                ((unsigned short)character_get_animation_frame(a0->f04) >= 0x14 &&
                 (unsigned short)character_get_animation_frame(a0->f04) < 0x17)) {
                playCue_2eafe0(0x42d6, a0->f04->position, gain = 1.0f, range = 10000.0f);
                a0->ff0 = 0.0f;
            }
        } else if (*info == 0x14fe) {
            if (((unsigned short)character_get_animation_frame(a0->f04) >= 7 &&
                 (unsigned short)character_get_animation_frame(a0->f04) <= 9) ||
                ((unsigned short)character_get_animation_frame(a0->f04) >= 0x14 &&
                 (unsigned short)character_get_animation_frame(a0->f04) < 0x17)) {
                playCue_2eafe0(0x42d6, a0->f04->position, gain = 1.0f, 10000.0f);
                a0->ff0 = 0.0f;
            }
        }
    }
    if (a0->f139 == 1) {
        a0->ff4 = playCue_2eafe0(0x42df, a0->f04->position, gain = 1.0f, 10000.0f);
        if (a0->ff4 != -1) {
            a0->f139 = 2;
        }
    }
}
