/* enemy/enemy_ckn: 0x002434c0 to 0x0024c950. The grouping is well supported. */

#include "character.h"
#include "hit.h"
#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-fpr-v1.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-spatial-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-geometry-v1.h"
#include "ps2-helpers/vu-transform-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/enemy/enemy_ckn.h"
#include "game/character/character_core.h"
#include "game/collision/collision_kernel.h"
#include "game/collision/collision_map.h"
#include "game/combat/battle_attack_queue.h"
#include "game/combat/battle_interface.h"
#include "game/effect/effect_projection.h"
#include "game/effect/effect_requests.h"
#include "game/enemy/enemy_common.h"
#include "game/enemy/enemy_manager.h"
#include "game/inventory/inventory.h"
#include "game/main/frame_time.h"
#include "game/main/result_statistics.h"
#include "game/map/room_lookup.h"
#include "game/save/game_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct Actor2 Actor2;

typedef struct Actor4 Actor4;
typedef struct Skeleton Skeleton;

typedef struct S S;
typedef struct Controller Controller;
typedef struct Entity Entity;

/* Object fields, handler signatures and settings provisional. */
#define FIELD(p, offset, type) (*(type *)((char *)(p) + (offset)))
#define F(p, offset) FIELD(p, offset, float)
#define H(p, offset) FIELD(p, offset, unsigned short)
typedef void (*Callback)(void *);
#define B(p, offset) FIELD(p, offset, unsigned char)
typedef struct { Callback update_callback; void *actor; float fields[82]; } Object;
/* Animation state and effect fields are inferred from the recorded accesses. */

/* Word-aligned view of a matrix stored inside the actor. */
typedef struct { float lane[4][4]; } MatrixCopy;
typedef struct { char pad[16]; Matrix transform; } Bone;
typedef struct { int reserved; Bone *bone; } Attachment;
typedef struct { int reserved; Attachment *attachment; } Model;
typedef struct {
    char pad[0x34];
    float heading;
    char reserved[8];
    MatrixCopy world_matrix;
    Model *first_joint;
} Actor;
typedef struct { int prefix[2]; int update_step; int reserved; unsigned short pose_variant; char more[0x18a]; float health; char pad[0x20]; unsigned status_flags; } Actor_243db0;
/* Dispatch the pending sound triggers. Field names are provisional. */
typedef struct {
    char gap[0xdc];
    int sustained, immediate;
    char work[0x51];
    unsigned char trigger;
    char spare[2];
    unsigned char phase;
} Sound;
typedef void (*Fn)(void *);
/* Inferred hit response state and field names. */

typedef struct {
    Vector hit_position, hit_direction;
    unsigned short hit_attack, hit_type;
    int flags;
    float damage_amount, hit_force;
    int status, data[6];
    float health, max_health;
} HitView;
/* The sound helper's source parameter order is provisional. The original
 * passes gain and range in f12/f13, then sound ID and position in a0/a1.
 */
struct Entity {
    char pad0[12];
    unsigned short kind;
    unsigned short id;
    char reserved10[0x10];
    Vector position;
    Vector rotation;
    char reserved40[0x84];
    int type_variant;
    char reservedc8[0x88];
    HitView hit;
};
/* Layout provisional. */
struct Controller {
    char update_callback[4];
    Entity *character;
    char reserved08[0x8];
    Vector target_position;
    unsigned char unknown20[56];
    float accumulated_damage;
    float body_height;
    char pad60[12];
    float width_scale;
    float height_scale;
    char reserved74[0x4];
    int x;
    char reserved7c[0x8];
    float sight_scale;
    char reserved88[0x24];
    float decay;
    unsigned char unknownb0[20];
    float volume;
    float interval;
    unsigned char unknowncc[4];
    float amount;
    unsigned char unknownd4[4];
    float impact;
    unsigned char unknowndc[8];
    float stagger_damage;
    unsigned char unknowne8[8];
    float timer;
    char reservedf4[0x4];
    float hearing_threshold_scale;
    char reservedfc[0x4];
    short dx;
    short dz;
    unsigned short count;
    unsigned char unknown106[2];
    unsigned short last_hit_type;
    unsigned char unknown10a[45];
    unsigned char cycles;
    unsigned char unknown138[24];
    float chance;
    unsigned char unknown154[2];
    unsigned short state;
    unsigned char state_step[2];
    unsigned short action;
    unsigned short action_step;
    short alert_level;
};
/* Object layout and callee declarations are provisional. */
struct Actor2 {
    int update_callback;
    Skeleton *character;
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
    char reserved7c[0x4];
    float factor;
    float sight_scale;
    float walk_speed;
    char reserved8c[16];
    float cooldown;
    float timeout;
    float refresh;
    float desired_yaw;
    float path_speed;
    int path_result;
    float damage_threshold;
    unsigned char reservedb8[8];
    float transitionTime;
    float heading;
    char reservedc8[0x10];
    int reactionTimer;
    char reserveddc[0x18];
    float turnTimer;
    char reservedf8[0x8];
    short counter;
    char reserved102[0x6];
    unsigned short last_hit_type;
    char reserved10a[0x26];
    unsigned char flag;
    char reserved131[0x2];
    unsigned char alternative;
    unsigned char moving;
    char reserved135[0x1];
    unsigned char action;
    unsigned char elapsed_137;
    unsigned char transitioning;
    char reserved139[0x17];
    float timer_150;
    unsigned char reserved154[8];
    unsigned short action_step;
    unsigned short alert_level;
};

/* Layout provisional. */
struct S {
    char update_callback[4];
    Character *actor;
    char pad1[8];
    Vec4 target_position;
    char reserved20[0x58];
    int x;
    char reserved7c[0x8];
    float sight_scale;
    char pad3[20];
    float f9c;
    float fa0;
    float fa4;
    char pad4[4];
    float fac;
    int fb0;
    char pad5[124];
    unsigned char f130;
    char pad6[43];
    unsigned short action_step;
    unsigned short alert_level;
};

struct Skeleton {
    char pad00[32];
    Vector position;
    float pad30;
    float yaw;
    unsigned char reserved38[72];
    Joint *first_joint;
    unsigned char reserved84[64];
    int type_variant;
    unsigned char reservedc8[60];
    float speed;
    char reserved108[0x8];
    float move_angle;
    char reserved114[0x88];
    float health;
};
/* The actor stores its original and adjusted aligned positions. */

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
    char pad00[6];
    unsigned short first_frame, end_frame;
} Animation;
typedef struct {
    int update_callback;
    void *character;
    char pad08[0x28];
    float x, y, z;
    char pad3c[0x2c];
    float body_radius;
} Actor_245d90;

typedef struct {
    int update_callback;
    Character *character;
    char opaque[24];
    Vector destination;
    char rest[68];
    int pending;
    char padding[186];
    unsigned char blocked;
    char padding133[39];
    unsigned short action;
} Object_246060;

typedef struct { unsigned char unknown[0x20]; float position[4]; } Pose_2463b0;
typedef struct {
    int update_callback;
    Pose_2463b0 *character;
    unsigned char unknown[0xf0];
    float hearing_threshold_scale;
} Actor_2463b0;
typedef struct Ent {
    char pad0[0x20];
    float position[4];
    char pad1[0x4];
    float f34;
} Ent;
typedef struct Obj_247780 {
    char update_callback[4];
    Ent *character;
    char pad1[0x64];
    float width_scale;
    char pad2[0x1c];
    float f8c;
    float f90;
    float f94;
    float f98;
    char pad3[0xc2];
    unsigned short alert_level;
} Obj_247780;
/* Names, field roles, and callee declarations are provisional. */

/* Inferred leap and landing animation. The original 00245b90 leaves
 * the entity pointer in a0 for the following call to 00245bf0. */
/* Inferred looping sounds and animation-frame effects. */

typedef struct {
    int update_callback;
    Character *actor;
    int data[18];
    float phase_timer;
    int work[6];
    float width_scale,height_scale,unknown[2],vy;
    int motion[17];
    float volume;
    int rest[3];
    float speed;
    char misc[46];
    short turn;
    char tail[42];
    unsigned char jumping,other[3],count,res[37];
    unsigned short action_step,alert_level;
} State;
#define POSE() do { \
    switch(e->actor->type_variant){ \
    case 6: battle_queue_attack(a, 0, 124, 0); break; \
    case 5: battle_queue_attack(a, 0, 126, 0); break; \
    default: battle_queue_attack(a, 0, 128, 0); break; \
    } \
} while(0)
typedef struct {
    unsigned char beforePosition[0x20];
    Vector position;
    unsigned char beforeContact[0xf0];
    Vector contact;
    float ground;
} Pose_248370;
typedef struct { int update_callback; Pose_248370 *character; } Actor_248370;

typedef struct { int update_callback; Character *actor; int data[18]; float phase_timer; int work[28]; float volume; int rest[3]; float speed; unsigned char tail[89],turn,other[4],count,res[37]; unsigned short action_step; } State_248430;
struct Actor4 {
    int update_callback;
    Character *character;
    char reserved08[0x50];
    float accumulated_damage;
    float body_height;
    unsigned char reserved60[12];
    float width_scale;
    float height_scale;
    unsigned char reserved74[64];
    float damage_threshold;
    char reservedb8[0x8];
    float fc0;
    float fc4;
    char pad2[16];
    int fd8;
    char reserveddc[0x24];
    short counter;
    unsigned char reserved102[46];
    unsigned char flag;
    char reserved131[0x5];
    unsigned char f136;
    char pad4[1];
    unsigned char f138;
    char pad5[35];
    unsigned short action_step;
};
typedef struct {
    int update_callback;
    Character *character;
    unsigned char unknown[0x50];
    float accumulated_damage;
    float body_height;
    unsigned char reserved60[0xc];
    float width_scale;
    float height_scale;
    unsigned char reserved74[0x40];
    float damage_threshold;
    unsigned char reservedb8[0x48];
    unsigned short counter;
    unsigned char reserved102[0x2e];
    unsigned char flag;
    unsigned char reserved131[0x2b];
    unsigned short action_step;
} Actor_248b70;
typedef struct { int update_callback; float *character; char before[0x50]; float accumulated_damage; char body_height[4]; int current_animation; char gap[0x50]; float damage_threshold; char pad[0x48]; short first,second; char pad2[0x2c]; char event; char pad3[0x2b]; unsigned short action_step; } Entity_2497e0;
typedef struct {
    int update_callback;
    float *character;
    char beforeFactor[0x64];
    float width_scale;
    char beforeLimit[0x50];
    float limit;
    char beforeTimer[0x14];
    float timer;
    char pad[0x80];
    unsigned short action_step;
} Entity_24a240;
typedef struct { unsigned int world_matrix[16]; } RawMatrix;
typedef union { Vector row[4]; RawMatrix words; } Matrix_24a4c0;
typedef struct Joint_24a4c0 {
    int index;
    struct Joint_24a4c0 *next;
    unsigned char fields[8];
    Matrix_24a4c0 transform;
} Joint_24a4c0;
typedef struct {
    unsigned char reserved[0x20];
    Vector position;
    unsigned char rotation[0x10];
    RawMatrix world_matrix;
    Joint_24a4c0 *first_joint;
} Pose_24a4c0;
typedef struct {
    unsigned char reserved[0x20];
    Vector position;
    unsigned char fields[0xe0];
    float move_angle;
} Pose_24a5a0;

typedef struct { int update_callback; float *character; char before[0x50]; float accumulated_damage; char gap[0x40]; float mark; char beforeSound[0x3c]; void *sound; char pad[0x20]; short first,second; char pad2[0x2c]; char event; char pad3[7]; unsigned char active; char beforeState[0x23]; unsigned short action_step; } Entity_24a670;
typedef struct {
    int update_callback;
    float *character;
    char beforeLimit[0xb8];
    float limit;
    char beforeTimer[20];
    float timer;
    void *sound;
    char beforeActive[0x58];
    unsigned char active;
    char beforeState[0x23];
    unsigned short action_step;
} Entity_24a950;
typedef struct { int update_callback; void *character; char unknown[0x154]; unsigned short action_step; } Actor_24b160;

typedef struct {
    int update_callback;
    Character *character;
    char pad08[0x18];
    Vector destination;
    char pad30[0x44];
    float fall_speed;
    char pad78[0x8a];
    volatile short track;
    char pad104[0x58];
    unsigned short action_step;
} Actor_24b280;
typedef struct {
    int update_callback;
    Skeleton *actor;
    char pad08[8];
    Vector target_position;
    char pad20[0x38];
    float accumulated_damage;
    char pad5c[0x10];
    float width_scale;
    char pad70[0x2c];
    int pending;
    char pada0[0x14];
    float damage_threshold;
    char padb8[0x0c];
    float sound_gain;
    char padc8[0x68];
    unsigned char settled;
    char pad131[5];
    unsigned char sounded;
    char pad137[0x25];
    unsigned short action_step;
} Object_24b460;
typedef struct {
    int update_callback;
    Skeleton *actor;
    char pad08[0xe4];
    float chance;
    char padf0[0x66];
    unsigned short state;
    char state_step[2];
    unsigned short mode;
} State_24b6c0;
typedef struct { int words[3]; } Entry;
typedef struct { int update_callback; Character *actor; int data[47]; float volume,other,timer; int misc[3]; int cue,loop; unsigned char rest[81],mode,reserved[2],pending,tail[33]; unsigned short action; } State_24c340;
/* Layout and callee declarations are provisional. */
typedef struct Actor_24c740 Actor_24c740;
typedef struct {
    char fields[0x19c];
    float health;
} Parameters;
typedef struct {
    int update_callback;
    Parameters *character;
    char beforeValue[0x50];
    float accumulated_damage;
    char beforeLimit[0x58];
    float damage_threshold;
    char beforeElapsed[0x2c];
    float stagger_damage, stagger_threshold;
    char beforeState[0x6e];
    unsigned short action;
} State_24c7a0;

typedef struct {
    int update_callback;
    Character *character;
    char pad08[8];
    Vector target_position;
    char pad20[0x30];
    float phase_timer, target_yaw;
    char pad58[8];
    int current_animation;
    char requested_animation[4];
    float body_radius, width_scale;
    char pad70[0x14];
    float sight_scale;
    char pad88[0xc];
    int action;
    char pad98[4];
    int actionTimer;
    char padA0[12];
    float delay;
    char padB0[0x24];
    float lifetime;
    char padD8[0x58];
    char enabled;
    char pad131[0x2b];
    unsigned short action_step;
} Actor_24b9f0;

