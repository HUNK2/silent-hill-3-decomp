/* enemy/enemy_nse: 0x0025d750 to 0x00266500. The grouping is well supported. */

#include "character.h"
#include "hit.h"
#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-store-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-geometry-v1.h"
#include "ps2-helpers/vu-scale-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/enemy/enemy_nse.h"
#include "game/character/character_core.h"
#include "game/character/event_actor_motion.h"
#include "game/collision/collision_kernel.h"
#include "game/collision/collision_map.h"
#include "game/combat/battle_interface.h"
#include "game/effect/effect_projection.h"
#include "game/effect/effect_requests.h"
#include "game/enemy/enemy_manager.h"
#include "game/inventory/inventory.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"
#include "game/main/result_statistics.h"
#include "game/map/room_lookup.h"

typedef struct S S;

typedef struct Obj25E Obj25E;

typedef struct Model Model;
typedef struct Actor2 Actor2;
typedef struct Entity2 Entity2;

/* Object fields, handler signatures and settings provisional. */
#define FIELD(p, offset, type) (*(type *)((char *)(p) + (offset)))
#define F(p, offset) FIELD(p, offset, float)
#define H(p, offset) FIELD(p, offset, unsigned short)
typedef void (*Callback)(void *);
#define B(p, offset) FIELD(p, offset, unsigned char)
typedef struct { Callback update_callback; void *character; float fields[82]; } Object;
/* Clip indices and state field roles are inferred from the animation calls. */
/* The height update preserves the entity argument for the next call. */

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
typedef struct { int prefix[2]; int update_step; int reserved; unsigned short pose_variant; char more[0x18a]; float health; char pad[0x20]; unsigned status_flags; } Actor;

struct Obj25E {
    char update_callback[4];
    Character *character;
    char reserved08[0x18];
    Vector destination;
    char reserved30[0x2c];
    float body_height;
    char pad60[12];
    float width_scale;
    float height_scale;
    int pending;
    char reserved78[0x8];
    float sight_scale;
    char pad84[112];
    float hearing_threshold_scale;
    char padf8[98];
    unsigned short action;
};
typedef void (*StateFn)(Obj25E *);
/* Object layout and callee declarations are provisional. */
struct Actor2 {
    int update_callback;
    Model *character;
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
    float width_scale;
    float height_scale;
    char reserved74[0x4];
    float alert_timer;
    float factor;
    float sight_scale;
    float walk_speed;
    char reserved88[0x4];
    float approachProgress;
    char reserved90[8];
    float cooldown;
    float delay;
    float searchDelay;
    float searchYaw;
    float damage_threshold;
    char reservedac[0x8];
    float response;
    float run_speed;
    char reservedbc[0x14];
    float state_value;
    int reactionTimer;
    char reservedd8[0x18];
    float disengage;
    char reservedf4[0x1c];
    short speed;
    unsigned char reserved112[30];
    unsigned char active;
    unsigned char trackTarget;
    unsigned char turnMode;
    char reserved133[0x4];
    unsigned char eventCount;
    unsigned char secondaryEvent;
    char reserved139[0x1];
    unsigned char reacting;
    unsigned char reserved13b[33];
    unsigned short action_step;
    unsigned short alert_level;
};
typedef struct {
    unsigned char fields[0x20];
    Vector position;
    float reserved30;
    float heading;
} Motion_261b00;
/* Layout provisional. */
struct S {
    int update_callback;
    Motion_261b00 *character;
    unsigned char reserved08[8];
    Vector target_position;
    char reserved20[0x58];
    int x;
    char reserved7c[0x28];
    float targetHeading;
    unsigned char reserveda8[20];
    float cooldown;
    float timer;
    float reservedc4;
    float lastHeading;
    float headingTolerance;
    unsigned char reservedd0[99];
    unsigned char canTrack;
    unsigned char reserved134;
    unsigned char attempts;
    unsigned char reserved136;
    unsigned char eventCount;
    unsigned char reserved138[36];
    unsigned short action_step;
    unsigned short alert_level;
};
/* Layout provisional. */ struct S_25e4c0 { char a[120]; int x; char b[226]; short state; };
/* The predecessor preserves the actor argument register for the next call. */

struct Model {
    char reserved00[0x20];
    Vector position;
    float reserved30;
    float heading;
    char reserved38[0x48];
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
/* Copy the old vector, then adjust the copied y coordinate. */
typedef struct {
    unsigned char reserved[0x20];
    float position[4];
    unsigned char unknown[0x60];
    float body_center[4];
} Pose_25fe30;
typedef struct { int update_callback; Pose_25fe30 *character; } Actor_25fe30;

typedef struct {
    unsigned char kind;
    unsigned char shape;
    unsigned short reserved;
    int group;
    int mask;
    unsigned int flags;
    Vector position;
    Vector dimensions;
} Shape;
typedef struct {
    int update_callback;
    void *character;
    char reserved08[0x28];
    float x, y, z;
    char reserved3c[0x2c];
    float body_radius;
} Object_25ffc0;
typedef struct {
    char reserved[6];
    unsigned short first, last;
} Clip;

typedef struct { unsigned char unknown[0x20]; float position[4]; } Pose_2604e0;
typedef struct {
    int update_callback;
    Pose_2604e0 *character;
    unsigned char unknown[0xec];
    float hearing_threshold_scale;
} Actor_2604e0;
typedef struct { int update_callback; float *character; char pad[8]; float target_position[4]; char beforeTimer[0x30]; float phase_timer; char gap[0x7c]; float scale; char tail[0x88]; unsigned short action_step; } Entity;
typedef struct { int update_callback; float *character; char pad[0x48]; float phase_timer; char gap[0x7c]; float scale; char tail[0x88]; unsigned short action_step; } Entity_261ea0;

typedef struct Obj {
    char update_callback[4];
    Character *character;
    char pad1[0x80];
    float f88;
    float f8c;
    float f90;
    char pad2[0xca];
    unsigned short alert_level;
} Obj;
typedef struct Obj_2620b0 {
    char update_callback[4];
    Character *character;
    char pad1[0x80];
    float f88;
    float f8c;
    float f90;
    char pad2[0x28];
    float fbc;
    char pad3[0x8];
    float fc8;
    char pad4[0x67];
    unsigned char f133;
    char pad5[0x2a];
    unsigned short alert_level;
} Obj_2620b0;

typedef struct {
    int update_callback;
    Character *character;
    char pad08[0x48];
    float phase_timer;
    char pad54[0x7c];
    float response;
    char padd4[0x5d];
    unsigned char rotate;
    char pad132[6];
    unsigned char played;
    char pad139[0x23];
    unsigned short action_step;
} State;
typedef struct Obj_262a80 {
    char update_callback[4];
    char *character;
    char pad1[0x84];
    float f8c;
    float f90;
    char pad2[0x9f];
    unsigned char f133;
    unsigned char f134;
    char pad3[0x27];
    unsigned short action_step;
} Obj_262a80;
struct Entity2 {
    int update_callback;
    float *character;
    char reserved08[0x50];
    float accumulated_damage;
    char reserved5c[0x10];
    float width_scale;
    char reserved70[0x38];
    float damage_threshold;
    char reservedac[0x8];
    float limit_b4;
    char beforeTimer[28];
    float timer_d4;
    char reservedd8[0x14];
    void *sound;
    char reservedf0[0x20];
    short input;
    char pad2[30];
    unsigned char event;
    char reserved131[0x9];
    unsigned char active;
    char beforeState[33];
    unsigned short action_step;
};
typedef struct { int update_callback; float *character; char before[0x50]; float accumulated_damage; char gap[0x4c]; float damage_threshold; char pad[0x64]; short first,second; char pad2[0x1c]; char event; char pad3[0x2b]; unsigned short action_step; } Entity_262ed0;

typedef struct {
    unsigned char update_callback[4];
    Character *character;
    unsigned char pad8[0x50];
    float accumulated_damage;
    unsigned char pad5c[0x4c];
    float damage_threshold;
    unsigned char padac[0x84];
    unsigned char finished;
    unsigned char pad131[6];
    unsigned char sound;
    unsigned char pad138[0x24];
    unsigned short action_step;
} State_2631f0;
/* Provisional motion update, including two timed sound triggers. */

typedef struct {
    int update_callback;
    Character *character;
    char before[0x50];
    float accumulated_damage;
    char body_height[4];
    int current_animation;
    char gap[0x44];
    float damage_threshold;
    char rest[0x64];
    short first,second;
    char misc[0x1c];
    char event;
    char other[6];
    unsigned char cues;
    char tail[0x24];
    unsigned short action_step;
} Entity_263c40;
typedef struct {
    int update_callback;
    float *character;
    char beforeFlash[0xac];
    float flash;
    char beforeTurn[0x1c];
    int turn;
    char beforeAudio[0x60];
    unsigned char audio, unused, active;
    char beforeState[0x21];
    unsigned short action_step;
} Entity_263e70;
typedef struct { float value[16]; } MatrixElements;
typedef union { __int128 aligned; MatrixElements elements; } AlignedMatrix;
typedef struct Joint_2647d0 {
    int index;
    struct Joint_2647d0 *next;
    unsigned char fields[8];
    Matrix transform;
} Joint_2647d0;
typedef struct {
    unsigned char reserved[0x20];
    Vector position;
    unsigned char rotation[0x10];
    MatrixElements world_matrix;
    Joint_2647d0 *first_joint;
} Pose_2647d0;
typedef struct {
    Vector fields[2];
    Vector position;
    Vector state[14];
    float move_angle;
} Object_264900;

typedef struct { int update_callback; float *character; char before[0x50]; float accumulated_damage; char gap[0x3c]; float mark; char beforeSound[0x50]; void *sound; char pad[0x20]; short first,second; char pad2[0x1c]; char event; char pad3[9]; unsigned char active; char beforeState[0x21]; unsigned short action_step; } Entity_2649d0;

typedef struct Obj_264af0 {
    char pad0[4];
    Character *f04;
    char pad1[0x50];
    int f58;
    char pad2[0x3c];
    int f98;
    char pad3[0x50];
    int fec;
    char pad4[0x20];
    short f110;
    short f112;
    char pad5[0x1c];
    unsigned char f130;
    char pad6[0x6];
    unsigned char f137;
    char pad7[0x2];
    unsigned char f13a;
    char pad8[0x21];
    unsigned short f15c;
} Obj_264af0;
struct Sub265 {
    char pad0[0x20];
    int f20;
    char pad24[0xe0];
    int f104;
    char pad108[0x8];
    int f110;
};
struct Obj265 {
    char update_callback[0x4];
    struct Sub265 *character;
    char pad8[0x110];
    unsigned short last_hit_type;
    char pad11a[0x1f];
    unsigned char f139;
    char pad13a[0x16];
    float f150;
    char pad154[0x8];
    unsigned short action_step;
};
typedef struct { int update_callback; void *character; char unknown[0x154]; unsigned short action_step; } Actor_2653b0;

typedef struct {
    int update_callback;
    Character *character;
    char pad08[0x18];
    Vector destination;
    char pad30[0x44];
    float fall_speed;
    char pad78[0x9a];
    volatile short track;
    char pad114[0x48];
    unsigned short action_step;
} Actor_2654d0;
typedef struct {
    unsigned char pad0[0xc4];
    int fc4;
} SubObj;
typedef struct {
    unsigned char update_callback[0x4];
    SubObj *character;
    unsigned char pad8[0x154];
    unsigned short action_step;
} Obj_2656b0;
/* Names, field roles, and callee declarations are provisional. */
typedef struct {
    char reserved[0x20];
    float position[3];
    char unknown[0xd8];
    float speed;
    char padding[8];
    float move_angle;
} Actor_265eb0;
typedef struct { int update_callback; Actor_265eb0 *character; } Object_265eb0;
typedef struct { int words[3]; } Entry;
/* Layout and callee declarations are provisional. */
typedef struct { char reserved[0xc4]; float amount; } State_2660e0;
typedef struct {
    unsigned char reserved[0x19c];
    float health;
} Actor_266140;
typedef struct {
    int update_callback;
    Actor_266140 *character;
    unsigned char fields[0x50];
    float accumulated_damage;
    unsigned char reserved[0x4c];
    float damage_threshold;
    unsigned char spare[0x2c];
    float stagger_damage, stagger_threshold;
} State_266140;
/* Provisional positional sound triggers, indexed by animation and frame.
 * Sound handles are checked in the entity after creation. */

typedef struct {
    int update_callback;
    Character *character;
    char other[0xdc];
    float time;
    int loop,oneShot;
    char rest[0x46];
    unsigned char playing,pad[3],trigger;
    char tail[0x1b];
    unsigned short state;
} Entity_2661b0;
/* Inferred hit response state and field names. */

typedef struct {
    Vector hit_position, hit_direction;
    unsigned short hit_attack, hit_type;
    int flags;
    float damage_amount, hit_force;
    int status, data[6];
    float health, max_health;
} HitView;
typedef struct {
    int data[8];
    Vector position, rotation;
    int data40[68];
    HitView hit;
} Entity_25e4e0;
typedef struct {
    int update_callback;
    Entity_25e4e0 * character;
    unsigned char unknown8[8];
    Vector target_position;
    unsigned char unknown20[56];
    float accumulated_damage;
    unsigned char unknown5c[80];
    float damage_decay_rate;
    float health_regen_rate;
    unsigned char unknownb4[16];
    float time;
    unsigned char unknownc8[12];
    float scale;
    float stagger_damage;
    unsigned char stagger_threshold[4];
    float interval;
    unsigned char unknowne4[44];
    short dx;
    short dz;
    unsigned short count;
    unsigned char unknown116[2];
    unsigned short last_hit_type;
    unsigned char unknown11a[31];
    unsigned char cycles;
    unsigned char unknown13a[22];
    float chance;
    unsigned char unknown154[2];
    unsigned short state;
    unsigned char state_step[2];
    unsigned short action;
    unsigned short action_step;
} Controller;
extern void battle_collect_hits(Entity_25e4e0 *);
extern void effect_request_hit_impact(HitView *,Vector *,int);
extern void enemy_clear_hit_result(HitView *);
extern void nse_clear_shared_flag_6(Controller *object);
extern void nse_set_alert_hurt(struct S_25e4c0 *p);
extern int nse_check_stagger(State_266140 *state);
extern void nse_show_hit_blood(State_2660e0 *state, void *hit, void *direction, void *actor, int option);
extern int sound_se_update_at(int, float, float *, int, int, int, float);

extern float cosf(float angle);
extern float sinf(float angle);
extern void *character_find(int, int);
extern int effect_count_clipped_points(const Matrix *, const Vector *, int);
extern int sound_se_play_at(int, const Vector *, int, int, float, float);
extern int sound_se_stop(int, void *);
extern int shadow_hide_part(unsigned short, short, short);
extern void player_get_position(void *);
extern unsigned char game_data_get_action_level(void);
extern float math_wrap_angle(float);
extern float math_vector_heading(const Vector *);
extern void math_heading_to_scaled_vector(Vector *, float, float);
extern void math_matrix_rotate_y(Matrix *, const Matrix *, float);
extern int math_random_int(void);
extern float math_random_float(void);
extern int collision_add_body(Shape *, Shape *, Model *, void (*)(void), int);
extern void collision_ray_test(Hit *, void *, const Vector *, const Vector *, unsigned);
extern void collision_ray_test_floor(Hit *, Object_264900 *, const Vector *, const Vector *);
extern long long model_set_visible_parts(void *, int, int, int, int);
extern void *character_get_animation_data(void *);
extern void character_set_update_callback(void *, void (*)(void *));
extern void character_start_animation(void *, int, int, const void *, void *);
extern void character_set_animation_speed(void *, int);
extern int character_is_animation_finished(void *);
extern unsigned short character_get_animation_frame(void *);
extern void character_set_animation_position(void *,int);
extern Clip *character_get_animation_entry(void *);
extern void battle_clear_hit(void *);
extern void battle_attack_clear(Model *, int);
extern int battle_queue_attack(Model *, int, int, int);
extern void enemy_set_flags(void *, int);
extern void enemy_clear_flags(void *, int);
extern int enemy_turn_toward_angle(float *, float, float, float);
extern void enemy_save_previous_transform(Character *);
extern float enemy_get_distance_to_player(const void *);
extern float enemy_get_distance_to_player_xz(const Vector *);
extern float enemy_get_angle_to_player(const Vector *);
extern int enemy_can_see_player_past_open_walls(Model *, const Vector *, float, float, float);
extern int enemy_can_see_player_unobstructed(Character *, float *, float, float, float);
extern void enemy_set_state(void *, int);
extern void enemy_set_action(void *, int);
extern void enemy_trace_line(Hit *, Object_264900 *, const Vector *, const Vector *);
extern int enemy_offset_target_from_walls(Vector *, Model *, const Vector *, const Vector *, float);
extern int enemy_find_detour_by_angle(Vector *, Model *, const Vector *, const Vector *, float, float, float);
extern int enemy_find_detour_along_wall(Vector *, Model *, const Vector *, const Vector *, float, float);
extern int enemy_find_detour_eight_way(Vector *, Model *, const Vector *, const Vector *, float);
extern float enemy_get_sense_scale(Character *);
extern int enemy_notices_flashlight(Model *, float);
extern void enemy_set_update_callback(void *, void (*)(void *));
extern float enemy_get_down_time(void *, float);
extern int enemy_get_heard_sound(Vector *, float *);
extern void nse_start_initial_animation(Actor *p);
extern void nse_update_alert(Actor2 *object);
extern void nse_set_alert(S *p);
extern void nse_lower_alert(struct S_25e4c0 *p);
extern void nse_handle_damage(Controller *ctrl);
static void nse_update_height(Actor2 *actor);
extern void nse_update_center_point(Actor_25fe30 *actor, float delta);
extern void nse_update_collision(Actor2 *actor);
extern void nse_update_collision_offset(Object_25ffc0 *object, int action);
extern void nse_update_floor(Obj25E *object);
extern int nse_is_player_near(const Actor2 *actor);
extern int nse_can_hear_sound(Vector *output, const Actor_2604e0 *actor);
extern void nse_try_melee_attack(Obj *a0, int unused2, float unused3);
extern void nse_try_gun_attack(Obj_2620b0 *a0, int unused2, float unused3);
extern float nse_get_lying_heading(const Pose_2647d0 *pose);
extern int nse_is_blocked_ahead(Object_264900 *object);
extern void nse_apply_velocity(Object_265eb0 *object);
extern void nse_play_animation(char *p,int id,int loop);
extern void nse_set_walk_animation_speed(char *p,float rate);
extern void nse_move_local(Model *object, Vector *offset);
extern void nse_update_sounds(Entity_2661b0 *e);
extern void effect_request_blood_pool(int *, struct Sub265 *, int);
extern Entry enemy_animation_table[];
extern char nse_initial_animation_clip[];
extern char nse_face_up_corpse_animation_clip[];
extern char nse_face_down_corpse_animation_clip[];
extern const Vector nse_melee_attack_ray_end_offset;
extern const Vector nse_gun_muzzle_offset;
extern const Vector nse_gun_ray_rear_offset;
extern StateFn nse_action_handlers[];
extern const Vector nse_body_collision_offsets[3];
extern unsigned int event_flags_704;
extern unsigned int event_flags_832;

static void nse_update_height(Actor2 *actor)
{
    Vector position;
    Joint *root = actor->character->first_joint;
    sh3_copy_quad(&position, root->next->next->next->next->next->next->next->world.row[3].v);
    actor->body_height = -position.v[1] + 100.0f * actor->height_scale;
}

void nse_action_melee_attack(Actor2 *actor)
{
    extern void nse_play_animation(Actor2 *, int, int);
    extern void nse_update_collision_offset(Actor2 *, int);
    extern void nse_move_local(Model *, const Vector *);
    extern void enemy_set_action(Actor2 *, int);
    extern void nse_apply_velocity(Actor2 *);
    Model *motion = actor->character;
    float target;
    float elapsed = 1000.0f * frame_get_seconds();

    switch (actor->action_step) {
    case 0:
        nse_play_animation(actor, 0x13e7, 1);
        battle_clear_hit(motion);
        actor->eventCount = 0;
        actor->secondaryEvent = 0;
        ++actor->action_step;
        break;
    case 1:
        character_set_animation_speed(motion, -0x200);
        if ((motion->speed -= elapsed) < 0.0f)
            motion->speed = 0.0f;
        ++actor->action_step;
        break;
    case 2:
        battle_attack_clear(motion, 0);
        battle_queue_attack(motion, 0, 0x8e, 0);
        if (actor->trackTarget) {
            float turn, heading;
            target = enemy_get_angle_to_player(&motion->position);
            turn = 2.8f * frame_get_seconds();
            enemy_turn_toward_angle(&heading, motion->heading, target, turn);
            motion->heading = heading;
        }
        if ((unsigned short)character_get_animation_frame(motion) > 0 &&
            (unsigned short)character_get_animation_frame(motion) < 17) {
            Vector step;
            sh3_vu_origin(&step);
            step.v[2] = 250.0f * frame_get_seconds();
            nse_move_local(motion, &step);
        }
        nse_update_collision_offset(actor, 0x13e7);
        if ((motion->speed -= elapsed) < 0.0f)
            motion->speed = 0.0f;
        if (((unsigned short)character_get_animation_frame(motion) >= 15 && actor->eventCount == 0) ||
            ((unsigned short)character_get_animation_frame(motion) >= 22 && actor->eventCount == 1)) {
            sound_se_play_at(0x429f, &motion->position, 0, 0, 1.0f, 10000.0f);
            ++actor->eventCount;
        }
        if ((unsigned short)character_get_animation_frame(motion) >= 14 && actor->secondaryEvent == 0) {
            sound_se_play_at(0x429e, &motion->position, 0, 0, 1.0f, 10000.0f);
            ++actor->secondaryEvent;
        }
        if (character_is_animation_finished(motion)) {
            actor->state_value = 2.0f;
            enemy_set_action(actor, 5);
            actor->phase_timer = 5.0f;
        }
        break;
    }
    nse_apply_velocity(actor);
    nse_update_height(actor);
    nse_update_collision(actor);
}

void nse_action_stagger_forward(Actor2 *actor)
{
    extern void nse_play_animation(Actor2 *, int, int);
    extern int character_is_animation_finished(Model *);
    extern int character_get_animation_frame(Model *);
    extern void nse_move_local(Model *, const Vector *);
    Model *motion = actor->character;
    float elapsed = 1000.0f * frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        motion->speed = 0.0f;
        if (motion->health <= 0.0f || !(actor->accumulated_damage < actor->damage_threshold)) {
            enemy_set_action(actor, 24);
            enemy_set_state(actor, 6);
            break;
        }
        nse_play_animation(actor, 0x13ef, 1);
        actor->eventCount = 0;
        ++actor->action_step;
    case 1:
        if ((motion->speed -= elapsed) < 0.0f)
            motion->speed = 0.0f;
        ++actor->action_step;
        break;
    case 2:
        if ((unsigned short)character_get_animation_frame(motion) > 0 &&
            (unsigned short)character_get_animation_frame(motion) < 9) {
            Vector step;
            sh3_vu_origin(&step);
            step.v[2] = 500.0f * frame_get_seconds();
            nse_move_local(motion, &step);
        }
        if (((unsigned short)character_get_animation_frame(motion) >= 8 && actor->eventCount == 0) ||
            ((unsigned short)character_get_animation_frame(motion) >= 25 && actor->eventCount == 1)) {
                        sound_se_play_at(0x429f, &motion->position, 0, 0, 1.0f, 10000.0f);
            ++actor->eventCount;
        }
        if (character_is_animation_finished(motion)) {
            actor->active = 1;
            enemy_set_action(actor, 3);
            enemy_set_state(actor, 0);
        }
        break;
    }
    nse_update_height(actor);
    nse_update_collision(actor);
}

