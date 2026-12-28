/* enemy/enemy_deb: 0x00266550 to 0x002704a0. The grouping is well supported. */

#include "character.h"
#include "hit.h"
#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-spatial-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-geometry-v1.h"
#include "ps2-helpers/vu-vector-v1.h"

typedef struct Actor2 Actor2;

typedef struct Skeleton Skeleton;
typedef struct S S;

typedef struct State State;

typedef struct Obj Obj;

typedef struct Entity Entity;

typedef struct Object2 Object2;

/* Object fields, handler signatures and settings provisional. */
#define FIELD(p, offset, type) (*(type *)((char *)(p) + (offset)))
#define F(p, offset) FIELD(p, offset, float)
#define H(p, offset) FIELD(p, offset, unsigned short)
typedef void (*Callback)(void *);
#define B(p, offset) FIELD(p, offset, unsigned char)
typedef struct { Callback update_callback; void *character; float fields[82]; } Object;
/* Actor fields and state labels are provisional. */

typedef struct Node Node;
struct Node {
    int reserved;
    Node *parent;
    unsigned char reserved8[8];
    Vector transform[4];
};
typedef struct {
    unsigned int first;
    unsigned int second;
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
typedef struct { int prefix[2]; int update_step; int reserved; unsigned short pose_variant; char more[0x18a]; float health; char pad[0x20]; unsigned status_flags; } Actor;
typedef void (*Fn)(void *);

struct Obj {
    char update_callback[4];
    Character *character;
    char reserved08[0x18];
    Vector destination;
    char reserved30[0x2c];
    float body_height;
    char reserved60[0xc];
    int pending;
    char reserved70[0x8];
    float sight_scale;
    char pad7C[12];
    float height_scale;
    char pad8C[76];
    float hearing_threshold_scale;
    char padDC[126];
    unsigned short action;
};
/* Object layout and callee declarations are provisional. */
struct Actor2 {
    int update_callback;
    Skeleton *character;
    char reserved08[8];
    Vector target_position;
    char reserved20[48];
    float phase_timer;
    float target_yaw;
    char reserved58[8];
    int current_animation;
    int requested_animation;
    float body_radius;
    char reserved6c[0x4];
    float alert_timer;
    char reserved74[0x4];
    float sight_scale;
    char reserved7c[16];
    float approachProgress;
    char reserved90[0x4];
    float life;
    float reserved98;
    float cooldown;
    float delay;
    float progress;
    char reserveda8[4];
    float searchDelay;
    char reservedb0[56];
    float remaining;
    char reservedec[68];
    unsigned char alert;
    char reserved131[43];
    unsigned short action_step;
    unsigned short alert_level;
};
/* Layout provisional. */
struct S {
    int update_callback;
    Skeleton *character;
    Vector target_position;
    char reserved20[0x30];
    float phase_timer;
    char target_yaw[0x4];
    float accumulated_damage;
    float body_height;
    int current_animation;
    int requested_animation;
    float body_radius;
    char reserved6c[0x4];
    int x;
    float horizontalRange;
    float sight_scale;
    float speed_limit;
    float rapid_limit;
    float attack_probability;
    float height_scale;
    float attack_delay;
    float attack_interval;
    float idle_time;
    char pad98[4];
    float delay;
    float timeout;
    float refresh;
    float desired_yaw;
    float path_speed;
    int path_result;
    float damage_threshold;
    char reservedb8[0x8];
    float scalar;
    float attack_cooldown;
    char reservedc8[0x4];
    unsigned int reset;
    char reservedd0[0x18];
    float transition;
    char reservedec[0x4];
    short track;
    short slope;
    char padf4[60];
    unsigned char settled;
    unsigned char turn;
    unsigned char attack_ready;
    unsigned char turning;
    char reserved134[0x2];
    unsigned char cue;
    unsigned char reserved;
    unsigned char ready;
    char to_phase[35];
    unsigned short action_step;
    unsigned short alert_level;
};
/* Layout provisional. */ struct S_267200 { char a[112]; int x; char b[234]; short state; };

struct Skeleton {
    char to_position[32];
    Vector position;
    char reserved30[0x4];
    float yaw;
    char to_root[72];
    Joint *first_joint;
    char reserved84[0x40];
    int type_variant;
    char reservedc8[60];
    float speed;
    char reserved108[0x8];
    float move_angle;
    char reserved114[0x88];
    float health;
};
/* The original and adjusted positions occupy aligned quadwords. */

typedef struct {
    Vector unknown[2];
    Vector position;
    float other;
    float angle;
} Motion;
typedef struct {
    int update_callback;
    Motion *character;
    char reserved[0x28];
    Vector body_offset;
    float state[11];
} Object_269460;
typedef struct {
    unsigned char command;
    unsigned char type;
    int mode;
    int flags;
    Vector position;
    Vector parameters;
} Request;
typedef struct {
    unsigned char pad0[6];
    unsigned short begin;
    unsigned short end;
} Animation;
struct State {
    char update_callback[4];
    void *character;
    char reserved08[0x28];
    float offset[3];
    unsigned char pad3c[44];
    float body_radius;
    char reserved6c[0xf0];
    unsigned short action_step;
};

typedef struct {
    char pad[0x20];
    Vector position;
} Target;
typedef struct {
    char update_callback[4];
    const Target *character;
    char pad8[0xd0];
    float hearing_threshold_scale;
} State_269b20;
/* Names, field roles, and callee declarations are provisional. */

struct Object2 {
    char update_callback[4];
    Character *character;
    char pad1[8];
    Vec4 target_position;
    char pad2[48];
    float phase_timer;
    char pad3[12];
    int current_animation;
    char pad4[20];
    float sight_scale;
    char pad5[24];
    float f94;
    char pad6[8];
    float fa0;
    char pad7[8];
    float fac;
    int fb0;
    char pad8[168];
    unsigned short action_step;
};

typedef struct {
    unsigned char update_callback[4];
    Character *character;
    unsigned char pad8[0x48];
    float phase_timer;
    unsigned char pad54[0x94];
    float speed;
    unsigned char padec[0x4a];
    unsigned char sound;
    unsigned char pad137[0x25];
    unsigned short action_step;
} State_26b8b0;

struct Obj26B {
    char update_callback[0x4];
    Character *character;
    char pad8[0x48];
    float phase_timer;
    char pad54[0x94];
    float fe8;
    char padec[0x70];
    unsigned short action_step;
};

typedef struct {
    int update_callback;
    Character *character;
    unsigned char reserved08[0x84];
    float savedHeight;
    float height;
    unsigned char reserved94[8];
    int recovery;
    unsigned char reserveda0[0x90];
    volatile unsigned char active;
    unsigned char reserved131[5];
    unsigned char eventCount;
    unsigned char reserved137[0x25];
    unsigned short action_step;
} Actor_26c010;
typedef struct Obj_26c2c0 {
    char update_callback[4];
    Character *character;
    char pad1[0xd4];
    int fdc;
    char pad2[0x50];
    unsigned char f130;
    char pad3[0x7];
    unsigned char f138;
    char pad4[0x23];
    unsigned short action_step;
} Obj_26c2c0;
struct Entity {
    int update_callback;
    float *character;
    char before[80];
    float accumulated_damage;
    char body_height[0x4];
    int current_animation;
    char reserved64[0x38];
    float mark;
    char reserveda0[0x14];
    float damage_threshold;
    char reservedb8[0x8];
    float flash;
    char beforeTurn[8];
    int turn;
    char reservedd0[0xc];
    int sound;
    char pad[16];
    short first;
    short second;
    char pad2[60];
    char event;
    char reserved131[0x5];
    unsigned char audio;
    unsigned char unused;
    unsigned char active;
    char beforeState[35];
    unsigned short action_step;
};
/* State layout and transition meanings provisional. Both final helpers use the same event argument. */

typedef struct {
    int update_callback;
    Character *character;
    char data[0xc0-8];
    float duration, reserved[2], timer;
    char work[0x15c-0xd0];
    unsigned short action_step;
} Event;

typedef struct Obj_26e2f0 {
    char update_callback[0x4];
    Character *character;
    char pad1[0xb8];
    float fc0;
    char pad2[0x8];
    float fcc;
    char pad3[0x8c];
    unsigned short action_step;
} Obj_26e2f0;
typedef struct {
    int update_callback;
    float *character;
    char beforeLimit[0xb8];
    float limit;
    char beforeTimer[8];
    float timer;
    char beforeSound[12];
    int sound;
    char beforeActive[0x58];
    unsigned char active;
    char beforeState[0x23];
    unsigned short action_step;
} Entity_26e8d0;
typedef struct Obj_26ef60 {
    char update_callback[4];
    Skeleton *character;
    char pad1[0x70];
    float sight_scale;
    char pad2[0x50];
    int fcc;
    char pad3[0x22];
    short ff2;
    char pad4[0x68];
    unsigned short action_step;
} Obj_26ef60;
typedef struct Ent_26f350 {
    char pad0[0x20];
    float position[4];
    char pad1[0xd4];
    float speed;
    char pad2[0x8];
    float move_angle;
} Ent_26f350;
typedef struct Obj_26f350 {
    char update_callback[4];
    Ent_26f350 *character;
    char pad1[0x80];
    float height_scale;
    char pad2[0x6c];
    unsigned short ff8;
    char pad3[0x3a];
    unsigned char f134;
    char pad4[0x1b];
    float f150;
    char pad5[0x8];
    unsigned short action_step;
} Obj_26f350;

typedef struct {
    int update_callback;
    Character *character;
    char pad08[0x18];
    Vector destination;
    char pad30[0x3c];
    float fall_speed;
    char pad70[0x82];
    volatile short track;
    char padf4[0x68];
    unsigned short action_step;
} Actor_26f680;
typedef struct { int words[3]; } Entry;
/* Layout and callee declarations are provisional. */
typedef struct Actor_2701d0 Actor_2701d0;
typedef struct { char reserved[0xc8]; float amount; } State_2701d0;
typedef struct {
    char fields[0x19c];
    float scale;
} Parameters;
typedef struct {
    int unknown;
    Parameters *parameters;
    char beforeValue[0x50];
    float value;
    char beforeLimit[0x58];
    float limit;
    char beforeElapsed[0x18];
    float elapsed, interval;
    char beforeState[0x82];
    unsigned short state;
} State_270230;

typedef struct Obj_2702b0 {
    char update_callback[4];
    Character *character;
    char pad1[0xd4];
    int fdc;
    char pad2[0x4];
    float fe4;
    char pad3[0x50];
    unsigned char f138;
} Obj_2702b0;
typedef struct {
    char reserved[0x20];
    float position[4];
} Body;
typedef struct {
    int update_callback;
    Body *character;
    char pad8[0x12f];
    unsigned char f137;
} Actor_2704a0;

extern float cosf(float angle);
extern float sinf(float angle);
extern int effect_count_clipped_points(const Matrix *, const Vector *, int);
extern int effect_get_clip_matrix(Matrix *);
extern int sound_se_play_at(int, const void *, int, int, float, float);
extern void sound_se_stop(int, int);
extern int inventory_has_light(void);
extern int map_get_room(void);
extern int map_is_player_lit(void);
extern int map_room_get_area_class(int);
extern int map_room_is_in_lit_check_list(int);
extern void player_get_position(void *);
extern void player_get_rotation(Vector *);
extern void game_data_count_enemy_kill(int, unsigned short);
extern unsigned char game_data_get_action_level(void);
extern unsigned char game_data_get_costume(void);
extern float frame_get_seconds(void);
extern float math_wrap_angle(float);
extern float math_vector_heading(const Vector *);
extern void math_heading_to_scaled_vector(Vector *, float, float);
extern void math_matrix_rotate_y(Matrix *, const Matrix *, float);
extern int math_random_int(void);
extern float math_random_float(void);
extern float angle_difference(float, float);
extern int collision_add_body(Request *, Request *, Motion *, void (*)(void), int);
extern void collision_ray_test(Hit *, void *, const Vector *, const Vector *, unsigned);
extern unsigned char collision_room_allows_body_offsets(void);
extern void character_set_scale_by_id(unsigned short, unsigned short, float, float, float);
extern void *character_get_animation_data(void *);
extern void character_set_update_callback(void *, void (*)(void *));
extern void character_start_animation(void *, int, int, const void *, void *);
extern void character_set_animation_speed(void *, int);
extern int character_is_animation_finished(void *);
extern unsigned short character_get_animation_frame(void *);
extern void character_set_animation_position(void *,int);
extern const Animation *character_get_animation_entry(void *);
extern void battle_clear_hit(void *);
extern void battle_attack_clear(void *, int);
extern int battle_queue_attack(void *, int, int, int);
extern int battle_is_player_attacking_downed(Character *);
extern void effect_request_blood_hit(Actor_2701d0 *, void *, void *, int);
extern void enemy_set_flags(void *, int);
extern void enemy_clear_flags(void *, int);
extern int enemy_turn_toward_angle(float *, float, float, float);
extern void enemy_save_previous_transform(Character *);
extern float enemy_get_distance_to_player(const Vector *);
extern float enemy_get_angle_to_player(Vector *);
extern int enemy_can_see_player_past_open_walls(Skeleton *, const void *, float, float, float);
extern int enemy_can_see_player_unobstructed(Skeleton *, const Vector *, float, float, float);
extern void enemy_set_state(void *, int);
extern void enemy_set_action(void *, int);
extern int enemy_offset_target_from_walls(Vector *, Skeleton *, const Vector *, const Vector *, float);
extern int enemy_find_detour_by_angle(Vector *, Skeleton *, const Vector *, const Vector *, float, float, float);
extern int enemy_find_detour_along_wall(Vector *, Skeleton *, const Vector *, const Vector *, float, float);
extern int enemy_find_detour_eight_way(Vector *, Skeleton *, const Vector *, const Vector *, float);
extern float enemy_get_sense_scale(Character *);
extern int enemy_notices_flashlight(Skeleton *, float);
extern void enemy_set_update_callback(void *, void (*)(void *));
extern int enemy_test_shared_flags(int);
extern void enemy_clear_shared_flag_6(void *);
extern float enemy_get_down_time(void *, float);
extern int enemy_get_heard_sound(Vector *, float *);
extern int enemy_find_nearest_bait(void *, Vector *, const Vector *, float, float, float, float);
extern int enemy_consume_bait(void *, float);
extern void deb_update_initial_animation(Actor *p);
extern int deb_is_room_lit(void);
extern void deb_update(Obj *o);
extern void deb_update_alert(Actor2 *object);
extern void deb_clear_alert(unsigned char * object0);
extern void deb_set_alert(S *p);
extern void deb_lower_alert(struct S_267200 *p);
extern void deb_handle_damage(Obj *);
static void deb_update_height(S *a0);
extern void deb_update_center_point(Character *pose, float height);
extern void deb_update_collision(Object_269460 *object);
extern void deb_update_collision_offset(State *state, int action);
extern void deb_body_collision_callback(void);
extern void deb_snap_to_ground(Obj *object);
extern int deb_is_player_near(const S *object);
extern int deb_is_on_screen(const Vector *center);
extern int deb_can_hear_noise(Vector *out, const State_269b20 *state);
extern void deb_apply_velocity(Object2 *object);
extern void deb_play_animation(char *p,int id,int loop);
extern void deb_match_animation_to_speed(char *p,float rate);
extern void deb_move_local(Skeleton *object, Vector *offset);
extern void deb_update_sound(Obj_2702b0 *a0);
extern void deb_play_costume_wake_sound(Actor_2704a0 *actor);
extern void effect_request_blood_pool(float *, Ent_26f350 *, int);
extern Entry enemy_animation_table[];
extern char deb_initial_animation_clip[];
extern char deb_first_pose_corpse_animation_clip[];
extern char deb_second_pose_corpse_animation_clip[];
extern const Vector deb_body_collision_offsets[4];
extern float deb_second_sleep_collision_offset[4];
extern float deb_first_sleep_collision_offset[4];
extern float deb_third_sleep_collision_offset[4];
extern const Vector deb_attack_source_axis;
extern Fn deb_action_handlers[];
extern float sqrtf(float);

void deb_init(Object *o)
{
    extern void enemy_set_state(void *, int);
    extern void deb_update(void *);
    extern void deb_update_initial_animation(void *);
    float variant = math_random_float();
    enemy_set_update_callback(o, deb_update);
    enemy_set_flags(o->character, 8);
    if (variant < 0.33f) {
        enemy_set_action(o, 37);
        enemy_set_state(o, 15);
        o->fields[24] = deb_first_sleep_collision_offset[3];
        o->fields[10] = deb_first_sleep_collision_offset[0];
        o->fields[11] = deb_first_sleep_collision_offset[1];
        o->fields[12] = deb_first_sleep_collision_offset[2];
        o->fields[13] = 1.0f;
    } else if (variant < 0.66f) {
        enemy_set_action(o, 38);
        enemy_set_state(o, 16);
        o->fields[24] = deb_second_sleep_collision_offset[3];
        o->fields[10] = deb_second_sleep_collision_offset[0];
        o->fields[11] = deb_second_sleep_collision_offset[1];
        o->fields[12] = deb_second_sleep_collision_offset[2];
        o->fields[13] = 1.0f;
    } else {
        enemy_set_action(o, 39);
        enemy_set_state(o, 17);
        o->fields[24] = deb_third_sleep_collision_offset[3];
        o->fields[10] = deb_third_sleep_collision_offset[0];
        o->fields[11] = deb_third_sleep_collision_offset[1];
        o->fields[12] = deb_third_sleep_collision_offset[2];
        o->fields[13] = 1.0f;
    }
    character_set_update_callback(o->character, deb_update_initial_animation);
    deb_clear_alert((unsigned char *)o);
    F(o->character, 0x104) = 0;
    F(o->character, 0x100) = 0;
    o->fields[21] = 1000.0f;
    o->fields[27] = 2.5f * o->fields[24];
    o->fields[32] = 1.0f;
    B(o, 0x130) = 0;
    o->fields[37] = 0;
    o->fields[33] = 0;
    B(o, 0x132) = 0;
    o->fields[47] = 0;
    o->fields[41] = 0;
    F(o->character, 0x19c) = F(o->character, 0x1a0) = 2500.0f - 400.0f * math_random_float();
    o->fields[43] = 180.0f - 60.0f * math_random_float();
    o->fields[20] = 0;
    o->fields[50] = 0;
    o->fields[48] = 1.0f;
    B(o, 0x134) = 0;
    o->fields[54] = 3.0f;
    o->fields[55] = 3.0f;
    B(o, 0x137) = 0;
    B(o, 0x138) = 0;
    switch (game_data_get_action_level()) {
    case 0:
        o->fields[29] = 200.0f + 100.0f * math_random_float() - 50.0f;
        o->fields[30] = 1200.0f + 200.0f * math_random_float() - 100.0f;
        o->fields[31] = 0.6f;
        B(o, 0x131) = 0;
        o->fields[34] = 3.0f;
        F(o->character, 0x1a0) *= 0.6f;
        F(o->character, 0x19c) = F(o->character, 0x1a0);
        o->fields[43] *= 0.6f;
        o->fields[44] = 0.5f;
        o->fields[45] = 0.5f;
        o->fields[51] = 14.0f;
        break;
    case 1:
        o->fields[29] = 200.0f + 100.0f * math_random_float() - 50.0f;
        o->fields[30] = 1200.0f + 200.0f * math_random_float() - 100.0f;
        o->fields[31] = 0.75f;
        B(o, 0x131) = 0;
        o->fields[34] = 2.5f;
        F(o->character, 0x1a0) *= 0.8f;
        F(o->character, 0x19c) = F(o->character, 0x1a0);
        o->fields[43] *= 0.8f;
        o->fields[44] = 0.8f;
        o->fields[45] = 4.0f;
        o->fields[51] = 19.0f;
        break;
    case 2:
        o->fields[29] = 200.0f + 100.0f * math_random_float() - 50.0f;
        o->fields[30] = 1200.0f + 200.0f * math_random_float() - 100.0f;
        o->fields[31] = 0.8f;
        B(o, 0x131) = 0;
        o->fields[34] = 1.7f;
        o->fields[44] = 1.0f;
        o->fields[45] = 8.0f;
        o->fields[51] = 24.0f;
        break;
    default:
        o->fields[29] = 350.0f + 100.0f * math_random_float() - 50.0f;
        o->fields[30] = 1200.0f + 200.0f * math_random_float() - 100.0f;
        o->fields[31] = 0.9f;
        B(o, 0x131) = 1;
        o->fields[34] = 1.2f;
        F(o->character, 0x1a0) *= 1.2f;
        F(o->character, 0x19c) = F(o->character, 0x1a0);
        o->fields[43] *= 1.2f;
        o->fields[44] = 3.0f;
        o->fields[45] = 15.0f;
        o->fields[51] = 29.0f;
        break;
    }
}

/* SH3_RODATA 0x003c5c70 */
/* The meanings of the action and node depth are inferred from their use. */
void deb_get_attack_source(Vector *out, Vector *direction, const Pose *pose, int action)
{
    Vector origin;
    Vector end;
    register Vector *endPointer;
    register const Vector *axisPointer;
    Vector delta;
    MatrixView world;
    MatrixView joint;
    Vector axis = deb_attack_source_axis;
    Node *node;
    int i;
    register int remaining;
    register Pair *output;
    register const volatile Pair *input;
    input = pose->world_matrix.pair;
    output = world.pair;
    remaining = 8;
    do {
        unsigned second;
        unsigned first = input->first;
        --remaining;
        second = input->second;
        output->first = first;
        ++input;
        output->second = second;
        ++output;
    } while (remaining > 0);

    {
    int depth;
    node = pose->first_joint;
    switch (action) {
    case 0x92:
    case 0x94:
    case 0x96:
    case 0x97:
    case 0x98:
        depth = 16;
        break;
    case 0x93:
    case 0x95:
    case 0x99:
        depth = 15;
        break;
    }
    for (i = 0; i < depth; ++i)
        node = node->parent;

    sh3_copy_matrix4(joint.row, node->transform);
    sh3_copy_quad(&origin, &node->transform[3]);
    joint.row[3].v[3] = 1.0f;
    joint.row[3].v[2] = 0.0f;
    joint.row[3].v[1] = 0.0f;
    joint.row[3].v[0] = 0.0f;

    sh3_vu_transform4(&origin, world.row, &origin);
    sh3_copy_quad(out, &origin);
    sh3_vu_transform4(endPointer = &end, joint.row, axisPointer = &axis);
    end.v[0] += node->transform[3].v[0];
    end.v[1] += node->transform[3].v[1];
    end.v[2] += node->transform[3].v[2];
    end.v[3] = node->transform[3].v[3];
    sh3_vu_transform4(endPointer, world.row, endPointer);
    sh3_vu_sub4(&delta, endPointer, &origin);
    sh3_vu_normalize3(direction, &delta);
    }
}

/* SH3_RODATA 0x003c5c90 */
void deb_update_initial_animation(Actor *p)
{
    const void *animation;
    switch(p->update_step){
    case 0:
        if(p->status_flags&0x2000){
            if(p->health<=0.0f){
                switch(p->pose_variant){
                case 0x140d:
                case 0x140e:
                case 0x140f:
                case 0x1411:
                case 0x1412:
                case 0x1414:
                case 0x1415:
                case 0x1418:
                case 0x141a:
                    animation=deb_first_pose_corpse_animation_clip;
                    character_start_animation(p,0,0,animation,character_get_animation_data(p));
                    character_set_animation_position(p,29);
                    break;
                case 0x1423:
                case 0x1410:
                case 0x1413:
                case 0x1416:
                case 0x1417:
                case 0x1419:
                case 0x141b:
                case 0x141c:
                case 0x141d:
                case 0x141e:
                case 0x141f:
                case 0x1420:
                case 0x1421:
                case 0x1422:
                default:
                    animation=deb_second_pose_corpse_animation_clip;
                    character_start_animation(p,0,0,animation,character_get_animation_data(p));
                    character_set_animation_position(p,29);
                    break;
                }
            } else {
                animation=deb_initial_animation_clip;
                character_start_animation(p,0,0,animation,character_get_animation_data(p));
            }
            ++p->update_step;
        }
        break;
    case 1:
        break;
    }
}

/* SH3_RODATA 0x003c5cf0 */
void deb_restore_dead(unsigned char *p)
{
    unsigned char *state=*(unsigned char **)(p+4);
    if (*(float *)(state+0x19c)<=0.0f) {
        switch(*(unsigned short *)(state+0x10)){
        case 0x140d:
        case 0x140e:
        case 0x140f:
        case 0x1411:
        case 0x1412:
        case 0x1414:
        case 0x1415:
        case 0x1418:
        case 0x141a:
            enemy_set_action(p,0x28);
            enemy_set_state(p,0xd);
            enemy_clear_flags(state,8);
            enemy_clear_flags(state,4);
            enemy_set_flags(state,2);
            break;
        case 0x1410:
        case 0x1413:
        case 0x1416:
        case 0x1417:
        case 0x1419:
        case 0x141b:
        case 0x141c:
        case 0x141d:
        case 0x141e:
        case 0x141f:
        case 0x1420:
        case 0x1421:
        case 0x1422:
        case 0x1423:
        default:
            enemy_set_action(p,0x29);
            enemy_set_state(p,0xd);
            enemy_clear_flags(state,8);
            enemy_clear_flags(state,4);
            enemy_set_flags(state,2);
            break;
        }
        *(float *)(p+0x88)=0.5f;
        *(short *)(p+0x15c)=3;
    }
}

/* Signature provisional. */ void deb_resume_none(void *unused1, int unused2) {  }

void deb_suspend_loop_sound(char *p)
{
    if((unsigned char)p[0x138]==2){
        sound_se_stop(0x4294,*(int *)(p+0xdc));
        p[0x138]=1;
    }
}

int deb_is_room_lit(void)
{
    int room = map_get_room();
    if (map_room_is_in_lit_check_list(room) && map_room_get_area_class(room) != 3) return 1;
    if (map_is_player_lit()) return 1;
    return 0;
}

void deb_update(Obj *o) {
    float v;

    v = enemy_get_sense_scale(o->character);
    o->sight_scale = v;
    o->hearing_threshold_scale = v;
    if (deb_is_room_lit() == 0) {
        if (inventory_has_light() != 0) {
            o->sight_scale *= 0.5f;
        } else {
            o->sight_scale *= 0.3f;
        }
    }
    enemy_save_previous_transform(o->character);
    deb_handle_damage(o);
    deb_snap_to_ground(o);
    character_set_scale_by_id(o->character->kind, o->character->id, 1.0f, o->height_scale, 1.0f);
    deb_action_handlers[o->action](o);
    deb_update_center_point((Character *)o->character, 0.8f * o->body_height);
    deb_update_sound((Obj_2702b0 *)o);
}

void deb_update_alert(Actor2 *object)
{
    if (object->alert_level == 2) {
        object->alert_timer += frame_get_seconds();
        if (!(object->alert_timer < 20.000000f))
            deb_lower_alert((struct S_267200 *)object);
    } else if (object->alert_level == 1) {
        object->alert_timer += frame_get_seconds();
        if (!(object->alert_timer < 20.000000f))
            deb_clear_alert((unsigned char *)object);
    }
}

/* Field types and callback signatures are inferred from register use. */

void deb_clear_alert(unsigned char * object0)
{
    *(short *)(object0 + 0x15e) = 0;
    *(int *)(object0 + 0x70) = 0;
}

 void deb_set_alert(S *p) { if (p->alert_level != 2) { p->alert_level = 1; p->x = 0; } }

 void deb_lower_alert(struct S_267200 *p) { p->state = 1; p->x = 0; }

 void deb_set_alert_hurt(struct S_267200 *p) { p->state = 2; p->x = 0; }

 void deb_clear_shared_flag_6(void *x) { enemy_clear_shared_flag_6(x); }

static void deb_update_height(S *a0) {
    Vec4 v;
    sh3_copy_quad(&v, &(*(Vec4 *)&a0->character->first_joint->next->next->next->next->next->next->next->next->world.row[3]));
    a0->body_height = 50.0f - v.y;
}

void deb_update_center_point(Character *pose, float height)
{
    sh3_copy_quad(pose->body_center.v, pose->position.v);
    pose->body_center.v[1] -= height;
}

void deb_update_collision(Object_269460 *object)
{
    Request from;
    Request to;
    Matrix rotation;
    Vector local;

    sh3_vu_identity4(&rotation);
    math_matrix_rotate_y(&rotation, &rotation, object->character->angle);

    to.command = from.command = 1;
    to.type = from.type = 3;
    to.mode = from.mode = 2;
    to.flags = from.flags = 0x1000;
    local.v[0] = object->body_offset.v[0];
    local.v[1] = object->body_offset.v[1];
    local.v[2] = object->body_offset.v[2];
    local.v[3] = 1.0f;

    sh3_vu_transform4(&local, &rotation, &local);
    sh3_vu_add4(&from.position, &local, &object->character->position);
    from.parameters.v[1] = from.position.v[1] - object->state[7];
    from.parameters.v[3] = object->state[10];
    sh3_copy_quad(&to.position, &from.position);
    sh3_transfer_quad(&from.parameters, &to.parameters);
    collision_add_body(&from, &to, object->character, deb_body_collision_callback, 0);
}

static inline float fraction_between(float frame, float lower, float upper)
{
    if (frame < lower)
        return 0.0f;
    if (!(frame < upper))
        return 1.0f;
    return (frame - lower) / upper;
}
void deb_update_collision_offset(State *state, int action)
{
    extern unsigned int character_get_animation_frame(void *);
    int start;
    int end;
    const Animation *animation;
    float frame;
    int duration;
    float fraction;
    const Vector *first;
    const Vector *last;
    Vector value;

    if (!collision_room_allows_body_offsets()) {
        state->offset[0] = deb_body_collision_offsets[0].v[0];
        state->offset[1] = deb_body_collision_offsets[0].v[1];
        state->offset[2] = deb_body_collision_offsets[0].v[2];
        state->body_radius = deb_body_collision_offsets[0].v[3];
        return;
    }

    switch (action) {
    case 0x1414:
    case 0x1416:
    case 0x1417:
        start = 0;
        end = 1;
        break;
    case 0x1415:
        start = 0;
        end = 2;
        break;
    case 0x1422:
        start = 0;
        end = 3;
        break;
    case 0x1423:
        start = 3;
        end = 2;
        break;
    case 0x1406:
        start = 3;
        end = 0;
        break;
    case 0x1408:
        start = 2;
        end = 0;
        break;
    case 0x140a:
        start = 1;
        end = 0;
        break;
    default:
        return;
    }
    animation = character_get_animation_entry(state->character);
    frame = character_get_animation_frame(state->character);
    duration = animation->end - animation->begin;
    fraction = fraction_between(frame, 0.0f, duration);
    sh3_vec_direction(&deb_body_collision_offsets[start], &deb_body_collision_offsets[end], &value);
    sh3_vu_scale4(&value, &value, fraction);
    sh3_vec_add(&value, &deb_body_collision_offsets[start], &value);
    state->offset[0] = value.v[0];
    state->offset[1] = value.v[1];
    state->offset[2] = value.v[2];
    state->body_radius = value.v[3];
}

void deb_body_collision_callback(void) {}

void deb_snap_to_ground(Obj *object)
{
    Vector below;
    Vector above;
    Vector delta;
    Hit contact;

    if (object->action != 0x2c) {
        sh3_copy_quad(&below, &object->character->position);
        sh3_copy_quad(&above, &object->character->position);
        below.v[1] -= 100.0f;
        above.v[1] += 5500.0f;
        collision_ray_test(&contact, 0, &below, &above, 0x108);
        if (1 != contact.kind) {
            sh3_vu_origin(&contact.point);
            sh3_vu_origin(&contact.normal);
            contact.normal.v[1] = -1.0f;
        } else if (!(contact.point.v[1] - object->character->position.v[1] <= 150.0f)) {
            deb_play_animation((char *)object, 0x1414, 1);
            character_set_animation_speed(object->character, 0x2000);
            object->pending = 0;
            sh3_vu_sub4(&delta, &object->character->position, &object->character->previous_position);
            sh3_vu_normalize3(&object->destination, &delta);
            enemy_set_action(object, 0x2c);
            enemy_set_state(object, 1);
            return;
        }
    }
    object->character->position.v[1] = contact.point.v[1];
    sh3_copy_quad(&object->character->ground_normal, &contact.normal);
    object->character->ground_height = contact.point.v[1];
}

int deb_is_player_near(const S *object)
{
    Vector delta;
    float radius;

    player_get_position(&delta);
    sh3_vu_sub4(&delta, &object->character->position, &delta);
    sh3_geo_square4(&delta, &delta);
    radius = sqrtf(delta.v[0] + delta.v[2]);
    if (radius < object->horizontalRange * object->sight_scale ||
        radius < 300.0f + object->body_radius) {
        if (delta.v[1] < 1000000.0f)
            return 1;
    }
    return 0;
}

/* The caller supplies an aligned center vector. */
int deb_is_on_screen(const Vector *center)
{
    Matrix matrix;
    Vector points[6];
    int i;

    for (i = 0; i < 6; ++i)
        sh3_copy_quad(&points[i], center);

    points[0].f.x += 500.0f;
    points[1].f.x -= 500.0f;
    points[2].f.z += 500.0f;
    points[3].f.z -= 500.0f;
    points[4].f.y -= 1000.0f;
    effect_get_clip_matrix(&matrix);
    return (effect_count_clipped_points(&matrix, points, 6) == 6) ^ 1;
}

/* The output and the temporary position are 16-byte aligned. */
int deb_can_hear_noise(Vector *out, const State_269b20 *state)
{
    Vector position;
    float amount;

    if (enemy_get_heard_sound(&position, &amount)) {
        const Vector *local = &position;
        float length = sh3_distance3(&state->character->position.f.x, &local->f.x);
        float scaled = 50000.0f * amount / length;
        if (!(scaled < 35.0f * state->hearing_threshold_scale)) {
            sh3_copy_quad(out, local);
            return 1;
        }
    }
    return 0;
}

 void deb_action_start(void *a) {
     enemy_set_action(a,0x1); }

void deb_action_idle(void *p) {
    enemy_set_action(p,2); deb_update_height((S *)p); deb_update_collision((Object_269460 *)p); }

static inline int probe(Vector *hit, Skeleton *motion, const Vector *start,
                        const Vector *end, float farRange, float nearRange)
{
    return enemy_find_detour_along_wall(hit, motion, start, end, nearRange, farRange);
}
static inline int sweep(float range, float arc, float step, Vector *hit,
                        Skeleton *motion, const Vector *start, const Vector *end)
{
    return enemy_find_detour_by_angle(hit, motion, start, end, arc, step, range);
}
void deb_action_wander(Actor2 *actor)
{
    extern int enemy_notices_flashlight(Skeleton *, float);
    Skeleton *motion;
    Vector difference, hit, start, end, searchHit;
    float yaw, maxTurn, minSpeed, searchTurn, accelerate, decelerate;
    float fieldOfView, farRange;
    unsigned int selectedId;

    deb_update_alert(actor);
    motion = actor->character;
    maxTurn = 2.5f * frame_get_seconds();
    minSpeed = 30.0f * frame_get_seconds();
    searchTurn = 2.0f * frame_get_seconds();
    accelerate = 500.0f * frame_get_seconds();
    decelerate = 1000.0f * frame_get_seconds();

    switch (actor->action_step) {
    case 0:
        if (actor->current_animation != 0x1404) {
            deb_play_animation((char *)actor, 0x1404, 1);
        }
        actor->phase_timer = 0.0f;
        ++actor->action_step;
        /* Fall through. */
    case 1:
        if (!((motion->speed += accelerate) <= 200.0f)) {
            motion->speed = 200.0f;
        }
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 150.0f;

        if (!((actor->phase_timer += frame_get_seconds()) < 5.0f)) {
            float side, range;
            if ((math_random_int() >> 10) & 1) {
                side = 1.5707964f + motion->yaw;
                if (!(side <= 3.1415927f)) {
                    side -= 6.2831855f;
                }
            } else {
                side = motion->yaw - 1.5707964f;
                if (side <= -3.1415927f) {
                    side += 6.2831855f;
                }
            }

            math_heading_to_scaled_vector(&end, side, 2500.0f);
            sh3_vec_add(&start, &end, &end);
            if (sweep(range = 2500.0f, 0.31415927f, 0.15707964f, &hit, motion, &start, &end)) {
                sh3_copy_quad(&end, &hit);
                enemy_offset_target_from_walls(&hit, motion, &start, &end, actor->body_radius);
                sh3_vec_direction(&start, &hit, &difference);
                actor->target_yaw = yaw = math_vector_heading(&difference);
                if (!enemy_turn_toward_angle(&yaw, motion->yaw, yaw, searchTurn)) {
                    actor->action_step = 2;
                }
                motion->yaw = yaw;
            }
            actor->phase_timer = 0.0f;
        } else {
            math_heading_to_scaled_vector(&end, motion->yaw, 2500.0f);
            sh3_vec_add(&start, &end, &end);
            switch (probe(&hit, motion, &start, &end, farRange = 1500.0f, 500.0f)) {
            case 0:
                actor->phase_timer = 0.0f;
                actor->target_yaw = math_wrap_angle(motion->yaw + 3.1415927f * (0.9f + 0.2f * math_random_float()));
                enemy_turn_toward_angle(&yaw, motion->yaw, actor->target_yaw, maxTurn);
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
                actor->target_yaw = yaw = math_vector_heading(&difference);
                enemy_turn_toward_angle(&yaw, motion->yaw, yaw, maxTurn);
                motion->yaw = yaw;
                break;
            }
        }
        break;
    case 2:
        if ((motion->speed -= decelerate) < minSpeed) {
            motion->speed = minSpeed;
        }
        if (enemy_turn_toward_angle(&yaw, motion->yaw, actor->target_yaw, searchTurn)) {
            actor->action_step = 1;
        }
        motion->yaw = yaw;
        break;
    case 3:
        if (!((motion->speed += accelerate) <= 200.0f)) {
            motion->speed = 200.0f;
        }
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 150.0f;
        sh3_copy_quad(&end, &actor->target_position);
        end.v[1] -= 150.0f;
        switch (enemy_find_detour_eight_way(&hit, motion, &start, &end, 2500.0f * actor->sight_scale)) {
        case 0:
            actor->phase_timer = 0.0f;
            actor->target_yaw = math_wrap_angle(motion->yaw + 3.1415927f * (0.9f + 0.2f * math_random_float()));
            enemy_turn_toward_angle(&yaw, motion->yaw, actor->target_yaw, maxTurn);
            motion->yaw = yaw;
            actor->action_step = 2;
            break;
        case 1:
            sh3_vec_direction(&start, &hit, &difference);
            enemy_turn_toward_angle(&yaw, motion->yaw, math_vector_heading(&difference), maxTurn);
            motion->yaw = yaw;
            break;
        case 2:
            sh3_vec_direction(&start, &hit, &difference);
            actor->target_yaw = math_vector_heading(&difference);
            enemy_turn_toward_angle(&yaw, motion->yaw, actor->target_yaw, maxTurn);
            motion->yaw = yaw;
            if (sh3_spatial_distance(actor->target_position.v, motion->position.v) <= 750.0f) {
                actor->action_step = 1;
            }
            break;
        }
        break;
    }

    deb_match_animation_to_speed((char *)motion, 600.0f);
    motion->move_angle = motion->yaw;
    deb_apply_velocity((Object2 *)actor);
    if ((actor->life -= frame_get_seconds()) < 0.0f)
        enemy_set_action(actor, 0x24);
    if (!(actor->searchDelay <= 0.0f))
        actor->searchDelay -= frame_get_seconds();
    if (actor->alert) {
        fieldOfView = 3.1384511f;
        if ((actor->cooldown -= frame_get_seconds()) <= 0.0f) {
            actor->alert = 0;
        }
    } else {
        fieldOfView = 0.7853982f;
    }

    if (deb_can_hear_noise((Vector *)&hit, (const State_269b20 *)actor)) {
        enemy_set_action(actor, 3);
        deb_set_alert((S *)actor);
        sh3_copy_quad(&actor->target_position, &hit);
        actor->delay = 5.0f;
        actor->progress = 0.0f;
    } else if (enemy_can_see_player_past_open_walls(motion, &motion->position, motion->yaw, fieldOfView, 3000.0f * actor->sight_scale) ||
               deb_is_player_near((const S *)actor) || enemy_notices_flashlight(motion, 2500.0f)) {
        enemy_set_action(actor, 3);
        deb_set_alert((S *)actor);
        player_get_position(&actor->target_position);
        actor->delay = 5.0f;
        actor->progress = 0.0f;
    }
    if (actor->searchDelay <= 0.0f &&
        enemy_find_nearest_bait(&selectedId, &searchHit, &motion->position, motion->yaw,
                     0.7853982f, 0.01f, 3000.0f / actor->sight_scale)) {
        enemy_set_action(actor, 6);
        deb_set_alert((S *)actor);
        sh3_copy_quad(&actor->target_position, &searchHit);
        actor->delay = 5.0f;
        actor->progress = 0.0f;
    }
    deb_update_height((S *)actor);
    deb_update_collision((Object_269460 *)actor);
}

static inline int attack_probe(Skeleton *motion, const Vector *position, float yaw,
                               float range, float angle)
{
    return enemy_can_see_player_unobstructed(motion, position, yaw, angle, range);
}
static inline int probe_route(Vector *hit, Skeleton *motion, const Vector *origin,
                              const Vector *end, float reach, float wide, float narrow)
{
    return enemy_find_detour_by_angle(hit, motion, origin, end, wide, narrow, reach);
}
void deb_action_pursue(S *actor)
{
    extern float math_vector_heading(const Vector *);
    extern int enemy_can_see_player_past_open_walls(Skeleton *, const Vector *, float, float, float);
    extern void enemy_set_action(S *, int);
    Skeleton *motion = actor->character;
    int rapid = 0;
    Vector delta, hit, origin, end, facing, backup;
    float limit, turn, increment, scale, adjusted, distance;
    float attack_range;

    if (!enemy_test_shared_flags(0x96)) {
        float angle, facing_distance;
        player_get_rotation(&facing);
        angle = math_wrap_angle(motion->yaw - facing.v[1]);
        if (angle < 0.7853982f && !(angle <= -0.7853982f) &&
            enemy_can_see_player_unobstructed(motion, &motion->position, motion->yaw,
                         0.7853982f, 3000.0f * actor->sight_scale))
            actor->attack_ready = 1;
        facing_distance = enemy_get_distance_to_player(&motion->position);
        if ((!(facing_distance < 2000.0f) && actor->current_animation == 0x1404) ||
            (facing_distance <= 2000.0f && !(facing_distance <= 700.0f) &&
             actor->attack_ready == 1 && actor->current_animation == 0x1404)) {
            actor->action_step = 0;
            rapid = 1;
        } else if (facing_distance <= 550.0f && actor->current_animation == 0x1424) {
            actor->action_step = 0;
            rapid = 0;
        } else if (actor->current_animation == 0x1424) {
            rapid = 1;
        }
    } else if (actor->current_animation == 0x1424) {
        rapid = 1;
    }
    if (rapid) {
        limit = actor->rapid_limit;
        increment = 1400.0f * frame_get_seconds();
    } else {
        limit = actor->speed_limit;
        increment = 700.0f * frame_get_seconds();
    }
    switch (game_data_get_action_level()) {
    case 0:
    case 1:
        limit *= 1.2f;
        break;
    case 2:
        limit *= 1.01f;
        break;
    default:
        limit *= 1.01f;
        break;
    }
    turn = 2.6f * frame_get_seconds();
    if (!deb_is_on_screen((Vector *)&motion->position)) {
        switch (game_data_get_action_level()) {
        case 0:
        case 1:
            limit *= 1.4f;
            break;
        case 2:
            limit *= 1.3f;
            break;
        default:
            limit *= 1.4f;
            break;
        }
    }
    motion->speed = limit;
    if (deb_can_hear_noise((Vector *)&hit, (State_269b20 *)actor)) {
        sh3_copy_quad(&actor->target_position, &hit);
        actor->timeout = 5.0f;
    } else if (enemy_can_see_player_past_open_walls(motion, &motion->position, motion->yaw,
                           0.7853982f, 3000.0f * actor->sight_scale) ||
               deb_is_player_near(actor) || enemy_notices_flashlight(motion, 3000.0f * actor->sight_scale)) {
        player_get_position(&actor->target_position);
        actor->timeout = 5.0f;
    }
    distance = sh3_fpu_distance_xz(motion->position.v, actor->target_position.v);
    if (!(distance <= 2000.0f))
        scale = 0.5f;
    else {
        float span = 1500.0f;
        float lower = 500.0f;
        if (distance < lower) {
            scale = 1.0f;
        } else {
            float fraction;
            distance -= lower;
            fraction = distance / span;
            scale = 0.5f + 0.5f * (1.0f - fraction);
        }
    }
    turn *= scale;

    switch (actor->action_step) {
    case 0:
        if (rapid) {
            if (actor->current_animation != 0x1424)
                deb_play_animation((char *)actor, 0x1424, 1);
        } else if (actor->current_animation != 0x1404) {
            deb_play_animation((char *)actor, 0x1404, 1);
        }
        ++actor->action_step;
        break;
    case 1:
        if (!((motion->speed += increment) <= limit))
            motion->speed = limit;
        if (actor->settled) {
            actor->settled = 0;
            actor->refresh = 0.0f;
        }
        sh3_copy_quad(&origin, &motion->position);
        origin.v[1] -= 150.0f;
        sh3_copy_quad(&end, &actor->target_position);
        end.v[1] -= 150.0f;
        if (actor->refresh <= 0.0f || actor->timeout == 5.0f) {
            actor->refresh = 1.5f;
            if (enemy_find_detour_eight_way(&hit, motion, &origin, &end, 1500.0f * actor->sight_scale)) {
                sh3_copy_quad(&backup, &hit);
                if (!probe_route(&hit, motion, &origin, &end, 1500.0f * actor->sight_scale,
                                 0.7853982f, 0.3926991f))
                    sh3_transfer_quad(&backup, &hit);
                sh3_vec_direction(&motion->position, &hit, &delta);
                actor->desired_yaw = math_vector_heading(&delta);
                enemy_turn_toward_angle(&adjusted, motion->yaw, actor->desired_yaw, turn);
                motion->yaw = adjusted;
            } else {
                enemy_set_action(actor, 2);
                actor->idle_time = 10.0f + 5.0f * math_random_float();
                actor->settled = 1;
                actor->delay = 2.0f;
            }
        }
        if ((!rapid && sh3_spatial_distance(actor->target_position.v, motion->position.v) <= 750.0f) ||
            (rapid == 1 && sh3_spatial_distance(actor->target_position.v, motion->position.v) <= 600.0f)) {
            actor->turning = 2;
            enemy_set_action(actor, 3);
            actor->action_step = 2;
        }
        actor->refresh -= frame_get_seconds();
        enemy_turn_toward_angle(&adjusted, motion->yaw, actor->desired_yaw, turn);
        motion->yaw = adjusted;
        break;
    case 2: {
        float angle;
        motion->speed = 0.0f;
        player_get_position(&actor->target_position);
        sh3_vec_direction(&motion->position, &actor->target_position, &delta);
        actor->desired_yaw = math_vector_heading(&delta);
        enemy_turn_toward_angle(&adjusted, motion->yaw, actor->desired_yaw, turn);
        angle = angle_difference(adjusted, motion->yaw);
        motion->yaw = adjusted;
        if ((!(angle <= 0.01f) || angle < -0.01f) && actor->turning != 1) {
            if (actor->current_animation != 0x1404)
                deb_play_animation((char *)actor, 0x1404, 1);
            actor->turning = 1;
        } else if (angle < 0.001f && !(angle <= -0.001f) && actor->turning) {
            if (actor->current_animation != 0x1403)
                deb_play_animation((char *)actor, 0x1403, 1);
            actor->turning = 0;
        }
        if (!(sh3_spatial_distance(actor->target_position.v, motion->position.v) <= 750.0f)) {
            enemy_set_action(actor, 2);
            actor->idle_time = 10.0f + 5.0f * math_random_float();
            deb_set_alert(actor);
            actor->settled = 1;
            actor->delay = 2.0f;
            actor->refresh = 0.0f;
        }
        break;
    }
    }
    if (!(actor->path_speed <= 0.0f))
        actor->path_speed -= frame_get_seconds();
    if ((actor->timeout -= frame_get_seconds()) <= 0.0f) {
        enemy_set_action(actor, 2);
        actor->idle_time = 10.0f + 5.0f * math_random_float();
        actor->settled = 1;
        actor->delay = 2.0f;
    }
    if (actor->action_step == 2) {
        motion->speed = 25.0f;
        deb_match_animation_to_speed((char *)motion, 100.0f);
        motion->speed = 0.0f;
    } else if (actor->requested_animation == 0x1404) {
        deb_match_animation_to_speed((char *)motion, 1000.0f);
    } else {
        deb_match_animation_to_speed((char *)motion, 1800.0f);
    }
    motion->move_angle = motion->yaw;
    deb_apply_velocity((Object2 *)actor);

    if (actor->attack_ready && actor->attack_cooldown <= 0.0f &&
        attack_probe(motion, &motion->position, motion->yaw, attack_range = 900.0f, 0.7853982f)) {
        enemy_set_action(actor, 10);
        actor->alert_level = 2;
        actor->attack_cooldown = 15.0f;
    } else if (enemy_can_see_player_unobstructed(motion, &motion->position,
                            math_wrap_angle(3.1415927f + motion->yaw), 0.98174775f, 812.5f) &&
               !enemy_test_shared_flags(0x96)) {
        enemy_set_action(actor, 11);
        actor->alert_level = 2;
    } else if (actor->attack_delay <= 0.0f && !enemy_test_shared_flags(0x96)) {
        if (!(math_random_float() <= actor->attack_probability)) {
            actor->attack_delay = actor->attack_interval;
        } else if (!enemy_test_shared_flags(8)) {
            if (enemy_can_see_player_unobstructed(motion, &motion->position, motion->yaw, 0.2617994f, 975.0f)) {
                if (enemy_get_distance_to_player(&actor->character->position) < 600.0f) {
                    enemy_set_action(actor, 9);
                    actor->alert_level = 2;
                } else {
                    enemy_set_action(actor, 8);
                    actor->alert_level = 2;
                }
            } else if (enemy_can_see_player_unobstructed(motion, &motion->position, motion->yaw, 0.7853982f, 650.0f)) {
                enemy_set_action(actor, 9);
                actor->alert_level = 2;
            }
        }
    }
    actor->attack_ready = 0;
    actor->attack_cooldown -= frame_get_seconds();
    if (!(actor->attack_delay <= 0.0f))
        actor->attack_delay -= frame_get_seconds();
    deb_update_height(actor);
    deb_update_collision((Object_269460 *)actor);
}

static inline int initial_path(float range, const float *radius, int *id, Vector *position,
                               float epsilon, const Vector *origin, float yaw, float cone)
{
    return enemy_find_nearest_bait(id, position, origin, yaw, cone, epsilon, range / *radius);
}
static inline int check_path(float range, const float *radius, float narrow, Vector *result,
                             Skeleton *motion, const Vector *start, const Vector *end, float broad)
{
    return enemy_find_detour_by_angle(result, motion, start, end, broad, narrow, range * *radius);
}
void deb_action_go_to_bait(S *actor)
{
    extern void enemy_set_state(S *, int);
    Skeleton *motion = actor->character;
    Vector direction, result, start, end, position, fallback;
    float speed_limit, adjusted, rotation_speed, increment;
    int path_result;
    float tick, epsilon, range, cone;
    speed_limit = actor->speed_limit;
    tick = frame_get_seconds();
    rotation_speed = 2.6f * tick;
    tick = frame_get_seconds();
    increment = 700.0f * tick;

    if (initial_path(range = 3000.0f, &actor->sight_scale, &path_result, &position, epsilon = 0.01f, &motion->position, motion->yaw, cone = 0.7853982f)) {
        sh3_copy_quad(&actor->target_position, &position);
        actor->timeout = 5.0f;
        actor->refresh = 0.0f;
        switch (actor->action_step) {
        case 0:
            if (actor->current_animation != 0x1404)
                deb_play_animation((char *)actor, 0x1404, 1);
            ++actor->action_step;
            goto update;
        case 1:
            if (!((motion->speed += increment) <= speed_limit))
                motion->speed = speed_limit;
            sh3_copy_quad(&start, &motion->position);
            start.v[1] -= 150.0f;
            sh3_copy_quad(&end, &actor->target_position);
            end.v[1] -= 150.0f;
            if (actor->refresh <= 0.0f || actor->timeout == 5.0f) {
                actor->refresh = 1.5f;
                if (enemy_find_detour_eight_way(&result, motion, &start, &end, 1500.0f * actor->sight_scale)) {
                    float wide, reach, narrow;
                    sh3_copy_quad(&fallback, &result);
                    if (!check_path(reach = 1500.0f, &actor->sight_scale, narrow = 0.3926991f,
                                    &result, motion, &start, &end, wide = 0.7853982f))
                        sh3_transfer_quad(&fallback, &result);
                    sh3_vec_direction(&motion->position, &result, &direction);
                    actor->desired_yaw = math_vector_heading(&direction);
                    enemy_turn_toward_angle(&adjusted, motion->yaw, actor->desired_yaw, rotation_speed);
                    motion->yaw = adjusted;
                } else {
                    enemy_set_action(actor, 2);
                    actor->settled = 1;
                    actor->delay = 2.0f;
                    actor->idle_time = 10.0f + 5.0f * math_random_float();
                }
            } else {
                actor->refresh -= frame_get_seconds();
                enemy_turn_toward_angle(&adjusted, motion->yaw, actor->desired_yaw, rotation_speed);
                motion->yaw = adjusted;
            }
            if (sh3_spatial_distance(actor->target_position.v, motion->position.v) <= 150.0f) {
                enemy_set_action(actor, 7);
                actor->path_result = path_result;
            }
            break;
        }
    } else {
        enemy_set_action(actor, 2);
        actor->idle_time = 10.0f + 5.0f * math_random_float();
    }

update:
    if ((actor->timeout -= frame_get_seconds()) <= 0.0f) {
        enemy_set_action(actor, 2);
        actor->idle_time = 10.0f + 5.0f * math_random_float();
    }
    if (deb_can_hear_noise((Vector *)&result, (const State_269b20 *)actor)) {
        enemy_set_action(actor, 3);
        sh3_copy_quad(&actor->target_position, &result);
        enemy_set_state(actor, 0);
        actor->timeout = 5.0f;
        actor->path_speed = 10.0f * actor->sight_scale;
    } else if (enemy_can_see_player_past_open_walls(motion, &motion->position, motion->yaw,
                           0.7853982f, 3000.0f * actor->sight_scale) ||
               deb_is_player_near(actor) || enemy_notices_flashlight(motion, 4000.0f)) {
        enemy_set_action(actor, 3);
        player_get_position(&actor->target_position);
        enemy_set_state(actor, 0);
        actor->timeout = 5.0f;
        actor->path_speed = 10.0f * actor->sight_scale;
    }
    deb_match_animation_to_speed((char *)motion, 600.0f);
    motion->move_angle = motion->yaw;
    deb_apply_velocity((Object2 *)actor);
    deb_update_height(actor);
    deb_update_collision((Object_269460 *)actor);
}

void deb_action_eat_bait(Object2 *a0) {
    extern void player_get_position(Vec4 *);
    extern int character_is_animation_finished(Character *);
    Character *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        ent->speed = 0.0f;
        if (a0->current_animation != 0x1403) {
            deb_play_animation((char *)a0, 0x1403, 1);
        }
        a0->phase_timer = 10.0f;
        a0->action_step++;
    case 1:
        character_set_animation_speed(ent, -0x200);
        a0->action_step++;
        break;
    case 2:
        if (deb_is_player_near((const S *)a0)) {
            deb_play_animation((char *)a0, 0x140b, 1);
            player_get_position(&a0->target_position);
            a0->action_step++;
        }
        a0->phase_timer -= frame_get_seconds();
        if (a0->phase_timer < 0.0f || !enemy_consume_bait((void *)a0->fb0, 0.0f)) {
            enemy_set_action(a0, 2);
            a0->f94 = 10.0f + 5.0f * math_random_float();
            a0->fa0 = 5.0f;
            a0->fac = 10.0f * a0->sight_scale;
        }
        break;
    case 3:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 3);
            a0->fa0 = 5.0f;
            a0->fac = 10.0f * a0->sight_scale;
        }
        break;
    }
    deb_apply_velocity(a0);
    deb_update_height((S *)a0);
    deb_update_collision((Object_269460 *)a0);
}