extern float cosf(float);
extern float sinf(float angle);
extern unsigned int effect_count_clipped_points(Matrix *, Vector *, int);
extern int sound_se_play_at(int, const float *, int, int, float, float);
extern int sound_se_update_at(int, float, void *, int, int, int, float);
extern void player_get_position(Vector *);
extern void player_get_rotation(Vector *);
extern float math_wrap_angle(float);
extern float math_vector_heading(const Vector *);
extern void math_heading_to_scaled_vector(Vector *, float, float);
extern void math_matrix_rotate_y(Matrix *, const Matrix *, float);
extern int math_random_int(void);
extern float math_random_float(void);
extern int collision_add_body(Shape *, Shape *, Skeleton *, void (*)(void), int);
extern void collision_ray_test(Hit *, void *, const Vector *, const Vector *, unsigned);
extern void collision_ray_test_floor(Hit *, Pose_24a5a0 *, const Vector *, const Vector *);
extern float math_normalize_angle(float);
extern void *character_get_animation_data(void *);
extern void character_set_update_callback(void *, void (*)(void *));
extern void character_start_animation(void *,int,int,const void *,void *);
extern void character_set_animation_speed(Character *, int);
extern int character_is_animation_finished(void *);
extern int character_get_animation_frame(Character *);
extern void character_set_animation_position(void *,int);
extern const Animation *character_get_animation_entry(void *);
extern void battle_clear_hit(Character *);
extern void battle_attack_clear(Character *,int);
extern void battle_collect_hits(Entity *);
extern void enemy_clear_hit_result(HitView *);
extern void enemy_set_flags(void *,int);
extern void enemy_clear_flags(void *,int);
extern int enemy_turn_toward_angle(float *, float, float, float);
extern void enemy_save_previous_transform(Entity *);
extern float enemy_get_angle_to_player(float *);
extern int enemy_can_see_player_past_open_walls(Skeleton *, const Vector *, float, float, float);
extern int enemy_can_see_player_unobstructed(Ent *, float *, float, float, float);
extern void enemy_set_state(Actor4 *, int);
extern void enemy_set_action(void *, int);
extern void enemy_trace_line(Hit *, Pose_24a5a0 *, const Vector *, const Vector *);
extern int enemy_offset_target_from_walls(Vector *, Skeleton *, const Vector *, const Vector *, float);
extern int enemy_find_detour_by_angle(Vector *, Skeleton *, const Vector *, const Vector *, float, float, float);
extern int enemy_find_detour_along_wall(Vector *, Skeleton *, const Vector *, const Vector *, float, float);
extern int enemy_find_detour_eight_way(Vector *, Skeleton *, const Vector *, const Vector *, float);
extern float enemy_get_sense_scale(Entity *);
extern int enemy_notices_flashlight(Skeleton *, float);
extern void enemy_set_update_callback(void *, void (*)(void *));
extern float enemy_get_down_time(Skeleton *, float);
extern int enemy_get_heard_sound(Vector *, float *);
extern int enemy_find_nearest_bait(unsigned int *, Vector *, const Vector *, float, float, float, float);
extern void ckn_update_initial_animation(Actor_243db0 *p);
extern void ckn_update(Controller *o);
extern void ckn_update_alert(Actor2 *object);
extern void ckn_set_alert(S *p);
extern void ckn_lower_alert(Controller *p);
extern void ckn_set_alert_hurt(Controller *p);
extern void ckn_handle_damage(Controller *ctrl);
extern void ckn_clear_shared_flag_6(Controller *ctrl);
static void ckn_update_height(Actor2 *actor);
extern void ckn_update_collision(Actor2 *actor);
extern void ckn_update_collision_offset(Actor_245d90 *entry, int animation_id);
extern void ckn_update_ground(Object_246060 *object);
extern int ckn_is_player_near(const Actor2 *actor);
extern int ckn_is_on_screen(const Actor2 *shape, const Vector *origin);
extern int ckn_can_hear_sound(Vector *output, const Actor_2463b0 *actor);
extern void ckn_select_attack(Obj_247780 *a0, unsigned int a1);
extern int ckn_check_landing(Actor_248370 *actor);
extern float ckn_get_body_heading(const Pose_24a4c0 *pose);
extern int ckn_is_blocked_ahead(Pose_24a5a0 *pose);
extern int ckn_can_dodge(State_24b6c0 *state);
extern void ckn_apply_velocity(S *object);
extern void ckn_play_animation(char *p,int id,int loop);
extern void ckn_sync_animation_to_speed(char *p,float rate);
extern void ckn_move_local(Skeleton *actor, Vector *step);
extern void ckn_update_sounds(State_24c340 *e);
extern void ckn_spawn_blood(Controller *state, HitView *hit, Vector *direction, void *actor, int unknown);
extern int ckn_check_stagger(State_24c7a0 *s);
extern int ckn_play_sound(Controller *entity, int sound, const float *position, int mode, float gain);
extern void ckn_update_sound_position(State_24c340 *state, int id, float *position, float volume, int arg3, int loop);
extern void ckn_stop_sound(char *arg0, int arg1, int arg2);
extern void effect_request_hit_impact(HitView *,Vector *,int);
extern void effect_request_blood_pool(Vector *, Skeleton *, int);
extern Entry enemy_animation_table[];
extern char ckn_initial_animation_clip[];
extern char ckn_first_pose_corpse_animation_clip[];
extern char ckn_second_pose_corpse_animation_clip[];
extern const Vector ckn_attack_origin_axis;
extern Fn ckn_action_handlers[];
extern const Vector ckn_body_collision_offsets[];

/* SH3_RODATA 0x003c52e0 */
/* SH3_RODATA 0x003c5310 */
/* SH3_RODATA 0x003c5340 */
/* SH3_RODATA 0x003c5360 */
/* SH3_RODATA 0x003c5380 */
/* SH3_RODATA 0x003c53b0 */
void ckn_handle_damage(Controller *ctrl)
{
    extern void enemy_set_state(Controller *,int);
    extern void enemy_set_action(Controller *,int);
    extern void player_get_position(Vector *);
    extern float math_vector_heading(Vector *);
    extern int ckn_play_sound(Controller *,int,Vector *,int,float);
    extern int ckn_can_dodge(Controller *);
    extern int ckn_check_stagger(Controller *);
    extern void ckn_spawn_blood(Controller *,HitView *,Vector *,Entity *,int);
    Entity *actor;
    HitView *hit;
    float value;
    int result, type;
    actor = ctrl->character;
    battle_collect_hits(actor);
    hit = &actor->hit;
    ctrl->interval += frame_get_seconds();
    switch (ctrl->state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        type = battle_attack_get_hit_type(hit->hit_attack);
        switch (type) {
        case 1:
            ckn_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->accumulated_damage += hit->hit_force;
            ctrl->stagger_damage += hit->hit_force;
            ctrl->last_hit_type = hit->hit_attack;
            result = ckn_check_stagger(ctrl);
            if (result != 0) {
                value = math_vector_heading(&hit->hit_direction);
                value = math_wrap_angle(value - actor->rotation.v[1]);
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_action(ctrl,10);
                }
                else {
                    enemy_set_action(ctrl,0xb);
                }
                enemy_set_state(ctrl,1);
                ckn_set_alert_hurt(ctrl);
                if (hit->hit_attack == 0x25) {
                    ctrl->dx = 0;
                    ctrl->dz = 0;
                }
                else {
                    ctrl->dx = 0;
                    ctrl->dz = 0;
                }
                ctrl->decay = ctrl->sight_scale * 10.0f;
                player_get_position(&ctrl->target_position);
            }
            if (ctrl->interval > 0.5f) {
                ckn_play_sound(ctrl,0x4282,&actor->position,0,ctrl->volume);
                ctrl->interval = 0.0f;
            }
            if (hit->hit_attack == 0x25) {
                effect_request_hit_impact(hit,&hit->hit_direction,0);
                break;
            }
            ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
            break;
        case 2:
            ckn_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->accumulated_damage += hit->hit_force;
            ctrl->stagger_damage += hit->hit_force;
            ctrl->last_hit_type = hit->hit_attack;
            result = ckn_check_stagger(ctrl);
            if (result != 0) {
                value = math_vector_heading(&hit->hit_direction);
                value = math_wrap_angle(value - actor->rotation.v[1]);
                if (ctrl->state == 4) break;
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_action(ctrl,10);
                }
                else {
                    enemy_set_action(ctrl,0xb);
                }
                enemy_set_state(ctrl,4);
                ckn_set_alert_hurt(ctrl);
                ctrl->dz = 0;
                ctrl->dx = 0;
                ctrl->decay = ctrl->sight_scale * 10.0f;
                player_get_position(&ctrl->target_position);
            }
            if (ctrl->interval > 0.5f) {
                ckn_play_sound(ctrl,0x4283,&actor->position,0,ctrl->volume);
                ctrl->interval = 0.0f;
            }
            ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
            break;
        case 3:
            ckn_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->accumulated_damage += hit->hit_force;
            ctrl->stagger_damage += hit->hit_force;
            ctrl->last_hit_type = hit->hit_attack;
            result = ckn_check_stagger(ctrl);
            if (result != 0) {
                value = math_vector_heading(&hit->hit_direction);
                value = math_wrap_angle(value - actor->rotation.v[1]);
                enemy_set_state(ctrl,1);
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_action(ctrl,0xe);
                    ctrl->dx = 0;
                }
                else {
                    enemy_set_action(ctrl,0xf);
                    ctrl->dx = 0;
                }
                ctrl->dz = 0;
                ctrl->decay = ctrl->sight_scale * 10.0f;
                ckn_set_alert_hurt(ctrl);
                player_get_position(&ctrl->target_position);
            }
            if (ctrl->interval > 0.5f) {
                ckn_play_sound(ctrl,0x4282,&actor->position,0,ctrl->volume);
                ctrl->interval = 0.0f;
            }
            ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
            break;
        case 4:
            ckn_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->accumulated_damage += hit->hit_force;
            ctrl->stagger_damage += hit->hit_force;
            ctrl->last_hit_type = hit->hit_attack;
            result = ckn_check_stagger(ctrl);
            if (result != 0) {
                value = math_vector_heading(&hit->hit_direction);
                value = math_wrap_angle(value - actor->rotation.v[1]);
                if (value >= 0.0f) {
                    enemy_set_action(ctrl,0x11);
                }
                else {
                    enemy_set_action(ctrl,0x10);
                }
                enemy_set_state(ctrl,1);
                ckn_set_alert_hurt(ctrl);
                ctrl->dz = 0;
                ctrl->dx = 0;
                ctrl->decay = ctrl->sight_scale * 10.0f;
                player_get_position(&ctrl->target_position);
            }
            if (ctrl->interval > 0.5f) {
                ckn_play_sound(ctrl,0x4283,&actor->position,0,ctrl->volume);
                ctrl->interval = 0.0f;
            }
            ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
            break;
        case 5:
            ckn_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->accumulated_damage += hit->hit_force;
            ctrl->stagger_damage += hit->hit_force;
            ctrl->last_hit_type = hit->hit_attack;
            result = ckn_check_stagger(ctrl);
            if (result != 0) {
                value = math_vector_heading(&hit->hit_direction);
                value = math_wrap_angle(value - actor->rotation.v[1]);
                if (value >= 0.0f && ctrl->state != 2) {
                    enemy_set_action(ctrl,0x11);
                    enemy_set_state(ctrl,2);
                }
                else {
                    if ((value >= 0.0f) || (ctrl->state == 3)) break;
                    enemy_set_action(ctrl,0x10);
                    enemy_set_state(ctrl,3);
                }
                ckn_set_alert_hurt(ctrl);
                ctrl->dz = 0;
                ctrl->dx = 0;
                ctrl->decay = ctrl->sight_scale * 10.0f;
                player_get_position(&ctrl->target_position);
            }
            if (ctrl->interval > 0.5f) {
                ckn_play_sound(ctrl,0x4283,&actor->position,0,ctrl->volume);
                ctrl->interval = 0.0f;
            }
            ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
            break;
        case 6:
            ckn_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->accumulated_damage += hit->hit_force;
            ctrl->stagger_damage += hit->hit_force;
            ctrl->last_hit_type = hit->hit_attack;
            result = ckn_check_stagger(ctrl);
            if (result != 0) {
                enemy_set_action(ctrl,0x12);
                enemy_set_state(ctrl,1);
                ckn_set_alert_hurt(ctrl);
                ctrl->dz = 0;
                if ((hit->hit_attack == 0x21) || (hit->hit_attack == 0x24)) {
                    ctrl->dx = 0;
                }
                else {
                    ctrl->dx = 0;
                }
                ctrl->decay = ctrl->sight_scale * 10.0f;
                player_get_position(&ctrl->target_position);
            }
            if (ctrl->interval > 0.5f) {
                ckn_play_sound(ctrl,0x4283,&actor->position,0,ctrl->volume);
                ctrl->interval = 0.0f;
            }
            ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
            break;
        case 7:
            ckn_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->accumulated_damage += hit->hit_force;
            ctrl->stagger_damage += hit->hit_force;
            ctrl->last_hit_type = hit->hit_attack;
            result = ckn_check_stagger(ctrl);
            if (result != 0) {
                if (ctrl->state == 4) break;
                enemy_set_action(ctrl,0x12);
                enemy_set_state(ctrl,4);
                ckn_set_alert_hurt(ctrl);
                ctrl->dz = 0;
                ctrl->dx = 0;
                ctrl->decay = ctrl->sight_scale * 10.0f;
                player_get_position(&ctrl->target_position);
            }
            if (ctrl->interval > 0.5f) {
                ckn_play_sound(ctrl,0x4283,&actor->position,0,ctrl->volume);
                ctrl->interval = 0.0f;
            }
            ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
            break;
        case 8:
            ckn_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->accumulated_damage += hit->hit_force;
            ctrl->stagger_damage += hit->hit_force;
            ctrl->last_hit_type = hit->hit_attack;
            value = math_vector_heading(&hit->hit_direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            value = cosf(value);
            if (value <= 0.0f) {
                enemy_set_action(ctrl,0xc);
            }
            else {
                enemy_set_action(ctrl,0xd);
            }
            enemy_set_state(ctrl,5);
            ckn_set_alert_hurt(ctrl);
            ctrl->dz = 0;
            player_get_position(&ctrl->target_position);
            ctrl->count++;
            ctrl->decay = ctrl->sight_scale * 10.0f;
            if (ctrl->interval > 0.5f) {
                ckn_play_sound(ctrl,0x4282,&actor->position,0,ctrl->volume);
                ctrl->interval = 0.0f;
            }
            ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
        }
        break;
    case 0xe:
        type = battle_attack_get_hit_type(hit->hit_attack);
        switch (type) {
        case 1:
        case 3:
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            if (hit->hit_attack == 0x25) {
                effect_request_hit_impact(hit,&hit->hit_direction,0);
            }
            else {
                ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
            }
            break;
        case 2:
        case 4:
        case 5:
        case 6:
        case 7:
            ctrl->last_hit_type = hit->hit_attack;
            hit->health -= hit->damage_amount;
            if (ctrl->interval > 0.5f) {
                ckn_play_sound(ctrl,0x4283,&actor->position,0,ctrl->volume);
                ctrl->interval = 0.0f;
            }
            ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
        }
        break;
    case 0xb:
        type = battle_attack_get_hit_type(hit->hit_attack);
        switch (type) {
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
                ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
            }
            if (ctrl->interval > 0.5f) {
                ckn_play_sound(ctrl,0x4283,&actor->position,0,ctrl->volume);
                ctrl->interval = 0.0f;
            }
            break;
        case 0:
            break;
        default:
            hit->health -= hit->damage_amount;
            if (hit->health <= 0.0f) {
                hit->health = 1.0f;
            }
            if (ctrl->interval > 0.5f) {
                ckn_play_sound(ctrl,0x4283,&actor->position,0,ctrl->volume);
                ctrl->interval = 0.0f;
            }
            ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
            break;
        }
        break;
    case 5:
        if (hit->hit_attack == 6 || hit->hit_attack == 0x32 || hit->hit_attack == 0x33 || hit->hit_attack == 0x34 ||
            hit->hit_attack == 0x35 || hit->hit_attack == 0x49 || hit->hit_attack == 0x4b || hit->hit_attack == 0x4c ||
            hit->hit_attack == 0x30 || hit->hit_attack == 0x31) {
            ckn_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->accumulated_damage += hit->hit_force;
            ctrl->count++;
            ctrl->last_hit_type = hit->hit_attack;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                value = math_vector_heading(&hit->hit_direction);
                value = math_wrap_angle(value - actor->rotation.v[1]);
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_action(ctrl,0xc);
                }
                else {
                    enemy_set_action(ctrl,0xd);
                }
                ckn_set_alert_hurt(ctrl);
                ctrl->dz = 0;
                player_get_position(&ctrl->target_position);
                ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
                ckn_play_sound(ctrl,0x4282,&actor->position,0,ctrl->volume);
            }
        }
        break;
    case 7:
        type = battle_attack_get_hit_type(hit->hit_attack);
        switch (type) {
        case 1:
        case 3:
            if (ctrl->interval > 0.5f) {
                ckn_play_sound(ctrl,0x4282,&actor->position,0,ctrl->volume);
                ctrl->interval = 0.0f;
            }
            ctrl->impact *= 2.0f;
            ckn_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            enemy_set_action(ctrl,0x19);
            player_get_position(&ctrl->target_position);
            if (hit->hit_attack == 0x25) {
                effect_request_hit_impact(hit,&hit->hit_direction,0);
            }
            else {
                ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
            }
            break;
        case 2:
        case 4:
        case 6:
            if (ctrl->interval > 0.5f) {
                ckn_play_sound(ctrl,0x4283,&actor->position,0,ctrl->volume);
                ctrl->interval = 0.0f;
            }
            ctrl->impact *= 2.0f;
            ckn_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            enemy_set_action(ctrl,0x19);
            player_get_position(&ctrl->target_position);
            ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
            break;
        case 9:
            ckn_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            enemy_set_action(ctrl,0x19);
            player_get_position(&ctrl->target_position);
            ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
            ckn_play_sound(ctrl,0x4282,&actor->position,0,ctrl->volume);
            break;
        case 5:
        case 7:
            if (ctrl->interval > 0.5f) {
                ckn_play_sound(ctrl,0x4283,&actor->position,0,ctrl->volume);
                ctrl->interval = 0.0f;
            }
            ctrl->impact *= 2.0f;
            ckn_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            enemy_set_action(ctrl,0x19);
            player_get_position(&ctrl->target_position);
            ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
            break;
        case 8:
            ctrl->impact *= 1.2f;
            ckn_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x19);
                enemy_set_state(ctrl,8);
                ckn_set_alert_hurt(ctrl);
                ctrl->dz = 0;
                player_get_position(&ctrl->target_position);
                ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
                ckn_play_sound(ctrl,0x4282,&actor->position,0,ctrl->volume);
            }
            break;
        }
        break;
    case 8:
        if (hit->hit_attack == 6 || hit->hit_attack == 0x32 || hit->hit_attack == 0x33 || hit->hit_attack == 0x34 ||
            hit->hit_attack == 0x35 || hit->hit_attack == 0x49 || hit->hit_attack == 0x4b || hit->hit_attack == 0x4c ||
            hit->hit_attack == 0x30 || hit->hit_attack == 0x31) {
            ckn_clear_shared_flag_6(ctrl);
            ctrl->impact *= 1.2f;
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x1b);
                ckn_set_alert_hurt(ctrl);
                ctrl->dz = 0;
                player_get_position(&ctrl->target_position);
                ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
                ckn_play_sound(ctrl,0x4282,&actor->position,0,ctrl->volume);
            }
        }
        break;
    case 9:
        type = battle_attack_get_hit_type(hit->hit_attack);
        switch (type) {
        case 1:
        case 3:
            if (ctrl->interval > 0.5f) {
                ckn_play_sound(ctrl,0x4282,&actor->position,0,ctrl->volume);
                ctrl->interval = 0.0f;
            }
            ctrl->impact *= 2.0f;
            ckn_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            enemy_set_action(ctrl,0x1a);
            player_get_position(&ctrl->target_position);
            if (hit->hit_attack == 0x25) {
                effect_request_hit_impact(hit,&hit->hit_direction,0);
            }
            else {
                ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
            }
            break;
        case 2:
        case 4:
        case 6:
            if (ctrl->interval > 0.5f) {
                ckn_play_sound(ctrl,0x4283,&actor->position,0,ctrl->volume);
                ctrl->interval = 0.0f;
            }
            ctrl->impact *= 2.0f;
            ckn_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            enemy_set_action(ctrl,0x1a);
            player_get_position(&ctrl->target_position);
            ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
            break;
        case 9:
            ckn_play_sound(ctrl,0x4282,&actor->position,0,ctrl->volume);
            ckn_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            enemy_set_action(ctrl,0x1a);
            player_get_position(&ctrl->target_position);
            ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
            break;
        case 5:
        case 7:
            if (ctrl->interval > 0.5f) {
                ckn_play_sound(ctrl,0x4283,&actor->position,0,ctrl->volume);
                ctrl->interval = 0.0f;
            }
            ctrl->impact *= 2.0f;
            ckn_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            enemy_set_action(ctrl,0x1a);
            player_get_position(&ctrl->target_position);
            ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
            break;
        case 8:
            ctrl->impact *= 1.2f;
            ckn_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x1a);
                enemy_set_state(ctrl,10);
                ckn_set_alert_hurt(ctrl);
                ctrl->dz = 0;
                player_get_position(&ctrl->target_position);
                ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
                ckn_play_sound(ctrl,0x4282,&actor->position,0,ctrl->volume);
            }
            break;
        }
        break;
    case 10:
        if (hit->hit_attack == 6 || hit->hit_attack == 0x32 || hit->hit_attack == 0x33 || hit->hit_attack == 0x34 ||
            hit->hit_attack == 0x35 || hit->hit_attack == 0x49 || hit->hit_attack == 0x4b || hit->hit_attack == 0x4c ||
            hit->hit_attack == 0x30 || hit->hit_attack == 0x31) {
            ckn_clear_shared_flag_6(ctrl);
            ctrl->impact *= 1.2f;
            hit->health -= hit->damage_amount;
            ctrl->last_hit_type = hit->hit_attack;
            ctrl->count++;
            if (ctrl->count >= 3) {
                ctrl->count = 0;
                enemy_set_action(ctrl,0x1c);
                ckn_set_alert_hurt(ctrl);
                ctrl->dz = 0;
                player_get_position(&ctrl->target_position);
                ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
                ckn_play_sound(ctrl,0x4282,&actor->position,0,ctrl->volume);
            }
        }
        break;
    case 0xc:
        type = battle_attack_get_hit_type(hit->hit_attack);
        if (((type != 0) && (ctrl->action_step != 0)) && (4 < ctrl->cycles)) {
            ctrl->cycles = 0;
            ckn_clear_shared_flag_6(ctrl);
            ctrl->chance *= 0.5f;
            if (ctrl->action == 0x1f) {
                enemy_set_action(ctrl,0x21);
            }
            else {
                if (ctrl->action == 0x20) {
                    enemy_set_action(ctrl,0x22);
                }
            }
            if (hit->hit_attack == 0x25) {
                effect_request_hit_impact(hit,&hit->hit_direction,0);
            }
            else {
                ckn_spawn_blood(ctrl,hit,&hit->hit_direction,actor,0);
            }
        }
        break;
    }
    if (battle_attack_get_hit_type(hit->hit_attack) == 0 && battle_has_player_just_attacked() && ctrl->timer > 2.0f) {
        ctrl->timer = 0.0f;
        if (ckn_can_dodge(ctrl)) {
            enemy_set_action(ctrl,0x24);
            enemy_set_state(ctrl,0xe);
        }
    }
    ctrl->timer += frame_get_seconds();
    enemy_clear_hit_result(hit);
    ctrl->amount += frame_get_seconds();
    hit->status = 0;
}