void nse_action_stagger_left(Actor2 *entity)
{
    extern void enemy_set_state(Actor2 *, int);
    extern int sound_se_play_at(int, const Vector *, int, int, float, float);
    extern int character_get_animation_frame(Model *);
    Model *anim = entity->character;
    float elapsed = 1000.0f * frame_get_seconds();
    switch (entity->action_step) {
    case 0:
        nse_play_animation((char *)entity, 0x13f1, 1);
        anim->speed = 0.0f;
        entity->eventCount = 0;
        ++entity->action_step;
    case 1:
        if ((anim->speed -= elapsed) < 0.0f)
            anim->speed = 0.0f;
        if ((unsigned short)character_get_animation_frame(anim) >= 4)
            ++entity->action_step;
        break;
    case 2:
        if ((anim->speed -= elapsed) < 0.0f)
            anim->speed = 0.0f;
        character_set_animation_speed(anim, entity->speed);
        if (character_is_animation_finished(anim)) {
            entity->active = 1;
            enemy_set_action(entity, 3);
            enemy_set_state(entity, 0);
            entity->speed = 0;
        }
        if (((unsigned short)character_get_animation_frame(anim) >= 7 && entity->eventCount == 0) ||
            ((unsigned short)character_get_animation_frame(anim) >= 14 && entity->eventCount == 1) ||
            ((unsigned short)character_get_animation_frame(anim) >= 28 && entity->eventCount == 2)) {
            float gain;
            sound_se_play_at(0x429f, &anim->position, 0, 0, gain = 1.0f, 10000.0f);
            ++entity->eventCount;
        }
        if (anim->health <= 0.0f || !(entity->accumulated_damage < entity->damage_threshold)) {
            enemy_set_action(entity, 22);
            enemy_set_state(entity, 6);
        }
        break;
    }
    if ((unsigned short)character_get_animation_frame(anim) > 0 &&
        (unsigned short)character_get_animation_frame(anim) <= 6) {
        Vector move;
        sh3_vu_origin(&move);
        move.v[0] = -500.0f * frame_get_seconds();
        nse_move_local(anim, &move);
    }
    if ((unsigned short)character_get_animation_frame(anim) <= 4) {
        Vector move;
        sh3_vu_origin(&move);
        move.v[2] = -250.0f * frame_get_seconds();
        nse_move_local(anim, &move);
    }
    nse_update_height(entity);
    nse_update_collision(entity);
}

void nse_action_wander_before_pursuit(Actor2 *actor)
{
    extern void nse_update_alert(Actor2 *);
    extern void nse_play_animation(Actor2 *, int, int);
    extern void nse_set_walk_animation_speed(Model *, float);
    extern void nse_apply_velocity(Actor2 *);
    Model *motion;
    Vector difference, hit, start, end;
    float yaw, maxSpeed, maxTurn, searchTurn, accelerate, step;

    nse_update_alert(actor);
    motion = actor->character;
    maxSpeed = 300.0f * actor->width_scale;
    maxTurn = 3.0f * frame_get_seconds();
    frame_get_seconds();
    step = frame_get_seconds();
    searchTurn = 2.0f * step / 4.0f;
    accelerate = actor->width_scale * (200.0f * frame_get_seconds());
    frame_get_seconds();

    switch (actor->action_step) {
    case 0:
        if (actor->current_animation != 0x13e3) {
            nse_play_animation(actor, 0x13e3, 1);
        }
        ++actor->action_step;
        /* Fall through. */
    case 1:
        if ((motion->speed += accelerate) > maxSpeed) {
            motion->speed = maxSpeed;
        }
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 150.0f;

        if ((actor->phase_timer += frame_get_seconds()) >= 5.0f) {
            float side;
            if ((math_random_int() >> 10) & 1) {
                side = 1.5707964f + motion->heading;
                if (!(side <= 3.1415927f)) {
                    side -= 6.2831855f;
                }
            } else {
                side = motion->heading - 1.5707964f;
                if (side <= -3.1415927f) {
                    side += 6.2831855f;
                }
            }

            math_heading_to_scaled_vector(&end, side, 2000.0f);
            sh3_vu_add4(&end, &start, &end);
            if (enemy_find_detour_by_angle(&hit, motion, &start, &end, 0.31415927f, 0.15707964f, 2000.0f)) {
                sh3_copy_quad(&end, &hit);
                enemy_offset_target_from_walls(&hit, motion, &start, &end, actor->body_radius);
                sh3_vec_direction(&start, &hit, &difference);
                actor->target_yaw = yaw = math_vector_heading(&difference);
                if (!enemy_turn_toward_angle(&yaw, motion->heading, yaw, searchTurn)) {
                    actor->action_step = 2;
                }
                motion->heading = yaw;
            }
            actor->phase_timer = 0.0f;
        } else {
            math_heading_to_scaled_vector(&end, motion->heading, 2000.0f);
            sh3_vu_add4(&end, &start, &end);
            switch (enemy_find_detour_along_wall(&hit, motion, &start, &end, 500.0f, 1500.0f)) {
            case 0:
                actor->phase_timer = 0.0f;
                actor->target_yaw = math_wrap_angle(motion->heading + 3.1415927f * (0.9f + 0.2f * math_random_float()));
                enemy_turn_toward_angle(&yaw, motion->heading, actor->target_yaw, maxTurn);
                motion->heading = yaw;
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
                enemy_turn_toward_angle(&yaw, motion->heading, yaw, maxTurn);
                motion->heading = yaw;
                break;
            }
        }
        break;
    case 2:
        if ((motion->speed += accelerate) > maxSpeed) {
            motion->speed = maxSpeed;
        }
        if (enemy_turn_toward_angle(&yaw, motion->heading, actor->target_yaw, searchTurn)) {
            actor->action_step = 1;
        }
        motion->heading = yaw;
        break;
    case 3:
        if ((motion->speed += accelerate) > maxSpeed) {
            motion->speed = maxSpeed;
        }
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 150.0f;
        sh3_copy_quad(&end, &actor->target_position);
        end.v[1] -= 150.0f;
        switch (enemy_find_detour_eight_way(&hit, motion, &start, &end, 2000.0f * actor->sight_scale)) {
        case 0:
            actor->phase_timer = 0.0f;
            actor->target_yaw = math_wrap_angle(motion->heading + 3.1415927f * (0.9f + 0.2f * math_random_float()));
            enemy_turn_toward_angle(&yaw, motion->heading, actor->target_yaw, maxTurn);
            motion->heading = yaw;
            actor->action_step = 2;
            break;
        case 1:
            sh3_vec_direction(&start, &hit, &difference);
            enemy_turn_toward_angle(&yaw, motion->heading, math_vector_heading(&difference), maxTurn);
            motion->heading = yaw;
            break;
        case 2:
            sh3_vec_direction(&start, &hit, &difference);
            actor->target_yaw = math_vector_heading(&difference);
            enemy_turn_toward_angle(&yaw, motion->heading, actor->target_yaw, maxTurn);
            motion->heading = yaw;
            if (sh3_distance3(motion->position.v, actor->target_position.v) <= 600.0f) {
                actor->action_step = 1;
            }
            break;
        }
        break;
    }

    nse_set_walk_animation_speed(motion, 600.0f * actor->width_scale);
    motion->move_angle = motion->heading;
    nse_apply_velocity(actor);
    if ((actor->state_value -= frame_get_seconds()) <= 0.0f) {
        enemy_set_action(actor, 3);
        player_get_position(&actor->target_position);
        actor->approachProgress = 0.0f;
        actor->active = 1;
        actor->cooldown = 0.0f;
    }
    nse_update_height(actor);
    nse_update_collision(actor);
}