void deb_action_attack_long(State_26b8b0 *state)
{
    extern void sound_se_play_at(int, const float *, int, int, float, float);
    extern int character_get_animation_frame(Character *);
    extern int character_is_animation_finished(Character *);
    extern void deb_update_collision(Object_269460 *);
    Character *actor = state->character;
    float elapsed = 1000.0f * frame_get_seconds();

    switch (state->action_step) {
    case 0:
        deb_play_animation((char *)state, 0x1420, 1);
        battle_clear_hit(actor);
        sound_se_play_at(0x4293, actor->position.v, 0, 0, 1.0f, 10000.0f);
        state->sound = 0;
        ++state->action_step;
        /* fall through */
    case 1:
        character_set_animation_speed(actor, -512);
        actor->speed -= elapsed;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        ++state->action_step;
        break;
    case 2:
        {
            Vector impulse;
            actor->speed -= elapsed;
            if (actor->speed < 0.0f)
                actor->speed = 0.0f;
            battle_attack_clear(actor, 0);
            battle_attack_clear(actor, 1);
            battle_queue_attack(actor, 0, 146, 0);
            battle_queue_attack(actor, 0, 147, 1);
            if ((unsigned short)character_get_animation_frame(actor) >= 3 &&
                (unsigned short)character_get_animation_frame(actor) < 11) {
                sh3_vu_origin(&impulse);
                impulse.v[2] = 750.0f * frame_get_seconds();
                deb_move_local((Skeleton *)actor, &impulse);
            }
            if ((unsigned short)character_get_animation_frame(actor) >= 11 &&
                (unsigned short)character_get_animation_frame(actor) < 17) {
                sh3_vu_origin(&impulse);
                impulse.v[2] = 250.0f * frame_get_seconds();
                deb_move_local((Skeleton *)actor, &impulse);
            }
            if (((unsigned short)character_get_animation_frame(actor) == 9 && state->sound == 0) ||
                ((unsigned short)character_get_animation_frame(actor) == 21 && state->sound == 1)) {
                sound_se_play_at(0x4290, actor->position.v, 0, 0, 1.0f, 10000.0f);
                ++state->sound;
            }
            if (character_is_animation_finished(actor)) {
                state->speed = 2.0f;
                enemy_set_action(state, 5);
                state->phase_timer = 5.0f;
            }
        }
        break;
    }
    deb_update_height((S *)state);
    deb_update_collision((Object_269460 *)state);
}