static inline int probe_route(Vector *hit, Skeleton *motion, const Vector *start, const Vector *end,
                              float range, float narrow, float broad)
{
    return enemy_find_detour_by_angle(hit, motion, start, end, broad, narrow, range);
}
void ckn_action_pursue(Actor2 *actor)
{
    extern int ckn_is_on_screen(Actor2 *, const Vector *);
    extern int ckn_can_hear_sound(Vector *, Actor2 *);
    extern int ckn_is_player_near(Actor2 *);
    extern void ckn_play_animation(Actor2 *, int, int);
    extern void enemy_set_action(Actor2 *, int);
    extern void ckn_sync_animation_to_speed(Skeleton *, float);
    extern void ckn_apply_velocity(Actor2 *);
    extern void ckn_select_attack(Actor2 *, int);
    extern void ckn_update_collision(void);
    Skeleton *motion = actor->character;
    Vector delta, result, start, end, fallback;
    float heading, speed, turn, impulse, factor, distance, change;
    speed = actor->walk_speed * actor->width_scale;
    switch (game_data_get_action_level()) {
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
    if (!ckn_is_on_screen(actor, &motion->position)) {
        switch (game_data_get_action_level()) {
        case 0:
        case 1:
            speed *= 1.6f;
            break;
        case 2:
            speed *= 1.5f;
            break;
        default:
            speed *= 1.8f;
            break;
        }
    }
    motion->speed = speed;
    turn = 3.0f * frame_get_seconds();
    impulse = actor->width_scale * (700.0f * frame_get_seconds());
    if (ckn_can_hear_sound(&result, actor)) {
        sh3_copy_quad(&actor->target_position, &result);
        actor->timeout = 5.0f;
    } else {
        if (enemy_can_see_player_past_open_walls(motion, &motion->position, motion->yaw, 0.7853982f,
                         3000.0f * actor->sight_scale)
            || ckn_is_player_near(actor) || enemy_notices_flashlight(motion, 4000.0f)) {
            player_get_position(&actor->target_position);
            actor->timeout = 5.0f;
        }
    }
    distance = sh3_fpu_distance_xz(motion->position.v, actor->target_position.v);
    if (!(distance <= 2000.0f))
        factor = 0.5f;
    else {
        float span = 1500.0f;
        float lower = 500.0f;
        if (distance < lower) {
            factor = 1.0f;
        } else {
            float fraction;
            distance -= lower;
            fraction = distance / span;
            factor = 0.5f + 0.5f * (1.0f - fraction);
        }
    }
    turn *= factor;

    switch (actor->action_step) {
    case 0:
        if (actor->alternative == 0) {
            if (actor->current_animation != 0x13ae)
                ckn_play_animation(actor, 0x13ae, 1);
        } else {
            if (actor->current_animation != 0x13af)
                ckn_play_animation(actor, 0x13af, 1);
        }
        actor->turnTimer = 1.0f;
        ++actor->action_step;
        break;
    case 1:
        motion->speed += impulse;
        actor->turnTimer -= frame_get_seconds();
        if (!(motion->speed <= speed))
            motion->speed = speed;
        if (actor->flag != 0) {
            actor->flag = 0;
            actor->refresh = 0.0f;
        }
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 150.0f;
        sh3_copy_quad(&end, &actor->target_position);
        end.v[1] -= 150.0f;
        if (actor->refresh <= 0.0f || actor->timeout == 5.0f) {
            actor->refresh = 1.5f;
            if (enemy_find_detour_eight_way(&result, motion, &start, &end, 1500.0f * actor->sight_scale)) {
                float broad, narrow;
                broad = 0.7853982f;
                sh3_copy_quad(&fallback, &result);
                if (!probe_route(&result, motion, &start, &end, 1500.0f * actor->sight_scale,
                                 narrow = 0.3926991f, broad))
                    sh3_transfer_quad(&fallback, &result);
                sh3_vec_direction(&motion->position, &result, &delta);
                actor->desired_yaw = math_vector_heading(&delta);
                enemy_turn_toward_angle(&heading, motion->yaw, actor->desired_yaw, turn);
                motion->yaw = heading;
            } else {
                enemy_set_action(actor, 2);
                actor->flag = 1;
                actor->cooldown = 2.0f;
            }
        }
        if (sh3_spatial_distance(actor->target_position.v, motion->position.v) <= 500.0f) {
            actor->moving = 2;
            enemy_set_action(actor, 3);
            actor->action_step = 2;
        }
        if (actor->turnTimer <= 0.0f) {
            if (!(math_random_float() <= 0.8f) && !ckn_is_player_weapon_ranged()) {
                enemy_set_action(actor, 3);
                actor->action_step = 3;
                actor->turnTimer = 7.0f;
            } else {
                actor->turnTimer = 1.0f;
            }
        }
        actor->refresh -= frame_get_seconds();
        enemy_turn_toward_angle(&heading, motion->yaw, actor->desired_yaw, turn);
        motion->yaw = heading;
        break;
    case 2:
        motion->speed = 0.0f;
        player_get_position(&actor->target_position);
        sh3_vec_direction(&motion->position, &actor->target_position, &delta);
        actor->desired_yaw = math_vector_heading(&delta);
        enemy_turn_toward_angle(&heading, motion->yaw, actor->desired_yaw, turn);
        change = angle_difference(heading, motion->yaw);
        motion->yaw = heading;
        if ((!(change <= 0.01f) || change < -0.01f) && actor->moving != 1) {
            if (actor->current_animation != 0x13ae)
                ckn_play_animation(actor, 0x13ae, 1);
            actor->moving = 1;
        } else if (change < 0.001f && !(change <= -0.001f) && actor->moving != 0) {
            if (actor->current_animation != 0x13ad)
                ckn_play_animation(actor, 0x13ad, 1);
            actor->moving = 0;
        }
        if (!(sh3_spatial_distance(actor->target_position.v, motion->position.v) <= 500.0f)) {
            actor->action_step = 0;
            actor->flag = 1;
            actor->cooldown = 2.0f;
        }
        break;
    case 3:
        motion->speed = 0.0f;
        player_get_position(&actor->target_position);
        sh3_vec_direction(&motion->position, &actor->target_position, &delta);
        actor->desired_yaw = math_vector_heading(&delta);
        enemy_turn_toward_angle(&heading, motion->yaw, actor->desired_yaw, turn);
        change = angle_difference(heading, motion->yaw);
        motion->yaw = heading;
        if (!(change <= 0.01f) || change < -0.01f) {
            if (actor->current_animation != 0x13ae)
                ckn_play_animation(actor, 0x13ae, 1);
            actor->moving = 1;
        } else if (change < 0.001f && !(change <= -0.001f)) {
            if (actor->current_animation != 0x13ad)
                ckn_play_animation(actor, 0x13ad, 1);
            actor->moving = 0;
        }
        actor->turnTimer -= frame_get_seconds();
        if (actor->turnTimer <= 0.0f ||
            ckn_is_player_weapon_ranged() || enemy_get_distance_to_player_xz(&motion->position) < 1000.0f) {
            enemy_set_action(actor, 3);
            actor->action_step = 0;
        }
        break;
    }
    actor->timeout -= frame_get_seconds();
    if (actor->timeout <= 0.0f)
        enemy_set_action(actor, 2);
    if (!(actor->path_speed <= 0.0f))
        actor->path_speed -= frame_get_seconds();
    if (actor->action_step == 2) {
        motion->speed = 200.0f;
        ckn_sync_animation_to_speed(motion, 100.0f);
        motion->speed = 0.0f;
    } else if (actor->requested_animation == 0x13ae) {
        ckn_sync_animation_to_speed(motion, 600.0f * actor->width_scale);
    } else {
        ckn_sync_animation_to_speed(motion, 1400.0f * actor->width_scale);
    }
    motion->move_angle = motion->yaw;
    ckn_apply_velocity(actor);
    ckn_select_attack(actor, 0);
    ckn_update_height(actor);
    ckn_update_collision();
}

void ckn_update_sounds(State_24c340 *e)
{
    extern unsigned short *character_get_animation_entry(Character *);
    extern unsigned short character_get_animation_frame(Character *);
    extern int ckn_play_sound(State_24c340 *,int,float *,int,float);
    extern void ckn_stop_sound(char *arg0, int arg1, int arg2);
    unsigned short *anim=character_get_animation_entry(e->actor);
    switch(e->action){
    case 3: case 8: case 9: case 10: case 11: case 12: case 13:
    case 14: case 15: case 16: case 17: case 18: case 36:
        if(e->mode==1 && e->loop!=-1)ckn_stop_sound((void *)e, 0x427c, e->loop);
        if(e->mode!=2){
            e->loop=ckn_play_sound(e,0x427d,e->actor->position.v,0,e->volume);
            if(((volatile State_24c340 *)e)->loop!=-1)e->mode=2;
        }else{
            ckn_update_sound_position(e,0x427d,e->actor->position.v,e->volume,0,e->loop);
            e->mode=2;
        }
        break;
    case 2: case 6: case 7: case 23: case 24:
        if(e->mode==2 && e->loop!=-1)ckn_stop_sound((void *)e, 0x427d, e->loop);
        if(e->mode!=1){
            e->loop=ckn_play_sound(e,0x427c,e->actor->position.v,0,e->volume);
            if(((volatile State_24c340 *)e)->loop!=-1)e->mode=1;
        }else{
            ckn_update_sound_position(e,0x427c,e->actor->position.v,e->volume,0,e->loop);
            e->mode=1;
        }
        break;
    default:
        if(e->mode==2)ckn_stop_sound((void *)e, 0x427d, e->loop);
        if(e->mode==1)ckn_stop_sound((void *)e, 0x427c, e->loop);
        e->mode=0;
        break;
    }
    e->timer+=frame_get_seconds();
    if(e->timer>0.1f){
        if(*anim==0x13ae){
            if((character_get_animation_frame(e->actor)>=26 && character_get_animation_frame(e->actor)<=28) ||
                (character_get_animation_frame(e->actor)>=58 && character_get_animation_frame(e->actor)<=60)){
                ckn_play_sound(e,0x427e,e->actor->position.v,0,e->volume);
                e->timer=0;
            }
        }else if(*anim==0x13af){
            if((character_get_animation_frame(e->actor)>=12 && character_get_animation_frame(e->actor)<=14) ||
                (character_get_animation_frame(e->actor)>=19 && character_get_animation_frame(e->actor)<=21)){
                ckn_play_sound(e,0x427e,e->actor->position.v,0,e->volume);
                e->timer=0;
            }
        }
    }
    if(e->pending==1){
        e->cue=ckn_play_sound(e,0x4280,e->actor->position.v,0,e->volume);
        if(((volatile State_24c340 *)e)->cue!=-1)e->pending=2;
    }
}

void ckn_update_sound_position(State_24c340 *state, int id, float *position, float volume, int arg3, int loop)
{
    if (*(int *)((char *)state->actor + 0xc4) == 7) {
        sound_se_update_at(id + 0x32, volume, position, arg3, 0, loop, 10000.0f);
    }
    else {
        sound_se_update_at(id, volume, position, arg3, 0, loop, 10000.0f);
    }
}

void ckn_init(Object *o)
{
    extern void ckn_update(void *);
    extern void ckn_update_initial_animation(void *);
    enemy_set_update_callback(o, ckn_update);
    enemy_set_action(o, 1);
    character_set_update_callback(o->actor, ckn_update_initial_animation);
    ckn_clear_alert((unsigned char *)o);
    F(o->actor, 0x104) = 0;
    F(o->actor, 0x100) = 0;
    B(o, 0x132) = 0;
    if (FIELD(o->actor, 0xc4, int) == 6) {
        F(o->actor, 0x19c) = F(o->actor, 0x1a0) = (700.0f - 100.0f * math_random_float());
        o->fields[43] = (115.0f - 30.0f * math_random_float());
        o->fields[25] = 1.0f;
        o->fields[26] = 1.0f;
        o->fields[47] = 0.9f;
    } else if (FIELD(o->actor, 0xc4, int) == 5) {
        F(o->actor, 0x19c) = F(o->actor, 0x1a0) = 0.7f * (700.0f - 100.0f * math_random_float());
        o->fields[43] = 0.7f * (115.0f - 30.0f * math_random_float());
        o->fields[25] = 0.7f;
        o->fields[26] = 0.7f;
        o->fields[47] = 0.8f;
    } else {
        F(o->actor, 0x19c) = F(o->actor, 0x1a0) = 1.2f * (700.0f - 100.0f * math_random_float());
        o->fields[43] = 1.2f * (115.0f - 30.0f * math_random_float());
        o->fields[25] = 1.2f;
        o->fields[26] = 1.2f;
        o->fields[47] = 1.0f;
    }
    o->fields[24] = 200.0f * o->fields[25];
    o->fields[21] = 1000.0f * o->fields[26];
    o->fields[30] = 2.5f * o->fields[24];
    o->fields[10] = 0;
    o->fields[11] = 0;
    o->fields[12] = 50.0f * o->fields[25];
    o->fields[13] = 1.0f;
    o->fields[20] = 0;
    o->fields[55] = 0;
    B(o, 0x130) = 0;
    o->fields[37] = 0;
    o->fields[35] = 0;
    o->fields[34] = 0;
    o->fields[41] = 0;
    B(o, 0x135) = 0;
    o->fields[48] = 3.0f;
    o->fields[49] = 3.0f;
    B(o, 0x138) = 0;
    o->fields[50] = 1.0f;
    o->fields[58] = 10.0f;
    B(o, 0x137) = 0;
    switch (game_data_get_action_level()) {
    case 0:
        o->fields[32] = 500.0f + 300.0f * math_random_float() - 150.0f;
        B(o, 0x133) = 0;
        o->fields[33] = 0.6f;
        B(o, 0x131) = 0;
        o->fields[36] = 2.0f;
        F(o->actor, 0x1a0) *= 0.6f;
        F(o->actor, 0x19c) = F(o->actor, 0x1a0);
        o->fields[43] *= 0.6f;
        o->fields[44] = 0.5f;
        o->fields[45] = 0.01f;
        o->fields[56] = 7.0f;
        o->fields[57] = 0.1f;
        break;
    case 1:
        o->fields[32] = 500.0f + 300.0f * math_random_float() - 150.0f;
        if (map_get_room() >= 106) B(o, 0x133) = 1;
        else B(o, 0x133) = 0;
        o->fields[33] = 0.6f;
        B(o, 0x131) = 0;
        o->fields[36] = 1.8f;
        F(o->actor, 0x1a0) *= 0.8f;
        F(o->actor, 0x19c) = F(o->actor, 0x1a0);
        o->fields[43] *= 0.8f;
        o->fields[44] = 0.8f;
        o->fields[45] = 1.0f;
        o->fields[56] = 12.0f;
        o->fields[57] = 0.3f;
        break;
    case 2:
        o->fields[32] = 500.0f + 300.0f * math_random_float() - 100.0f;
        if (map_get_room() >= 106) B(o, 0x133) = 1;
        else B(o, 0x133) = 0;
        o->fields[33] = 0.7f;
        B(o, 0x131) = 0;
        o->fields[36] = 1.2f;
        o->fields[44] = 1.0f;
        o->fields[45] = 5.0f;
        o->fields[56] = 17.0f;
        o->fields[57] = 0.5f;
        break;
    default:
        o->fields[32] = 800.0f + 300.0f * math_random_float() - 150.0f;
        B(o, 0x133) = 1;
        o->fields[33] = 0.8f;
        B(o, 0x131) = 1;
        o->fields[36] = 0.7f;
        F(o->actor, 0x1a0) *= 1.2f;
        F(o->actor, 0x19c) = F(o->actor, 0x1a0);
        o->fields[43] *= 1.2f;
        o->fields[44] = 3.0f;
        o->fields[45] = 10.0f;
        o->fields[56] = 22.0f;
        o->fields[57] = 0.7f;
        break;
    }
}

/* SH3_RODATA 0x003c5200 */
void ckn_get_attack_origin(Vector *position, Vector *direction, const Actor *actor, int event)
{
    Vector origin;
    Vector aim;
    Vector delta;
    MatrixCopy world;
    Matrix boneTransform;
    Vector localDirection = ckn_attack_origin_axis;
    Model *model;
    const Bone *bone;

    world = actor->world_matrix;
    model = actor->first_joint;
    switch (event) {
    case 124:
    case 126:
    case 128:
        {
            bone = model->attachment->bone;
            sh3_copy_matrix4(&boneTransform, &bone->transform);
            sh3_transfer_quad(&bone->transform.row[3], &origin);
            boneTransform.row[3].v[3] = 1.0f;
            boneTransform.row[3].v[2] = 0.0f;
            boneTransform.row[3].v[1] = 0.0f;
            boneTransform.row[3].v[0] = 0.0f;
            sh3_transform_vector(&origin, &world, &origin);
            sh3_transfer_quad(&origin, position);
            sh3_vu_identity4(&boneTransform);
            math_matrix_rotate_y(&boneTransform, &boneTransform, actor->heading - 1.5707964f);
            sh3_transform_vector(&localDirection, &boneTransform, &delta);
            sh3_vu_normalize3(direction, &delta);
            if (event == 128)
                position->v[1] += 150.0f;
        }
        break;
    case 125:
    case 127:
    case 129:
        {
            bone = model->attachment->bone;
            sh3_copy_matrix4(&boneTransform, &bone->transform);
            sh3_transfer_quad(&bone->transform.row[3], &origin);
            boneTransform.row[3].v[3] = 1.0f;
            boneTransform.row[3].v[2] = 0.0f;
            boneTransform.row[3].v[1] = 0.0f;
            boneTransform.row[3].v[0] = 0.0f;
            sh3_transform_vector(&origin, &world, &origin);
            sh3_transfer_quad(&origin, position);
            sh3_transform_vector(&localDirection, &boneTransform, &aim);
            aim.v[0] += bone->transform.row[3].v[0];
            aim.v[1] += bone->transform.row[3].v[1];
            aim.v[2] += bone->transform.row[3].v[2];
            aim.v[3] = bone->transform.row[3].v[3];
            sh3_transform_vector(&aim, &world, &aim);
            sh3_vu_sub4(&delta, &aim, &origin);
            sh3_vu_normalize3(direction, &delta);
            direction->v[1] = 0.0f;
            if (event == 129)
                position->v[1] += 150.0f;
        }
        break;
    }
}

/* SH3_RODATA 0x003c5220 */
void ckn_update_initial_animation(Actor_243db0 *p)
{
    const void *animation;
    switch(p->update_step){
    case 0:
        if(p->status_flags&0x2000){
            if(p->health<=0.0f){
                switch(p->pose_variant){
                case 0x13b2:
                case 0x13b3:
                case 0x13b4:
                case 0x13b6:
                case 0x13b7:
                case 0x13b9:
                case 0x13ba:
                case 0x13bf:
                case 0x13c1:
                case 0x13c8:
                    animation=ckn_first_pose_corpse_animation_clip;
                    character_start_animation(p,0,0,animation,character_get_animation_data(p));
                    character_set_animation_position(p,20);
                    break;
                case 0x13c9:
                case 0x13b5:
                case 0x13b8:
                case 0x13bb:
                case 0x13bc:
                case 0x13bd:
                case 0x13be:
                case 0x13c0:
                case 0x13c2:
                case 0x13c3:
                case 0x13c4:
                case 0x13c5:
                case 0x13c6:
                case 0x13c7:
                default:
                    animation=ckn_second_pose_corpse_animation_clip;
                    character_start_animation(p,0,0,animation,character_get_animation_data(p));
                    character_set_animation_position(p,19);
                    break;
                }
            } else {
                animation=ckn_initial_animation_clip;
                character_start_animation(p,0,0,animation,character_get_animation_data(p));
            }
            ++p->update_step;
        }
        break;
    case 1:
        break;
    }
}

/* SH3_RODATA 0x003c5280 */
void ckn_restore_dead(unsigned char *p)
{
    extern void enemy_set_state(void *,int);
    unsigned char *state=*(unsigned char **)(p+4);
    if (*(float *)(state+0x19c)<=0.0f) {
        switch(*(unsigned short *)(state+0x10)){
        case 0x13b2:
        case 0x13b3:
        case 0x13b4:
        case 0x13b6:
        case 0x13b7:
        case 0x13b9:
        case 0x13ba:
        case 0x13bf:
        case 0x13c1:
        case 0x13c8:
            enemy_set_action(p,0x1f);
            enemy_set_state(p,0xd);
            enemy_clear_flags(state,8);
            enemy_clear_flags(state,4);
            enemy_set_flags(state,2);
            break;
        case 0x13b5:
        case 0x13b8:
        case 0x13bb:
        case 0x13bc:
        case 0x13bd:
        case 0x13be:
        case 0x13c0:
        case 0x13c2:
        case 0x13c3:
        case 0x13c4:
        case 0x13c5:
        case 0x13c6:
        case 0x13c7:
        case 0x13c9:
        default:
            enemy_set_action(p,0x20);
            enemy_set_state(p,0xd);
            enemy_clear_flags(state,8);
            enemy_clear_flags(state,4);
            enemy_set_flags(state,2);
            break;
        }
        if (*(int *)(*(unsigned char **)(p+4)+0xc4)==7) *(float *)(p+0x70)=0.5f;
        *(short *)(p+0x15c)=3;
    }
}

/* Signature provisional. */ void ckn_resume_none(unsigned char *unused1, unsigned short unused2) {  }

void ckn_suspend_loop_sound(Sound *p)
{
    if (p->trigger == 2) {
        ckn_stop_sound((void *)((int)p), 0x427d, p->immediate);
    } else if (p->trigger == 1) {
        ckn_stop_sound((void *)((int)p), 0x427c, p->immediate);
    }
    p->trigger = 0;
    if (p->phase == 2) {
        ckn_stop_sound((void *)((int)p), 0x4280, p->sustained);
        p->phase = 1;
    }
}

int ckn_is_area_lit(void)
{
    int room = map_get_room();
    if (map_room_is_in_lit_check_list(room) && map_room_get_area_class(room) != 3) return 1;
    if (map_is_player_lit()) return 1;
    return 0;
}

void ckn_update(Controller *o) {
    float v;

    v = enemy_get_sense_scale(o->character);
    o->sight_scale = v;
    o->hearing_threshold_scale = v;
    if (ckn_is_area_lit() == 0) {
        if (inventory_has_light() != 0) {
            o->sight_scale *= 0.5f;
        } else {
            o->sight_scale *= 0.3f;
        }
    }
    enemy_save_previous_transform(o->character);
    ckn_handle_damage((Controller *)o);
    ckn_update_ground((Object_246060 *)o);
    character_set_scale_by_id(o->character->kind, o->character->id, o->width_scale, o->height_scale, o->width_scale);
    ckn_action_handlers[o->action](o);
    ckn_update_center_point((Character *)o->character, 0.8f * o->body_height);
    ckn_update_sounds((State_24c340 *)o);
}

void ckn_update_alert(Actor2 *object)
{
    if (object->alert_level == 2) {
        object->alert_timer += frame_get_seconds();
        if (!(object->alert_timer < 20.000000f))
            ckn_lower_alert((Controller *)object);
    } else if (object->alert_level == 1) {
        object->alert_timer += frame_get_seconds();
        if (!(object->alert_timer < 20.000000f))
            ckn_clear_alert((unsigned char *)object);
    }
}

/* Field types and callback signatures are inferred from register use. */

void ckn_clear_alert(unsigned char * object0)
{
    *(short *)(object0 + 0x15e) = 0;
    *(int *)(object0 + 0x78) = 0;
}

 void ckn_set_alert(S *p) { if (p->alert_level != 2) { p->alert_level = 1; p->x = 0; } }

 void ckn_lower_alert(Controller *p) { p->alert_level = 1; p->x = 0; }

 void ckn_set_alert_hurt(Controller *p) { p->alert_level = 2; p->x = 0; }

 void ckn_clear_shared_flag_6(Controller *ctrl) { enemy_clear_shared_flag_6(ctrl); }

static void ckn_update_height(Actor2 *actor)
{
    Vector position;
    sh3_copy_quad(&position, actor->character->first_joint->next->world.row[3].v);
    actor->body_height = (150.0f - position.v[1]) * actor->height_scale;
}

void ckn_update_center_point(Character *pose, float height)
{
    sh3_copy_quad(pose->body_center.v, pose->position.v);
    pose->body_center.v[1] -= height;
}

void ckn_update_collision(Actor2 *actor)
{
    Shape first, second;
    Matrix rotation;
    Vector offset;

    sh3_vu_identity4(&rotation);
    math_matrix_rotate_y(&rotation, &rotation, actor->character->yaw);
    first.kind = 1;
    first.shape = 3;
    first.mask = 0x1000;
    second.mask = 0x1000;
    second.kind = 1;
    second.shape = 3;
    switch (actor->character->type_variant) {
    case 5:
        first.group = 1;
        second.group = 1;
        break;
    case 6:
        first.group = 2;
        second.group = 2;
        break;
    default:
        first.group = 3;
        second.group = 3;
        break;
    }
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
    collision_add_body(&first, &second, actor->character, ckn_body_callback, 0);
}

void ckn_update_collision_offset(Actor_245d90 *entry, int animation_id)
{
    extern unsigned int character_get_animation_frame(void *);
    Actor_245d90 *actor;
    int animation, dest;
    const Animation *info;
    int first = 0, last = 0;
    float frame, blend;
    Vector offset;

    actor = entry;
    animation = animation_id;
    if (!collision_room_allows_body_offsets()) {
        actor->x = ckn_body_collision_offsets[0].v[0];
        actor->y = ckn_body_collision_offsets[0].v[1];
        actor->z = ckn_body_collision_offsets[0].v[2];
        actor->body_radius = ckn_body_collision_offsets[0].v[3];
        return;
    }
    switch (animation) {
    case 0x13b9:
    case 0x13bb:
    case 0x13bc:
        animation = 0;
        dest = 1;
        break;
    case 0x13ba:
        animation = 0;
        dest = 2;
        break;
    case 0x13bd:
        animation = 2;
        dest = 0;
        break;
    case 0x13be:
        animation = 1;
        dest = 0;
        break;
    case 0x13b1:
        if ((unsigned short)character_get_animation_frame(actor->character) < 24) {
            animation = 0;
            dest = 3;
            last = 24;
        } else {
            animation = 3;
            dest = 0;
            first = 24;
        }
        break;
    case 0x13c7:
        if ((unsigned short)character_get_animation_frame(actor->character) < 16) {
            animation = 0;
            dest = 4;
            last = 16;
        } else {
            animation = 4;
            dest = 0;
            first = 16;
        }
        break;
    default:
        return;
    }

    info = character_get_animation_entry(actor->character);
    frame = (float)character_get_animation_frame(actor->character);
    if (last == 0)
        last = info->end_frame - info->first_frame;
    if (frame < first)
        blend = 0.0f;
    else if (!(frame < last))
        blend = 1.0f;
    else
        blend = (frame - first) / (last - first);

    sh3_vec_direction(&ckn_body_collision_offsets[animation], &ckn_body_collision_offsets[dest], &offset);
    sh3_vu_scale4(&offset, &offset, blend);
    sh3_vu_add4(&offset, &offset, &ckn_body_collision_offsets[animation]);
    actor->x = offset.v[0];
    actor->y = offset.v[1];
    actor->z = offset.v[2];
    actor->body_radius = offset.v[3];
}

void ckn_body_callback(void) {}

void ckn_update_ground(Object_246060 *object)
{
    extern void character_set_animation_speed(Character *, int);
    extern void enemy_set_action(Object_246060 *, int);
    extern void enemy_set_state(Object_246060 *, int);
    Vector below;
    Vector above;
    Vector delta;
    Hit contact;

    if (object->blocked)
        return;

    /* The original skips contact initialization when action is already 0x23. */
    if (object->action != 0x23) {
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
            ckn_play_animation((char *)object, 0x13b9, 1);
            character_set_animation_speed(object->character, 0x2000);
            object->pending = 0;
            sh3_vu_sub4(&delta, &object->character->position, &object->character->previous_position);
            sh3_vu_normalize3(&object->destination, &delta);
            enemy_set_action(object, 0x23);
            enemy_set_state(object, 1);
            return;
        }
    }
    object->character->position.v[1] = contact.point.v[1];
    sh3_copy_quad(&object->character->ground_normal, &contact.normal);
    object->character->ground_height = contact.point.v[1];
}