void nse_init(Object *o)
{
    extern void nse_start_initial_animation(void *);
    enemy_set_update_callback(o, nse_update);
    enemy_set_action(o, 0);
    character_set_update_callback(o->character, nse_start_initial_animation);
    nse_clear_alert((unsigned char *)o);
    F(o->character, 0x104) = 0;
    F(o->character, 0x100) = 0;
    o->fields[25] = 1.0f;
    o->fields[26] = 1.0f;
    o->fields[21] = 1000.0f;
    o->fields[24] = 125.0f;
    o->fields[29] = 2.5f * o->fields[24];
    o->fields[10] = 0;
    o->fields[11] = 0;
    o->fields[12] = 50.0f;
    o->fields[13] = 1.0f;
    B(o, 0x130) = 0;
    o->fields[33] = 0;
    F(o->character, 0x19c) = F(o->character, 0x1a0) = 960.00006f - 300.0f * math_random_float();
    o->fields[40] = 120.0f - 30.0f * math_random_float();
    o->fields[20] = 0;
    o->fields[52] = 0;
    B(o, 0x133) = 6;
    o->fields[47] = 1.0f;
    B(o, 0x136) = 0;
    o->fields[54] = 3.0f;
    o->fields[55] = 3.0f;
    B(o, 0x13a) = 0;
    B(o, 0x139) = 0;
    switch (game_data_get_action_level()) {
    case 0:
        o->fields[31] = 300.0f + 150.0f * math_random_float() - 50.0f;
        o->fields[44] = 900.0f + 200.0f * math_random_float() - 100.0f;
        o->fields[32] = 0.7f;
        B(o, 0x131) = 0;
        o->fields[34] = 2.0f;
        F(o->character, 0x1a0) *= 0.6f;
        F(o->character, 0x19c) = F(o->character, 0x1a0);
        o->fields[40] *= 0.6f;
        o->fields[41] = 0.5f;
        o->fields[42] = 0.5f;
        o->fields[53] = 10.0f;
        break;
    case 1:
        o->fields[31] = 300.0f + 150.0f * math_random_float() - 50.0f;
        o->fields[44] = 900.0f + 200.0f * math_random_float() - 100.0f;
        o->fields[32] = 0.8f;
        B(o, 0x131) = 0;
        o->fields[34] = 1.5f;
        F(o->character, 0x1a0) *= 0.8f;
        F(o->character, 0x19c) = F(o->character, 0x1a0);
        o->fields[40] *= 0.8f;
        o->fields[41] = 0.8f;
        o->fields[42] = 2.0f;
        o->fields[53] = 15.0f;
        break;
    case 2:
        o->fields[31] = 300.0f + 150.0f * math_random_float() - 50.0f;
        o->fields[44] = 900.0f + 200.0f * math_random_float() - 100.0f;
        o->fields[32] = 0.8f;
        B(o, 0x131) = 1;
        o->fields[34] = 0.8f;
        o->fields[41] = 1.0f;
        o->fields[42] = 5.0f;
        o->fields[53] = 20.0f;
        break;
    default:
        o->fields[31] = 500.0f + 150.0f * math_random_float() - 50.0f;
        o->fields[44] = 900.0f + 200.0f * math_random_float() - 100.0f;
        o->fields[32] = 0.9f;
        B(o, 0x131) = 1;
        o->fields[34] = 0.5f;
        F(o->character, 0x1a0) *= 1.2f;
        F(o->character, 0x19c) = F(o->character, 0x1a0);
        o->fields[40] *= 1.2f;
        o->fields[41] = 3.0f;
        o->fields[42] = 10.0f;
        o->fields[53] = 25.0f;
        break;
    }
}

void nse_get_attack_point(Vector *out, Vector *direction, const Pose *pose, int action)
{
    Vector origin, end, delta;
    MatrixView world, joint;
    Vector axis = nse_melee_attack_ray_end_offset;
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

    node = pose->first_joint;
    for (i = 0; i < 24; ++i)
        node = node->parent;

    sh3_store_matrix4(node->transform, joint.row);
    if (action != 0x91) {
        register Vector *endPointer;
        register const Vector *axisPointer;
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
    } else {
        Vector alternateEnd = nse_gun_muzzle_offset;
        Vector alternateOrigin = nse_gun_ray_rear_offset;
        MatrixView alternateJoint;
        sh3_copy_matrix4(alternateJoint.row, node->transform);
        sh3_vu_origin(&alternateJoint.row[3]);
        sh3_vu_transform4(&origin, alternateJoint.row, &alternateOrigin);
        sh3_vu_add4(&origin, &origin, &node->transform[3]);
        sh3_vu_transform4(&origin, world.row, &origin);

        sh3_copy_matrix4(alternateJoint.row, node->transform);
        sh3_vu_origin(&alternateJoint.row[3]);
        sh3_vu_transform4(&end, alternateJoint.row, &alternateEnd);
        sh3_vu_add4(&end, &end, &node->transform[3]);
        sh3_vu_transform4(&end, world.row, &end);
        sh3_copy_quad(out, &end);
        sh3_vu_sub4(&delta, &end, &origin);
        sh3_vu_normalize3(direction, &delta);
    }
}

/* SH3_RODATA 0x003c5a50 */
void nse_start_initial_animation(Actor *p)
{
    const void *animation;
    switch(p->update_step){
    case 0:
        if(p->status_flags&0x2000){
            if(p->health<=0.0f){
                switch(p->pose_variant){
                case 0x13ec:
                case 0x13ed:
                case 0x13ee:
                case 0x13f0:
                case 0x13f1:
                case 0x13f3:
                case 0x13f4:
                case 0x13f8:
                case 0x13f9:
                case 0x13ff:
                    animation=nse_face_up_corpse_animation_clip;
                    character_start_animation(p,0,0,animation,character_get_animation_data(p));
                    character_set_animation_position(p,14);
                    break;
                case 0x1400:
                case 0x13ef:
                case 0x13f2:
                case 0x13f5:
                case 0x13f6:
                case 0x13f7:
                case 0x13fa:
                case 0x13fb:
                case 0x13fc:
                case 0x13fd:
                case 0x13fe:
                default:
                    animation=nse_face_down_corpse_animation_clip;
                    character_start_animation(p,0,0,animation,character_get_animation_data(p));
                    character_set_animation_position(p,14);
                    break;
                }
            } else {
                animation=nse_initial_animation_clip;
                character_start_animation(p,0,0,animation,character_get_animation_data(p));
            }
            ++p->update_step;
        }
        break;
    case 1:
        break;
    }
}

/* SH3_RODATA 0x003c5ab0 */
void nse_restore_dead(unsigned char *p)
{
    unsigned char *state=*(unsigned char **)(p+4);
    if (*(float *)(state+0x19c)<=0.0f) {
        switch(*(unsigned short *)(state+0x10)){
        case 0x13ec:
        case 0x13ed:
        case 0x13ee:
        case 0x13f0:
        case 0x13f1:
        case 0x13f3:
        case 0x13f4:
        case 0x13f8:
        case 0x13f9:
        case 0x13ff:
            enemy_set_action(p,0x22);
            enemy_set_state(p,0xd);
            enemy_clear_flags(state,8);
            enemy_clear_flags(state,4);
            enemy_set_flags(state,2);
            *(short *)(p+0x15c)=2;
            break;
        case 0x13ef:
        case 0x13f2:
        case 0x13f5:
        case 0x13f6:
        case 0x13f7:
        case 0x13fa:
        case 0x13fb:
        case 0x13fc:
        case 0x13fd:
        case 0x13fe:
        case 0x1400:
        default:
            enemy_set_action(p,0x23);
            enemy_set_state(p,0xd);
            enemy_clear_flags(state,8);
            enemy_clear_flags(state,4);
            enemy_set_flags(state,2);
            *(short *)(p+0x15c)=2;
            break;
        }
    }
}

/* Signature provisional. */ void nse_resume_none(void *unused1, unsigned short unused2) {  }

void nse_suspend(void *arg0)
{
    int iVar1;

    iVar1 = (int)arg0;
    if (*(unsigned char *)(iVar1 + 0x13a) == '\x02') {
        sound_se_stop(0x429b,(void *)(*(int *)(iVar1 + 0xec)));
        *(unsigned char *)(iVar1 + 0x13a) = 1;
    }
    if (*(unsigned char *)(iVar1 + 0x136) == '\x01') {
        sound_se_stop(0x429a,(void *)(*(int *)(iVar1 + 0xe8)));
        *(unsigned char *)(iVar1 + 0x136) = 0;
    }
    iVar1 = *(int *)(*(int *)(iVar1 + 4) + 0xc4);
    if ((iVar1 == 0xd) || (iVar1 == 0xe)) {
        enemy_set_action((void *)arg0,0x27);
    }
}

int nse_is_room_lit(void)
{
    int room = map_get_room();
    if (map_room_is_in_lit_check_list(room) && map_room_get_area_class(room) != 3) return 1;
    if (map_is_player_lit()) return 1;
    return 0;
}

static inline void setSound(unsigned short key, unsigned short id, Obj25E *object)
{
    character_set_scale_by_id(id, key, object->width_scale, object->height_scale, object->width_scale);
}
static inline void addSound(unsigned short id, short key)
{
    shadow_hide_parts_begin(id, key);
}
static inline void tagSound(unsigned short id, short key)
{
    shadow_hide_part(id, key, 0x18);
}
void nse_update(void *object) {
    Obj25E *a0 = object;
    Character *sub;
    int state;
    state = (sub = a0->character)->type_variant;
    if (0xd == state) {
        if ((event_flags_704 >> 3) & 1)
            return;
    }
    a0->hearing_threshold_scale = a0->sight_scale = enemy_get_sense_scale(sub);
    if (nse_is_room_lit() == 0) {
        if (inventory_has_light() != 0) {
            a0->sight_scale *= 0.5f;
        } else {
            a0->sight_scale *= 0.3f;
        }
    }
    enemy_save_previous_transform(a0->character);
    nse_handle_damage((Controller *)a0);
    if (a0->character->type_variant != 0xd && a0->character->type_variant != 0xe) {
        nse_update_floor(a0);
    }
    sub = a0->character;
    {
        unsigned short id, key;
        setSound(key = (*(short *)&sub->id), id = sub->kind, a0);
    }
    nse_action_handlers[a0->action](a0);
    sub = a0->character;
    {
        unsigned short id;
        short key;
        addSound(id = sub->kind, key = (*(short *)&sub->id));
    }
    switch (a0->character->type_variant) {
    case 0xc:
        {
            short key;
            unsigned short id;
            tagSound(id = a0->character->kind, key = (*(short *)&a0->character->id));
        }
        break;
    case 0xb:
        break;
    }
    nse_update_center_point((Actor_25fe30 *)a0, 0.8f * a0->body_height);
    nse_update_sounds((Entity_2661b0 *)a0);
}

void nse_update_alert(Actor2 *object)
{
    if (object->alert_level == 2) {
        object->alert_timer += frame_get_seconds();
        if (!(object->alert_timer < 20.000000f))
            nse_lower_alert((struct S_25e4c0 *)object);
    } else if (object->alert_level == 1) {
        object->alert_timer += frame_get_seconds();
        if (!(object->alert_timer < 20.000000f))
            nse_clear_alert((unsigned char *)object);
    }
}

/* Field types and callback signatures are inferred from register use. */

void nse_clear_alert(unsigned char * object0)
{
    *(short *)(object0 + 0x15e) = 0;
    *(int *)(object0 + 0x78) = 0;
}

 void nse_set_alert(S *p) { if (p->alert_level != 2) { p->alert_level = 1; p->x = 0; } }

 void nse_lower_alert(struct S_25e4c0 *p) { p->state = 1; p->x = 0; }

 void nse_set_alert_hurt(struct S_25e4c0 *p) { p->state = 2; p->x = 0; }

 void nse_clear_shared_flag_6(Controller *object) { enemy_clear_shared_flag_6(object); }

void nse_update_center_point(Actor_25fe30 *actor, float delta)
{
    Pose_25fe30 *pose = actor->character;
    sh3_copy_quad(pose->body_center, pose->position);
    pose = actor->character;
    pose->body_center[1] -= delta;
}

void nse_update_collision(Actor2 *actor)
{
    Shape first, second;
    Matrix rotation;
    Vector offset;

    sh3_vu_identity4(&rotation);
    math_matrix_rotate_y(&rotation, &rotation, actor->character->heading);
    first.kind = 1;
    second.kind = 1;
    first.shape = 3;
    second.shape = 3;
    first.group = 2;
    second.group = 2;
    first.mask = 0x1000;
    second.mask = 0x1000;
    offset.v[0] = actor->offset[0] * actor->width_scale;
    offset.v[1] = actor->offset[1] * actor->height_scale;
    offset.v[2] = actor->offset[2] * actor->width_scale;
    offset.v[3] = 1.0f;
    sh3_vu_transform4(&offset, &rotation, &offset);
    sh3_vu_add4(&first.position, &offset, &actor->character->position);
    /* Only the Y and W lanes of the dimensions are defined by this caller. */
    first.dimensions.v[1] = first.position.v[1] - actor->body_height;
    first.dimensions.v[3] = actor->body_radius * actor->width_scale;
    sh3_copy_quad(&second.position, &first.position);
    sh3_transfer_quad(&first.dimensions, &second.dimensions);
    collision_add_body(&first, &second, actor->character, nse_collision_callback_none, 0);
}

/* SH3_RODATA 0x003c5c00 */
/* Position of a frame inside [first, last], limited to 0..1. */
static inline float clip_phase(float frame, float first, int span)
{
    if (frame < first)
        return 0.0f;
    if (frame >= span)
        return 1.0f;
    return (frame - first) / span;
}
/* Weighted point between two vectors. */
static inline void vector_mix(const Vector *from, const Vector *to, float weight, Vector *out)
{
    sh3_vec_direction(from, to, out);
    sh3_scale_xyzw(out, out, weight);
    sh3_vu_add4(out, out, from);
}
void nse_update_collision_offset(Object_25ffc0 *object, int action)
{
    extern unsigned int character_get_animation_frame(void *);
    int start, end;
    Vector point;
    Clip *clip;
    float frame, phase;

    if (!collision_room_allows_body_offsets()) {
        object->x = nse_body_collision_offsets[0].v[0];
        object->y = nse_body_collision_offsets[0].v[1];
        object->z = nse_body_collision_offsets[0].v[2];
        object->body_radius = nse_body_collision_offsets[0].v[3];
        return;
    }

    switch (action) {
    case 0x13f3:
    case 0x13f5:
    case 0x13f6:
        start = 0;
        end = 1;
        break;
    case 0x13f4:
        start = 0;
        end = 2;
        break;
    case 0x13f7:
        start = 2;
        end = 0;
        break;
    case 0x13fa:
        start = 1;
        end = 0;
        break;
    case 0x13f8:
    case 0x13f9:
    default:
        return;
    }

    clip = character_get_animation_entry(object->character);
    frame = character_get_animation_frame(object->character);
    phase = clip_phase(frame, 0.0f, clip->last - clip->first);

    vector_mix(&nse_body_collision_offsets[start], &nse_body_collision_offsets[end], phase, &point);
    object->x = point.v[0];
    object->y = point.v[1];
    object->z = point.v[2];
    object->body_radius = point.v[3];
}