void deb_action_attack_short(struct Obj26B *a0) {
    extern void deb_update_collision(Object_269460 *);
    Character *sub = a0->character;
    float dt = 1000.0f * frame_get_seconds();
    switch (a0->action_step) {
    case 0:
        deb_play_animation((char *)a0, 0x140c, 1);
        battle_clear_hit(sub);
        sound_se_play_at(0x4293, &(*(int *)&sub->position), 0, 0, 1.0f, 10000.0f);
        a0->action_step++;
        /* fallthrough */
    case 1:
        character_set_animation_speed(sub, -0x400);
        sub->speed -= dt;
        if (sub->speed < 0.0f) {
            sub->speed = 0.0f;
        }
        a0->action_step++;
        break;
    case 2:
        battle_attack_clear(sub, 0);
        battle_attack_clear(sub, 1);
        battle_queue_attack(sub, 0, 0x94, 0);
        battle_queue_attack(sub, 0, 0x95, 1);
        sub->speed -= dt;
        if (sub->speed < 0.0f) {
            sub->speed = 0.0f;
        }
        if (character_is_animation_finished(sub) != 0) {
            a0->fe8 = 2.0f;
            enemy_set_action(a0, 5);
            a0->phase_timer = 5.0f;
        }
        break;
    }
    deb_update_height((S *)a0);
    deb_update_collision((Object_269460 *)a0);
}