int ckn_is_player_near(const Actor2 *actor)
{
    Vector difference;
    const Skeleton *pose;
    float distance;
    player_get_position(&difference);
    pose = actor->character;
    sh3_vu_sub4(&difference, &pose->position, &difference);
    sh3_geo_square4(&difference, &difference);
    distance = __sqrt(difference.v[0] + difference.v[2], 0.0f);
    if (distance < actor->factor * actor->sight_scale ||
        distance < 300.0f + actor->body_radius) {
        if (difference.v[1] < 2250000.0f)
            return 1;
    }
    return 0;
}

int ckn_is_on_screen(const Actor2 *shape, const Vector *origin)
{
    Matrix transform;
    Vector points[6];
    int i;

    for (i = 0; i < 6; ++i)
        sh3_copy_quad(&points[i], origin);
    points[0].v[0] += 400.0f * shape->width_scale;
    points[1].v[0] -= 400.0f * shape->width_scale;
    points[2].v[2] += 400.0f * shape->width_scale;
    points[3].v[2] -= 400.0f * shape->width_scale;
    points[4].v[1] -= 700.0f * shape->height_scale;
    effect_get_clip_matrix(&transform);
    return 1 ^ (effect_count_clipped_points(&transform, points, 6) == 6);
}

int ckn_can_hear_sound(Vector *output, const Actor_2463b0 *actor)
{
    Vector source;
    float gain;
    if (enemy_get_heard_sound(&source, &gain)) {
        const float *point = source.v;
        float distance = sh3_distance3(actor->character->position, point);
        float scaled = 50000.0f * gain / distance;
        if (!(scaled < 35.0f * actor->hearing_threshold_scale)) {
            sh3_copy_quad(output, point);
            return 1;
        }
    }
    return 0;
}