void nse_collision_callback_none(void) {}

void nse_update_floor(Obj25E *object)
{
    extern void nse_play_animation(Obj25E *, int, int);
    Vector below;
    Vector above;
    Vector delta;
    Hit contact;

    /* The original skips contact initialization when action is already 0x26. */
    if (object->action != 0x26) {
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
            nse_play_animation(object, 0x13f3, 1);
            character_set_animation_speed(object->character, 0x2000);
            object->pending = 0;
            sh3_vu_sub4(&delta, &object->character->position, &object->character->previous_position);
            sh3_vu_normalize3(&object->destination, &delta);
            enemy_set_action(object, 0x26);
            enemy_set_state(object, 1);
            return;
        }
    }
    object->character->position.v[1] = contact.point.v[1];
    sh3_copy_quad(&object->character->ground_normal, &contact.normal);
    object->character->ground_height = contact.point.v[1];
}

int nse_is_player_near(const Actor2 *actor)
{
    Vector difference;
    const Model *pose;
    float distance;
    player_get_position(&difference);
    pose = actor->character;
    sh3_vu_sub4(&difference, &pose->position, &difference);
    sh3_geo_square4(&difference, &difference);
    distance = __sqrt(difference.v[0] + difference.v[2], 0.0f);
    if (distance < actor->factor * actor->sight_scale ||
        distance < 300.0f + actor->body_radius) {
        if (difference.v[1] < 1000000.0f)
            return 1;
    }
    return 0;
}

/* The caller supplies an aligned center vector. */
int nse_is_on_screen(const Vector *center)
{
    Matrix matrix;
    Vector points[6];
    int i;

    for (i = 0; i < 6; ++i)
        sh3_copy_quad(&points[i], center);

    points[0].f.x += 300.0f;
    points[1].f.x -= 300.0f;
    points[2].f.z += 300.0f;
    points[3].f.z -= 300.0f;
    points[4].f.y -= 1000.0f;
    effect_get_clip_matrix(&matrix);
    return (effect_count_clipped_points(&matrix, points, 6) == 6) ^ 1;
}

int nse_can_hear_sound(Vector *output, const Actor_2604e0 *actor)
{
    Vector source;
    float gain;
    if (enemy_get_heard_sound(&source, &gain)) {
        const float *point = source.v;
        float distance = sh3_distance3(actor->character->position, point);
        float scaled = 50000.0f * gain / distance;
        if (!(scaled < 30.0f * actor->hearing_threshold_scale)) {
            sh3_copy_quad(output, point);
            return 1;
        }
    }
    return 0;
}

void nse_action_start(int arg0)
{
    int iVar1;
    int iVar2;

    iVar1 = *(int *)((int)arg0 + 4);
    iVar2 = *(int *)(iVar1 + 0xc4);
    if (iVar2 == 0xc) {
        model_set_visible_parts((void *)iVar1, 1, 0, 0, 0);
        enemy_set_action((void *)arg0,1);
    }
    else if (iVar2 == 0xd) {
        model_set_visible_parts((void *)iVar1, 2, 0, 0, 0);
        enemy_set_action((void *)arg0,0x27);
    }
    else if (iVar2 == 0xe) {
        model_set_visible_parts((void *)iVar1, 1, 0, 0, 0);
        enemy_set_action((void *)arg0,0x27);
    }
    else {
        model_set_visible_parts((void *)iVar1, 2, 0, 0, 0);
        enemy_set_action((void *)arg0,1);
    }
}

void nse_action_start_wandering(void *p) {
    enemy_set_action(p,2); nse_update_height(p); nse_update_collision((Actor2 *)p); }

void nse_action_wander(Actor2 *actor)
{
    extern void nse_play_animation(Actor2 *, int, int);
    extern void nse_set_walk_animation_speed(Model *, float);
    extern void nse_apply_velocity(Actor2 *);
    extern void nse_try_gun_attack(Actor2 *, int, float);
    extern void nse_try_melee_attack(Actor2 *, int, float);
    extern int nse_can_hear_sound(Vector *, Actor2 *);
    extern int nse_is_player_near(Actor2 *);
    extern void nse_set_alert(Actor2 *);
    extern void nse_update_height(Actor2 *);
    extern void nse_update_collision(void);
    Model *motion;
    Vector difference, hit, start, end;
    float yaw, maxTurn, minSpeed, searchTurn, accelerate, decelerate;
    float fieldOfView;

    nse_update_alert(actor);
    motion = actor->character;
    maxTurn = 3.0f * frame_get_seconds();
    minSpeed = 30.0f * frame_get_seconds();
    searchTurn = 2.0f * frame_get_seconds();
    accelerate = 200.0f * frame_get_seconds();
    decelerate = 1000.0f * frame_get_seconds();

    switch (actor->action_step) {
    case 0:
        if (actor->current_animation != 0x13e3) {
            nse_play_animation(actor, 0x13e3, 1);
        }
        actor->phase_timer = 0.0f;
        ++actor->action_step;
        /* Fall through. */
    case 1:
        if ((motion->speed += accelerate) > 300.0f) {
            motion->speed = 300.0f;
        }
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 150.0f;

        if ((actor->phase_timer += frame_get_seconds()) >= 5.0f) {
            float side;
            if ((math_random_int() >> 10) & 1) {
                side = 1.5707964f + motion->heading;
                if (!(side <= 3.1415927f)) {
                    side -= 6.2831855f;
                }
            } else {
                side = motion->heading - 1.5707964f;
                if (side <= -3.1415927f) {
                    side += 6.2831855f;
                }
            }

            math_heading_to_scaled_vector(&end, side, 2000.0f);
            sh3_vu_add4(&end, &start, &end);
            if (enemy_find_detour_by_angle(&hit, motion, &start, &end, 0.31415927f, 0.15707964f, 2000.0f)) {
                sh3_copy_quad(&end, &hit);
                enemy_offset_target_from_walls(&hit, motion, &start, &end, actor->body_radius);
                sh3_vec_direction(&start, &hit, &difference);
                actor->target_yaw = yaw = math_vector_heading(&difference);
                if (!enemy_turn_toward_angle(&yaw, motion->heading, yaw, searchTurn)) {
                    actor->action_step = 2;
                }
                motion->heading = yaw;
            }
            actor->phase_timer = 0.0f;
        } else {
            math_heading_to_scaled_vector(&end, motion->heading, 2000.0f);
            sh3_vu_add4(&end, &start, &end);
            switch (enemy_find_detour_along_wall(&hit, motion, &start, &end, 500.0f, 1500.0f)) {
            case 0:
                actor->phase_timer = 0.0f;
                actor->target_yaw = math_wrap_angle(motion->heading + 3.1415927f * (0.9f + 0.2f * math_random_float()));
                enemy_turn_toward_angle(&yaw, motion->heading, actor->target_yaw, maxTurn);
                motion->heading = yaw;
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
                enemy_turn_toward_angle(&yaw, motion->heading, yaw, maxTurn);
                motion->heading = yaw;
                break;
            }
        }
        break;
    case 2:
        if ((motion->speed -= decelerate) < minSpeed) {
            motion->speed = minSpeed;
        }
        if (enemy_turn_toward_angle(&yaw, motion->heading, actor->target_yaw, searchTurn)) {
            actor->action_step = 1;
        }
        motion->heading = yaw;
        break;
    case 3:
        if ((motion->speed += accelerate) > 300.0f) {
            motion->speed = 300.0f;
        }
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 150.0f;
        sh3_copy_quad(&end, &actor->target_position);
        end.v[1] -= 150.0f;
        switch (enemy_find_detour_eight_way(&hit, motion, &start, &end, 2000.0f * actor->sight_scale)) {
        case 0:
            actor->phase_timer = 0.0f;
            actor->target_yaw = math_wrap_angle(motion->heading + 3.1415927f * (0.9f + 0.2f * math_random_float()));
            enemy_turn_toward_angle(&yaw, motion->heading, actor->target_yaw, maxTurn);
            motion->heading = yaw;
            actor->action_step = 2;
            break;
        case 1:
            sh3_vec_direction(&start, &hit, &difference);
            enemy_turn_toward_angle(&yaw, motion->heading, math_vector_heading(&difference), maxTurn);
            motion->heading = yaw;
            break;
        case 2:
            sh3_vec_direction(&start, &hit, &difference);
            actor->target_yaw = math_vector_heading(&difference);
            enemy_turn_toward_angle(&yaw, motion->heading, actor->target_yaw, maxTurn);
            motion->heading = yaw;
            if (sh3_distance3(motion->position.v, actor->target_position.v) <= 600.0f) {
                actor->action_step = 1;
            }
            break;
        }
        break;
    }

    nse_set_walk_animation_speed(motion, 400.0f);
    motion->move_angle = motion->heading;
    nse_apply_velocity(actor);
    if (actor->character->type_variant == 12) {
        nse_try_gun_attack(actor, 1, 0.7f);
    } else {
        nse_try_melee_attack(actor, 1, 0.7f);
    }
    if (actor->active) {
        fieldOfView = 3.1384511f;
        if ((actor->cooldown -= frame_get_seconds()) <= 0.0f) {
            actor->active = 0;
        }
    } else {
        fieldOfView = 0.7853982f;
    }

    if (nse_can_hear_sound(&hit, actor)) {
        enemy_set_action(actor, 3);
        nse_set_alert(actor);
        sh3_copy_quad(&actor->target_position, &hit);
        actor->delay = 5.0f;
        actor->searchDelay = 0.0f;
    } else if (enemy_can_see_player_past_open_walls(motion, &motion->position, motion->heading, fieldOfView, 3000.0f * actor->sight_scale) ||
               nse_is_player_near(actor) || enemy_notices_flashlight(motion, 2500.0f)) {
        enemy_set_action(actor, 3);
        nse_set_alert(actor);
        player_get_position(&actor->target_position);
        actor->delay = 5.0f;
        actor->searchDelay = 0.0f;
    }
    nse_update_height(actor);
    nse_update_collision();
}

static inline int probe_route(Vector *hit, Model *motion, const Vector *origin,
                              const Vector *end, float wide, float narrow, const float *rangeScale)
{
    return enemy_find_detour_by_angle(hit, motion, origin, end, wide, narrow, 1500.0f * *rangeScale);
}
void nse_action_pursue(Actor2 *actor)
{
    extern int game_data_get_action_level(void);
    extern void nse_play_animation(Actor2 *, int, int);
    extern void nse_set_walk_animation_speed(Model *, float);
    extern void nse_apply_velocity(Actor2 *);
    extern void nse_try_gun_attack(Actor2 *, int, float);
    extern void nse_try_melee_attack(Actor2 *, int, float);
    extern void nse_update_collision(Actor2 *);
    Model *motion = actor->character;
    int fast = 0;
    Vector difference, hit, start, end, saved;
    float speed, turn, accelerate, distance, targetDistance, factor, yaw, change;

    distance = enemy_get_distance_to_player(&motion->position);
    if (distance >= 2000.0f && actor->current_animation == 0x13e3) {
        actor->action_step = 0;
        fast = 1;
    } else if (distance <= 500.0f && actor->current_animation == 0x13e5) {
        actor->action_step = 0;
        fast = 0;
    } else if (actor->current_animation == 0x13e5) {
        fast = 1;
    }
    if (fast) {
        speed = actor->run_speed;
        accelerate = 400.0f * frame_get_seconds();
    } else {
        speed = actor->walk_speed;
        accelerate = 200.0f * frame_get_seconds();
    }
    switch ((unsigned char)game_data_get_action_level()) {
    case 0:
    case 1:
        speed *= 1.2f;
        break;
    case 2:
        speed *= 1.01f;
        break;
    default:
        speed *= 1.01f;
        break;
    }
    turn = 2.8f * frame_get_seconds();
    if (!nse_is_on_screen((Vector *)&motion->position)) {
        switch ((unsigned char)game_data_get_action_level()) {
        case 0:
        case 1:
            speed *= 1.4f;
            break;
        case 2:
            speed *= 1.3f;
            break;
        default:
            speed *= 1.4f;
            break;
        }
    }

    motion->speed = speed;
    if (nse_can_hear_sound(&hit, (Actor_2604e0 *)actor)) {
        sh3_copy_quad(&actor->target_position, &hit);
        actor->delay = 5.0f;
    } else if (enemy_can_see_player_past_open_walls(motion, &motion->position, motion->heading, 0.7853982f, 3000.0f * actor->sight_scale) ||
               nse_is_player_near(actor) || enemy_notices_flashlight(motion, 2500.0f)) {
        player_get_position(&actor->target_position);
        actor->delay = 5.0f;
    }

    targetDistance = sh3_fpu_distance_xz(motion->position.v, actor->target_position.v);
    if (!(targetDistance <= 2000.0f)) {
        factor = 0.3f;
    } else if (targetDistance < 500.0f) {
        factor = 1.0f;
    } else {
        float span = 1500.0f;
        float weight = 0.7f;
        float upper = 1.0f;
        targetDistance -= 500.0f;
        factor = 0.3f + weight * (upper - targetDistance / span);
    }
    turn *= factor;

    switch (actor->action_step) {
    case 0:
        if (fast) {
            if (actor->current_animation != 0x13e5)
                nse_play_animation(actor, 0x13e5, 1);
        } else if (actor->current_animation != 0x13e3) {
            nse_play_animation(actor, 0x13e3, 1);
        }
        actor->disengage = 1.0f;
        ++actor->action_step;
        break;
    case 1:
        motion->speed += accelerate;
        actor->disengage -= frame_get_seconds();
        if (!(motion->speed <= speed))
            motion->speed = speed;
        if (actor->active) {
            actor->active = 0;
            actor->searchDelay = 0.0f;
        }
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 150.0f;
        sh3_copy_quad(&end, &actor->target_position);
        end.v[1] -= 150.0f;
        if (actor->searchDelay <= 0.0f || actor->delay == 5.0f) {
            actor->searchDelay = 1.0f;
            if (enemy_find_detour_eight_way(&hit, motion, &start, &end, 1500.0f * actor->sight_scale)) {
                float wide, narrow;
                wide = 0.7853982f;
                sh3_copy_quad(&saved, &hit);
                if (!probe_route(&hit, motion, &start, &end, wide, narrow = 0.3926991f,
                                 &actor->sight_scale))
                    sh3_transfer_quad(&saved, &hit);
                sh3_vec_direction(&motion->position, &hit, &difference);
                actor->searchYaw = math_vector_heading(&difference);
                enemy_turn_toward_angle(&yaw, motion->heading, actor->searchYaw, turn);
                motion->heading = yaw;
            } else {
                enemy_set_action(actor, 2);
                actor->active = 1;
                actor->cooldown = 2.0f;
            }
        }
        if (sh3_distance3(motion->position.v, actor->target_position.v) <= 600.0f) {
            actor->turnMode = 2;
            enemy_set_action(actor, 3);
            actor->action_step = 2;
        } else if (actor->disengage <= 0.0f) {
            if (!(math_random_float() <= 0.8f) && !nse_is_player_weapon_ranged()) {
                enemy_set_action(actor, 3);
                actor->action_step = 3;
                actor->disengage = 7.0f;
            } else {
                actor->disengage = 1.0f;
            }
        }
        actor->searchDelay -= frame_get_seconds();
        enemy_turn_toward_angle(&yaw, motion->heading, actor->searchYaw, turn);
        motion->heading = yaw;
        break;
    case 2:
        motion->speed = 0.0f;
        player_get_position(&actor->target_position);
        sh3_vec_direction(&motion->position, &actor->target_position, &difference);
        actor->searchYaw = math_vector_heading(&difference);
        enemy_turn_toward_angle(&yaw, motion->heading, actor->searchYaw, turn);
        change = angle_difference(yaw, motion->heading);
        motion->heading = yaw;
        if ((!(change <= 0.01f) || change < -0.01f) && actor->turnMode != 1) {
            if (actor->current_animation != 0x13e3)
                nse_play_animation(actor, 0x13e3, 1);
            actor->turnMode = 1;
        } else if (change < 0.001f && !(change <= -0.001f) && actor->turnMode) {
            if (actor->current_animation != 0x13e2)
                nse_play_animation(actor, 0x13e2, 1);
            actor->turnMode = 0;
        }
        if (!(sh3_distance3(motion->position.v, actor->target_position.v) <= 600.0f)) {
            enemy_set_action(actor, 2);
            nse_set_alert((S *)actor);
            actor->active = 1;
            actor->cooldown = 2.0f;
            actor->searchDelay = 0.0f;
        }
        break;
    case 3:
        motion->speed = 0.0f;
        player_get_position(&actor->target_position);
        sh3_vec_direction(&motion->position, &actor->target_position, &difference);
        actor->searchYaw = math_vector_heading(&difference);
        enemy_turn_toward_angle(&yaw, motion->heading, actor->searchYaw, turn);
        change = angle_difference(yaw, motion->heading);
        motion->heading = yaw;
        if (!(change <= 0.01f) || change < -0.01f) {
            if (actor->current_animation != 0x13e3)
                nse_play_animation(actor, 0x13e3, 1);
            actor->turnMode = 1;
        } else if (change < 0.001f && !(change <= -0.001f)) {
            if (actor->current_animation != 0x13e2)
                nse_play_animation(actor, 0x13e2, 1);
            actor->turnMode = 0;
        }
        actor->disengage -= frame_get_seconds();
        speed = actor->character->type_variant == 11 ? 1000.0f : 3000.0f;
        if (actor->disengage <= 0.0f || nse_is_player_weapon_ranged() || enemy_get_distance_to_player_xz(&motion->position) < speed)
            actor->action_step = 0;
        break;
    }

    if ((actor->delay -= frame_get_seconds()) <= 0.0f)
        enemy_set_action(actor, 2);
    if (fast) {
        nse_set_walk_animation_speed(motion, 1900.0f);
        motion->move_angle = motion->heading;
        nse_apply_velocity(actor);
    } else if (actor->action_step == 2) {
        motion->speed = 200.0f;
        nse_set_walk_animation_speed(motion, 400.0f);
        motion->speed = 0.0f;
        motion->move_angle = motion->heading;
        nse_apply_velocity(actor);
    } else {
        nse_set_walk_animation_speed(motion, 400.0f);
        motion->move_angle = motion->heading;
        nse_apply_velocity(actor);
    }
    if (actor->character->type_variant == 12)
        nse_try_gun_attack(actor, 1, 0.7f);
    else
        nse_try_melee_attack(actor, 1, 0.7f);
    nse_update_height(actor);
    nse_update_collision(actor);
}