void deb_action_attack_from_behind(S *actor)
{
    extern int enemy_turn_toward_angle(float *, float, float, float);
    extern unsigned short character_get_animation_frame(Skeleton *);
    extern int character_is_animation_finished(Skeleton *);
    extern void enemy_set_state(S *, int);
    Skeleton *skeleton = actor->character;
    float elapsed = 1000.0f * frame_get_seconds();

    switch (actor->action_step) {
    case 0:
        deb_play_animation((char *)actor, 0x140b, 1);
        battle_clear_hit(skeleton);
        sound_se_play_at(0x4293, &skeleton->position, 0, 0, 1.0f, 10000.0f);
        actor->cue = 0;
        ++actor->action_step;
    case 1:
        character_set_animation_speed(skeleton, -0x200);
        enemy_set_state(actor, 0x12);
        skeleton->speed -= elapsed;
        if (skeleton->speed < 0)
            skeleton->speed = 0;
        ++actor->action_step;
        break;
    case 2:
        skeleton->speed -= elapsed;
        if (skeleton->speed < 0)
            skeleton->speed = 0;
        if (actor->turn) {
            float heading;
            float target = enemy_get_angle_to_player(&skeleton->position);
            enemy_turn_toward_angle(&heading, skeleton->yaw, target, 2.6f * frame_get_seconds());
            skeleton->yaw = heading;
        }
        battle_attack_clear(skeleton, 0);
        battle_queue_attack(skeleton, 0, 0x96, 0);
        if (character_get_animation_frame(skeleton) > 0 && character_get_animation_frame(skeleton) < 21) {
            Vector motion;
            sh3_vu_origin(&motion);
            motion.v[2] = 1000.0f * frame_get_seconds();
            deb_move_local((Skeleton *)skeleton, (Vector *)&motion);
        }
        if ((character_get_animation_frame(skeleton) == 4 && actor->cue == 0) ||
            (character_get_animation_frame(skeleton) == 13 && actor->cue == 1) ||
            (character_get_animation_frame(skeleton) == 19 && actor->cue == 2)) {
            sound_se_play_at(0x4290, &skeleton->position, 0, 0, 1.0f, 10000.0f);
            ++actor->cue;
        }
        if (character_is_animation_finished(skeleton)) {
            actor->transition = 2.0f;
            enemy_set_action(actor, 5);
            enemy_set_state(actor, 0);
            actor->phase_timer = 5.0f;
        }
        break;
    }
    deb_update_height(actor);
    deb_update_collision((Object_269460 *)actor);
}