void ckn_action_start(void *a) { enemy_set_action(a,0x1); }

void ckn_action_begin_wander(Actor2 *actor)
{
    enemy_set_action(actor, 2);
    ckn_update_height(actor);
    ckn_update_collision(actor);
}

static inline int sweep(Vector *hit, Skeleton *motion, const Vector *start, const Vector *end,
                        float increment, float angle, float distance)
{
    return enemy_find_detour_by_angle(hit, motion, start, end, angle, increment, distance);
}
void ckn_action_wander(Actor2 *actor)
{
    extern void enemy_set_action(Actor2 *, int);
    Skeleton *motion;
    Vector difference, hit, start, end, path;
    float yaw, maxSpeed, maxTurn, searchTurn, minSpeed, accelerate, decelerate;
    float fieldOfView;
    unsigned int pathId;

    ckn_update_alert((Actor2 *)actor);
    motion = actor->character;
    maxSpeed = 500.0f * actor->width_scale;
    maxTurn = 3.0f * frame_get_seconds();
    minSpeed = 30.0f * frame_get_seconds();
    searchTurn = 2.0f * frame_get_seconds();
    accelerate = actor->width_scale * (500.0f * frame_get_seconds());
    decelerate = 1000.0f * frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        if (actor->current_animation != 0x13ae) {
            ckn_play_animation((char *)actor, 0x13ae, 1);
        }
        actor->phase_timer = 0.0f;
        ++actor->action_step;
        /* Fall through. */
    case 1:
        if ((motion->speed += accelerate) > maxSpeed) {
            motion->speed = maxSpeed;
        }
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 150.0f;

        if ((actor->phase_timer += frame_get_seconds()) >= 5.0f) {
            float side, radius, increment;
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

            math_heading_to_scaled_vector(&end, side, radius = 2000.0f);
            sh3_vu_add4(&end, &start, &end);
            if (sweep(&hit, motion, &start, &end, increment = 0.15707964f, 0.31415927f, radius)) {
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
            math_heading_to_scaled_vector(&end, motion->yaw, 2000.0f);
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
        if ((motion->speed -= decelerate) < minSpeed) {
            motion->speed = minSpeed;
        }
        if (enemy_turn_toward_angle(&yaw, motion->yaw, actor->target_yaw, searchTurn)) {
            actor->action_step = 1;
        }
        motion->yaw = yaw;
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
            if (sh3_distance3(motion->position.v, actor->target_position.v) <= 500.0f) {
                actor->action_step = 1;
            }
            break;
        }
        break;
    }

    ckn_sync_animation_to_speed((char *)motion, 600.0f * actor->width_scale);
    motion->move_angle = motion->yaw;
    ckn_apply_velocity((S *)actor);
    if (!(actor->path_speed <= 0.0f))
        actor->path_speed -= frame_get_seconds();
    ckn_select_attack((Obj_247780 *)actor, 0);
    if (actor->flag) {
        fieldOfView = 3.1384511f;
        if ((actor->cooldown -= frame_get_seconds()) <= 0.0f)
            actor->flag = 0;
    } else {
        fieldOfView = 0.7853982f;
    }
    if (ckn_can_hear_sound((Vector *)&hit, (const Actor_2463b0 *)actor)) {
        enemy_set_action(actor, 3);
        ckn_set_alert((S *)actor);
        sh3_copy_quad(&actor->target_position, &hit);
        actor->timeout = 5.0f;
        actor->refresh = 0.0f;
    } else if (enemy_can_see_player_past_open_walls(motion, &motion->position, motion->yaw, fieldOfView, 3000.0f * actor->sight_scale) ||
               ckn_is_player_near((const Actor2 *)actor) || enemy_notices_flashlight(motion, 4000.0f)) {
        enemy_set_action(actor, 3);
        ckn_set_alert((S *)actor);
        player_get_position(&actor->target_position);
        actor->timeout = 5.0f;
        actor->refresh = 0.0f;
    }
    if (actor->path_speed <= 0.0f &&
        enemy_find_nearest_bait(&pathId, &path, &motion->position, motion->yaw, 0.7853982f, 0.01f,
                     3000.0f / actor->sight_scale)) {
        enemy_set_action(actor, 6);
        ckn_set_alert((S *)actor);
        sh3_copy_quad(&actor->target_position, &path);
        actor->timeout = 5.0f;
        actor->refresh = 0.0f;
    }
    ckn_update_height((Actor2 *)actor);
    ckn_update_collision((Actor2 *)actor);
}

void ckn_select_attack(Obj_247780 *a0, unsigned int a1) {
    extern void enemy_set_action(Obj_247780 *, int);
    Ent *ent = a0->character;
    if (a0->f94 <= 0.0f) {
        if (math_random_float() > a0->f8c) {
            a0->f94 = a0->f98;
            return;
        }
        if (!enemy_test_shared_flags(0x9e)) {
            if (enemy_can_see_player_unobstructed(ent, ent->position, ent->f34, 0.7853982f, 800.0f * a0->width_scale)) {
                enemy_set_action(a0, 9);
                a0->alert_level = 2;
            } else if (enemy_can_see_player_unobstructed(ent, ent->position, ent->f34, 0.15707964f, 1100.0f * a0->width_scale)) {
                if (a0->f90 <= 0.0f) {
                    enemy_set_action(a0, 8);
                    a0->alert_level = 2;
                } else {
                    a0->f90 = (float)a1;
                }
            }
        }
    }
    if (a0->f94 > 0.0f) {
        a0->f94 -= frame_get_seconds();
    }
    if (a0->f90 > 0.0f) {
        a0->f90 -= frame_get_seconds();
    }
}

static inline int initial_path(float range, float epsilon, float broad, int *path_result,
                               Vector *position, const Vector *origin, float yaw)
{
    extern int enemy_find_nearest_bait(int *, Vector *, const Vector *, float, float, float, float);
    return enemy_find_nearest_bait(path_result, position, origin, yaw, broad, epsilon, range);
}
static inline int check_path(float broad, float range, float narrow, Vector *result,
                             Skeleton *motion, const Vector *start, const Vector *end)
{
    return enemy_find_detour_by_angle(result, motion, start, end, broad, narrow, range);
}
void ckn_action_go_to_bait(Actor2 *actor)
{
    extern void enemy_set_action(Actor2 *, int);
    extern void enemy_set_state(Actor2 *, int);
    Skeleton *motion = actor->character;
    Vector direction, result, start, end, position, fallback;
    float speed_limit, adjusted, rotation_speed, increment;
    int path_result;
    float tick, epsilon, range, cone;
    speed_limit = actor->walk_speed * actor->width_scale;
    tick = frame_get_seconds();
    rotation_speed = 3.0f * tick;
    tick = frame_get_seconds();
    increment = actor->width_scale * (700.0f * tick);

    if (initial_path(range = 3000.0f / actor->sight_scale, epsilon = 0.01f, cone = 0.7853982f,
                     &path_result, &position, &motion->position, motion->yaw)) {
        sh3_copy_quad(&actor->target_position, &position);
        actor->timeout = 5.0f;
        actor->refresh = 0.0f;
        switch (actor->action_step) {
        case 0:
            if (!actor->alternative) {
                if (actor->current_animation != 0x13ae)
                    ckn_play_animation((char *)actor, 0x13ae, 1);
            } else {
                if (actor->current_animation != 0x13af)
                    ckn_play_animation((char *)actor, 0x13af, 1);
            }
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
                    float narrow, range, broad;
                    sh3_copy_quad(&fallback, &result);
                    if (!check_path(broad = 0.7853982f, range = 1500.0f * actor->sight_scale,
                                   narrow = 0.3926991f, &result, motion, &start, &end))
                        sh3_transfer_quad(&fallback, &result);
                    sh3_vec_direction(&motion->position, &result, &direction);
                    actor->desired_yaw = math_vector_heading(&direction);
                    enemy_turn_toward_angle(&adjusted, motion->yaw, actor->desired_yaw, rotation_speed);
                    motion->yaw = adjusted;
                } else {
                    enemy_set_action(actor, 2);
                    actor->flag = 1;
                    actor->cooldown = 2.0f;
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
    }

update:
    if ((actor->timeout -= frame_get_seconds()) <= 0.0f)
        enemy_set_action(actor, 2);
    if (ckn_can_hear_sound((Vector *)&result, (const Actor_2463b0 *)actor)) {
        enemy_set_action(actor, 3);
        sh3_copy_quad(&actor->target_position, &result);
        enemy_set_state(actor, 0);
        actor->timeout = 5.0f;
        actor->path_speed = 10.0f * actor->sight_scale;
    } else if (enemy_can_see_player_past_open_walls(motion, &motion->position, motion->yaw,
                           0.7853982f, 3000.0f * actor->sight_scale) ||
               ckn_is_player_near((const Actor2 *)actor) || enemy_notices_flashlight(motion, 4000.0f)) {
        enemy_set_action(actor, 3);
        player_get_position(&actor->target_position);
        enemy_set_state(actor, 0);
        actor->timeout = 5.0f;
        actor->path_speed = 10.0f * actor->sight_scale;
    }
    if (actor->requested_animation == 0x13ae)
        ckn_sync_animation_to_speed((char *)motion, 600.0f * actor->width_scale);
    else
        ckn_sync_animation_to_speed((char *)motion, 1400.0f * actor->width_scale);
    motion->move_angle = motion->yaw;
    ckn_apply_velocity((S *)actor);
    ckn_update_height((Actor2 *)actor);
    ckn_update_collision((Actor2 *)actor);
}

void ckn_action_eat_bait(S *a0) {
    extern int character_is_animation_finished(Character *);
    extern void player_get_position(Vec4 *);
    extern void enemy_set_action(S *, int);
    Character *ent = a0->actor;
    switch (a0->action_step) {
    case 0:
        ent->speed = 0.0f;
        ckn_play_animation((char *)a0, 0x13c3, 1);
        a0->action_step++;
    case 1:
        if (character_is_animation_finished(ent)) {
            ckn_play_animation((char *)a0, 0x13c6, 1);
            a0->action_step++;
        }
        break;
    case 2:
        if (ckn_is_player_near((const Actor2 *)a0)) {
            ckn_play_animation((char *)a0, 0x13c4, 1);
            player_get_position(&a0->target_position);
            a0->action_step++;
        }
        if (!enemy_consume_bait((void *)a0->fb0, 4.0f)) {
            ckn_play_animation((char *)a0, 0x13c5, 1);
            a0->action_step += 2;
        }
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 2);
        }
        break;
    case 3:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 3);
            a0->fa0 = 5.0f;
            a0->fac = 10.0f * a0->sight_scale;
        }
        break;
    case 4:
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 2);
            ckn_set_alert((S *)a0);
            a0->f130 = 1;
            a0->f9c = 2.0f;
            a0->fa4 = 0.0f;
        }
        break;
    }
    ckn_apply_velocity((S *)a0);
    ckn_update_height((Actor2 *)a0);
    ckn_update_collision((Actor2 *)a0);
}

void ckn_action_leap_attack(State *e)
{
    extern int character_is_animation_finished(Character *);
    extern unsigned short character_get_animation_frame(Character *);
    extern int ckn_play_sound(State *,int,float *,int,float);
    extern void enemy_set_action(State *,int);
    Character *a=e->actor;
    switch(e->action_step){
    case 0:
        a->speed=0;
        e->vy=500.0f*e->height_scale;
        ckn_play_animation((char *)e,0x13b0,1);
        battle_clear_hit(a);
        e->jumping=1;
        e->count=0;
        if(e->alert_level==2) e->turn=0x400;
        else e->turn=0;
        ++e->action_step;
    case 1:
        if(character_get_animation_frame(a)>=9){
            if(a->speed==0) a->speed=8000.0f*e->width_scale;
            a->position.v[1]-=e->vy*frame_get_seconds();
            e->vy-=4900.0f*frame_get_seconds();
            a->speed-=e->width_scale*(8000.0f*frame_get_seconds()/4.0f);
        }
        POSE();
        if((e->vy<0 && ckn_check_landing((Actor_248370 *)e))||character_get_animation_frame(a)>=18){
            ++e->action_step;
            a->speed=0;
            e->jumping=0;
            ckn_play_sound(e,0x427e,a->position.v,0,e->volume);
        }
        break;
    case 2:
        POSE();
        if(character_get_animation_frame(a)==45 && e->count==0){
            ckn_play_sound(e,0x427e,a->position.v,0,e->volume);
            e->count++;
        }
        if(character_is_animation_finished(a)){
            e->speed=2;
            enemy_set_action(e,5);
            e->phase_timer=5;
        }
        break;
    }
    ckn_apply_velocity((S *)e);
    ckn_update_height((Actor2 *)e);
    ckn_update_collision((Actor2 *)e);
}

static inline void apply_hit(Actor_248370 *actor, const Vector *contact, const float *height)
{
    actor->character->position.v[1] = *height;
    sh3_copy_quad(&actor->character->contact, contact);
    actor->character->ground = *height;
}
int ckn_check_landing(Actor_248370 *actor)
{
    Vector start, end;
    Hit hit;
    sh3_copy_quad(&start, &actor->character->position);
    sh3_copy_quad(&end, &actor->character->position);
    start.v[1] -= 150.0f;
    end.v[1] += 50.0f;
    collision_ray_test(&hit, 0, &start, &end, 0x108);
    if (hit.kind != 1)
        return 0;
    apply_hit(actor, &hit.normal, &hit.point.v[1]);
    return 1;
}

void ckn_action_attack(State_248430 *e)
{
    extern int character_is_animation_finished(Character *);
    extern unsigned short character_get_animation_frame(Character *);
    extern int ckn_play_sound(State_248430 *,int,float *,int,float);
    extern void character_set_animation_speed(Character *,short);
    extern int enemy_turn_toward_angle(float *, float, float, float);
    extern void enemy_set_action(State_248430 *,int);
    Character *a=e->actor;
    float y,target;
    float dt=1000.0f*frame_get_seconds();
    switch(e->action_step){
    case 0:
        ckn_play_animation((char *)e,0x13b1,1);
        battle_clear_hit(a);
        ckn_play_sound(e,0x427f,a->position.v,0,e->volume);
        e->count=0;
        e->action_step++;
    case 1:
        character_set_animation_speed(a,math_random_int()%512-256);
        a->speed-=dt;
        if(a->speed<0)a->speed=0;
        switch(e->actor->type_variant){
        case 6: battle_queue_attack(a, 0, 125, 0); break;
        case 5: battle_queue_attack(a, 0, 127, 0); break;
        default:
            battle_attack_clear(a,0);
            battle_queue_attack(a, 0, 129, 0);
            break;
        }
        e->action_step++;
        break;
    case 2:
        if(e->turn){
            target=enemy_get_angle_to_player(a->position.v);
            enemy_turn_toward_angle(&y, a->rotation.v[1], target, 3.0f*frame_get_seconds());
            a->rotation.v[1]=y;
        }
        if((character_get_animation_frame(a)==12 && e->count==0)||(character_get_animation_frame(a)==39 && e->count==1)){
            ckn_play_sound(e,0x427e,a->position.v,0,e->volume);
            e->count++;
        }
        ckn_update_collision_offset((Actor_245d90 *)e,0x13b1);
        a->speed-=dt;
        if(a->speed<0)a->speed=0;
        switch(e->actor->type_variant){
        case 6: battle_queue_attack(a, 0, 125, 0); break;
        case 5: battle_queue_attack(a, 0, 127, 0); break;
        default:
            battle_attack_clear(a,0);
            battle_queue_attack(a, 0, 129, 0);
            break;
        }
        if(character_is_animation_finished(a)){
            e->speed=2;
            enemy_set_action(e,5);
            e->phase_timer=5;
        }
        break;
    }
    ckn_update_height((Actor2 *)e);
    ckn_update_collision((Actor2 *)e);
}