void nse_action_raise_gun(Entity *p)
{
    extern int sound_se_play_at(int,void *,int,int,float,float);
    extern void nse_play_animation(Entity *,int,int);
    extern void nse_apply_velocity(Entity *);
    float *a=p->character;
    frame_get_seconds();
    switch(p->action_step){
    case 0:
        nse_play_animation(p,0x13e9,1);
        a[0x104/4]=0.0f;
        ++p->action_step;
        break;
    case 1:
        character_set_animation_speed(a,0x200);
        ++p->action_step;
        break;
    case 2:
        if(character_is_animation_finished(a)){
            enemy_set_action(p,0xb);
            player_get_position(p->target_position);
            sound_se_play_at(0x2b38,a+8,0,0,1.0f,10000.0f);
        }
        break;
    }
    nse_apply_velocity(p);
    nse_update_height((Actor2 *)p);
    nse_update_collision((Actor2 *)p);
}

void nse_action_aim_gun(S *actor)
{
    extern float enemy_get_distance_to_player(const Vector *);
    extern void nse_set_alert(S *);
    extern void nse_play_animation(S *, int, int);
    extern void character_set_animation_speed(Motion_261b00 *, int);
    extern int enemy_can_see_player_unobstructed(Motion_261b00 *, const Vector *, float, float, float);
    extern int character_get_animation_frame(Motion_261b00 *);
    extern void nse_update_collision(void);
    Motion_261b00 *motion = actor->character;
    float turn = (2.8f * frame_get_seconds()) / 2.0f;
    switch (actor->action_step) {
    case 0:
        if (!actor->canTrack || !(actor->cooldown <= 0.0f) ||
            !(enemy_get_distance_to_player(&motion->position) < 3000.0f)) {
            enemy_set_action(actor, 12);
            nse_set_alert(actor);
        } else {
            ++actor->action_step;
        }
                actor->timer = 3.0f;
        actor->headingTolerance = 0.08726646f;
        actor->attempts = 0;
        actor->eventCount = 0;
        nse_play_animation(actor, 0x13fe, 1);
        break;
    case 1:
    {
        Vector difference;
        float heading;
        character_set_animation_speed(motion, 0x200);
        player_get_position(&actor->target_position);
        sh3_vec_direction(&motion->position, &actor->target_position, &difference);
        actor->targetHeading = math_vector_heading(&difference);
        enemy_turn_toward_angle(&heading, motion->heading, actor->targetHeading, turn);
        motion->heading = heading;
        if (!enemy_test_shared_flags(0x9e) &&
            enemy_can_see_player_unobstructed(motion, &motion->position, motion->heading, 0.04712389f, 2500.0f) &&
            !(sh3_unary_abs(motion->heading - actor->lastHeading) <= actor->headingTolerance)) {
            actor->lastHeading = motion->heading;
            ++actor->attempts;
            ++actor->action_step;
        } else if (!actor->canTrack || actor->timer <= 0.0f || actor->attempts >= 4 ||
                   !(enemy_get_distance_to_player(&motion->position) < 3000.0f) || enemy_test_shared_flags(0x9e)) {
            enemy_set_action(actor, 12);
            nse_set_alert(actor);
            actor->cooldown = 2.0f;
        }
        actor->headingTolerance -= 0.0008726646f;
        if (!(actor->timer <= 0.0f)) {
            float delta = frame_get_seconds();
            actor->timer -= delta;
        }
        if (((unsigned short)character_get_animation_frame(motion) >= 8 && actor->eventCount == 0) ||
            ((unsigned short)character_get_animation_frame(motion) >= 16 && actor->eventCount == 1)) {
            sound_se_play_at(0x429f, &motion->position, 0, 0, 1.0f, 10000.0f);
            ++actor->eventCount;
            if (actor->eventCount == 2)
                actor->eventCount = 0;
        }
        break;
    }
    case 2:
        enemy_set_action(actor, 9);
        break;
    }
    nse_apply_velocity((Object_265eb0 *)actor);
    nse_update_height((Actor2 *)actor);
    nse_update_collision();
}

void nse_action_lower_gun(Entity_261ea0 *p)
{
    extern void nse_play_animation(Entity_261ea0 *,int,int);
    float *a=p->character;
    frame_get_seconds();
    switch(p->action_step){
    case 0:
        nse_play_animation(p,0x13eb,1);
        a[0x104/4]=0.0f;
        ++p->action_step;
        break;
    case 1:
        character_set_animation_speed(a,-0x200);
        ++p->action_step;
        break;
    case 2:
        if(character_is_animation_finished(a)){
            p->scale=2.0f;
            enemy_set_action(p,5);
            p->phase_timer=5.0f;
        }
        break;
    }
    nse_apply_velocity((Object_265eb0 *)p);
    nse_update_height((Actor2 *)p);
    nse_update_collision((Actor2 *)p);
}

static inline int inRange(float radius, Character *ent, float angle)
{
    return enemy_can_see_player_unobstructed(ent, ent->position.v, ent->rotation.v[1], angle, radius);
}
void nse_try_melee_attack(Obj *a0, int unused2, float unused3) {
    Character *ent = a0->character;
    if (a0->f8c <= 0.0f) {
        if (!(math_random_float() <= a0->f88)) {
            a0->f8c = a0->f90;
            return;
        }
        if (!enemy_test_shared_flags(0x9e)) {
            float radius;
            if (inRange(radius = 750.0f, ent, 0.7853982f)) {
                enemy_set_action(a0, 6);
                a0->alert_level = 2;
            } else if (enemy_can_see_player_unobstructed(ent, ent->position.v, ent->rotation.v[1], 0.12566371262073517f, radius = 1000.0f)) {
                enemy_set_action(a0, 7);
                a0->alert_level = 2;
            }
        }
    }
    if (!(a0->f8c <= 0.0f)) {
        a0->f8c -= frame_get_seconds();
    }
}

void nse_try_gun_attack(Obj_2620b0 *a0, int unused2, float unused3) {
    Character *ent = a0->character;
    if (a0->f8c <= 0.0f) {
        if (math_random_float() > a0->f88) {
            a0->f8c = a0->f90;
            return;
        }
        if (!enemy_test_shared_flags(0x9e)) {
            if (inRange(550.0f, ent, 0.7853982f)) {
                enemy_set_action(a0, 8);
                a0->alert_level = 2;
            } else if (enemy_can_see_player_unobstructed(ent, ent->position.v, ent->rotation.v[1], 0.04712389f, 2500.0f) &&
                       a0->f133 != 0 && a0->fbc <= 0.0f &&
                       enemy_get_distance_to_player(ent->position.v) >= 900.0f) {
                enemy_set_action(a0, 10);
                a0->fc8 = 3.1415927f + ent->rotation.v[1];
                a0->alert_level = 2;
            }
        }
    }
    if (a0->f8c > 0.0f) {
        a0->f8c -= frame_get_seconds();
    }
    if (a0->fbc > 0.0f) {
        a0->fbc -= frame_get_seconds();
    }
}

void nse_action_lunge_attack(Actor2 *actor)
{
    extern void nse_play_animation(Actor2 *, int, int);
    extern void nse_update_collision_offset(Actor2 *, int);
    extern void character_set_animation_speed(Model *, int);
    extern int battle_queue_attack(Model *, int, int, int);
    extern unsigned short character_get_animation_frame(Model *);
    extern void nse_move_local(Model *, Vector *);
    extern int sound_se_play_at(int, Vector *, int, int, float, float);
    extern void enemy_set_action(Actor2 *, int);
    extern void nse_update_collision(Actor2 *);
    Model *skeleton = actor->character;
    float elapsed = 1000.0f * frame_get_seconds();

    switch (actor->action_step) {
    case 0:
        nse_play_animation(actor, 0x13e8, 1);
        battle_clear_hit(skeleton);
        sound_se_play_at(0x429e, &skeleton->position, 0, 0, 1.0f, 10000.0f);
        actor->eventCount = 0;
        actor->secondaryEvent = 0;
        ++actor->action_step;
        break;
    case 1:
        character_set_animation_speed(skeleton, -0x200);
        skeleton->speed -= elapsed;
        if (skeleton->speed < 0)
            skeleton->speed = 0;
        ++actor->action_step;
        break;
    case 2:
        battle_queue_attack(skeleton, 0, 0x8f, 0);
        if (character_get_animation_frame(skeleton) >= 7 && character_get_animation_frame(skeleton) < 14) {
            Vector motion;
            sh3_vu_origin(&motion);
            motion.v[2] = 1000.0f * frame_get_seconds();
            nse_move_local(skeleton, &motion);
        }
        nse_update_collision_offset(actor, 0x13e8);
        skeleton->speed -= elapsed;
        if (skeleton->speed < 0)
            skeleton->speed = 0;
        if ((character_get_animation_frame(skeleton) >= 10 && actor->eventCount == 0) ||
            (character_get_animation_frame(skeleton) >= 22 && actor->eventCount == 1)) {
            sound_se_play_at(0x429f, &skeleton->position, 0, 0, 1.0f, 10000.0f);
            ++actor->eventCount;
        }
        if (character_get_animation_frame(skeleton) >= 12 && actor->secondaryEvent == 0) {
            sound_se_play_at(0x429e, &skeleton->position, 0, 0, 1.0f, 10000.0f);
            ++actor->secondaryEvent;
        }
        if (character_is_animation_finished(skeleton)) {
            actor->state_value = 2.0f;
            enemy_set_action(actor, 5);
            actor->phase_timer = 5.0f;
        }
        break;
    }

    nse_update_height(actor);
    nse_update_collision(actor);
}

void nse_action_gun_melee_attack(State *state)
{
    extern void nse_play_animation(State *, int, int);
    extern void character_set_animation_speed(Character *, int);
    extern void battle_attack_clear(Character *, int);
    extern int battle_queue_attack(Character *, int, int, int);
    extern float enemy_get_angle_to_player(Vector *);
    extern int enemy_turn_toward_angle(float *, float, float, float);
    extern int character_get_animation_frame(Character *);
    extern void nse_move_local(Character *, Vector *);
    extern void nse_update_collision_offset(State *, int);
    extern int sound_se_play_at(int, Vector *, int, int, float, float);
    extern void nse_apply_velocity(State *);
    Character *actor = state->character;
    float desiredHeading, heading;
    Vector move;
    float rate;

    rate = 1000.0f * frame_get_seconds();

    switch (state->action_step) {
    case 0:
        actor->speed = 0.0f;
        nse_play_animation(state, 0x13e7, 1);
        battle_clear_hit(actor);
        state->played = 0;
        ++state->action_step;
        break;
    case 1:
        character_set_animation_speed(actor, -0x200);
        actor->speed -= rate;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        ++state->action_step;
        break;
    case 2:
        battle_attack_clear(actor, 0);
        battle_queue_attack(actor, 0, 0x90, 0);
        if (state->rotate) {
            desiredHeading = enemy_get_angle_to_player(&actor->position);
            enemy_turn_toward_angle(&heading, actor->rotation.v[1], desiredHeading, 2.8f * frame_get_seconds());
            actor->rotation.v[1] = heading;
        }
        if ((unsigned short)character_get_animation_frame(actor) > 0 && (unsigned short)character_get_animation_frame(actor) < 17) {
            sh3_vu_origin(&move);
            move.v[2] = 250.0f * frame_get_seconds();
            nse_move_local(actor, &move);
        }
        nse_update_collision_offset(state, 0x13e7);
        actor->speed -= rate;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if ((unsigned short)character_get_animation_frame(actor) >= 14 && state->played == 0) {
            sound_se_play_at(0x429e, &actor->position, 0, 0, 1.0f, 10000.0f);
            ++state->played;
        }
        if (character_is_animation_finished(actor)) {
            state->response = 2.0f;
            enemy_set_action(state, 5);
            state->phase_timer = 5.0f;
        }
        break;
    }
    nse_apply_velocity(state);
    nse_update_height((Actor2 *)state);
    nse_update_collision((Actor2 *)state);
}

void nse_action_fire_gun(Obj_262a80 *a0) {
    extern void nse_play_animation(Obj_262a80 *, int, int);
    extern int character_get_animation_frame(void *);
    extern int sound_se_play_at(int, void *, int, int, float, float);
    extern int battle_queue_attack(void *, int, int, int);
    extern void nse_update_collision_offset(Obj_262a80 *, int);
    extern void nse_set_alert(Obj_262a80 *);
    char *ent = a0->character;
    frame_get_seconds();
    switch (a0->action_step) {
    case 0:
        nse_play_animation(a0, 0x13ea, 1);
        battle_clear_hit(ent);
        a0->f134 = 1;
        a0->action_step++;
        break;
    case 1: {
        unsigned short frame = character_get_animation_frame(ent);
        if (1 >= frame)
            goto update;
        if (a0->f134) {
            sound_se_play_at(0x2b14, ent + 0x20, 0, 0, 1.0f, 10000.0f);
            battle_queue_attack(ent, 0, 0x91, 0);
            a0->f134 = 0;
        }
update:
        nse_update_collision_offset(a0, 0x13ea);
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 0xc);
            nse_set_alert(a0);
            a0->f8c = a0->f90;
            a0->f133--;
        }
        break;
    }
    }
    nse_update_height((Actor2 *)a0);
    nse_update_collision((Actor2 *)a0);
}