static inline void startSound(float distance, int id, const Vector *position)
{
    sound_se_play_at(id, position, 0, 0, 1.0f, distance);
}
static inline float limitTurn(float delta, float step, float target, const Character *motion)
{
    if (delta < -step || delta > step)
        return motion->rotation.v[1] - step;
    return target;
}
void deb_action_attack_turning(Actor_26c010 *actor)
{
    extern int character_is_animation_finished(Character *);
    extern int character_get_animation_frame(Character *);
    extern void enemy_set_state(Actor_26c010 *, int);
    Character *motion = actor->character;
    float elapsed = 1000.0f * frame_get_seconds();
    float turnStep = 3.0f * (2.6f * frame_get_seconds());
    float distance;

    switch (actor->action_step) {
    case 0:
        deb_play_animation((char *)actor, 0x141f, 1);
        battle_clear_hit(motion);
        startSound(distance = 10000.0f, 0x4293, &motion->position);
        actor->eventCount = 0;
        ++actor->action_step;
    case 1:
        character_set_animation_speed(motion, -0x200);
        if ((motion->speed -= elapsed) < 0.0f)
            motion->speed = 0.0f;
        ++actor->action_step;
        break;
    case 2:
        if ((motion->speed -= elapsed) < 0.0f)
            motion->speed = 0.0f;
        if ((unsigned short)character_get_animation_frame(motion) >= 11 &&
            (unsigned short)character_get_animation_frame(motion) < 18) {
            Vector player, difference;
            float heading, delta;
            battle_attack_clear(motion, 0);
            battle_queue_attack(motion, 0, 0x97, 0);
            player_get_position(&player);
            sh3_vec_direction(&motion->position, &player, &difference);
            heading = math_vector_heading(&difference);
            delta = math_wrap_angle(heading - motion->rotation.v[1]);
            motion->rotation.v[1] = math_wrap_angle(limitTurn(delta, turnStep, heading, motion));
        }
        if ((unsigned short)character_get_animation_frame(motion) == 15 && actor->eventCount == 0) {
            startSound(10000.0f, 0x4290, &motion->position);
            ++actor->eventCount;
        }
        if (character_is_animation_finished(motion)) {
            enemy_set_action(actor, 3);
            enemy_set_state(actor, 0);
            actor->active = 1;
            actor->savedHeight = actor->height;
            actor->active = 1;
            actor->recovery = 0;
        }
        break;
    }
    deb_update_height((S *)actor);
    deb_update_collision((Object_269460 *)actor);
}

void deb_action_attack_while_down(Obj_26c2c0 *a0) {
    extern void sound_se_play_at(int, float *, float, float, int, int);
    Character *ent = a0->character;
    float dec = 1000.0f * frame_get_seconds();
    switch (a0->action_step) {
    case 0:
        deb_play_animation((char *)a0, 0x1421, 1);
        battle_clear_hit(ent);
        sound_se_play_at(0x4293, ent->position.v, 1.0f, 10000.0f, 0, 0);
        if (a0->f138 == 2) {
            sound_se_stop(0x4294, a0->fdc);
        }
        a0->f138 = 0;
        a0->action_step++;
    case 1:
        character_set_animation_speed(ent, -0x400);
        ent->speed -= dec;
        if (ent->speed < 0.0f) {
            ent->speed = 0.0f;
        }
        a0->action_step++;
        break;
    case 2:
        battle_queue_attack(ent, 0, 0x98, 0);
        battle_queue_attack(ent, 0, 0x99, 1);
        deb_update_collision_offset((State *)a0, 0x1421);
        ent->speed -= dec;
        if (ent->speed < 0.0f) {
            ent->speed = 0.0f;
        }
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 3);
            enemy_set_state(a0, 0);
            a0->f130 = 1;
        }
        break;
    }
    deb_update_height((S *)a0);
    deb_update_collision((Object_269460 *)a0);
}

void deb_action_flinch_front(Entity *p)
{
    float *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step){
    case 0:
        deb_play_animation((char *)p,0x140d,1);
        a[0x104/4]=0.0f;
        ++p->action_step;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(!(character_get_animation_frame(a)<7)) ++p->action_step;
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,p->first);
        if(character_is_animation_finished(a)){
            p->event=1;
            enemy_set_action(p,3);
            enemy_set_state(p,0);
            p->first=0;
        }
        if(a[0x19c/4]<=0.0f || !(p->accumulated_damage<p->damage_threshold)){
            enemy_set_action(p,0x16);
            enemy_set_state(p,6);
            p->second=(short)0xfb00;
        }
        break;
    }
    deb_update_height((S *)p);
    deb_update_collision((Object_269460 *)p);
}

void deb_action_flinch_back(Entity *p)
{
    float *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step){
    case 0:
        deb_play_animation((char *)p,0x140e,1);
        a[0x104/4]=0.0f;
        ++p->action_step;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(!(character_get_animation_frame(a)<7)) ++p->action_step;
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,p->first);
        if(character_is_animation_finished(a)){
            p->event=1;
            enemy_set_action(p,3);
            enemy_set_state(p,0);
            p->first=0;
        }
        if(a[0x19c/4]<=0.0f || !(p->accumulated_damage<p->damage_threshold)){
            enemy_set_action(p,0x16);
            enemy_set_state(p,6);
            p->second=(short)0xfb00;
        }
        break;
    }
    deb_update_height((S *)p);
    deb_update_collision((Object_269460 *)p);
}

void deb_action_flinch_rapid_front(Entity *p)
{
    float *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step){
    case 0:
        deb_play_animation((char *)p,0x140d,0);
        a[0x104/4]=0.0f;
        ++p->action_step;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,0x400);
        ++p->action_step;
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,0x400);
        if(character_is_animation_finished(a)){
            p->event=1;
            enemy_set_action(p,3);
            enemy_set_state(p,0);
            p->first=0;
        }
        if(a[0x19c/4]<=0.0f || !(p->accumulated_damage<p->damage_threshold)){
            enemy_set_action(p,0x16);
            enemy_set_state(p,6);
            p->second=(short)0xfb00;
        }
        break;
    }
    deb_update_height((S *)p);
    deb_update_collision((Object_269460 *)p);
}

void deb_action_flinch_rapid_back(Entity *p)
{
    float *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step){
    case 0:
        deb_play_animation((char *)p,0x140e,0);
        a[0x104/4]=0.0f;
        ++p->action_step;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,0x400);
        ++p->action_step;
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,0x400);
        if(character_is_animation_finished(a)){
            p->event=1;
            enemy_set_action(p,3);
            enemy_set_state(p,0);
            p->first=0;
        }
        if(a[0x19c/4]<=0.0f || !(p->accumulated_damage<p->damage_threshold)){
            enemy_set_action(p,0x16);
            enemy_set_state(p,6);
            p->second=(short)0xfb00;
        }
        break;
    }
    deb_update_height((S *)p);
    deb_update_collision((Object_269460 *)p);
}