void ckn_action_flinch_front(Actor4 *actor)
{
    extern int character_is_animation_finished(Character *);
    extern void enemy_set_action(Actor4 *, int);
    Character *skeleton = actor->character;
    float elapsed = 1000.0f * frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        ckn_play_animation((char *)actor, 5042, 1);
        skeleton->speed = 0.0f;
        ++actor->action_step;
    case 1:
        if ((skeleton->speed -= elapsed) < 0.0f)
            skeleton->speed = 0.0f;
        if ((unsigned short)character_get_animation_frame(skeleton) >= 7)
            ++actor->action_step;
        break;
    case 2:
        if ((skeleton->speed -= elapsed) < 0.0f)
            skeleton->speed = 0.0f;
        character_set_animation_speed(skeleton, actor->counter);
        if (character_is_animation_finished(skeleton)) {
            actor->flag = 1;
            enemy_set_action(actor, 3);
            enemy_set_state(actor, 0);
            actor->counter = 0;
        }
        if (skeleton->damage.health <= 0.0f || !(actor->accumulated_damage < actor->damage_threshold)) {
            enemy_set_action(actor, 19);
            enemy_set_state(actor, 6);
        }
        break;
    }
    if ((unsigned short)character_get_animation_frame(skeleton) <= 3) {
        Vector step;
        sh3_vu_origin(&step);
        step.v[2] = actor->width_scale * (-600.0f * frame_get_seconds());
        ckn_move_local((Skeleton *)skeleton, (Vector *)&step);
    }
    if ((unsigned short)character_get_animation_frame(skeleton) >= 15 &&
        (unsigned short)character_get_animation_frame(skeleton) <= 22) {
        Vector step;
        sh3_vu_origin(&step);
        step.v[2] = actor->width_scale * (500.0f * frame_get_seconds());
        ckn_move_local((Skeleton *)skeleton, (Vector *)&step);
    }
    ckn_update_height((Actor2 *)actor);
    ckn_update_collision((Actor2 *)actor);
}

void ckn_action_flinch_back(Actor4 *actor)
{
    extern int character_is_animation_finished(Character *);
    extern void enemy_set_action(Actor4 *, int);
    Character *skeleton = actor->character;
    float elapsed = 1000.0f * frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        ckn_play_animation((char *)actor, 5043, 1);
        skeleton->speed = 0.0f;
        ++actor->action_step;
    case 1:
        if ((skeleton->speed -= elapsed) < 0.0f)
            skeleton->speed = 0.0f;
        if ((unsigned short)character_get_animation_frame(skeleton) >= 7)
            ++actor->action_step;
        break;
    case 2:
        if ((skeleton->speed -= elapsed) < 0.0f)
            skeleton->speed = 0.0f;
        character_set_animation_speed(skeleton, actor->counter);
        if (character_is_animation_finished(skeleton)) {
            actor->flag = 1;
            enemy_set_action(actor, 3);
            enemy_set_state(actor, 0);
            actor->counter = 0;
        }
        if (skeleton->damage.health <= 0.0f || !(actor->accumulated_damage < actor->damage_threshold)) {
            enemy_set_action(actor, 19);
            enemy_set_state(actor, 6);
        }
        break;
    }
    if ((unsigned short)character_get_animation_frame(skeleton) < 4) {
        Vector step;
        sh3_vu_origin(&step);
        step.v[2] = actor->width_scale * (500.0f * frame_get_seconds());
        ckn_move_local((Skeleton *)skeleton, (Vector *)&step);
    }
    ckn_update_height((Actor2 *)actor);
    ckn_update_collision((Actor2 *)actor);
}

void ckn_action_flinch_rapid_front(Actor_248b70 *actor)
{
    extern int character_is_animation_finished(Character *);
    extern void enemy_set_action(Actor_248b70 *, int);
    extern void enemy_set_state(Actor_248b70 *, int);
    Character *skeleton = actor->character;
    float elapsed = 1000.0f * frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        ckn_play_animation((char *)actor, 5042, 0);
        skeleton->speed = 0.0f;
        ++actor->action_step;
    case 1:
        if ((skeleton->speed -= elapsed) < 0.0f)
            skeleton->speed = 0.0f;
        character_set_animation_speed(skeleton, 1024);
        ++actor->action_step;
        break;
    case 2:
        if ((skeleton->speed -= elapsed) < 0.0f)
            skeleton->speed = 0.0f;
        character_set_animation_speed(skeleton, 1024);
        if (character_is_animation_finished(skeleton)) {
            actor->flag = 1;
            enemy_set_action(actor, 3);
            enemy_set_state(actor, 0);
            actor->counter = 0;
        }
        if (skeleton->damage.health <= 0.0f || !(actor->accumulated_damage < actor->damage_threshold)) {
            enemy_set_action(actor, 19);
            enemy_set_state(actor, 6);
        }
        break;
    }
    if ((unsigned short)character_get_animation_frame(skeleton) < 4) {
        Vector step;
        sh3_vu_origin(&step);
        step.v[2] = actor->width_scale * (-500.0f * frame_get_seconds());
        ckn_move_local((Skeleton *)skeleton, (Vector *)&step);
    }
    ckn_update_height((Actor2 *)actor);
    ckn_update_collision((Actor2 *)actor);
}

void ckn_action_flinch_rapid_back(Actor_248b70 *actor)
{
    extern int character_is_animation_finished(Character *);
    extern void enemy_set_action(Actor_248b70 *, int);
    extern void enemy_set_state(Actor_248b70 *, int);
    Character *skeleton = actor->character;
    float elapsed = 1000.0f * frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        ckn_play_animation((char *)actor, 5043, 0);
        ++actor->action_step;
        skeleton->speed = 0.0f;
    case 1:
        if ((skeleton->speed -= elapsed) < 0.0f)
            skeleton->speed = 0.0f;
        character_set_animation_speed(skeleton, 1024);
        ++actor->action_step;
        break;
    case 2:
        if ((skeleton->speed -= elapsed) < 0.0f)
            skeleton->speed = 0.0f;
        character_set_animation_speed(skeleton, 1024);
        if (character_is_animation_finished(skeleton)) {
            actor->flag = 1;
            enemy_set_action(actor, 3);
            enemy_set_state(actor, 0);
            actor->counter = 0;
        }
        if (skeleton->damage.health <= 0.0f || !(actor->accumulated_damage < actor->damage_threshold)) {
            enemy_set_action(actor, 19);
            enemy_set_state(actor, 6);
        }
        break;
    }
    if ((unsigned short)character_get_animation_frame(skeleton) < 4) {
        Vector step;
        sh3_vu_origin(&step);
        step.v[2] = actor->width_scale * (500.0f * frame_get_seconds());
        ckn_move_local((Skeleton *)skeleton, (Vector *)&step);
    }
    ckn_update_height((Actor2 *)actor);
    ckn_update_collision((Actor2 *)actor);
}

void ckn_action_flinch_shotgun_front(Actor2 *actor)
{
    extern int character_is_animation_finished(Skeleton *);
    extern void enemy_set_action(Actor2 *, int);
    extern void enemy_set_state(Actor2 *, int);
    extern int character_get_animation_frame(Skeleton *);
    extern int ckn_play_sound(Actor2 *, int, Vector *, int, float);
    Skeleton *skeleton = actor->character;
    float elapsed = 1000.0f * frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        skeleton->speed = 0.0f;
        if (skeleton->health <= 0.0f || !(actor->accumulated_damage < actor->damage_threshold)) {
            enemy_set_action(actor, 20);
            enemy_set_state(actor, 6);
            break;
        }
        ckn_play_animation((char *)actor, 5044, 1);
        actor->action = 0;
        ++actor->action_step;
    case 1:
        if ((skeleton->speed -= elapsed) < 0.0f)
            skeleton->speed = 0.0f;
        ++actor->action_step;
        break;
    case 2:
        if ((skeleton->speed -= elapsed) < 0.0f)
            skeleton->speed = 0.0f;
        if (character_is_animation_finished(skeleton)) {
            actor->flag = 1;
            enemy_set_action(actor, 3);
            enemy_set_state(actor, 0);
            actor->counter = 0;
        }
        if (((unsigned short)character_get_animation_frame(skeleton) == 8 && actor->action == 0) ||
            ((unsigned short)character_get_animation_frame(skeleton) == 55 && actor->action == 1)) {
            ckn_play_sound(actor, 0x427e, &skeleton->position, 0, actor->heading);
            ++actor->action;
        }
        break;
    }
    if ((unsigned short)character_get_animation_frame(skeleton) < 9) {
        Vector step;
        sh3_vu_origin(&step);
        step.v[2] = actor->width_scale * (-500.0f * frame_get_seconds());
        ckn_move_local((Skeleton *)skeleton, (Vector *)&step);
    }
    ckn_update_height((Actor2 *)actor);
    ckn_update_collision((Actor2 *)actor);
}

void ckn_action_flinch_shotgun_back(Actor2 *actor)
{
    extern int character_is_animation_finished(Skeleton *);
    extern void enemy_set_action(Actor2 *, int);
    extern void enemy_set_state(Actor2 *, int);
    extern int character_get_animation_frame(Skeleton *);
    extern int ckn_play_sound(Actor2 *, int, Vector *, int, float);
    Skeleton *skeleton = actor->character;
    float elapsed = 1000.0f * frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        skeleton->speed = 0.0f;
        if (skeleton->health <= 0.0f || !(actor->accumulated_damage < actor->damage_threshold)) {
            enemy_set_action(actor, 21);
            enemy_set_state(actor, 6);
            break;
        }
        ckn_play_animation((char *)actor, 5045, 1);
        actor->action = 0;
        ++actor->action_step;
    case 1:
        if ((skeleton->speed -= elapsed) < 0.0f)
            skeleton->speed = 0.0f;
        ++actor->action_step;
        break;
    case 2:
        if (character_is_animation_finished(skeleton)) {
            actor->flag = 1;
            enemy_set_action(actor, 3);
            enemy_set_state(actor, 0);
            actor->counter = 0;
        }
        if ((unsigned short)character_get_animation_frame(skeleton) == 10 && actor->action == 0) {
            ckn_play_sound(actor, 0x427e, &skeleton->position, 0, actor->heading);
            actor->action = 1;
        }
        break;
    }
    if ((unsigned short)character_get_animation_frame(skeleton) < 10) {
        Vector step;
        sh3_vu_origin(&step);
        step.v[2] = actor->width_scale * (-450.0f * frame_get_seconds());
        ckn_move_local((Skeleton *)skeleton, (Vector *)&step);
    }
    ckn_update_height((Actor2 *)actor);
    ckn_update_collision((Actor2 *)actor);
}

void ckn_action_flinch_side_minus(Actor4 *actor)
{
    extern int character_is_animation_finished(Character *);
    extern void enemy_set_action(Actor4 *, int);
    Character *skeleton = actor->character;
    float elapsed = 1000.0f * frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        skeleton->speed = 0.0f;
        ckn_play_animation((char *)actor, 5046, 1);
        ++actor->action_step;
    case 1:
        if ((skeleton->speed -= elapsed) < 0.0f)
            skeleton->speed = 0.0f;
        if ((unsigned short)character_get_animation_frame(skeleton) >= 4)
            ++actor->action_step;
        break;
    case 2:
        if ((skeleton->speed -= elapsed) < 0.0f)
            skeleton->speed = 0.0f;
        character_set_animation_speed(skeleton, actor->counter);
        if (character_is_animation_finished(skeleton)) {
            actor->flag = 1;
            enemy_set_action(actor, 3);
            enemy_set_state(actor, 0);
            actor->counter = 0;
        }
        if (skeleton->damage.health <= 0.0f || !(actor->accumulated_damage < actor->damage_threshold)) {
            enemy_set_action(actor, 19);
            enemy_set_state(actor, 6);
        }
        break;
    }
    if ((unsigned short)character_get_animation_frame(skeleton) > 0 &&
        (unsigned short)character_get_animation_frame(skeleton) < 7) {
        Vector lateralStep;
        sh3_vu_origin(&lateralStep);
        lateralStep.v[0] = -500.0f * frame_get_seconds();
        ckn_move_local((Skeleton *)skeleton, (Vector *)&lateralStep);
    }
    if ((unsigned short)character_get_animation_frame(skeleton) < 5) {
        Vector step;
        sh3_vu_origin(&step);
        step.v[2] = actor->width_scale * (-250.0f * frame_get_seconds());
        ckn_move_local((Skeleton *)skeleton, (Vector *)&step);
    }
    ckn_update_height((Actor2 *)actor);
    ckn_update_collision((Actor2 *)actor);
}

void ckn_action_flinch_side_plus(Actor4 *actor)
{
    extern int character_is_animation_finished(Character *);
    extern void enemy_set_action(Actor4 *, int);
    Character *skeleton = actor->character;
    float elapsed = 1000.0f * frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        skeleton->speed = 0.0f;
        ckn_play_animation((char *)actor, 5047, 1);
        ++actor->action_step;
    case 1:
        if ((skeleton->speed -= elapsed) < 0.0f)
            skeleton->speed = 0.0f;
        if ((unsigned short)character_get_animation_frame(skeleton) >= 7)
            ++actor->action_step;
        break;
    case 2:
        if ((skeleton->speed -= elapsed) < 0.0f)
            skeleton->speed = 0.0f;
        character_set_animation_speed(skeleton, actor->counter);
        if (character_is_animation_finished(skeleton)) {
            actor->flag = 1;
            enemy_set_action(actor, 3);
            enemy_set_state(actor, 0);
            actor->counter = 0;
        }
        if (skeleton->damage.health <= 0.0f || !(actor->accumulated_damage < actor->damage_threshold)) {
            enemy_set_action(actor, 19);
            enemy_set_state(actor, 6);
        }
        break;
    }
    if ((unsigned short)character_get_animation_frame(skeleton) > 0 &&
        (unsigned short)character_get_animation_frame(skeleton) < 7) {
        Vector lateralStep;
        sh3_vu_origin(&lateralStep);
        lateralStep.v[0] = 500.0f * frame_get_seconds();
        ckn_move_local((Skeleton *)skeleton, (Vector *)&lateralStep);
    }
    if ((unsigned short)character_get_animation_frame(skeleton) < 5) {
        Vector step;
        sh3_vu_origin(&step);
        step.v[2] = actor->width_scale * (-250.0f * frame_get_seconds());
        ckn_move_local((Skeleton *)skeleton, (Vector *)&step);
    }
    ckn_update_height((Actor2 *)actor);
    ckn_update_collision((Actor2 *)actor);
}

void ckn_action_flinch_heavy(Entity_2497e0 *p)
{
    extern void character_set_animation_speed(void *,int);
    extern void enemy_set_action(Entity_2497e0 *,int);
    extern void enemy_set_state(Entity_2497e0 *,int);
    extern unsigned short character_get_animation_frame(void *);
    float *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step){
    case 0:
        if(p->current_animation!=0x13b8) ckn_play_animation((char *)p,0x13b8,1);
        a[0x104/4]=0.0f;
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
            enemy_set_action(p,0x16);
            enemy_set_state(p,6);
        }
        break;
    }
    ckn_update_height((Actor2 *)p);
    ckn_update_collision((Actor2 *)p);
}

void ckn_action_fall(Actor2 *entity)
{
    extern unsigned short character_get_animation_frame(Skeleton *);
    extern int character_is_animation_finished(Skeleton *);
    extern int ckn_play_sound(Actor2 *, int, const Vector *, int, float);
    extern void enemy_set_action(Actor2 *, int);
    extern void enemy_set_state(Actor2 *, int);
    Skeleton *actor = entity->character;
    float delta = 1000.0f * frame_get_seconds();
    float zero = 0.0f;
    unsigned short phase = entity->action_step;
    switch (phase) {
    case 0:
        ckn_play_animation((char *)entity, 0x13b9, 1);
        entity->action = 0;
        ++entity->action_step;
    case 1:
        actor->speed -= delta;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        ++entity->action_step;
        break;
    case 2:
        ckn_update_collision_offset((Actor_245d90 *)entity, 0x13b9);
        actor->speed -= delta;
        if (actor->speed < 0.0f)
            actor->speed = 0.0f;
        if (character_get_animation_frame(actor) > 0 && character_get_animation_frame(actor) < 13) {
            Vector force;
            sh3_vu_origin(&force);
            force.v[2] = entity->width_scale * (-500.0f * frame_get_seconds());
            ckn_move_local((Skeleton *)actor, (Vector *)&force);
        }
        if (character_get_animation_frame(actor) >= 19 && character_get_animation_frame(actor) < 22) {
            Vector force;
            sh3_vu_origin(&force);
            force.v[2] = entity->width_scale * (-500.0f * frame_get_seconds());
            ckn_move_local((Skeleton *)actor, (Vector *)&force);
        }
        if (character_get_animation_frame(actor) == 23 && !entity->action) {
            ckn_play_sound(entity, 0x4281, &actor->position, 0, entity->heading);
            entity->action = 1;
        }
        if (character_is_animation_finished(actor)) {
            if (actor->health <= zero) {
                enemy_set_action(entity, 0x20);
                enemy_set_state(entity, 12);
            } else {
                enemy_set_action(entity, 0x18);
                enemy_set_state(entity, 9);
                entity->reactionTimer = 0;
                entity->transitionTime = enemy_get_down_time(actor, 30.0f);
                entity->transitioning = 1;
            }
        }
        break;
    }
    ckn_update_height((Actor2 *)entity);
    ckn_update_collision(entity);
}