void nse_action_flinch_front(Entity2 *p)
{
    extern void nse_play_animation(Entity2 *,int,int);
    float *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step){
    case 0:
        nse_play_animation(p,0x13ec,1);
        a[0x104/4]=0.0f;
        ++p->action_step;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(!(character_get_animation_frame(a)<0x7)) ++p->action_step;
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,p->input);
        if(character_is_animation_finished(a)){
            p->event=1;
            enemy_set_action(p,3);
            enemy_set_state(p,0);
            p->input=0;
        }
        if(a[0x19c/4]<=0.0f || !(p->accumulated_damage<p->damage_threshold)){
            enemy_set_action(p,0x16);
            enemy_set_state(p,6);
        }
        break;
    }
    nse_update_height((Actor2 *)p);
    nse_update_collision((Actor2 *)p);
}

void nse_action_flinch_back(Entity2 *p)
{
    extern void nse_play_animation(Entity2 *,int,int);
    float *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step){
    case 0:
        nse_play_animation(p,0x13ed,1);
        a[0x104/4]=0.0f;
        ++p->action_step;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(!(character_get_animation_frame(a)<0x7)) ++p->action_step;
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,p->input);
        if(character_is_animation_finished(a)){
            p->event=1;
            enemy_set_action(p,3);
            enemy_set_state(p,0);
            p->input=0;
        }
        if(a[0x19c/4]<=0.0f || !(p->accumulated_damage<p->damage_threshold)){
            enemy_set_action(p,0x16);
            enemy_set_state(p,6);
        }
        break;
    }
    nse_update_height((Actor2 *)p);
    nse_update_collision((Actor2 *)p);
}

void nse_action_flinch_front_rapid(Entity_262ed0 *p)
{
    extern void nse_play_animation(Entity_262ed0 *,int,int);
    float *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step){
    case 0:
        nse_play_animation(p,0x13ec,0);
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
        }
        break;
    }
    nse_update_height((Actor2 *)p);
    nse_update_collision((Actor2 *)p);
}

void nse_action_flinch_back_rapid(Entity_262ed0 *p)
{
    extern void nse_play_animation(Entity_262ed0 *,int,int);
    float *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step){
    case 0:
        nse_play_animation(p,0x13ed,0);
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
        }
        break;
    }
    nse_update_height((Actor2 *)p);
    nse_update_collision((Actor2 *)p);
}

void nse_action_stagger_backward(State_2631f0 *state)
{
    extern void nse_play_animation(State_2631f0 *, int, int);
    extern int character_get_animation_frame(Character *);
    extern void nse_move_local(Character *, const Vector *);
    extern int sound_se_play_at(int, const float *, int, int, float, float);
    Character *actor = state->character;
    float elapsed = 1000.0f * frame_get_seconds();

    switch (state->action_step) {
    case 0:
        actor->speed = 0.0f;
        if (actor->damage.health <= 0.0f || !(state->accumulated_damage < state->damage_threshold)) {
            enemy_set_action(state, 23);
            enemy_set_state(state, 6);
            break;
        }
        nse_play_animation(state, 5102, 1);
        state->sound = 0;
        ++state->action_step;
        /* fall through */
    case 1:
        actor->speed -= elapsed;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        ++state->action_step;
        break;
    case 2:
        actor->speed -= elapsed;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;

        if ((unsigned short)character_get_animation_frame(actor) > 0 &&
            (unsigned short)character_get_animation_frame(actor) < 10) {
            Vector impulse;
            sh3_vu_origin(&impulse);
            impulse.v[2] = -(500.0f * frame_get_seconds());
            nse_move_local(actor, &impulse);
        }
        if (((unsigned short)character_get_animation_frame(actor) >= 6 && state->sound == 0) ||
            ((unsigned short)character_get_animation_frame(actor) >= 31 && state->sound == 1)) {
            sound_se_play_at(0x429f, actor->position.v, 0, 0, 1.0f, 10000.0f);
            ++state->sound;
        }
        if (character_is_animation_finished(actor)) {
            state->finished = 1;
            enemy_set_action(state, 3);
            enemy_set_state(state, 0);
        }
        break;
    }
    nse_update_height((Actor2 *)state);
    nse_update_collision((Actor2 *)state);
}

void nse_action_stagger_right(Actor2 *actor)
{
    extern void nse_play_animation(Actor2 *, int, int);
    extern void character_set_animation_speed(Model *, int);
    extern int character_get_animation_frame(Model *);
    extern void nse_move_local(Model *, const Vector *);
    Model *motion = actor->character;
    float elapsed = 1000.0f * frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        nse_play_animation(actor, 0x13f0, 1);
        motion->speed = 0.0f;
        actor->eventCount = 0;
        ++actor->action_step;
    case 1:
        if ((motion->speed -= elapsed) < 0.0f)
            motion->speed = 0.0f;
        if ((unsigned short)character_get_animation_frame(motion) >= 7)
            ++actor->action_step;
        break;
    case 2:
        if ((motion->speed -= elapsed) < 0.0f)
            motion->speed = 0.0f;
        character_set_animation_speed(motion, actor->speed);
        if (character_is_animation_finished(motion)) {
            actor->active = 1;
            enemy_set_action(actor, 3);
            enemy_set_state(actor, 0);
        }
        if (((unsigned short)character_get_animation_frame(motion) >= 8 && actor->eventCount == 0) ||
            ((unsigned short)character_get_animation_frame(motion) >= 11 && actor->eventCount == 1) ||
            ((unsigned short)character_get_animation_frame(motion) >= 33 && actor->eventCount == 2)) {
                        sound_se_play_at(0x429f, &motion->position, 0, 0, 1.0f, 10000.0f);
            ++actor->eventCount;
        }
        if (motion->health <= 0.0f || !(actor->accumulated_damage < actor->damage_threshold)) {
            enemy_set_action(actor, 22);
            enemy_set_state(actor, 6);
        }
        break;
    }
    if ((unsigned short)character_get_animation_frame(motion) > 0 &&
        (unsigned short)character_get_animation_frame(motion) < 7) {
        Vector step;
        sh3_vu_origin(&step);
        step.v[0] = 500.0f * frame_get_seconds();
        nse_move_local(motion, &step);
    }
    if ((unsigned short)character_get_animation_frame(motion) < 5) {
        Vector step;
        sh3_vu_origin(&step);
        step.v[2] = -250.0f * frame_get_seconds();
        nse_move_local(motion, &step);
    }
    nse_update_height(actor);
    nse_update_collision(actor);
}

static inline void playCue(float range, float *position)
{
    sound_se_play_at(0x429f, (const Vector *)position, 0, 0, 1.0f, range);
}
void nse_action_stagger_heavy(Entity_263c40 *p)
{
    extern void nse_play_animation(Entity_263c40 *,int,int);
    Character *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step){
    case 0:
        if(p->current_animation!=0x13f2) nse_play_animation(p,0x13f2,1);
        a->speed=0.0f;
        p->cues=0;
        ++p->action_step;
    case 1:
        a->speed-=amount;
        if(a->speed<0.0f) a->speed=0.0f;
        if(character_get_animation_frame(a)>=5) ++p->action_step;
        break;
    case 2:
        a->speed-=amount;
        if(a->speed<0.0f) a->speed=0.0f;
        character_set_animation_speed(a,p->first);
        if(character_is_animation_finished(a)){
            p->event=1;
            enemy_set_action(p,3);
            enemy_set_state(p,0);
            p->first=0;
        }
        if((character_get_animation_frame(a)>=4 && p->cues==0) || (character_get_animation_frame(a)>=31 && p->cues==1)){
            float range;
            playCue(range = 10000.0f, a->position.v);
            p->cues++;
        }
        if(a->damage.health<=0.0f || !(p->accumulated_damage<p->damage_threshold)){
            enemy_set_action(p,0x19);
            enemy_set_state(p,6);
        }
        break;
    }
    nse_update_height((Actor2 *)p);
    nse_update_collision((Actor2 *)p);
}

void nse_action_collapse(Entity_263e70 *p)
{
    extern void nse_play_animation(Entity_263e70 *,int,int);
    float *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step) {
    case 0:
        nse_play_animation(p,0x13f3,1);
        ++p->action_step;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,-0x200);
        ++p->action_step;
        break;
    case 2:
        nse_update_collision_offset((Object_25ffc0 *)p,0x13f3);
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(character_is_animation_finished(a)) {
            if(a[0x19c/4]<=0.0f) {
                enemy_set_action(p,0x23);
                enemy_set_state(p,0xc);
            } else {
                enemy_set_action(p,0x1b);
                enemy_set_state(p,9);
                p->turn=0;
                p->flash=enemy_get_down_time(a,30.0f);
                p->active=1;
            }
        }
        break;
    }
    nse_update_height((Actor2 *)p);
    nse_update_collision((Actor2 *)p);
}

void nse_action_knockdown_backward(Actor2 *actor)
{
    extern void nse_play_animation(Actor2 *, int, int);
    extern int character_get_animation_frame(Model *);
    extern void nse_move_local(Model *, const Vector *);
    Model *motion = actor->character;
    float elapsed = 1000.0f * frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        nse_play_animation(actor, 0x13f4, 1);
        ++actor->action_step;
    case 1:
        if ((motion->speed -= elapsed) < 0.0f)
            motion->speed = 0.0f;
        character_set_animation_speed(motion, -0x100);
        ++actor->action_step;
        break;
    case 2:
        nse_update_collision_offset((Object_25ffc0 *)actor, 0x13f4);
        if ((motion->speed -= elapsed) < 0.0f)
            motion->speed = 0.0f;
        if ((unsigned short)character_get_animation_frame(motion) > 0 &&
            (unsigned short)character_get_animation_frame(motion) < 6) {
            Vector step;
            sh3_vu_origin(&step);
            step.v[2] = -(2500.0f * frame_get_seconds());
            nse_move_local(motion, &step);
        }
        if (character_is_animation_finished(motion)) {
            if (motion->health <= 0.0f) {
                enemy_set_action(actor, 34);
                enemy_set_state(actor, 12);
            } else {
                enemy_set_action(actor, 26);
                enemy_set_state(actor, 7);
                actor->reactionTimer = 0;
                actor->response = enemy_get_down_time(motion, 30.0f);
                actor->reacting = 1;
            }
        }
        break;
    }
    nse_update_height(actor);
    nse_update_collision(actor);
}

void nse_action_knockdown_forward(Actor2 *actor)
{
    extern void nse_play_animation(Actor2 *, int, int);
    extern int character_get_animation_frame(Model *);
    extern void nse_move_local(Model *, const Vector *);
    Model *motion = actor->character;
    float elapsed = 1000.0f * frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        nse_play_animation(actor, 0x13f5, 1);
        ++actor->action_step;
    case 1:
        if ((motion->speed -= elapsed) < 0.0f)
            motion->speed = 0.0f;
        character_set_animation_speed(motion, -0x100);
        ++actor->action_step;
        break;
    case 2:
        nse_update_collision_offset((Object_25ffc0 *)actor, 0x13f5);
        if ((motion->speed -= elapsed) < 0.0f)
            motion->speed = 0.0f;
        if ((unsigned short)character_get_animation_frame(motion) > 0 &&
            (unsigned short)character_get_animation_frame(motion) < 6) {
            Vector step;
            sh3_vu_origin(&step);
            step.v[2] = 2500.0f * frame_get_seconds();
            nse_move_local(motion, &step);
        }
        if (character_is_animation_finished(motion)) {
            if (motion->health <= 0.0f) {
                enemy_set_action(actor, 35);
                enemy_set_state(actor, 12);
            } else {
                enemy_set_action(actor, 27);
                enemy_set_state(actor, 9);
                actor->reactionTimer = 0;
                actor->response = enemy_get_down_time(motion, 30.0f);
                actor->reacting = 1;
            }
        }
        break;
    }
    nse_update_height(actor);
    nse_update_collision(actor);
}

void nse_action_collapse_forward(Entity_263e70 *p)
{
    extern void nse_play_animation(Entity_263e70 *,int,int);
    float *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step) {
    case 0:
        nse_play_animation(p,0x13f6,1);
        ++p->action_step;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,-0x200);
        ++p->action_step;
        break;
    case 2:
        nse_update_collision_offset((Object_25ffc0 *)p,0x13f6);
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(character_is_animation_finished(a)) {
            if(a[0x19c/4]<=0.0f) {
                enemy_set_action(p,0x23);
                enemy_set_state(p,0xc);
            } else {
                enemy_set_action(p,0x1b);
                enemy_set_state(p,9);
                p->turn=0;
                p->flash=enemy_get_down_time(a,30.0f);
                p->active=1;
            }
        }
        break;
    }
    nse_update_height((Actor2 *)p);
    nse_update_collision((Actor2 *)p);
}

void nse_action_lie_face_up(Entity2 *p)
{
    extern void nse_play_animation(Entity2 *,int,int);
    extern void nse_apply_velocity(Entity2 *);
    float *a=p->character;
    float amount;
    float delta,timer,speed;
    amount=frame_get_seconds()*1000.0f;
    switch(p->action_step){
    case 0:
        nse_play_animation(p,5112,1);
        enemy_set_flags(a,8);
        ++p->action_step;
    case 1:
        speed=a[0x104/4]-amount;
        a[0x104/4]=speed;
        if(speed<75.0f) a[0x104/4]=75.0f;
        a[0x110/4]=nse_get_lying_heading((Pose_2647d0 *)a);
        delta=frame_get_seconds();
        timer=p->timer_d4+delta;
        p->timer_d4=timer;
        if(!(timer<p->limit_b4)){
            enemy_set_action(p,32);
            enemy_set_state(p,0xb);
            enemy_clear_flags(a,8);
        }
        break;
    }
    if(nse_is_blocked_ahead((Object_264900 *)a)) a[0x104/4]=0.0f;
    else nse_apply_velocity(p);
    nse_update_height((Actor2 *)p);
    nse_update_collision((Actor2 *)p);
}

void nse_action_lie_face_down(Entity2 *p)
{
    extern void nse_play_animation(Entity2 *,int,int);
    extern void nse_apply_velocity(Entity2 *);
    float *a=p->character;
    float amount;
    float delta,timer,speed;
    amount=frame_get_seconds()*1000.0f;
    switch(p->action_step){
    case 0:
        nse_play_animation(p,5115,1);
        enemy_set_flags(a,8);
        ++p->action_step;
    case 1:
        speed=a[0x104/4]-amount;
        a[0x104/4]=speed;
        if(speed<75.0f) a[0x104/4]=75.0f;
        a[0x110/4]=nse_get_lying_heading((Pose_2647d0 *)a);
        delta=frame_get_seconds();
        timer=p->timer_d4+delta;
        p->timer_d4=timer;
        if(!(timer<p->limit_b4)){
            enemy_set_action(p,33);
            enemy_set_state(p,0xb);
            enemy_clear_flags(a,8);
        }
        break;
    }
    if(nse_is_blocked_ahead((Object_264900 *)a)) a[0x104/4]=0.0f;
    else nse_apply_velocity(p);
    nse_update_height((Actor2 *)p);
    nse_update_collision((Actor2 *)p);
}