void deb_action_flinch_shotgun_front(S *actor)
{
    extern void enemy_set_action(S *, int);
    extern int character_get_animation_frame(Skeleton *);
    Skeleton *motion = actor->character;
    float elapsed = 1000.0f * frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        motion->speed = 0.0f;
        if (motion->health <= 0.0f || !(actor->accumulated_damage < actor->damage_threshold)) {
            enemy_set_action(actor, 23);
            enemy_set_state(actor, 6);
            actor->slope = -0x500;
            break;
        }
        deb_play_animation((char *)actor, 0x140f, 1);
        actor->cue = 0;
        ++actor->action_step;
    case 1:
        character_set_animation_speed(motion, -0x400);
        if ((motion->speed -= elapsed) < 0.0f)
            motion->speed = 0.0f;
        ++actor->action_step;
        break;
    case 2:
        if ((motion->speed -= elapsed) < 0.0f)
            motion->speed = 0.0f;
        if ((unsigned short)character_get_animation_frame(motion) >= 3 &&
            (unsigned short)character_get_animation_frame(motion) < 11) {
            Vector step;
            sh3_vu_origin(&step);
            step.v[2] = -(375.0f * frame_get_seconds());
            deb_move_local(motion, &step);
        }
        if (((unsigned short)character_get_animation_frame(motion) == 5 && actor->cue == 0) ||
            ((unsigned short)character_get_animation_frame(motion) == 7 && actor->cue == 1) ||
            ((unsigned short)character_get_animation_frame(motion) == 11 && actor->cue == 2)) {
            sound_se_play_at(0x4290, &motion->position, 0, 0, 1.0f, 10000.0f);
            ++actor->cue;
        }
        if (character_is_animation_finished(motion)) {
            enemy_set_action(actor, 3);
            enemy_set_state(actor, 0);
            actor->slope = -0x500;
        }
        break;
    }
    deb_update_height(actor);
    deb_update_collision((Object_269460 *)actor);
}

static inline void play_step(float range, float gain, const Skeleton *motion)
{
    sound_se_play_at(0x4290, &motion->position, 0, 0, gain, range);
}
void deb_action_flinch_shotgun_back(S *actor)
{
    extern int character_get_animation_frame(Skeleton *);
    extern void deb_update_collision(Object_269460 *);
    Skeleton *motion = actor->character;
    float decrement = 1000.0f * frame_get_seconds();

    switch (actor->action_step) {
    case 0:
        motion->speed = 0.0f;
        if (motion->health <= 0.0f || !(actor->accumulated_damage < actor->damage_threshold)) {
            enemy_set_action(actor, 24);
            enemy_set_state(actor, 6);
            actor->slope = -0x500;
            break;
        }
        deb_play_animation((char *)actor, 0x1410, 1);
        actor->cue = 0;
        ++actor->action_step;
    case 1:
        character_set_animation_speed(motion, -0x400);
        motion->speed -= decrement;
        if (motion->speed < 0.0f)
            motion->speed = 0.0f;
        ++actor->action_step;
        break;
    case 2: {
        float range;
        if ((unsigned short)character_get_animation_frame(motion) >= 2 &&
            (unsigned short)character_get_animation_frame(motion) < 8) {
            Vector movement;
            sh3_vu_origin(&movement);
            movement.v[2] = 375.0f * frame_get_seconds();
            deb_move_local(motion, &movement);
        }
        if (((unsigned short)character_get_animation_frame(motion) == 2 && actor->cue == 0) ||
            ((unsigned short)character_get_animation_frame(motion) == 4 && actor->cue == 1) ||
            ((unsigned short)character_get_animation_frame(motion) == 6 && actor->cue == 2) ||
            ((unsigned short)character_get_animation_frame(motion) == 8 && actor->cue == 3)) {
            play_step(range = 10000.0f, 1.0f, motion);
            ++actor->cue;
        }
        if (character_is_animation_finished(motion)) {
            actor->settled = 1;
            enemy_set_action(actor, 3);
            enemy_set_state(actor, 0);
        }
        break;
    }
    }

    deb_update_height(actor);
    deb_update_collision((Object_269460 *)actor);
}

void deb_action_flinch_side_minus(S *actor)
{
    extern int character_get_animation_frame(Skeleton *);
    Skeleton *motion = actor->character;
    float decrement = 1000.0f * frame_get_seconds();

    switch (actor->action_step) {
    case 0:
        motion->speed = 0.0f;
        deb_play_animation((char *)actor, 0x1411, 1);
        ++actor->action_step;
    case 1:
        motion->speed -= decrement;
        if (motion->speed < 0.0f)
            motion->speed = 0.0f;
        if ((unsigned short)character_get_animation_frame(motion) >= 4)
            ++actor->action_step;
        break;
    case 2:
        motion->speed -= decrement;
        if (motion->speed < 0.0f)
            motion->speed = 0.0f;
        character_set_animation_speed(motion, actor->track);
        if (character_is_animation_finished(motion) != 0) {
            actor->settled = 1;
            enemy_set_action(actor, 3);
            enemy_set_state(actor, 0);
            actor->track = 0;
        }
        if (motion->health <= 0.0f || !(actor->accumulated_damage < actor->damage_threshold)) {
            enemy_set_action(actor, 22);
            enemy_set_state(actor, 6);
            actor->slope = -0x600;
        }
        break;
    }

    if ((unsigned short)character_get_animation_frame(motion) < 5) {
        Vector movement;
        sh3_vu_origin(&movement);
        movement.v[2] = -150.0f * frame_get_seconds();
        deb_move_local(motion, &movement);
    }
    deb_update_height(actor);
    deb_update_collision((Object_269460 *)actor);
}

void deb_action_flinch_side_plus(S *actor)
{
    extern int character_get_animation_frame(Skeleton *);
    Skeleton *motion = actor->character;
    float decrement = 1000.0f * frame_get_seconds();

    switch (actor->action_step) {
    case 0:
        motion->speed = 0.0f;
        deb_play_animation((char *)actor, 0x1412, 1);
        ++actor->action_step;
    case 1:
        motion->speed -= decrement;
        if (motion->speed < 0.0f)
            motion->speed = 0.0f;
        if ((unsigned short)character_get_animation_frame(motion) >= 7)
            ++actor->action_step;
        break;
    case 2:
        motion->speed -= decrement;
        if (motion->speed < 0.0f)
            motion->speed = 0.0f;
        character_set_animation_speed(motion, actor->track);
        if (character_is_animation_finished(motion) != 0) {
            actor->settled = 1;
            enemy_set_action(actor, 3);
            enemy_set_state(actor, 0);
        }
        if (motion->health <= 0.0f || !(actor->accumulated_damage < actor->damage_threshold)) {
            enemy_set_action(actor, 22);
            enemy_set_state(actor, 6);
            actor->slope = -0x600;
        }
        break;
    }

    if ((unsigned short)character_get_animation_frame(motion) < 5) {
        Vector movement;
        sh3_vu_origin(&movement);
        movement.v[2] = -150.0f * frame_get_seconds();
        deb_move_local(motion, &movement);
    }
    deb_update_height(actor);
    deb_update_collision((Object_269460 *)actor);
}

void deb_action_flinch_heavy(Entity *p)
{
    extern void enemy_set_action(Entity *,int);
    extern void enemy_set_state(Entity *,int);
    float *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step){
    case 0:
        a[0x104/4]=0.0f;
        if(p->current_animation!=0x1413) deb_play_animation((char *)p,0x1413,1);
        ++p->action_step;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(!(character_get_animation_frame(a)<5)) ++p->action_step;
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,p->first);
        if(character_is_animation_finished(a)){
            p->event=1;
            enemy_set_action(p,3);
            enemy_set_state(p,0);
            p->first=0;
        }
        if(a[0x19c/4]<=0.0f || !(p->accumulated_damage<p->damage_threshold)){
            enemy_set_action(p,0x19);
            enemy_set_state(p,6);
            p->second=(short)0xfb00;
        }
        break;
    }
    deb_update_height((S *)p);
    deb_update_collision((Object_269460 *)p);
}

void deb_action_fall(Entity *p)
{
    extern void sound_se_play_at(int,void *,int,int,float,float);
    float *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step) {
    case 0:
        deb_play_animation((char *)p,5140,1);
        p->audio=0;
        ++p->action_step;
    case 1:
        character_set_animation_speed(a,-0x400);
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        ++p->action_step;
        break;
    case 2:
        deb_update_collision_offset((State *)p,5140);
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(character_get_animation_frame(a)==16 && !p->audio) {
            sound_se_play_at(0x4296,a+8,0,0,1.0f,10000.0f);
            p->audio=1;
        }
        if(character_is_animation_finished(a)) {
            if(a[0x19c/4]<=0.0f) {
                enemy_set_action(p,0x29);
                enemy_set_state(p,0xc);
            } else {
                enemy_set_action(p,0x1c);
                enemy_set_state(p,9);
                p->turn=0;
                p->flash=enemy_get_down_time(a,30.0f);
                p->active=1;
            }
        }
        break;
    }
    deb_update_height((S *)p);
    deb_update_collision((Object_269460 *)p);
}

void deb_action_fall_shotgun_front(S *actor)
{
    extern unsigned short character_get_animation_frame(Skeleton *);
    extern float enemy_get_down_time(Skeleton *, float);
    Skeleton *skeleton = actor->character;
    float elapsed = 1000.0f * frame_get_seconds();

    switch (actor->action_step) {
    case 0:
        deb_play_animation((char *)actor, 0x1415, 1);
        actor->cue = 0;
        ++actor->action_step;
    case 1:
        character_set_animation_speed(skeleton, -0x400);
        skeleton->speed -= elapsed;
        if (skeleton->speed < 0)
            skeleton->speed = 0;
        ++actor->action_step;
        break;
    case 2:
        deb_update_collision_offset((State *)actor, 0x1415);
        skeleton->speed -= elapsed;
        if (skeleton->speed < 0)
            skeleton->speed = 0;
        if (character_get_animation_frame(skeleton) >= 3 && character_get_animation_frame(skeleton) < 17) {
            Matrix rotation;
            Vector motion;
            sh3_vu_origin(&motion);
            motion.v[2] = -(750.0f * frame_get_seconds());
            sh3_vu_identity4(&rotation);
            math_matrix_rotate_y(&rotation, &rotation, skeleton->yaw);
            sh3_vu_transform4(&motion, &rotation, &motion);
            sh3_vu_add4(&skeleton->position, &skeleton->position, &motion);
        }
        if ((character_get_animation_frame(skeleton) == 4 && actor->cue == 0) ||
            (character_get_animation_frame(skeleton) == 7 && actor->cue == 1) ||
            (character_get_animation_frame(skeleton) == 9 && actor->cue == 2)) {
            sound_se_play_at(0x4290, &skeleton->position, 0, 0, 1.0f, 10000.0f);
            ++actor->cue;
        }
        if (character_get_animation_frame(skeleton) == 16 && actor->cue == 3) {
            sound_se_play_at(0x4296, &skeleton->position, 0, 0, 1.0f, 10000.0f);
            actor->cue = 1;
        }
        if (character_is_animation_finished(skeleton)) {
            if (skeleton->health <= 0) {
                enemy_set_action(actor, 0x28);
                enemy_set_state(actor, 0xc);
            } else {
                enemy_set_action(actor, 0x1b);
                enemy_set_state(actor, 7);
                actor->reset = 0;
                actor->scalar = enemy_get_down_time(skeleton, 30.0f);
                actor->ready = 1;
            }
        }
        break;
    }
    deb_update_height((S *)actor);
    deb_update_collision((Object_269460 *)actor);
}

void deb_action_fall_shotgun_back(S *actor)
{
    extern unsigned short character_get_animation_frame(Skeleton *);
    Skeleton *skeleton = actor->character;
    float elapsed = 1000.0f * frame_get_seconds();

    switch (actor->action_step) {
    case 0:
        deb_play_animation((char *)actor, 0x1416, 1);
        actor->cue = 0;
        ++actor->action_step;
    case 1:
        character_set_animation_speed(skeleton, -0x400);
        skeleton->speed -= elapsed;
        if (skeleton->speed < 0)
            skeleton->speed = 0;
        ++actor->action_step;
        break;
    case 2:
        deb_update_collision_offset((State *)actor, 0x1416);
        skeleton->speed -= elapsed;
        if (skeleton->speed < 0)
            skeleton->speed = 0;
        if (character_get_animation_frame(skeleton) >= 11 && character_get_animation_frame(skeleton) < 18) {
            Vector motion;
            sh3_vu_origin(&motion);
            motion.v[2] = 750.0f * frame_get_seconds();
            deb_move_local((Skeleton *)skeleton, (Vector *)&motion);
        }
        if (character_get_animation_frame(skeleton) == 11 && actor->cue == 0) {
            sound_se_play_at(0x4290, &skeleton->position, 0, 0, 1.0f, 10000.0f);
            ++actor->cue;
        }
        if (character_get_animation_frame(skeleton) == 20 && actor->cue == 1) {
            sound_se_play_at(0x4296, &skeleton->position, 0, 0, 1.0f, 10000.0f);
            actor->cue = 1;
        }
        if (character_is_animation_finished(skeleton)) {
            if (skeleton->health <= 0) {
                enemy_set_action(actor, 0x29);
                enemy_set_state(actor, 0xc);
            } else {
                enemy_set_action(actor, 0x1c);
                enemy_set_state(actor, 9);
                actor->reset = 0;
                actor->scalar = enemy_get_down_time(skeleton, 30.0f);
                actor->ready = 1;
            }
        }
        break;
    }
    deb_update_height((S *)actor);
    deb_update_collision((Object_269460 *)actor);
}

void deb_action_fall_heavy(Entity *p)
{
    float *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step) {
    case 0:
        deb_play_animation((char *)p,5143,1);
        p->audio=0;
        ++p->action_step;
    case 1:
        character_set_animation_speed(a,-0x400);
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        ++p->action_step;
        break;
    case 2:
        deb_update_collision_offset((State *)p,5143);
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(character_get_animation_frame(a)==33 && !p->audio) {
            sound_se_play_at(0x4296,a+8,0,0,1.0f,10000.0f);
            p->audio=1;
        }
        if(character_is_animation_finished(a)) {
            if(a[0x19c/4]<=0.0f) {
                enemy_set_action(p,0x29);
                enemy_set_state(p,0xc);
            } else {
                enemy_set_action(p,0x1c);
                enemy_set_state(p,9);
                p->turn=0;
                p->flash=enemy_get_down_time(a,30.0f);
                p->active=1;
            }
        }
        break;
    }
    deb_update_height((S *)p);
    deb_update_collision((Object_269460 *)p);
}