void ckn_action_fall_shotgun_front(Actor2 *actor)
{
    extern int character_is_animation_finished(Skeleton *);
    extern void enemy_set_action(Actor2 *, int);
    extern void enemy_set_state(Actor2 *, int);
    extern int character_get_animation_frame(Skeleton *);
    extern int ckn_play_sound(Actor2 *, int, Vector *, int, float);
    Skeleton *skeleton = actor->character;
    float elapsed = 1000.0f * frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        ckn_play_animation((char *)actor, 5050, 1);
        actor->action = 0;
        skeleton->speed = 0.0f;
        ++actor->action_step;
    case 1:
        if ((skeleton->speed -= elapsed) < 0.0f)
            skeleton->speed = 0.0f;
        ++actor->action_step;
        break;
    case 2:
        ckn_update_collision_offset((Actor_245d90 *)actor, 5050);
        if ((skeleton->speed -= elapsed) < 0.0f)
            skeleton->speed = 0.0f;
        if ((unsigned short)character_get_animation_frame(skeleton) > 0 &&
            (unsigned short)character_get_animation_frame(skeleton) < 13) {
            Vector step;
            sh3_vu_origin(&step);
            step.v[2] = actor->width_scale * (-1000.0f * frame_get_seconds());
            ckn_move_local((Skeleton *)skeleton, (Vector *)&step);
        }
        if ((unsigned short)character_get_animation_frame(skeleton) == 24 && actor->action == 0) {
            ckn_play_sound(actor, 0x4281, &skeleton->position, 0, actor->heading);
            actor->action = 1;
        }
        if (character_is_animation_finished(skeleton)) {
            if (skeleton->health <= 0.0f) {
                enemy_set_action(actor, 31);
                enemy_set_state(actor, 12);
            } else {
                enemy_set_action(actor, 23);
                enemy_set_state(actor, 7);
                actor->reactionTimer = 0;
                actor->transitionTime = enemy_get_down_time(skeleton, 30.0f);
                actor->transitioning = 1;
            }
        }
        break;
    }
    ckn_update_height((Actor2 *)actor);
    ckn_update_collision((Actor2 *)actor);
}

void ckn_action_fall_shotgun_back(Actor2 *actor)
{
    extern int character_is_animation_finished(Skeleton *);
    extern void enemy_set_action(Actor2 *, int);
    extern void enemy_set_state(Actor2 *, int);
    extern int character_get_animation_frame(Skeleton *);
    extern int ckn_play_sound(Actor2 *, int, Vector *, int, float);
    Skeleton *skeleton = actor->character;
    float elapsed = 1000.0f * frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        ckn_play_animation((char *)actor, 5051, 1);
        actor->action = 0;
        skeleton->speed = 0.0f;
        ++actor->action_step;
    case 1:
        if ((skeleton->speed -= elapsed) < 0.0f)
            skeleton->speed = 0.0f;
        ++actor->action_step;
        break;
    case 2:
        ckn_update_collision_offset((Actor_245d90 *)actor, 5051);
        if ((skeleton->speed -= elapsed) < 0.0f)
            skeleton->speed = 0.0f;
        if ((unsigned short)character_get_animation_frame(skeleton) > 0 &&
            (unsigned short)character_get_animation_frame(skeleton) < 8) {
            Vector step;
            sh3_vu_origin(&step);
            step.v[2] = actor->width_scale * (1000.0f * frame_get_seconds());
            ckn_move_local((Skeleton *)skeleton, (Vector *)&step);
        }
        if ((unsigned short)character_get_animation_frame(skeleton) == 24 && actor->action == 0) {
            ckn_play_sound(actor, 0x4281, &skeleton->position, 0, actor->heading);
            actor->action = 1;
        }
        if (character_is_animation_finished(skeleton)) {
            if (skeleton->health <= 0.0f) {
                enemy_set_action(actor, 32);
                enemy_set_state(actor, 12);
            } else {
                enemy_set_action(actor, 24);
                enemy_set_state(actor, 9);
                actor->reactionTimer = 0;
                actor->transitionTime = enemy_get_down_time(skeleton, 30.0f);
                actor->transitioning = 1;
            }
        }
        break;
    }
    ckn_update_height((Actor2 *)actor);
    ckn_update_collision((Actor2 *)actor);
}

void ckn_action_fall_heavy(Actor4 *a0) {
    extern int ckn_play_sound(Actor4 *, int, float *, int, float);
    extern int character_is_animation_finished(Character *);
    extern void enemy_set_action(Actor4 *, int);
    extern float enemy_get_down_time(Character *, float);
    Character *ent = a0->character;
    float dec = 1000.0f * frame_get_seconds();
    switch (a0->action_step) {
    case 0:
        ckn_play_animation((char *)a0, 0x13bc, 1);
        a0->f136 = 0;
        a0->action_step++;
    case 1:
        ent->speed -= dec;
        if (ent->speed < 0.0f) {
            ent->speed = 0.0f;
        }
        a0->action_step++;
        break;
    case 2:
        ckn_update_collision_offset((Actor_245d90 *)a0, 0x13bc);
        ent->speed -= dec;
        if (ent->speed < 0.0f) {
            ent->speed = 0.0f;
        }
        if ((unsigned short)character_get_animation_frame(ent) == 0x18 && a0->f136 == 0) {
            ckn_play_sound(a0, 0x4281, ent->position.v, 0, a0->fc4);
            a0->f136 = 1;
        }
        if (character_is_animation_finished(ent)) {
            if (ent->damage.health <= 0.0f) {
                enemy_set_action(a0, 0x20);
                enemy_set_state(a0, 0xc);
            } else {
                enemy_set_action(a0, 0x18);
                enemy_set_state(a0, 9);
                a0->fd8 = 0;
                a0->fc0 = enemy_get_down_time(ent, 30.0f);
                a0->f138 = 1;
            }
        }
        break;
    }
    ckn_update_height((Actor2 *)a0);
    ckn_update_collision((Actor2 *)a0);
}

void ckn_action_lie_1(Entity_24a240 *p)
{
    extern void enemy_set_action(Entity_24a240 *,int);
    extern void enemy_set_state(Entity_24a240 *,int);
    float *a=p->character;
    float amount, floor;
    float delta,timer,speed;
    floor=75.0f*p->width_scale;
    amount=frame_get_seconds()*1000.0f;
    switch(p->action_step){
    case 0:
        ckn_play_animation((char *)p,5055,1);
        enemy_set_flags(a,8);
        ++p->action_step;
    case 1:
        speed=a[0x104/4]-amount;
        a[0x104/4]=speed;
        if(speed<floor) a[0x104/4]=floor;
        a[0x110/4]=ckn_get_body_heading((const Pose_24a4c0 *)a);
        delta=frame_get_seconds();
        timer=p->timer+delta;
        p->timer=timer;
        if(!(timer<p->limit)){
            enemy_set_action(p,29);
            enemy_set_state(p,0xb);
            enemy_clear_flags(a,8);
        }
        break;
    }
    if(ckn_is_blocked_ahead((Pose_24a5a0 *)a)) a[0x104/4]=0.0f;
    else ckn_apply_velocity((S *)p);
    ckn_update_height((Actor2 *)p);
    ckn_update_collision((Actor2 *)p);
}

void ckn_action_lie_2(Entity_24a240 *p)
{
    extern void enemy_set_action(Entity_24a240 *,int);
    extern void enemy_set_state(Entity_24a240 *,int);
    float *a=p->character;
    float amount, floor;
    float delta,timer,speed;
    floor=75.0f*p->width_scale;
    amount=frame_get_seconds()*1000.0f;
    switch(p->action_step){
    case 0:
        ckn_play_animation((char *)p,5056,1);
        enemy_set_flags(a,8);
        ++p->action_step;
    case 1:
        speed=a[0x104/4]-amount;
        a[0x104/4]=speed;
        if(speed<floor) a[0x104/4]=floor;
        a[0x110/4]=ckn_get_body_heading((const Pose_24a4c0 *)a);
        delta=frame_get_seconds();
        timer=p->timer+delta;
        p->timer=timer;
        if(!(timer<p->limit)){
            enemy_set_action(p,30);
            enemy_set_state(p,0xb);
            enemy_clear_flags(a,8);
        }
        break;
    }
    if(ckn_is_blocked_ahead((Pose_24a5a0 *)a)) a[0x104/4]=0.0f;
    else ckn_apply_velocity((S *)p);
    ckn_update_height((Actor2 *)p);
    ckn_update_collision((Actor2 *)p);
}

float ckn_get_body_heading(const Pose_24a4c0 *pose)
{
    Vector point, direction;
    Matrix_24a4c0 rotation, jointTransform;
    const Joint_24a4c0 *joint;
    rotation.words = pose->world_matrix;
    joint = pose->first_joint->next;
    sh3_copy_matrix4(&jointTransform, &joint->transform);
    sh3_copy_quad(&point, &joint->transform.row[3]);
    jointTransform.row[3].v[3] = 1.0f;
    jointTransform.row[3].v[2] = 0.0f;
    jointTransform.row[3].v[1] = 0.0f;
    jointTransform.row[3].v[0] = 0.0f;
    sh3_vu_transform4(&point, &rotation, &point);
    sh3_vec_direction(&pose->position, &point, &direction);
    return math_vector_heading(&direction);
}

int ckn_is_blocked_ahead(Pose_24a5a0 *pose)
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

void ckn_action_get_up_1(Entity_24a670 *p)
{
    extern void character_set_animation_speed(void *,int);
    extern void enemy_set_action(Entity_24a670 *,int);
    extern void enemy_set_state(Entity_24a670 *,int);
    float *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step){
    case 0:
        ckn_play_animation((char *)p,0x13bd,1);
        if(p->active==2) ckn_stop_sound((void *)((int)p), 0x4280, (int)p->sound);
        p->active=0;
        ++p->action_step;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,p->second);
        ++p->action_step;
        break;
    case 2:
        ckn_update_collision_offset((Actor_245d90 *)p,0x13bd);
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
    ckn_update_height((Actor2 *)p);
    ckn_update_collision((Actor2 *)p);
}

void ckn_action_get_up_2(Entity_24a670 *p)
{
    extern void character_set_animation_speed(void *,int);
    extern void enemy_set_action(Entity_24a670 *,int);
    extern void enemy_set_state(Entity_24a670 *,int);
    float *a=p->character;
    float amount=frame_get_seconds()*1000.0f;
    switch(p->action_step){
    case 0:
        ckn_play_animation((char *)p,0x13be,1);
        if(p->active==2) ckn_stop_sound((void *)((int)p), 0x4280, (int)p->sound);
        p->active=0;
        ++p->action_step;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,p->second);
        ++p->action_step;
        break;
    case 2:
        ckn_update_collision_offset((Actor_245d90 *)p,0x13be);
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
    ckn_update_height((Actor2 *)p);
    ckn_update_collision((Actor2 *)p);
}

void ckn_action_lying_hit_1(Entity_24a950 *p)
{
    extern void enemy_set_action(Entity_24a950 *,int);
    extern void enemy_set_state(Entity_24a950 *,int);
    float *a=p->character;
    switch(p->action_step) {
    case 0:
        ckn_play_animation((char *)p,5057,1);
        ++p->action_step;
    case 1:
        ++p->action_step;
        break;
    case 2: {
        float delta, timer;
        delta=frame_get_seconds();
        timer=p->timer+delta;
        p->timer=timer;
        if(!(timer<p->limit)) {
            enemy_set_action(p,29);
            enemy_set_state(p,0xb);
            enemy_clear_flags(a,8);
        } else if(character_is_animation_finished(a)) {
            enemy_set_action(p,23);
            enemy_set_state(p,7);
        }
        break;
    }
    }
    if(a[0x19c/4]<=0.0f) {
        enemy_set_action(p,31);
        enemy_set_state(p,0xc);
        if(p->active==2) ckn_stop_sound((void *)((int)p), 0x4280, (int)p->sound);
        p->active=0;
    }
    ckn_update_height((Actor2 *)p);
    ckn_update_collision((Actor2 *)p);
}

void ckn_action_lying_hit_1_repeat(Entity_24a950 *p)
{
    extern void character_set_animation_speed(void *,int);
    extern void enemy_set_action(Entity_24a950 *,int);
    extern void enemy_set_state(Entity_24a950 *,int);
    float *a=p->character;
    switch(p->action_step) {
    case 0:
        ckn_play_animation((char *)p,5057,0);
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
            enemy_set_action(p,29);
            enemy_set_state(p,0xb);
            enemy_clear_flags(a,8);
        } else if(character_is_animation_finished(a)) {
            enemy_set_action(p,23);
            enemy_set_state(p,7);
        }
        break;
    }
    }
    if(a[0x19c/4]<=0.0f) {
        enemy_set_action(p,31);
        enemy_set_state(p,0xc);
        if(p->active==2) ckn_stop_sound((void *)((int)p), 0x4280, (int)p->sound);
        p->active=0;
    }
    ckn_update_height((Actor2 *)p);
    ckn_update_collision((Actor2 *)p);
}

void ckn_action_lying_hit_2(Entity_24a950 *p)
{
    extern void enemy_set_action(Entity_24a950 *,int);
    extern void enemy_set_state(Entity_24a950 *,int);
    float *a=p->character;
    switch(p->action_step) {
    case 0:
        ckn_play_animation((char *)p,5058,1);
        ++p->action_step;
    case 1:
        ++p->action_step;
        break;
    case 2: {
        float delta, timer;
        delta=frame_get_seconds();
        timer=p->timer+delta;
        p->timer=timer;
        if(!(timer<p->limit)) {
            enemy_set_action(p,30);
            enemy_set_state(p,0xb);
            enemy_clear_flags(a,8);
        } else if(character_is_animation_finished(a)) {
            enemy_set_action(p,24);
            enemy_set_state(p,9);
        }
        break;
    }
    }
    if(a[0x19c/4]<=0.0f) {
        enemy_set_action(p,32);
        enemy_set_state(p,0xc);
        if(p->active==2) ckn_stop_sound((void *)((int)p), 0x4280, (int)p->sound);
        p->active=0;
    }
    ckn_update_height((Actor2 *)p);
    ckn_update_collision((Actor2 *)p);
}

void ckn_action_lying_hit_2_repeat(Entity_24a950 *p)
{
    extern void character_set_animation_speed(void *,int);
    extern void enemy_set_action(Entity_24a950 *,int);
    extern void enemy_set_state(Entity_24a950 *,int);
    float *a=p->character;
    switch(p->action_step) {
    case 0:
        ckn_play_animation((char *)p,5058,0);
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
            enemy_set_action(p,30);
            enemy_set_state(p,0xb);
            enemy_clear_flags(a,8);
        } else if(character_is_animation_finished(a)) {
            enemy_set_action(p,24);
            enemy_set_state(p,9);
        }
        break;
    }
    }
    if(a[0x19c/4]<=0.0f) {
        enemy_set_action(p,32);
        enemy_set_state(p,0xc);
        if(p->active==2) ckn_stop_sound((void *)((int)p), 0x4280, (int)p->sound);
        p->active=0;
    }
    ckn_update_height((Actor2 *)p);
    ckn_update_collision((Actor2 *)p);
}