float nse_get_lying_heading(const Pose_2647d0 *pose)
{
    Vector point, direction;
    AlignedMatrix poseTransform;
    Matrix jointTransform;
    const Joint_2647d0 *joint;
    int i;
    poseTransform.elements = pose->world_matrix;
    for (i = 0, joint = pose->first_joint; i < 9; ++i)
        joint = joint->next;
    sh3_copy_matrix4(&jointTransform, &joint->transform);
    sh3_copy_quad(&point, &joint->transform.row[3]);
    jointTransform.row[3].v[3] = 1.0f;
    jointTransform.row[3].v[2] = 0.0f;
    jointTransform.row[3].v[1] = 0.0f;
    jointTransform.row[3].v[0] = 0.0f;
    sh3_vu_transform4(&point, &poseTransform, &point);
    sh3_vec_direction(&pose->position, &point, &direction);
    return math_vector_heading(&direction);
}

int nse_is_blocked_ahead(Object_264900 *object)
{
    Hit result;
    Vector base;
    Vector end;
    Vector raised;

    sh3_copy_quad(&base, &object->position);
    base.v[1] -= 150.0f;
    math_heading_to_scaled_vector(&end, object->move_angle, 750.0f);
    sh3_vu_add4(&end, &base, &end);
    enemy_trace_line(&result, object, &base, &end);
    if ((*(unsigned int *)&result.kind) == 0) {
        sh3_copy_quad(&raised, &end);
        raised.v[1] += 200.0f;
        collision_ray_test_floor(&result, object, &end, &raised);
        return (*(unsigned int *)&result.kind) == 0;
    }
    return 1;
}

void nse_action_get_up_face_up(Entity_2649d0 *p)
{
    extern void nse_play_animation(Entity_2649d0 *,int,int);
    float *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step){
    case 0:
        nse_play_animation(p,0x13f7,1);
        if(p->active==2) sound_se_stop(0x429b,p->sound);
        p->active=0;
        ++p->action_step;
    case 1:
        nse_update_collision_offset((Object_25ffc0 *)p,0x13f7);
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
    nse_update_height((Actor2 *)p);
    nse_update_collision((Actor2 *)p);
}

static inline void playAtRange(float distance, int sound, void *position, float gain)
{
    extern int sound_se_play_at(int, void *, int, int, float, float);
    sound_se_play_at(sound, position, 0, 0, gain, distance);
}
void nse_action_get_up_face_down(Obj_264af0 *a0) {
    extern void nse_play_animation(Obj_264af0 *, int, int);
    extern int character_get_animation_frame(Character *);
    extern void nse_update_collision(void);
    Character *ent = a0->f04;
    float dec = 1000.0f * frame_get_seconds();
    switch (a0->f15c) {
    case 0:
        nse_play_animation(a0, 0x13fa, 1);
        if (a0->f13a == 2) {
            sound_se_stop(0x429b, (void *)a0->fec);
        }
        a0->f13a = 0;
        a0->f137 = 0;
        a0->f15c++;
    case 1:
        nse_update_collision_offset((Object_25ffc0 *)a0, 0x13fa);
        ent->speed -= dec;
        if (ent->speed < 0.0f) {
            ent->speed = 0.0f;
        }
        character_set_animation_speed(ent, a0->f112);
        if (((unsigned short)character_get_animation_frame(ent) >= 0x21 && a0->f137 == 0) ||
            ((unsigned short)character_get_animation_frame(ent) >= 0x2a && a0->f137 == 1)) {
            float radius;
            playAtRange(radius = 10000.0f, 0x429f, ent->position.v, 1.0f);
            a0->f137++;
        }
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 3);
            enemy_set_state(a0, 0);
            a0->f58 = 0;
            a0->f110 = 0;
            a0->f112 = 0;
            a0->f130 = 1;
            a0->f98 = 0;
        }
        break;
    }
    nse_update_height((Actor2 *)a0);
    nse_update_collision();
}

void nse_action_hit_face_up(Entity2 *p)
{
    extern void nse_play_animation(Entity2 *,int,int);
    extern void nse_update_collision(void);
    float *a=p->character;
    switch(p->action_step) {
    case 0:
        nse_play_animation(p,5113,1);
        ++p->action_step;
    case 1:
        ++p->action_step;
        break;
    case 2: {
        float delta, timer;
        delta=frame_get_seconds();
        timer=p->timer_d4+delta;
        p->timer_d4=timer;
        if(!(timer<p->limit_b4)) {
            enemy_set_action(p,32);
            enemy_set_state(p,0xb);
            enemy_clear_flags(a,8);
        } else if(!(character_get_animation_frame(a)<2)) {
            enemy_set_action(p,26);
            enemy_set_state(p,7);
        }
        break;
    }
    }
    if(a[0x19c/4]<=0.0f) {
        if(p->active==2) sound_se_stop(0x429b,p->sound);
        p->active=0;
        enemy_set_action(p,34);
        enemy_set_state(p,0xc);
    }
    nse_update_height((Actor2 *)p);
    nse_update_collision();
}

static inline int canRecover(Controller *ctrl)
{
    return ctrl->character->hit.max_health > ctrl->character->hit.health;
}

static inline int overLimit(Controller *ctrl)
{
    return ctrl->character->hit.max_health < ctrl->character->hit.health;
}

static inline void recover(Controller *ctrl, float value)
{
    float *health;
    int result;
    result = canRecover(ctrl);
    health = &ctrl->character->hit.health;
    if (result) {
        *health += value;
        result = overLimit(ctrl);
        health = &ctrl->character->hit.health;
        if (result) *health = ctrl->character->hit.max_health;
    }
}

/* SH3_RODATA 0x003c5b10 */
/* SH3_RODATA 0x003c5b40 */
/* SH3_RODATA 0x003c5b70 */
/* SH3_RODATA 0x003c5b90 */
/* SH3_RODATA 0x003c5bc0 */
void nse_handle_damage(Controller *ctrl)
{
    extern void enemy_set_state(Controller *,int);
    extern void enemy_set_action(Controller *,int);
    extern void player_get_position(Vector *);
    extern int sound_se_play_at(int,Vector *,int,int,float,float);
    extern void nse_clear_shared_flag_6(Controller *);
    extern int nse_check_stagger(Controller *);
    extern void nse_show_hit_blood(Controller *,HitView *,Vector *,Entity_25e4e0 *,int);
    Entity_25e4e0 *actor;
    HitView *hit;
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
        recover(ctrl, ctrl->health_regen_rate * frame_get_seconds());
        /* fall through */
    case 1:
    case 2:
    case 3:
    case 4:
        type = battle_attack_get_hit_type(hit->hit_attack);
        switch (type) {
        case 1:
            nse_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->accumulated_damage += hit->hit_force;
            ctrl->stagger_damage += hit->hit_force;
            ctrl->last_hit_type = hit->hit_attack;
            result = nse_check_stagger(ctrl);
            if (result != 0) {
                value = math_vector_heading((const Vector *)&hit->hit_direction);
                value = math_wrap_angle(value - actor->rotation.v[1]);
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_action(ctrl,0xd);
                }
                else {
                    enemy_set_action(ctrl,0xe);
                }
                enemy_set_state(ctrl,1);
                nse_set_alert_hurt((struct S_25e4c0 *)ctrl);
                if (hit->hit_attack == 0x25) {
                    ctrl->dx = -1024;
                    ctrl->dz = -1024;
                }
                else {
                    ctrl->dx = 0;
                    ctrl->dz = -512;
                }
                player_get_position(&ctrl->target_position);
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x429c,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            if (hit->hit_attack == 0x25) {
                effect_request_hit_impact(hit,&hit->hit_direction,0);
            }
            else {
                nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
            }
            break;
        case 2:
            nse_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->accumulated_damage += hit->hit_force;
            ctrl->stagger_damage += hit->hit_force;
            ctrl->last_hit_type = hit->hit_attack;
            result = nse_check_stagger(ctrl);
            if (result != 0) {
                value = math_vector_heading((const Vector *)&hit->hit_direction);
                value = math_wrap_angle(value - actor->rotation.v[1]);
                if (ctrl->state == 4) break;
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_action(ctrl,0xd);
                }
                else {
                    enemy_set_action(ctrl,0xe);
                }
                enemy_set_state(ctrl,4);
                nse_set_alert_hurt((struct S_25e4c0 *)ctrl);
                ctrl->dz = -512;
                ctrl->dx = 0;
                player_get_position(&ctrl->target_position);
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x429c,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
            break;
        case 3:
            nse_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->accumulated_damage += hit->hit_force;
            ctrl->stagger_damage += hit->hit_force;
            ctrl->last_hit_type = hit->hit_attack;
            result = nse_check_stagger(ctrl);
            if (result != 0) {
                value = math_vector_heading((const Vector *)&hit->hit_direction);
                value = math_wrap_angle(value - actor->rotation.v[1]);
                enemy_set_state(ctrl,1);
                ctrl->dz = -512;
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_action(ctrl,0x11);
                    ctrl->dx = 0;
                }
                else {
                    enemy_set_action(ctrl,0x12);
                    ctrl->dx = 0;
                }
                nse_set_alert_hurt((struct S_25e4c0 *)ctrl);
                player_get_position(&ctrl->target_position);
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x429c,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
            break;
        case 4:
            nse_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->accumulated_damage += hit->hit_force;
            ctrl->stagger_damage += hit->hit_force;
            ctrl->last_hit_type = hit->hit_attack;
            result = nse_check_stagger(ctrl);
            if (result != 0) {
                value = math_vector_heading((const Vector *)&hit->hit_direction);
                value = math_wrap_angle(value - actor->rotation.v[1]);
                if (value >= 0.0f) {
                    enemy_set_action(ctrl,0x14);
                }
                else {
                    enemy_set_action(ctrl,0x13);
                }
                enemy_set_state(ctrl,1);
                nse_set_alert_hurt((struct S_25e4c0 *)ctrl);
                ctrl->dz = -512;
                ctrl->dx = 0;
                player_get_position(&ctrl->target_position);
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x429c,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
            break;
        case 5:
            nse_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->accumulated_damage += hit->hit_force;
            ctrl->stagger_damage += hit->hit_force;
            ctrl->last_hit_type = hit->hit_attack;
            result = nse_check_stagger(ctrl);
            if (result != 0) {
                value = math_vector_heading((const Vector *)&hit->hit_direction);
                value = math_wrap_angle(value - actor->rotation.v[1]);
                if (value >= 0.0f && ctrl->state != 2) {
                    enemy_set_action(ctrl,0x14);
                    enemy_set_state(ctrl,2);
                }
                else {
                    if ((value >= 0.0f) || (ctrl->state == 3)) break;
                    enemy_set_action(ctrl,0x13);
                    enemy_set_state(ctrl,3);
                }
                nse_set_alert_hurt((struct S_25e4c0 *)ctrl);
                ctrl->dz = -512;
                ctrl->dx = -512;
                player_get_position(&ctrl->target_position);
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x429c,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
            break;
        case 6:
            nse_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->accumulated_damage += hit->hit_force;
            ctrl->stagger_damage += hit->hit_force;
            ctrl->last_hit_type = hit->hit_attack;
            result = nse_check_stagger(ctrl);
            if (result != 0) {
                enemy_set_action(ctrl,0x15);
                enemy_set_state(ctrl,1);
                nse_set_alert_hurt((struct S_25e4c0 *)ctrl);
                ctrl->dz = -512;
                if ((hit->hit_attack == 0x21) || (hit->hit_attack == 0x24)) {
                    ctrl->dx = -512;
                }
                else {
                    ctrl->dx = 0;
                }
                player_get_position(&ctrl->target_position);
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x429c,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
            break;
        case 7:
            nse_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->accumulated_damage += hit->hit_force;
            ctrl->stagger_damage += hit->hit_force;
            ctrl->last_hit_type = hit->hit_attack;
            result = nse_check_stagger(ctrl);
            if (result != 0) {
                if (ctrl->state == 4) break;
                enemy_set_action(ctrl,0x15);
                enemy_set_state(ctrl,4);
                nse_set_alert_hurt((struct S_25e4c0 *)ctrl);
                ctrl->dz = -512;
                ctrl->dx = -512;
                player_get_position(&ctrl->target_position);
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x429c,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
            break;
        case 8:
            nse_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->accumulated_damage += hit->hit_force;
            ctrl->stagger_damage += hit->hit_force;
            ctrl->last_hit_type = hit->hit_attack;
            value = math_vector_heading((const Vector *)&hit->hit_direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            value = cosf(value);
            if (value <= 0.0f) {
                enemy_set_action(ctrl,0xf);
            }
            else {
                enemy_set_action(ctrl,0x10);
            }
            enemy_set_state(ctrl,5);
            nse_set_alert_hurt((struct S_25e4c0 *)ctrl);
            ctrl->dz = -512;
            player_get_position(&ctrl->target_position);
            ctrl->count++;
            nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x429c,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
        }
        break;
    case 0xb:
        type = battle_attack_get_hit_type(hit->hit_attack);
        switch (type) {
        case 0:
            break;
        case 2:
        case 4:
        case 5:
        case 6:
        case 7:
            hit->health -= hit->damage_amount;
            if (hit->health <= 0.0f) {
                hit->health = 1.0f;
            }
            if (hit->hit_attack == 0x25) {
                effect_request_hit_impact(hit,&hit->hit_direction,0);
            }
            else {
                nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x429c,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            break;
        default:
            hit->health -= hit->damage_amount;
            if (hit->health <= 0.0f) {
                hit->health = 1.0f;
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x429c,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
            break;
        }
        break;
    case 5:
        if (hit->hit_attack == 6 || hit->hit_attack == 0x32 || hit->hit_attack == 0x33 || hit->hit_attack == 0x34 ||
            hit->hit_attack == 0x35 || hit->hit_attack == 0x49 || hit->hit_attack == 0x4b || hit->hit_attack == 0x4c ||
            hit->hit_attack == 0x30 || hit->hit_attack == 0x31) {
            nse_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->accumulated_damage += hit->hit_force;
            ctrl->last_hit_type = hit->hit_attack;
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                value = math_vector_heading((const Vector *)&hit->hit_direction);
                value = math_wrap_angle(value - actor->rotation.v[1]);
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_action(ctrl,0xf);
                }
                else {
                    enemy_set_action(ctrl,0x10);
                }
                nse_set_alert_hurt((struct S_25e4c0 *)ctrl);
                ctrl->dz = -512;
                player_get_position(&ctrl->target_position);
                nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x429c,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
            }
        }
        break;
    case 6:
        break;
    case 7:
        recover(ctrl, ctrl->health_regen_rate * frame_get_seconds() * 2.0f);
        type = battle_attack_get_hit_type(hit->hit_attack);
        switch (type) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
            ctrl->scale *= 2.0f;
            nse_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            enemy_set_action(ctrl,0x1c);
            player_get_position(&ctrl->target_position);
            if (hit->hit_attack == 0x25) {
                effect_request_hit_impact(hit,&hit->hit_direction,0);
            }
            else {
                nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x429c,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            break;
        case 9:
            nse_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            enemy_set_action(ctrl,0x1c);
            player_get_position(&ctrl->target_position);
            nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x429c,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            break;
        case 5:
        case 7:
            nse_clear_shared_flag_6(ctrl);
            ctrl->scale *= 2.0f;
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            enemy_set_action(ctrl,0x1c);
            player_get_position(&ctrl->target_position);
            nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x429c,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            break;
        case 8:
            nse_clear_shared_flag_6(ctrl);
            ctrl->scale *= 1.2f;
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x1c);
                enemy_set_state(ctrl,8);
                nse_set_alert_hurt((struct S_25e4c0 *)ctrl);
                ctrl->dz = -512;
                player_get_position(&ctrl->target_position);
                nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x429c,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
            }
            break;
        }
        break;
    case 8:
        if (hit->hit_attack == 6 || hit->hit_attack == 0x32 || hit->hit_attack == 0x33 || hit->hit_attack == 0x34 ||
            hit->hit_attack == 0x35 || hit->hit_attack == 0x49 || hit->hit_attack == 0x4b || hit->hit_attack == 0x4c ||
            hit->hit_attack == 0x30 || hit->hit_attack == 0x31) {
            nse_clear_shared_flag_6(ctrl);
            ctrl->scale *= 1.2f;
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x1e);
                nse_set_alert_hurt((struct S_25e4c0 *)ctrl);
                ctrl->dz = -512;
                player_get_position(&ctrl->target_position);
                nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x429c,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
            }
        }
        break;
    case 9:
        recover(ctrl, ctrl->health_regen_rate * frame_get_seconds() * 2.0f);
        type = battle_attack_get_hit_type(hit->hit_attack);
        switch (type) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
            ctrl->scale *= 2.0f;
            nse_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            enemy_set_action(ctrl,0x1d);
            player_get_position(&ctrl->target_position);
            if (hit->hit_attack == 0x25) {
                effect_request_hit_impact(hit,&hit->hit_direction,0);
            }
            else {
                nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
            }
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x429c,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            break;
        case 9:
            nse_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            enemy_set_action(ctrl,0x1d);
            player_get_position(&ctrl->target_position);
            nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
            sound_se_play_at(0x429c,&actor->position,0,0,1.0f,10000.0f);
            break;
        case 5:
        case 7:
            nse_clear_shared_flag_6(ctrl);
            ctrl->scale *= 2.0f;
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            enemy_set_action(ctrl,0x1d);
            player_get_position(&ctrl->target_position);
            nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
            if (ctrl->interval > 0.5f) {
                sound_se_play_at(0x429c,&actor->position,0,0,1.0f,10000.0f);
                ctrl->interval = 0.0f;
            }
            break;
        case 8:
            nse_clear_shared_flag_6(ctrl);
            ctrl->scale *= 1.2f;
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x1d);
                enemy_set_state(ctrl,10);
                nse_set_alert_hurt((struct S_25e4c0 *)ctrl);
                ctrl->dz = -512;
                player_get_position(&ctrl->target_position);
                nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x429c,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
            }
            break;
        }
        break;
    case 10:
        if (hit->hit_attack == 6 || hit->hit_attack == 0x32 || hit->hit_attack == 0x33 || hit->hit_attack == 0x34 ||
            hit->hit_attack == 0x35 || hit->hit_attack == 0x49 || hit->hit_attack == 0x4b || hit->hit_attack == 0x4c ||
            hit->hit_attack == 0x30 || hit->hit_attack == 0x31) {
            nse_clear_shared_flag_6(ctrl);
            ctrl->scale *= 1.2f;
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x1f);
                nse_set_alert_hurt((struct S_25e4c0 *)ctrl);
                ctrl->dz = -512;
                player_get_position(&ctrl->target_position);
                nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
                if (ctrl->interval > 0.5f) {
                    sound_se_play_at(0x429c,&actor->position,0,0,1.0f,10000.0f);
                    ctrl->interval = 0.0f;
                }
            }
        }
        break;
    case 0xc:
        type = battle_attack_get_hit_type(hit->hit_attack);
        if (((type != 0) && (ctrl->action_step != 0)) && (4 < ctrl->cycles)) {
            ctrl->cycles = 0;
            nse_clear_shared_flag_6(ctrl);
            ctrl->chance *= 0.5f;
            if (ctrl->action == 0x22) {
                enemy_set_action(ctrl,0x24);
            }
            else {
                if (ctrl->action == 0x23) {
                    enemy_set_action(ctrl,0x25);
                }
            }
            if (hit->hit_attack == 0x25) {
                effect_request_hit_impact(hit,&hit->hit_direction,0);
            }
            else {
                nse_show_hit_blood(ctrl,hit,&hit->hit_direction,actor,0);
            }
        }
        break;
    }
    enemy_clear_hit_result(hit);
    ctrl->time += frame_get_seconds();
    hit->status = 0;
}