void deb_action_change_lying_pose_unused(Entity *p)
{
    float *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step) {
    case 0:
        deb_play_animation((char *)p,0x1423,1);
        ++p->action_step;
    case 1:
        character_set_animation_speed(a,-0x400);
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        ++p->action_step;
        break;
    case 2:
        deb_update_collision_offset((State *)p,0x1423);
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(character_is_animation_finished(a)) {
            if(a[0x19c/4]<=0.0f) {
                enemy_set_action(p,0x29);
                enemy_set_state(p,0xc);
            } else {
                enemy_set_action(p,0x1c);
                enemy_set_state(p,9);
                p->turn=0;
                p->flash=enemy_get_down_time(a,30.0f);
                p->active=1;
            }
        }
        break;
    }
    deb_update_height((S *)p);
    deb_update_collision((Object_269460 *)p);
}

/* SH3_RODATA 0x003c5e50 */
void deb_action_lie_1(Event *s)
{
    extern unsigned short character_get_animation_frame(Character *);
    Character *a = s->character;
    frame_get_seconds();
    switch (s->action_step) {
    case 0:
        deb_play_animation((char *)s,0x1418,1);
        enemy_set_flags(a,8);
        ++s->action_step;
    case 1:
        character_set_animation_speed(a,-1024);
        ++s->action_step;
        break;
    case 2:
        s->timer += frame_get_seconds();
        if (s->timer >= s->duration) {
            enemy_set_action(s,33);
            enemy_set_state(s,11);
            enemy_clear_flags(a,8);
        } else if (character_get_animation_frame(s->character) >= 34 && math_random_float() < 0.5f) {
            ++s->action_step;
        } else if (battle_is_player_attacking_downed(s->character) && math_random_float() < 0.03f) {
            enemy_set_action(s,12);
            enemy_set_state(s,14);
            s->timer = 0.0f;
            enemy_clear_flags(a,8);
        }
        break;
    case 3:
        deb_play_animation((char *)s,0x1419,1);
        ++s->action_step;
    case 4:
        character_set_animation_speed(a,-512);
        ++s->action_step;
        break;
    case 5:
        s->timer += frame_get_seconds();
        if (character_is_animation_finished(a)) s->action_step = 0;
        break;
    }
    a->speed = 0.0f;
    deb_update_height((S *)s);
    deb_update_collision((Object_269460 *)s);
}

/* SH3_RODATA 0x003c5e70 */
void deb_action_lie_2(Obj_26e2f0 *a0) {
    extern unsigned short character_get_animation_frame(Character *);
    Character *ent = a0->character;
    frame_get_seconds();
    switch (a0->action_step) {
    case 0:
        deb_play_animation((char *)a0, 0x141b, 1);
        enemy_set_flags(ent, 8);
        a0->action_step++;
    case 1:
        character_set_animation_speed(ent, -0x400);
        a0->action_step++;
        break;
    case 2:
        a0->fcc += frame_get_seconds();
        if (a0->fcc >= a0->fc0) {
            enemy_set_action(a0, 0x22);
            enemy_set_state(a0, 0xb);
            enemy_clear_flags(ent, 8);
        } else if (character_get_animation_frame(a0->character) >= 0x22 && math_random_float() < 0.5f) {
            a0->action_step++;
        }
        break;
    case 3:
        deb_play_animation((char *)a0, 0x141c, 1);
        a0->action_step++;
    case 4:
        character_set_animation_speed(ent, -0x400);
        a0->action_step++;
        break;
    case 5:
        a0->fcc += frame_get_seconds();
        if (character_is_animation_finished(ent)) {
            a0->action_step = 0;
        }
        break;
    }
    (*(int *)&ent->speed) = 0;
    deb_update_height((S *)a0);
    deb_update_collision((Object_269460 *)a0);
}

void deb_action_get_up_1(Entity *p)
{
    float *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step){
    case 0:
        deb_play_animation((char *)p,0x1408,1);
        if(p->active==2) sound_se_stop(0x4294,p->sound);
        p->active=0;
        ++p->action_step;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,p->second);
        ++p->action_step;
        break;
    case 2:
        deb_update_collision_offset((State *)p,0x1408);
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,p->second);
        if(character_is_animation_finished(a)){
            enemy_set_action(p,3);
            enemy_set_state(p,0);
            p->accumulated_damage=0.0f;
            p->first=0;
            p->second=0;
            p->event=1;
            p->mark=0.0f;
        }
        break;
    }
    deb_update_height((S *)p);
    deb_update_collision((Object_269460 *)p);
}

void deb_action_get_up_2(Entity *p)
{
    float *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step){
    case 0:
        deb_play_animation((char *)p,0x140a,1);
        if(p->active==2) sound_se_stop(0x4294,p->sound);
        p->active=0;
        ++p->action_step;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,p->second);
        ++p->action_step;
        break;
    case 2:
        deb_update_collision_offset((State *)p,0x140a);
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,p->second);
        if(character_is_animation_finished(a)){
            enemy_set_action(p,3);
            enemy_set_state(p,0);
            p->accumulated_damage=0.0f;
            p->first=0;
            p->second=0;
            p->event=1;
            p->mark=0.0f;
        }
        break;
    }
    deb_update_height((S *)p);
    deb_update_collision((Object_269460 *)p);
}

void deb_action_get_up_3(Entity *p)
{
    float *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step){
    case 0:
        deb_play_animation((char *)p,0x1406,1);
        ++p->action_step;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,p->second);
        ++p->action_step;
        break;
    case 2:
        deb_update_collision_offset((State *)p,0x1406);
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,p->second);
        if(character_is_animation_finished(a)){
            enemy_set_action(p,3);
            enemy_set_state(p,0);
            p->accumulated_damage=0.0f;
            p->first=0;
            p->second=(short)64000;
            p->event=1;
            p->mark=0.0f;
        }
        break;
    }
    deb_update_height((S *)p);
    deb_update_collision((Object_269460 *)p);
}

void deb_action_lying_hit_1(Entity_26e8d0 *p)
{
    float *a=p->character;
    switch(p->action_step) {
    case 0:
        deb_play_animation((char *)p,5146,1);
        ++p->action_step;
    case 1:
        character_set_animation_speed(a,-0x200);
        ++p->action_step;
        break;
    case 2: {
        float delta, timer;
        delta=frame_get_seconds();
        timer=p->timer+delta;
        p->timer=timer;
        if(!(timer<p->limit)) {
            enemy_set_action(p,33);
            enemy_set_state(p,0xb);
            enemy_clear_flags(a,8);
        } else if(character_is_animation_finished(a)) {
            enemy_set_action(p,27);
            enemy_set_state(p,7);
        }
        break;
    }
    }
    if(a[0x19c/4]<=0.0f) {
        enemy_set_action(p,40);
        enemy_set_state(p,0xc);
        if(p->active==2) sound_se_stop(0x4294,p->sound);
        p->active=0;
    }
    deb_update_height((S *)p);
    deb_update_collision((Object_269460 *)p);
}

void deb_action_lying_hit_1_repeat(Entity_26e8d0 *p)
{
    float *a=p->character;
    switch(p->action_step) {
    case 0:
        deb_play_animation((char *)p,5146,0);
        ++p->action_step;
    case 1:
        character_set_animation_speed(a,0x400);
        ++p->action_step;
        break;
    case 2: {
        float delta, timer;
        character_set_animation_speed(a,0x400);
        delta=frame_get_seconds();
        timer=p->timer+delta;
        p->timer=timer;
        if(!(timer<p->limit)) {
            enemy_set_action(p,33);
            enemy_set_state(p,0xb);
            enemy_clear_flags(a,8);
        } else if(character_is_animation_finished(a)) {
            enemy_set_action(p,27);
            enemy_set_state(p,7);
        }
        break;
    }
    }
    if(a[0x19c/4]<=0.0f) {
        enemy_set_action(p,40);
        enemy_set_state(p,0xc);
        if(p->active==2) sound_se_stop(0x4294,p->sound);
        p->active=0;
    }
    deb_update_height((S *)p);
    deb_update_collision((Object_269460 *)p);
}

void deb_action_lying_hit_2(Entity_26e8d0 *p)
{
    float *a=p->character;
    switch(p->action_step) {
    case 0:
        deb_play_animation((char *)p,5149,1);
        ++p->action_step;
    case 1:
        character_set_animation_speed(a,-0x200);
        ++p->action_step;
        break;
    case 2: {
        float delta, timer;
        delta=frame_get_seconds();
        timer=p->timer+delta;
        p->timer=timer;
        if(!(timer<p->limit)) {
            enemy_set_action(p,34);
            enemy_set_state(p,0xb);
            enemy_clear_flags(a,8);
        } else if(character_is_animation_finished(a)) {
            enemy_set_action(p,28);
            enemy_set_state(p,9);
        }
        break;
    }
    }
    if(a[0x19c/4]<=0.0f) {
        enemy_set_action(p,41);
        enemy_set_state(p,0xc);
        if(p->active==2) sound_se_stop(0x4294,p->sound);
        p->active=0;
    }
    deb_update_height((S *)p);
    deb_update_collision((Object_269460 *)p);
}

void deb_action_lying_hit_2_repeat(Entity_26e8d0 *p)
{
    extern void deb_update_collision(Object_269460 *);
    float *a=p->character;
    switch(p->action_step) {
    case 0:
        deb_play_animation((char *)p,5149,0);
        ++p->action_step;
    case 1:
        character_set_animation_speed(a,0x400);
        ++p->action_step;
        break;
    case 2: {
        float delta, timer;
        character_set_animation_speed(a,0x400);
        delta=frame_get_seconds();
        timer=p->timer+delta;
        p->timer=timer;
        if(!(timer<p->limit)) {
            enemy_set_action(p,34);
            enemy_set_state(p,0xb);
            enemy_clear_flags(a,8);
        } else if(character_is_animation_finished(a)) {
            enemy_set_action(p,28);
            enemy_set_state(p,9);
        }
        break;
    }
    }
    if(a[0x19c/4]<=0.0f) {
        enemy_set_action(p,41);
        enemy_set_state(p,0xc);
        if(p->active==2) sound_se_stop(0x4294,p->sound);
        p->active=0;
    }
    deb_update_height((S *)p);
    deb_update_collision((Object_269460 *)p);
}

void deb_action_lie_down(State *a0) {
    void *s = a0->character;
    switch (a0->action_step) {
    case 0:
        deb_play_animation((char *)a0, 0x1422, 0);
        a0->action_step++;
        break;
    case 1:
        character_set_animation_speed(s, -0x600);
        a0->action_step++;
        break;
    case 2:
        deb_update_collision_offset((State *)a0, 0x1422);
        if (character_is_animation_finished(s) != 0) {
            enemy_set_action(a0, 0x27);
            enemy_set_state(a0, 0x11);
        }
        break;
    }
    deb_update_height((S *)a0);
    deb_update_collision((Object_269460 *)a0);
}

void deb_action_sleep_1(Obj_26ef60 *a0) {
    extern void deb_update_collision(Object_269460 *);
    Skeleton *ent = a0->character;
    float buf[4];
    switch (a0->action_step) {
    case 0:
        deb_play_animation((char *)a0, 0x1418, 1);
        a0->action_step++;
    case 1:
        character_set_animation_speed(ent, -0x600);
        a0->action_step++;
        break;
    case 2:
        if (enemy_can_see_player_past_open_walls(ent, (char *)ent + 0x20, ent->yaw, 0.7853982f, 1250.0f * a0->sight_scale) ||
            deb_is_player_near((const S *)a0) ||
            enemy_notices_flashlight(ent, 2500.0f) ||
            deb_can_hear_noise((Vector *)buf, (const State_269b20 *)a0)) {
            enemy_set_action(a0, 0x21);
            enemy_set_state(a0, 0xb);
            a0->fcc = 0;
            enemy_clear_flags(ent, 8);
            a0->ff2 = -0x500;
            deb_play_costume_wake_sound((Actor_2704a0 *)a0);
        }
        break;
    }
    deb_update_height((S *)a0);
    deb_update_collision((Object_269460 *)a0);
}

void deb_action_sleep_2(Obj_26ef60 *a0) {
    extern void deb_update_collision(Object_269460 *);
    Skeleton *ent = a0->character;
    float buf[4];
    switch (a0->action_step) {
    case 0:
        deb_play_animation((char *)a0, 0x141b, 1);
        a0->action_step++;
    case 1:
        character_set_animation_speed(ent, -0x600);
        a0->action_step++;
        break;
    case 2:
        if (enemy_can_see_player_past_open_walls(ent, (char *)ent + 0x20, ent->yaw, 0.7853982f, 1250.0f * a0->sight_scale) ||
            deb_is_player_near((const S *)a0) ||
            enemy_notices_flashlight(ent, 2500.0f) ||
            deb_can_hear_noise((Vector *)buf, (const State_269b20 *)a0)) {
            enemy_set_action(a0, 0x22);
            enemy_set_state(a0, 0xb);
            a0->fcc = 0;
            enemy_clear_flags(ent, 8);
            a0->ff2 = -0x500;
            deb_play_costume_wake_sound((Actor_2704a0 *)a0);
        }
        break;
    }
    deb_update_height((S *)a0);
    deb_update_collision((Object_269460 *)a0);
}