void ckn_action_die(Actor2 *actor)
{
    extern void enemy_set_flags(Skeleton *, int);
    extern void enemy_clear_flags(Skeleton *, int);
    extern int ckn_play_sound(Actor2 *, int, Vector *, int, float);
    extern void enemy_set_state(Actor2 *, int);
    Skeleton *model = actor->character;
    unsigned short phase = actor->action_step;
    switch (phase) {
    case 0:
    {
        Matrix rotation;
        Vector point;
        enemy_set_flags(model, 8);
        enemy_set_flags(model, 4);
        model->speed = 0.0f;
        model->move_angle = 0.0f;
        ckn_play_sound(actor, 0x4284, &model->position, 0, actor->heading);
        sh3_vu_origin(&point);
        point.v[0] = 0.0f;
        point.v[2] = -50.0f * actor->width_scale;
        sh3_vu_identity4(&rotation);
        math_matrix_rotate_y(&rotation, &rotation, model->yaw);
        sh3_vu_transform4(&point, &rotation, &point);
        sh3_vu_add4(&point, &point, &model->position);
        effect_request_blood_pool(&point, model, 0);
        game_data_count_enemy_kill(0x201, actor->last_hit_type);
        actor->timer_150 = 10.0f;
        ++actor->action_step;
    }
    case 1:
        if ((actor->timer_150 -= frame_get_seconds()) < 0.0f) {
            enemy_clear_flags(model, 8);
            enemy_clear_flags(model, 4);
            enemy_set_flags(model, 2);
            enemy_set_state(actor, 13);
            if (actor->character->type_variant == 7)
                actor->action_step = 2;
            else
                actor->action_step = 3;
        }
        ckn_update_height((Actor2 *)actor);
        ckn_update_collision((Actor2 *)actor);
        break;
    case 2:
        if (!(actor->height_scale <= 0.5f))
            actor->height_scale -= 0.1f * frame_get_seconds();
        else
            actor->action_step = phase + 1;
        break;
    case 3:
        break;
    }
    ++actor->elapsed_137;
}

void ckn_action_dying_hit_1(Actor_24b160 *p)
{
    void *anim=p->character;
    switch(p->action_step){
    case 0:
        ckn_play_animation((char *)p,0x13c8,1);
        ++p->action_step;
    case 1:
        if(character_is_animation_finished(anim)){
            enemy_set_action(p,0x1f);
            p->action_step=1;
        }
        break;
    }
    ckn_update_height((Actor2 *)p);
    ckn_update_collision((Actor2 *)p);
}

void ckn_action_dying_hit_2(Actor_24b160 *p)
{
    void *anim=p->character;
    switch(p->action_step){
    case 0:
        ckn_play_animation((char *)p,0x13c9,1);
        ++p->action_step;
    case 1:
        if(character_is_animation_finished(anim)){
            enemy_set_action(p,0x20);
            p->action_step=1;
        }
        break;
    }
    ckn_update_height((Actor2 *)p);
    ckn_update_collision((Actor2 *)p);
}

static inline void apply_motion(float *vertical, Vector *delta, Actor_24b280 *actor, float rise)
{
    *vertical = rise;
    sh3_vu_add4(&actor->character->position, &actor->character->position, delta);
    actor->character->ground_height = *vertical;
}
void ckn_action_drop(Actor_24b280 *actor)
{
    extern int character_is_animation_finished(Character *);
    extern void character_set_animation_speed(Character *, int);
    extern void enemy_set_action(Actor_24b280 *, int);
    extern void enemy_set_state(Actor_24b280 *, int);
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
        ckn_play_animation((char *)actor, 0x13be, 1);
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

void ckn_action_dodge(Object_24b460 *object)
{
    extern void battle_clear_hit(Skeleton *);
    extern int character_get_animation_frame(Skeleton *);
    extern int ckn_play_sound(Object_24b460 *, int, const Vector *, int, float);
    extern int character_is_animation_finished(Skeleton *);
    extern void enemy_set_action(Object_24b460 *, int);
    extern void enemy_set_state(Object_24b460 *, int);
    extern void ckn_update_collision(Object_24b460 *);
    Skeleton *actor = object->actor;

    switch (object->action_step) {
    case 0:
        actor->speed = 0.0f;
        ckn_play_animation((char *)object, 0x13c7, 1);
        battle_clear_hit(actor);
        object->sounded = 0;
        ++object->action_step;
    case 1:
        ckn_update_collision_offset((Actor_245d90 *)object, 0x13c7);

        if ((unsigned short)character_get_animation_frame(actor) >= 2 &&
            (unsigned short)character_get_animation_frame(actor) < 8) {
            Vector advance;
            sh3_vu_origin(&advance);
            advance.v[2] = object->width_scale * (750.0f * frame_get_seconds());
            ckn_move_local((Skeleton *)actor, (Vector *)&advance);
        }

        if ((unsigned short)character_get_animation_frame(actor) >= 14 &&
            (unsigned short)character_get_animation_frame(actor) < 26) {
            Vector retreat;
            sh3_vu_origin(&retreat);
            retreat.v[2] = object->width_scale * (-2400.0f * frame_get_seconds());
            ckn_move_local((Skeleton *)actor, (Vector *)&retreat);
        }

        if (((unsigned short)character_get_animation_frame(actor) >= 20 && object->sounded == 0) ||
            ((unsigned short)character_get_animation_frame(actor) >= 25 && object->sounded == 1)) {
            ckn_play_sound(object, 0x427e, &actor->position, 0, object->sound_gain);
            ++object->sounded;
        }

        if (character_is_animation_finished(actor)) {
            if (actor->health <= sh3_fpr_bits(0) || !(object->accumulated_damage < object->damage_threshold)) {
                enemy_set_action(object, 19);
                enemy_set_state(object, 6);
            } else {
                enemy_set_action(object, 3);
                enemy_set_state(object, 0);
                player_get_position(&object->target_position);
                object->settled = 1;
                object->pending = 0;
            }
        }
        break;
    }

    ckn_apply_velocity((S *)object);
    ckn_update_height((Actor2 *)object);
    ckn_update_collision(object);
}

int ckn_can_dodge(State_24b6c0 *state)
{
    extern void math_matrix_rotate_y(Matrix *, Matrix *, float);
    extern void collision_ray_test(int *, Skeleton *, Vector *, Vector *, int);
    int result[16];
    Matrix rotation;
    Vector start, end, sample;
    float angle;
    volatile float *endY;
    int mode, failed;

    if (state->state)
        return 0;
    mode = state->mode;
    if (mode != 1 && mode != 2 && mode != 3 && mode != 4 && mode != 5)
        return 0;
    if (!(enemy_get_distance_to_player(&state->actor->position) <= 1000.0f))
        return 0;

    player_get_position(&sample);
    sh3_vec_sub(&sample, &state->actor->position, &sample);
    angle = math_vector_heading(&sample);
    angle = angle_difference(angle, state->actor->yaw);
    angle = math_normalize_angle(1.57079637f + angle);
    if (!(angle <= 1.91986215f) || angle < 1.22173047f)
        return 0;

    player_get_position(&sample);
    sh3_vec_direction(&sample, &state->actor->position, &sample);
    angle = math_vector_heading(&sample);
    player_get_rotation(&sample);
    angle = angle_difference(angle, sample.v[1]);
    angle = math_normalize_angle(1.57079637f + angle);
    if (!(angle <= 2.61799383f) || angle < 0.52359879f)
        return 0;

    if (!(math_random_float() <= state->chance))
        return 0;

    angle = math_normalize_angle(3.14159274f + state->actor->yaw);
    sh3_transfer_quad(&state->actor->position, &start);
    start.v[1] -= 50.0f;

    endY = &end.v[1];
    end.v[0] = 0.0f;
    *endY = 0.0f;
    end.v[2] = 750.0f;
    end.v[3] = 1.0f;
    sh3_vu_identity4(&rotation);
    math_matrix_rotate_y(&rotation, &rotation, angle);
    sh3_transform_vector(&end, &rotation, &end);
    sh3_vu_add4(&end, &end, &state->actor->position);
    *endY -= 150.0f;
    collision_ray_test(result, state->actor, &start, &end, 0x133);
    failed = result[0] != 0;
    return failed ^ 1;
}

void ckn_action_none(void) {}

void ckn_action_break_away(Actor_24b9f0 *actor)
{
    extern void ckn_update_alert(Actor_24b9f0 *);
    extern void ckn_play_animation(Actor_24b9f0 *, int, int);
    extern int enemy_offset_target_from_walls(Vector *, Character *, Vector *, const Vector *, float);
    extern int enemy_find_detour_by_angle(Vector *, Character *, const Vector *, const Vector *, float, float, float);
    extern int enemy_find_detour_along_wall(Vector *, Character *, const Vector *, const Vector *, float, float);
    extern int enemy_find_detour_eight_way(Vector *, Character *, const Vector *, const Vector *, float);
    extern float math_vector_heading(const Vector *);
    extern void ckn_sync_animation_to_speed(Character *, float);
    extern void ckn_apply_velocity(Actor_24b9f0 *);
    extern void enemy_set_action(Actor_24b9f0 *, int);
    extern void player_get_position(Vector *);
    extern void ckn_update_height(Actor_24b9f0 *);
    extern void ckn_update_collision(void);
    float yaw, maxSpeed, turn, slowTurn, impulse;
    Vector delta, hit, ground, end;
    Character *motion;
    ckn_update_alert(actor);
    maxSpeed = 500.0f * actor->width_scale;
    motion = actor->character;
    turn = 3.0f * frame_get_seconds();
    frame_get_seconds();
    slowTurn = (2.0f * frame_get_seconds()) / 4.0f;
    impulse = actor->width_scale * (500.0f * frame_get_seconds());
    frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        if (actor->current_animation != 0x13ae)
            ckn_play_animation(actor, 0x13ae, 1);
        ++actor->action_step;
    case 1:
        motion->speed += impulse;
        if (!(motion->speed <= maxSpeed))
            motion->speed = maxSpeed;
        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= 150.0f;
        actor->phase_timer += frame_get_seconds();
        if (!(actor->phase_timer < 5.0f)) {
            float heading, broad, narrow;
            if ((math_random_int() >> 10) & 1) {
                heading = 1.5707964f + motion->rotation.v[1];
                if (!(heading <= 3.1415927f))
                    heading -= 6.2831855f;
            } else {
                heading = motion->rotation.v[1] - 1.5707964f;
                if (heading <= -3.1415927f)
                    heading += 6.2831855f;
            }
            math_heading_to_scaled_vector((Vector *)&end, heading, 2000.0f);
            sh3_vec_add(&ground, &end, &end);
            narrow = 0.15707964f;
            broad = 0.31415927f;
            if (enemy_find_detour_by_angle(&hit, motion, &ground, &end, broad, narrow, 2000.0f)) {
                sh3_copy_quad(&end, &hit);
                enemy_offset_target_from_walls(&hit, motion, &ground, &end, actor->body_radius);
                sh3_vec_direction(&ground, &hit, &delta);
                yaw = math_vector_heading(&delta);
                actor->target_yaw = yaw;
                if (!enemy_turn_toward_angle(&yaw, motion->rotation.v[1], yaw, slowTurn))
                    actor->action_step = 2;
                motion->rotation.v[1] = yaw;
            }
            actor->phase_timer = 0.0f;
        } else {
            float range, clearance;
            math_heading_to_scaled_vector((Vector *)&end, motion->rotation.v[1], 2000.0f);
            clearance = 500.0f;
            range = 1500.0f;
            sh3_vec_add(&ground, &end, &end);
            switch (enemy_find_detour_along_wall(&hit, motion, &ground, &end, clearance, range)) {
            case 0:
                actor->phase_timer = 0.0f;
                actor->target_yaw = math_wrap_angle(motion->rotation.v[1] + 3.1415927f * (0.9f + 0.2f * math_random_float()));
                enemy_turn_toward_angle(&yaw, motion->rotation.v[1], actor->target_yaw, turn);
                motion->rotation.v[1] = yaw;
                actor->action_step = 2;
                break;
            case 1:
                sh3_copy_quad(&actor->target_position, &hit);
                actor->target_position.v[1] = motion->position.v[1];
                actor->action_step = 3;
                break;
            case 2:
                sh3_vec_direction(&ground, &hit, &delta);
                yaw = math_vector_heading(&delta);
                actor->target_yaw = yaw;
                enemy_turn_toward_angle(&yaw, motion->rotation.v[1], yaw, turn);
                motion->rotation.v[1] = yaw;
                break;
            }
        }
        break;
    case 2:
        motion->speed += impulse;
        if (!(motion->speed <= maxSpeed))
            motion->speed = maxSpeed;
        if (enemy_turn_toward_angle(&yaw, motion->rotation.v[1], actor->target_yaw, slowTurn))
            actor->action_step = 1;
        motion->rotation.v[1] = yaw;
        break;
    case 3:
        motion->speed += impulse;
        if (!(motion->speed <= maxSpeed))
            motion->speed = maxSpeed;
        sh3_copy_quad(&ground, &motion->position);
        ground.v[1] -= 150.0f;
        sh3_copy_quad(&end, &actor->target_position);
        end.v[1] -= 150.0f;
        switch (enemy_find_detour_eight_way(&hit, motion, &ground, &end, 2000.0f * actor->sight_scale)) {
        case 0:
            actor->phase_timer = 0.0f;
            actor->target_yaw = math_wrap_angle(motion->rotation.v[1] + 3.1415927f * (0.9f + 0.2f * math_random_float()));
            enemy_turn_toward_angle(&yaw, motion->rotation.v[1], actor->target_yaw, turn);
            motion->rotation.v[1] = yaw;
            actor->action_step = 2;
            break;
        case 1:
            sh3_vec_direction(&ground, &hit, &delta);
            enemy_turn_toward_angle(&yaw, motion->rotation.v[1], math_vector_heading(&delta), turn);
            motion->rotation.v[1] = yaw;
            break;
        case 2:
            sh3_vec_direction(&ground, &hit, &delta);
            actor->target_yaw = math_vector_heading(&delta);
            enemy_turn_toward_angle(&yaw, motion->rotation.v[1], actor->target_yaw, turn);
            motion->rotation.v[1] = yaw;
            if (sh3_spatial_distance(actor->target_position.v, motion->position.v) <= 500.0f)
                actor->action_step = 1;
            break;
        }
        break;
    }
    ckn_sync_animation_to_speed(motion, 600.0f * actor->width_scale);
    motion->move_angle = motion->rotation.v[1];
    ckn_apply_velocity(actor);
    if (!(actor->delay <= 0.0f))
        actor->delay -= frame_get_seconds();
    actor->lifetime -= frame_get_seconds();
    if (actor->lifetime <= 0.0f) {
        enemy_set_action(actor, 3);
        player_get_position(&actor->target_position);
        actor->action = 0;
        actor->enabled = 1;
        actor->actionTimer = 0;
    }
    ckn_update_height(actor);
    ckn_update_collision();
}

void ckn_apply_velocity(S *object)
{
    Character *actor = object->actor;
    float time = frame_get_seconds();
    float distance = actor->speed * time;
    ((float *)&actor->position)[0] += distance * sinf(actor->move_angle);
    ((float *)&actor->position)[2] += distance * cosf(actor->move_angle);
}

void ckn_play_animation(char *p,int id,int loop)
{
    void *result;
    Entry *entry;
    *(int *)(p+0x64)=id;
    entry=&enemy_animation_table[id-5000];
    result=character_get_animation_data(*(void **)(p+4));
    character_start_animation(*(void **)(p+4),0,loop?4:2,entry,result);
    *(int *)(p+0x60)=id;
}

void ckn_sync_animation_to_speed(char *p,float rate)
{
    extern void character_set_animation_speed(void *,int);
    float base=frame_get_seconds();
    float from=*(float *)(p+0x104)*base;
    float step=frame_get_seconds();
    int amount=(int)(2048.0f*(from/(rate*step)))-1024;
    if(amount<-1023) amount=-1023;
    character_set_animation_speed(p,(short)amount);
}

void ckn_move_local(Skeleton *actor, Vector *step)
{
    Matrix rotation;
    sh3_vu_identity4(&rotation);
    math_matrix_rotate_y(&rotation, &rotation, actor->yaw);
    sh3_vu_transform4(step, &rotation, step);
    sh3_vu_add4(&actor->position, &actor->position, step);
}

void ckn_spawn_blood(Controller *state, HitView *hit, Vector *direction, void *actor, int unknown)
{
    if (!(state->amount <= 0.3f)) {
        effect_request_blood_hit((Actor_24c740 *)hit, direction, actor, unknown);
        state->amount = 0.0f;
    }
}

int ckn_check_stagger(State_24c7a0 *s)
{
    if (s->character->health <= 0.0f ||
        !(s->accumulated_damage < s->damage_threshold) || !(s->stagger_damage < s->stagger_threshold) ||
        s->action == 7) {
        s->stagger_damage -= s->stagger_threshold;
        return 1;
    }
    return 0;
}

/* SH3_RODATA 0x003c53f0 */
int ckn_is_player_weapon_ranged(void)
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

int ckn_play_sound(Controller *entity, int sound, const float *position, int mode, float gain)
{
    int result;
    if (entity->character->type_variant == 7) {
        result = sound_se_play_at(sound + 0x32, position, mode, 0, gain, 10000.0f);
    } else {
        result = sound_se_play_at(sound, position, mode, 0, gain, 10000.0f);
    }
    return result;
}

void ckn_stop_sound(char *arg0, int arg1, int arg2)
{
    if (*(int *)(*(int *)(arg0 + 4) + 0xc4) == 7) {
        sound_se_stop((int)arg1 + 0x32, arg2);
    }
    else {
        sound_se_stop(arg1, arg2);
    }
}