void nse_action_hit_face_up_rapid(Entity2 *p)
{
    extern void nse_play_animation(Entity2 *,int,int);
    float *a=p->character;
    switch(p->action_step) {
    case 0:
        nse_play_animation(p,5113,0);
        ++p->action_step;
    case 1:
        character_set_animation_speed(a,0x400);
        ++p->action_step;
        break;
    case 2: {
        float delta, timer;
        character_set_animation_speed(a,0x400);
        delta=frame_get_seconds();
        timer=p->timer_d4+delta;
        p->timer_d4=timer;
        if(!(timer<p->limit_b4)) {
            enemy_set_action(p,32);
            enemy_set_state(p,0xb);
            enemy_clear_flags(a,8);
        } else if(!(character_get_animation_frame(a)<2)) {
            enemy_set_action(p,26);
            enemy_set_state(p,7);
        }
        break;
    }
    }
    if(a[0x19c/4]<=0.0f) {
        if(p->active==2) sound_se_stop(0x429b,p->sound);
        p->active=0;
        enemy_set_action(p,34);
        enemy_set_state(p,0xc);
    }
    nse_update_height((Actor2 *)p);
    nse_update_collision((Actor2 *)p);
}

void nse_action_hit_face_down(Entity2 *p)
{
    extern void nse_play_animation(Entity2 *,int,int);
    float *a=p->character;
    switch(p->action_step) {
    case 0:
        nse_play_animation(p,5116,1);
        ++p->action_step;
    case 1:
        ++p->action_step;
        break;
    case 2: {
        float delta, timer;
        delta=frame_get_seconds();
        timer=p->timer_d4+delta;
        p->timer_d4=timer;
        if(!(timer<p->limit_b4)) {
            enemy_set_action(p,33);
            enemy_set_state(p,0xb);
            enemy_clear_flags(a,8);
        } else if(!(character_get_animation_frame(a)<2)) {
            enemy_set_action(p,27);
            enemy_set_state(p,9);
        }
        break;
    }
    }
    if(a[0x19c/4]<=0.0f) {
        if(p->active==2) sound_se_stop(0x429b,p->sound);
        p->active=0;
        enemy_set_action(p,35);
        enemy_set_state(p,0xc);
    }
    nse_update_height((Actor2 *)p);
    nse_update_collision((Actor2 *)p);
}

void nse_action_hit_face_down_rapid(Entity2 *p)
{
    extern void nse_play_animation(Entity2 *,int,int);
    float *a=p->character;
    switch(p->action_step) {
    case 0:
        nse_play_animation(p,5116,0);
        ++p->action_step;
    case 1:
        character_set_animation_speed(a,0x400);
        ++p->action_step;
        break;
    case 2: {
        float delta, timer;
        delta=frame_get_seconds();
        timer=p->timer_d4+delta;
        p->timer_d4=timer;
        character_set_animation_speed(a,0x400);
        if(!(p->timer_d4<p->limit_b4)) {
            enemy_set_action(p,33);
            enemy_set_state(p,0xb);
            enemy_clear_flags(a,8);
        } else if(!(character_get_animation_frame(a)<2)) {
            enemy_set_action(p,27);
            enemy_set_state(p,9);
        }
        break;
    }
    }
    if(a[0x19c/4]<=0.0f) {
        if(p->active==2) sound_se_stop(0x429b,p->sound);
        p->active=0;
        enemy_set_action(p,35);
        enemy_set_state(p,0xc);
    }
    nse_update_height((Actor2 *)p);
    nse_update_collision((Actor2 *)p);
}

void nse_action_dead(struct Obj265 *a0) {
    extern int sound_se_play_at(int, int *, int, int, float, float);
    struct Sub265 *sub = a0->character;
    switch (a0->action_step) {
    case 0:
        enemy_set_flags(sub, 8);
        enemy_set_flags(sub, 4);
        sub->f104 = 0;
        sub->f110 = 0;
        effect_request_blood_pool(&sub->f20, sub, 0);
        game_data_count_enemy_kill(0x203, a0->last_hit_type);
        sound_se_play_at(0x429d, &sub->f20, 0, 0, 1.0f, 10000.0f);
        a0->f150 = 10.0f;
        a0->action_step++;
        /* fallthrough */
    case 1:
        a0->f150 -= frame_get_seconds();
        if (a0->f150 < 0.0f) {
            enemy_clear_flags(sub, 8);
            enemy_clear_flags(sub, 4);
            enemy_set_flags(sub, 2);
            enemy_set_state(a0, 0xd);
            a0->action_step++;
        }
        nse_update_height((Actor2 *)a0);
        nse_update_collision((Actor2 *)a0);
        break;
    case 2:
        break;
    }
    a0->f139++;
}

void nse_action_corpse_hit_face_up(Actor_2653b0 *p)
{
    extern void nse_play_animation(void *,int,int);
    void *anim=p->character;
    switch(p->action_step){
    case 0:
        nse_play_animation(p,0x13ff,1);
        ++p->action_step;
    case 1:
        if(character_is_animation_finished(anim)){
            enemy_set_action(p,0x22);
            p->action_step=1;
        }
        break;
    }
    nse_update_height((Actor2 *)p);
    nse_update_collision((Actor2 *)p);
}

void nse_action_corpse_hit_face_down(Actor_2653b0 *p)
{
    extern void nse_play_animation(void *,int,int);
    void *anim=p->character;
    switch(p->action_step){
    case 0:
        nse_play_animation(p,0x1400,1);
        ++p->action_step;
    case 1:
        if(character_is_animation_finished(anim)){
            enemy_set_action(p,0x23);
            p->action_step=1;
        }
        break;
    }
    nse_update_height((Actor2 *)p);
    nse_update_collision((Actor2 *)p);
}

static inline void apply_motion(float *vertical, Vector *delta, Actor_2654d0 *actor, float rise)
{
    *vertical = rise;
    sh3_vu_add4(&actor->character->position, &actor->character->position, delta);
    actor->character->ground_height = *vertical;
}
void nse_action_fall(Actor_2654d0 *actor)
{
    extern void nse_play_animation(Actor_2654d0 *, int, int);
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
        nse_play_animation(actor, 0x13fa, 1);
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

void nse_action_scripted_scene(Obj_2656b0 *obj) {
    extern void nse_play_animation(Obj_2656b0 *, int, int);
    if (obj->character->fc4 == 0xd) {
        switch (obj->action_step) {
        case 0:
            if ((event_flags_704 >> 2) & 1) {
                nse_play_animation(obj, 0x1401, 0);
                event_actor_play_animation(character_find(0x101f, -1), 0x2715, 0);
                obj->action_step++;
            }
            break;
        case 1:
            break;
        }
    } else {
        switch (obj->action_step) {
        case 0:
            if ((event_flags_832 >> 14) & 1) {
                nse_play_animation(obj, 0x1402, 0);
                event_actor_play_animation(character_find(0x101f, -1), 0x2717, 0);
                obj->action_step++;
            }
            break;
        case 1:
            break;
        }
    }
}

void nse_action_none(void) {}

void nse_apply_velocity(Object_265eb0 *object)
{
    Actor_265eb0 *actor = object->character;
    float time = frame_get_seconds();
    float distance = actor->speed * time;
    actor->position[0] += distance * sinf(actor->move_angle);
    actor->position[2] += distance * cosf(actor->move_angle);
}

void nse_play_animation(char *p,int id,int loop)
{
    void *result;
    Entry *entry;
    *(int *)(p+0x64)=id;
    entry=&enemy_animation_table[id-5000];
    result=character_get_animation_data(*(void **)(p+4));
    character_start_animation(*(void **)(p+4),0,loop?4:2,entry,result);
    *(int *)(p+0x60)=id;
}

void nse_set_walk_animation_speed(char *p,float rate)
{
    float base=frame_get_seconds();
    float from=*(float *)(p+0x104)*base;
    float step=frame_get_seconds();
    int amount=(int)(2048.0f*(from/(rate*step)))-1024;
    if(amount<-1023) amount=-1023;
    character_set_animation_speed(p,(short)amount);
}

void nse_move_local(Model *object, Vector *offset)
{
    Matrix rotation;

    sh3_vu_identity4(&rotation);
    math_matrix_rotate_y(&rotation, &rotation, object->heading);
    sh3_vu_transform4(offset, &rotation, offset);
    sh3_vu_add4(&object->position, &object->position, offset);
}

void nse_show_hit_blood(State_2660e0 *state, void *hit, void *direction, void *actor, int option)
{
    if (!(state->amount <= 0.300000012f)) {
        effect_request_blood_hit(hit, direction, actor, option);
        state->amount = 0.0f;
    }
}

int nse_check_stagger(State_266140 *state)
{
    int accepted;
    if (!(state->character->health <= 0.0f) && state->accumulated_damage < state->damage_threshold) {
        accepted = 0;
        if (state->stagger_damage < state->stagger_threshold)
            goto done;
    }
    state->stagger_damage -= state->stagger_threshold;
    accepted = 1;
done:
    return accepted;
}

void nse_update_sounds(Entity_2661b0 *e)
{
    extern unsigned short *character_get_animation_entry(Character *);
    extern unsigned short character_get_animation_frame(Character *);
    extern int sound_se_play_at(int,float,float *,int,int,float);
    extern void sound_se_stop(int,int);
    unsigned short *motion=character_get_animation_entry(e->character);
    if(e->character->type_variant==13 || e->character->type_variant==14) return;
    switch(e->state) {
    case 12: case 13:
        if(e->playing==1) sound_se_stop(0x429a,e->loop);
        e->playing=0;
        break;
    default:
        if(e->playing!=1) {
            e->loop=sound_se_play_at(0x429a,1.0f,e->character->position.v,0,0,10000.0f);
            if(e->loop!=-1) e->playing=1;
        } else if(e->playing==1) sound_se_update_at(0x429a, 1.0f, e->character->position.v, 0, 0, e->loop, 10000.0f);
    }
    e->time+=frame_get_seconds();
    if(e->time>0.1f) {
        if(*motion==0x13e3) {
            if((character_get_animation_frame(e->character)>=7 && character_get_animation_frame(e->character)<=9) ||
               (character_get_animation_frame(e->character)>=15 && character_get_animation_frame(e->character)<=17) ||
               (character_get_animation_frame(e->character)>=37 && character_get_animation_frame(e->character)<=39) ||
               (character_get_animation_frame(e->character)>=47 && character_get_animation_frame(e->character)<=48)) {
                sound_se_play_at(0x429f,1.0f,e->character->position.v,0,0,10000.0f);
                e->time=0;
            }
        } else if(*motion==0x13e5) {
            if((character_get_animation_frame(e->character)>=5 && character_get_animation_frame(e->character)<=7) ||
               (character_get_animation_frame(e->character)>=17 && character_get_animation_frame(e->character)<=19)) {
                sound_se_play_at(0x429f,1.0f,e->character->position.v,0,0,10000.0f);
                e->time=0;
            }
        }
    }
    if(e->trigger==1) {
        e->oneShot=sound_se_play_at(0x429b,1.0f,e->character->position.v,0,0,10000.0f);
        if(e->oneShot!=-1)e->trigger=2;
    }
}

/* SH3_RODATA 0x003c5c20 */
int nse_is_player_weapon_ranged(void)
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