void deb_action_sleep_3(Obj_26ef60 *a0) {
    extern void deb_update_collision(Object_269460 *);
    Skeleton *ent = a0->character;
    float buf[4];
    switch (a0->action_step) {
    case 0:
        deb_play_animation((char *)a0, 0x1405, 1);
        a0->action_step++;
    case 1:
        character_set_animation_speed(ent, -0x600);
        a0->action_step++;
        break;
    case 2:
        if (enemy_can_see_player_past_open_walls(ent, (char *)ent + 0x20, ent->yaw, 0.7853982f, 1250.0f * a0->sight_scale) ||
            deb_is_player_near((const S *)a0) ||
            enemy_notices_flashlight(ent, 2500.0f) ||
            deb_can_hear_noise((Vector *)buf, (const State_269b20 *)a0)) {
            enemy_set_action(a0, 0x23);
            enemy_set_state(a0, 0xb);
            a0->fcc = 0;
            a0->ff2 = -0x500;
            enemy_clear_flags(ent, 8);
            deb_play_costume_wake_sound((Actor_2704a0 *)a0);
        }
        break;
    }
    deb_update_height((S *)a0);
    deb_update_collision((Object_269460 *)a0);
}

static inline void playAtRange(float distance, int sound, void *position, float gain)
{
    sound_se_play_at(sound, position, 0, 0, gain, distance);
}
void deb_action_die(Obj_26f350 *a0) {
    Ent_26f350 *ent = a0->character;
    float radius;
    switch (a0->action_step) {
    case 0:
        enemy_set_flags(ent, 8);
        enemy_set_flags(ent, 4);
        ent->speed = 0.0f;
        ent->move_angle = 0.0f;
        effect_request_blood_pool(ent->position, ent, 0);
        game_data_count_enemy_kill(0x204, a0->ff8);
        playAtRange(radius = 10000.0f, 0x4295, ent->position, 1.0f);
        a0->f150 = 10.0f;
        a0->action_step++;
    case 1:
        a0->f150 -= frame_get_seconds();
        if (a0->f150 < 0.0f) {
            enemy_clear_flags(ent, 8);
            enemy_clear_flags(ent, 4);
            enemy_set_flags(ent, 2);
            enemy_set_state(a0, 0xd);
            a0->action_step++;
        }
        deb_update_height((S *)a0);
        deb_update_collision((Object_269460 *)a0);
        break;
    case 2:
        if (a0->height_scale > 0.5f) {
            a0->height_scale -= 0.1f * frame_get_seconds();
        } else {
            a0->action_step++;
        }
        break;
    case 3:
        break;
    }
    a0->f134++;
}

void deb_action_dead_hit_1(State *a0) {
    void *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        deb_play_animation((char *)a0, 0x1425, 1);
        a0->action_step++;
        break;
    case 1:
        character_set_animation_speed(ent, -0x400);
        a0->action_step++;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 0x28);
            a0->action_step = 1;
        }
        break;
    }
    deb_update_height((S *)a0);
    deb_update_collision((Object_269460 *)a0);
}

void deb_action_dead_hit_2(State *a0) {
    void *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        deb_play_animation((char *)a0, 0x1426, 1);
        a0->action_step++;
        break;
    case 1:
        character_set_animation_speed(ent, -0x400);
        a0->action_step++;
    case 2:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 0x29);
            a0->action_step = 1;
        }
        break;
    }
    deb_update_height((S *)a0);
    deb_update_collision((Object_269460 *)a0);
}

static inline void apply_motion(float *vertical, Vector *delta, Actor_26f680 *actor, float rise)
{
    *vertical = rise;
    sh3_vu_add4(&actor->character->position, &actor->character->position, delta);
    actor->character->ground_height = *vertical;
}
void deb_action_drop(Actor_26f680 *actor)
{
    extern int character_is_animation_finished(Character *);
    extern void enemy_set_state(Actor_26f680 *, int);
    switch (actor->action_step) {
    case 0: {
        Vector delta;
        Hit hit;
        Vector below;
        Vector above;
        float elapsed;

        actor->fall_speed += 2450.0f;
        sh3_copy_quad(&delta, &actor->destination);
        sh3_vu_scale4(&delta, &delta, 1000.0f * frame_get_seconds());
        elapsed = frame_get_seconds();
        apply_motion(&delta.v[1], &delta, actor, actor->fall_speed * elapsed);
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
    case 2: {
        int track;
        deb_play_animation((char *)actor, 0x140a, 1);
        track = actor->track;
        character_set_animation_speed(*(Character *volatile *)&actor->character, track);
        ++actor->action_step;
        break;
    }
    case 3: {
        int track;
        track = actor->track;
        character_set_animation_speed(*(Character *volatile *)&actor->character, track);
        if (character_is_animation_finished(actor->character)) {
            enemy_set_action(actor, 3);
            enemy_set_state(actor, 0);
            actor->track = 0;
        }
        break;
    }
}
}

void deb_action_none(void) {}

static inline int sweep_26f870(Vector *hit, Skeleton *motion, const Vector *start, const Vector *end,
                        float distance, float angle, float increment)
{
    return enemy_find_detour_by_angle(hit, motion, start, end, angle, increment, distance);
}
void deb_action_wander_after_attack(Actor2 *actor)
{
    Skeleton *motion;
    Vector difference, hit, start, end;
    float yaw, maxTurn, searchTurn, accelerate, step;

    deb_update_alert((Actor2 *)actor);
    motion = actor->character;
    maxTurn = 2.5f * frame_get_seconds();
    frame_get_seconds();
    step = frame_get_seconds();
    searchTurn = 2.0f * step / 4.0f;
    accelerate = 500.0f * frame_get_seconds();
    frame_get_seconds();

    switch (actor->action_step) {
    case 0:
        if (actor->current_animation != 0x1404) {
            deb_play_animation((char *)actor, 0x1404, 1);
        }
        ++actor->action_step;
        /* Fall through. */
    case 1:
        if ((motion->speed += accelerate) > 200.0f) {
            motion->speed = 200.0f;
        }
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 150.0f;

        if ((actor->phase_timer += frame_get_seconds()) >= 5.0f) {
            float side, distance;
            if ((math_random_int() >> 10) & 1) {
                side = 1.5707964f + motion->yaw;
                if (!(side <= 3.1415927f)) {
                    side -= 6.2831855f;
                }
            } else {
                side = motion->yaw - 1.5707964f;
                if (side <= -3.1415927f) {
                    side += 6.2831855f;
                }
            }

            math_heading_to_scaled_vector(&end, side, 2500.0f);
            sh3_vu_add4(&end, &start, &end);
            if (sweep_26f870(&hit, motion, &start, &end, distance = 2500.0f, 0.31415927f, 0.15707964f)) {
                sh3_copy_quad(&end, &hit);
                enemy_offset_target_from_walls(&hit, motion, &start, &end, actor->body_radius);
                sh3_vec_direction(&start, &hit, &difference);
                actor->target_yaw = yaw = math_vector_heading(&difference);
                if (!enemy_turn_toward_angle(&yaw, motion->yaw, yaw, searchTurn)) {
                    actor->action_step = 2;
                }
                motion->yaw = yaw;
            }
            actor->phase_timer = 0.0f;
        } else {
            math_heading_to_scaled_vector(&end, motion->yaw, 2500.0f);
            sh3_vu_add4(&end, &start, &end);
            switch (enemy_find_detour_along_wall(&hit, motion, &start, &end, 500.0f, 1500.0f)) {
            case 0:
                actor->phase_timer = 0.0f;
                actor->target_yaw = math_wrap_angle(motion->yaw + 3.1415927f * (0.9f + 0.2f * math_random_float()));
                enemy_turn_toward_angle(&yaw, motion->yaw, actor->target_yaw, maxTurn);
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
                actor->target_yaw = yaw = math_vector_heading(&difference);
                enemy_turn_toward_angle(&yaw, motion->yaw, yaw, maxTurn);
                motion->yaw = yaw;
                break;
            }
        }
        break;
    case 2:
        if ((motion->speed += accelerate) > 200.0f) {
            motion->speed = 200.0f;
        }
        if (enemy_turn_toward_angle(&yaw, motion->yaw, actor->target_yaw, searchTurn)) {
            actor->action_step = 1;
        }
        motion->yaw = yaw;
        break;
    case 3:
        if ((motion->speed += accelerate) > 200.0f) {
            motion->speed = 200.0f;
        }
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 150.0f;
        sh3_copy_quad(&end, &actor->target_position);
        end.v[1] -= 150.0f;
        switch (enemy_find_detour_eight_way(&hit, motion, &start, &end, 2500.0f * actor->sight_scale)) {
        case 0:
            actor->phase_timer = 0.0f;
            actor->target_yaw = math_wrap_angle(motion->yaw + 3.1415927f * (0.9f + 0.2f * math_random_float()));
            enemy_turn_toward_angle(&yaw, motion->yaw, actor->target_yaw, maxTurn);
            motion->yaw = yaw;
            actor->action_step = 2;
            break;
        case 1:
            sh3_vec_direction(&start, &hit, &difference);
            enemy_turn_toward_angle(&yaw, motion->yaw, math_vector_heading(&difference), maxTurn);
            motion->yaw = yaw;
            break;
        case 2:
            sh3_vec_direction(&start, &hit, &difference);
            actor->target_yaw = math_vector_heading(&difference);
            enemy_turn_toward_angle(&yaw, motion->yaw, actor->target_yaw, maxTurn);
            motion->yaw = yaw;
            if (sh3_distance3(motion->position.v, actor->target_position.v) <= 750.0f) {
                actor->action_step = 1;
            }
            break;
        }
        break;
    }

    deb_match_animation_to_speed((char *)motion, 600.0f);
    motion->move_angle = motion->yaw;
    deb_apply_velocity((Object2 *)actor);
    if (!(actor->searchDelay <= 0.0f))
        actor->searchDelay -= frame_get_seconds();
    if ((actor->remaining -= frame_get_seconds()) <= 0.0f) {
        enemy_set_action(actor, 3);
        player_get_position(&actor->target_position);
        actor->approachProgress = 0.0f;
        actor->alert = 1;
        actor->cooldown = 0.0f;
    }
    deb_update_height((S *)actor);
    deb_update_collision((Object_269460 *)actor);
}

void deb_apply_velocity(Object2 *object)
{
    Character *actor = object->character;
    float time = frame_get_seconds();
    float distance = actor->speed * time;
    ((float *)&actor->position)[0] += distance * sinf(actor->move_angle);
    ((float *)&actor->position)[2] += distance * cosf(actor->move_angle);
}

void deb_play_animation(char *p,int id,int loop)
{
    void *result;
    Entry *entry;
    *(int *)(p+0x64)=id;
    entry=&enemy_animation_table[id-5000];
    result=character_get_animation_data(*(void **)(p+4));
    character_start_animation(*(void **)(p+4),0,loop?4:2,entry,result);
    *(int *)(p+0x60)=id;
}

void deb_match_animation_to_speed(char *p,float rate)
{
    float base=frame_get_seconds();
    float from=*(float *)(p+0x104)*base;
    float step=frame_get_seconds();
    int amount=(int)(2048.0f*(from/(rate*step)))-1024;
    if(amount<-1023) amount=-1023;
    character_set_animation_speed(p,(short)amount);
}

void deb_move_local(Skeleton *object, Vector *offset)
{
    Matrix rotation;

    sh3_vu_identity4(&rotation);
    math_matrix_rotate_y(&rotation, &rotation, object->yaw);
    sh3_vu_transform4(offset, &rotation, offset);
    sh3_vu_add4(&object->position, &object->position, offset);
}

void deb_spawn_blood(State_2701d0 *state, Actor_2701d0 *actor, int first, int second, int third)
{
    if (!(state->amount <= 0.300000012f)) {
        effect_request_blood_hit(actor, (void *)first, (void *)second, third);
        state->amount = 0.0f;
    }
}

int deb_check_stagger(State_270230 *s)
{
    if (s->parameters->scale <= 0.0f ||
        !(s->value < s->limit) || !(s->elapsed < s->interval) ||
        s->state == 7) {
        s->elapsed -= s->interval;
        return 1;
    }
    return 0;
}

/* Both helpers are inferred. Loading the position inside the helper sets the
 * order of the constants at the last call. */
static inline int playCueInRange(Obj_2702b0 *object, int cue, float range)
{
    extern int sound_se_play_at(float, int, void *, int, int, float);
    return sound_se_play_at(1.0f, cue, object->character->position.v, 0, 0, range);
}
static inline int playCue(Obj_2702b0 *object, int cue)
{
    extern int sound_se_play_at(float, int, void *, int, int, float);
    return sound_se_play_at(1.0f, cue, object->character->position.v, 0, 0, 10000.0f);
}
void deb_update_sound(Obj_2702b0 *a0) {
    extern unsigned short *character_get_animation_entry(Character *);
    extern int character_get_animation_frame(Character *);
    unsigned short *info = character_get_animation_entry(a0->character);
    a0->fe4 += frame_get_seconds();
    if (a0->fe4 > 0.1f) {
        if (*info == 0x1404) {
            if (((unsigned short)character_get_animation_frame(a0->character) >= 2 &&
                 (unsigned short)character_get_animation_frame(a0->character) <= 4) ||
                ((unsigned short)character_get_animation_frame(a0->character) >= 0xe &&
                 (unsigned short)character_get_animation_frame(a0->character) < 0x11)) {
                playCueInRange(a0, 0x4290, 10000.0f);
                a0->fe4 = 0.0f;
            }
        } else if (*info == 0x1424) {
            if (((unsigned short)character_get_animation_frame(a0->character) >= 2 &&
                 (unsigned short)character_get_animation_frame(a0->character) <= 4) ||
                ((unsigned short)character_get_animation_frame(a0->character) >= 0xe &&
                 (unsigned short)character_get_animation_frame(a0->character) < 0x11)) {
                playCueInRange(a0, 0x4290, 10000.0f);
                a0->fe4 = 0.0f;
            }
        }
    }
    if (a0->f138 == 1) {
        a0->fdc = playCue(a0, 0x4294);
        if (a0->fdc != -1) {
            a0->f138 = 2;
        }
    }
}

static inline void playSound(float distance, int route, float *position, int sound)
{
    extern int sound_se_play_at(float, float, int, float *, int, int);
    sound_se_play_at(1.0f, distance, sound, position, route, 0);
}
void deb_play_costume_wake_sound(Actor_2704a0 *actor)
{
    if (map_get_room() == 0x7f && game_data_get_costume() == 3 && actor->f137 == 0) {
        float distance;
        playSound(distance = 10000.0f, 0, actor->character->position, 0x345d);
        actor->f137 = 1;
    }
}
