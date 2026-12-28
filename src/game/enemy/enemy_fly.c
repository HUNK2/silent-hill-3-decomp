/* enemy/enemy_fly: 0x00290de0 to 0x0029abf0. The grouping is well supported. */

#include "character.h"
#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-spatial-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-geometry-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/enemy/enemy_fly.h"
#include "game/character/character_core.h"
#include "game/combat/battle_attack_queue.h"
#include "game/combat/battle_interface.h"
#include "game/effect/effect_requests.h"
#include "game/enemy/enemy_common.h"
#include "game/enemy/enemy_manager.h"
#include "game/input/pad_manager.h"
#include "game/main/frame_time.h"
#include "game/main/result_statistics.h"
#include "game/map/room_lookup.h"
#include "game/save/game_data.h"
#include "game/sound/sd_sound_control.h"

typedef struct Obj Obj;
typedef struct Parameters Parameters;
typedef struct S S;
typedef struct Controller2 Controller2;
typedef struct Pose Pose;

typedef struct Actor2 Actor2;
typedef struct Contact Contact;
typedef struct Behavior Behavior;
typedef struct Enemy Enemy;
typedef struct Sub2 Sub2;
typedef struct Obj2 Obj2;
typedef struct Object2 Object2;
typedef struct Motion2 Motion2;

/* Copy the aligned position and lower its y coordinate. */
struct Pose {
    char pad00[12];
    unsigned short kind;
    unsigned short id;
    char reserved10[0x10];
    float position[4];
    unsigned char other[96];
    float body_center[4];
    char reserveda0[0x24];
    int type_variant;
};
typedef struct {
    char pad00[0xc];
    float body_height;
    char pad10[0x14];
    float body_radius;
    float width_scale;
    float height_scale;
    float fall_speed;
    float size_ratio;
} Inner;
struct Obj {
    int update_callback;
    Pose *character;
    char pad08[72];
    Inner inner;
    char pad88[210];
    unsigned short action;
};
/* Actor initialization. Health, size and callback names inferred. */
typedef struct { char data[0x4c]; float health, max_health; } Battle;
typedef struct {
    char header[16]; unsigned short pose_variant;
    char fields[0xc4-18]; int type_variant;
    char extra[0x150-0xc8]; Battle battle;
} Actor;
typedef struct {
    char data[12]; float body_height;
    char flags[20]; float body_radius, width_scale, height_scale, fall_speed, size_ratio;
} Work;
typedef struct {
    int update_callback; Actor *character;
    char data[0x50-8]; Work work;
    char extra[0x100-sizeof(Work)];
    float dying_seconds;
    char flags[8]; unsigned short action_step;
} Event;
typedef struct {
    unsigned health; char data[48]; float size, spread;
    char extra[0xd8-60]; float timer;
} Params;
/* Actor, behavior, and settings names are inferred from field use. */
/* Provisional actor and controller field names. */
/* Enemy motion fields and tuning parameter names are provisional. */

typedef struct JointView JointView;
struct JointView {
    int unused;
    JointView *next;
    Matrix world;
};
typedef struct {
    char prefix[0x40];
    Matrix world_matrix;
    JointView *first_joint;
} Actor_291150;
typedef struct { int prefix[2]; int update_step; int reserved; unsigned short pose_variant; char more[0x18a]; float health; char pad[0x20]; unsigned status_flags; } Actor_291370;
typedef struct {
    unsigned char prefix[0x19c];
    float health;
} Entity;
typedef struct {
    unsigned char prefix[8];
    float knockdown_damage;
    unsigned char unknown[0x58];
    float stagger_damage;
} State;
typedef struct {
    int update_callback;
    Entity *character;
    unsigned char prefix[0x48];
    State stateData;
    unsigned char reserved[0x9e];
    unsigned short state;
} Controller;
struct Parameters {
    unsigned char prefix[20];
    float stagger;
    unsigned char unknown18[16];
    float timer;
    float force;
    unsigned char unknown30[140];
    float nearLimit;
    float farLimit;
};
typedef struct {
    int update_callback;
    Entity *character;
    unsigned char prefix[0x48];
    State stateData;
} Controller_291720;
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
} Entity_291770;
typedef struct {
    unsigned char unknown0[8];
    float knockdown_damage;
    unsigned char unknownc[8];
    int flinch_speed_offset;
    int get_up_speed_offset;
    unsigned rapid_hit_count;
    unsigned char unknown20[44];
    unsigned charges_after_flinch;
    unsigned char unknown50[8];
    int loop_sound_state;
    unsigned char unknown5c[4];
    void * loop_sound_handle;
    float stagger_damage;
    unsigned last_hit_type;
    unsigned char unknown6c[8];
    float hurt_sound_timer;
    float down_timer;
    float down_seconds;
} State_291770;
typedef struct {
    int update_callback;
    Entity_291770 * character;
    unsigned char unknown8[8];
    Vector target_position;
    unsigned char unknown20[48];
    State_291770 stateData;
    unsigned char unknownd0[128];
    float dying_seconds;
    unsigned char unknown154[2];
    unsigned short state;
    unsigned char state_step[2];
    unsigned short action;
} Controller_291770;
typedef struct { char pad[0x58]; int loop_sound_state; } Inner_2935f0;
/* Movement and animation state fields provisional. */

struct S {
    int update_callback;
    Character *character;
    char data[56];
    float action_start_position[4];
    Inner_2935f0 data_50;
    char reservedac[0xb0];
    unsigned short action_step;
};
typedef struct { unsigned char fields[0x58]; int loop_sound_state; } Control;
typedef struct { unsigned char fields[0x50]; Control control; } State_293650;
typedef struct { char p0[0x50]; char p1[0x58]; int loop_sound_state; char p2[4]; int loop_sound_handle; } Obj_2936a0;
typedef struct Sub_293720 {
    char pad0[0x58];
    int loop_sound_state;
    int f5c;
    int loop_sound_handle;
} Sub_293720;
typedef struct Obj_293720 {
    char update_callback[0x4];
    char *character;
    char pad1[0x48];
    Sub_293720 s;
    char pad2[0x44];
} Obj_293720;
typedef struct {
    unsigned char prefix[0x58];
    int loop_sound_state;
    int unknown;
    int loop_sound_handle;
} State_293890;

typedef struct Ent {
    char pad0[0x20];
    Vec4 position;
    char pad1[0xd4];
    float speed;
} Ent;
struct Controller2 {
    char update_callback[4];
    Ent *character;
    char pad1[56];
    Vec4 action_start_position;
    State_293890 stateData;
    char reservedb4[0xa8];
    unsigned short action_step;
};
typedef float Vector_293930[4] __attribute__((aligned(16)));
typedef struct Joint_293930 {
    int id;
    const struct Joint_293930 *next;
    char reserved[0x38];
    Vector_293930 position;
} Joint_293930;
typedef struct {
    char reserved[0x80];
    const Joint_293930 *first_joint;
} Body;
typedef struct {
    char reserved[0xc];
    float body_height;
    char unknown[0x1c];
    float height_scale;
} Motion;
typedef struct {
    int update_callback;
    const Body *character;
    char reserved[0x48];
    Motion motion;
    char unknown[0xd6];
    unsigned short state;
} Actor_293930;
typedef struct {
    Vector unknown[2];
    Vector position;
    float other;
    float angle;
} Motion_293a10;
typedef struct {
    float unknown[3];
    float body_height;
    float extra[5];
    float body_radius;
    float width_scale;
} Config;
typedef struct {
    int update_callback;
    Motion_293a10 *character;
    char reserved[0x48];
    Config config;
    char rest[0xda];
    unsigned short state;
} Object;
typedef struct {
    unsigned char command;
    unsigned char type;
    int mode;
    int flags;
    Vector position;
    Vector parameters;
} Request;
typedef struct {
    char pad0[0x24];
    float y;
} Target;
typedef struct {
    char update_callback[4];
    Target *character;
} Obj_293be0;

/* Field roles, layout, and linked declarations are provisional. */
struct Motion2 {
    char reserved[32];
    Vector position;
    char reserved30[0x4];
    float heading;
    Matrix world_matrix;
    Joint *first_joint;
    char reserved84[0x4c];
    Vector previous_position;
    char reservede0[0x24];
    float speed;
    char pad108[8];
    float move_angle;
    Vector ground_normal;
    float ground_height;
    char reserved134[0x68];
    float health;
};
typedef struct {
    char reserved[0x30];
    int pending;
} State_293ca0;
typedef struct {
    int update_callback;
    Motion2 *character;
    char pad08[0x18];
    Vector fall_direction;
    char pad30[0x20];
    State_293ca0 state;
    char pad84[0xd6];
    unsigned short action;
} Actor_293ca0;
typedef struct {
    int reserved[2];
    unsigned int flags;
} Material;
struct Contact {
    int kind;
    Vector point;
    Vector normal;
    Material *material;
};

typedef struct {
    char pad00[0x30];
    float fall_speed;
    char pad34[0x48];
    float down_seconds;
} State_2994e0;
struct Actor2 {
    int update_callback;
    Character *character;
    char pad08[24];
    Vector fall_direction;
    char pad30[32];
    State_2994e0 state;
    char reservedd0[0x8a];
    unsigned short action;
    unsigned short action_step;
};
typedef struct {
    char reserved[0x24];
    float body_radius;
} Settings;
typedef struct {
    int update_callback;
    const Character *character;
    char reserved[0x48];
    Settings settings;
    char unknown[0xe2];
    unsigned short action;
} Actor_293f90;
typedef struct { float phase_timer; char reserved[12]; int current_animation; char gap[28]; float fall_speed; } Frame;
typedef struct { int update_callback; float *character; char pad[0x48]; Frame frame; char gap[0xd8]; unsigned short action_step; } Entity_294280;
struct Behavior {
    float phase_timer;
    float target_yaw;
    char pad08[8];
    int current_animation;
    char reserved14[0x10];
    float body_radius;
    char reserved28[0xc];
    float size_ratio;
    unsigned char reserved38[16];
    float action_timer;
};
struct Enemy {
    int update_callback;
    Motion2 *character;
    unsigned char reserved08[8];
    Vector target_position;
    unsigned char reserved20[48];
    Behavior behavior;
    unsigned char reserved9c[192];
    unsigned short action_step;
};
typedef struct {
    char pad00[8];
    float speed;
    char pad0c[0x30];
    float fast_turn;
    char pad40[0x1c];
    float slow_turn;
    char pad60[0x70];
    float age_limit;
} Settings_294440;
typedef struct {
    float phase_timer, target_yaw;
    char unused08[8];
    int current_animation;
    char unused14[16];
    float body_radius;
    char unused28[32];
    float action_timer;
} State_294bc0;
typedef struct {
    int update_callback;
    Motion2 *character;
    char unused8[8];
    Vector target_position;
    char unused20[0x30];
    State_294bc0 state;
    char unused9c[0xc0];
    unsigned short action_step;
} Actor_294bc0;
typedef struct {
    char unused00[8];
    float topSpeed;
    char unused0c[0x24];
    int variant;
    char unused34[8];
    float turnRate;
    char unused40[0x1c];
    float searchTurn;
    char unused60[0x24];
    float attackSpeed, attackAngle;
    char unused8c[0x24];
    float probeDrop;
} Params_294bc0;
typedef struct {
    float reserved[24];
    float time_limit, angle, speed, max_rate, acceleration, reserved74, turn, reserved7c;
    float probe_range;
    float reserved84[6], attack_angle, attack_range;
} Settings_295c20;
typedef struct {
    char pad00[0x30];
    int variant;
    char pad34[0x2c];
    float time_limit, angle, speed, max_rate, acceleration, reserved74, turn, reserved7c;
    float probe_range, fallback_speed, fallback_angle;
    float reserved8c[2], attack_angle, attack_range;
    char pad9c[0x14];
    float probe_drop;
} Settings_2960a0;
typedef struct Arg {
    char pad0[0xac];
    float fac;
    float fb0;
    char pad1[0x14];
    unsigned int fc8;
} Arg;
typedef struct { char header[180]; float rise; } Params_2967d0;
typedef struct {
    char pad00[0x48];
    float action_timer;
} State_2969e0;
typedef struct {
    int update_callback;
    Motion2 *character;
    char pad08[8];
    Vector target_position;
    char pad20[0x20];
    Vector action_start_position;
    State_2969e0 state;
    char pad9c[0xc0];
    unsigned short action_step;
} Actor_2969e0;
typedef struct {
    char pad00[0x30];
    int variant;
    char pad34[0x90];
    float acceleration;
    char padc8[0x14];
    float limit;
} Config_2969e0;
typedef struct {
    char pad00[0x48];
    float action_timer;
    char charges_after_flinch[4];
    float charge_angle_step, charge_swept_angle;
} State_296da0;
typedef struct {
    int update_callback;
    Motion2 *character;
    char pad08[8];
    Vector target_position;
    char pad20[0x20];
    Vector action_start_position;
    State_296da0 state;
    char pada8[0xb4];
    unsigned short action_step;
} Actor_296da0;
typedef struct {
    char pad00[0x30];
    int variant;
    char pad34[0x3c];
    float radial_acceleration;
    char pad74[0x50];
    float acceleration;
    char padc8[0x14];
    float limit;
} Config_296da0;
typedef struct Arg_297520 {
    char pad0[0x30];
    int f30;
    char pad1[0xac];
    short fe0;
} Arg_297520;
typedef struct Sub_297520 {
    char pad0[0x20];
    int f20;
} Sub_297520;
typedef struct Obj_297520 {
    char update_callback[4];
    Motion2 *character;
    char pad1[0x8];
    Vec4 target_position;
    char pad2[0x30];
    Sub_297520 s;
    char pad3[0xe8];
    unsigned short action_step;
} Obj_297520;
typedef struct { char pad[0x20]; int counter; } Step;
typedef struct {
    int update_callback;
    float *character;
    char beforePos[8];
    float target_position[4];
    char beforeStep[0x30];
    Step step;
    char beforePhase[0xe8];
    unsigned short action_step;
} Entity_2976c0;
typedef struct { char work[0x30]; int mode; char other[176]; short action; } Config_2976c0;
typedef struct { char work[0x30]; int mode; char other[180]; short action; } Config_297830;
typedef struct Arg_2979a0 {
    char pad0[0x8c];
    unsigned int f8c;
} Arg_2979a0;
struct Sub2 {
    char pad0[20];
    int flinch_speed_offset;
    char pad1[48];
    float action_timer;
    unsigned int charges_after_flinch;
};
struct Obj2 {
    char update_callback[4];
    Motion2 *character;
    char pad1[72];
    Sub2 s;
    char pad2[188];
    unsigned short action_step;
};
typedef struct {
    int reserved[2];
    float knockdown_damage;
    int unknown[2];
    union { int word; short angle; } flinch_speed_offset;
} State_297ec0;
struct Object2 {
    char update_callback[4];
    Motion2 *character;
    char reserved08[0x48];
    State_297ec0 state;
    char padding[244];
    unsigned short action_step;
};
typedef struct {
    float reserved[5];
    float threshold;
    char padding[0x74];
    unsigned int limit;
} Input;
/* Inferred action state and frame timing, provisional fields. */
typedef struct { float data[19]; } Work_2989a0;
typedef struct {
    int update_callback;
    float *character;
    unsigned char state[0x48];
    Work_2989a0 work;
    unsigned char state2[0xc0];
    unsigned short action_step;
} Actor_2989a0;
struct Obj298 {
    char update_callback[0x4];
    void *character;
    char pad8[0x148];
    float dying_seconds;
    char pad154[0x8];
    unsigned short action_step;
};
typedef struct { int update_callback; float *character; float data[85]; unsigned short action_step; } Entity_298ee0;
typedef struct {
    char reserved[0x28];
    float descent;
} Config_2994e0;

typedef struct Arg_299770 {
    char pad0[0xcc];
    float fcc;
} Arg_299770;
typedef struct Sub_299770 {
    char pad0[0x30];
    float fall_speed;
} Sub_299770;
typedef struct Obj_299770 {
    char update_callback[4];
    Character *character;
    char pad1[0x8];
    Vec4 target_position;
    Vec4 fall_direction;
    char pad2[0x20];
    Sub_299770 s;
    char pad3[0xd8];
    unsigned short action_step;
} Obj_299770;
typedef struct Sub_299970 {
    char pad0[0x78];
    float down_timer;
    float down_seconds;
} Sub_299970;
typedef struct Obj_299970 {
    char update_callback[4];
    Motion2 *character;
    char pad1[0x48];
    Sub_299970 s;
    char pad2[0x8c];
    unsigned short action_step;
} Obj_299970;
typedef struct {
    char beforeBase[8];
    float knockdown_damage;
    int unused,current_animation;
    unsigned flinch_speed_offset;
    union { int state; short blend; } get_up_speed_offset;
    char beforeExtra[0x2c];
    float action_timer;
    char beforeTimer[0x20];
    float timer;
    char beforeEnd[0x20];
    float end;
} Frame_299d40;
typedef struct {
    int update_callback;
    float *character;
    char pad[0x48];
    Frame_299d40 frame;
    char gap[0x78];
    unsigned short action_step;
} Entity_299d40;
typedef struct Sub_29a480 {
    char pad0[0x10];
    int current_animation;
    char pad1[0x54];
    unsigned short f68;
} Sub_29a480;
typedef struct Obj_29a480 {
    char update_callback[0x4];
    void *character;
    char pad1[0x48];
    Sub_29a480 s;
    char pad2[0x94];
    float dying_seconds;
    char pad3[0x8];
    unsigned short action_step;
} Obj_29a480;
typedef union {
    int word;
    struct { short track; short reserved; } part;
} Track;
typedef struct {
    char pad00[0x18];
    Track get_up_speed_offset;
    char pad1c[0x14];
    float fall_speed;
} State_29a7a0;
typedef struct {
    int update_callback;
    Motion2 *character;
    char pad08[0x18];
    Vector fall_direction;
    char pad30[0x20];
    State_29a7a0 state;
    char pad84[0xd8];
    unsigned short action_step;
} Actor_29a7a0;
typedef struct { int fields[3]; } Entry;
typedef struct { Vector reserved[2]; Vector position; } Motion_29ab40;
typedef struct {
    int update_callback;
    Motion_29ab40 *character;
    char unknown[0x8c];
    float horizontalRange;
} Object_29ab40;
typedef struct Sub_29abf0 {
    char pad0[0x10];
    unsigned short pose_variant;
    char pad1[0x18a];
    float health;
} Sub_29abf0;
typedef struct Obj_29abf0 {
    char update_callback[0x4];
    Sub_29abf0 *character;
    char pad1[0x154];
    short action_step;
} Obj_29abf0;

typedef struct {
    char reserved00[0x20];
    Vector position;
    float reserved30;
    float yaw;
    char reserved38[0xcc];
    float speed;
    char reserved108[8];
    float move_angle;
} Motion_2953f0;
typedef struct {
    float phase_timer, target_yaw;
    char reserved08[8];
    int current_animation;
    char reserved14[16];
    float body_radius;
} State_2953f0;
typedef struct {
    int update_callback;
    Motion_2953f0 *character;
    char reserved08[8];
    Vector target_position;
    char reserved20[0x30];
    State_2953f0 state;
    char reserved78[0xe4];
    unsigned short action_step;
} Actor_2953f0;
typedef struct {
    char reserved00[0x5c];
    float slowTurn;
    char reserved60[0x18];
    float turn;
} Tuning;

extern int rand(void);
extern int sprintf(char *, const char *);
extern void sceVu0ApplyMatrix(Vector *, const Matrix *, const Vector *);
extern float sceVu0InnerProduct(const Vector *, const Vector *);
extern void sceVu0AddVector(void *, const void *, const void *);
extern void sceVu0SubVector(Vector *, const Vector *, const Vector *);
extern void sceVu0ScaleVector(Vec4 *, Vec4 *, float);
extern void sceVu0CopyVector(void *, const void *);
extern void sceVu0CopyMatrix(Matrix *, const Matrix *);
extern void sceVu0UnitMatrix(Matrix *);
extern void sceVu0RotMatrixY(Matrix *, const Matrix *, float);
extern void sceVu0RotMatrix(Matrix *, const Matrix *, const Vector *);
extern void sceVu0ScaleVectorXYZ(Vector *, const Vector *, float);
extern float cosf(float);
extern float sinf(float);
extern float fmodf(float, float);
extern void pad_get_mode(int, int *);
extern int sound_se_play_at(int, Vector *, int, int, float, float);
extern int sound_se_update_at(int, float, char *, int, int, int, float);
extern void player_get_position(void *);
extern float math_wrap_angle(float);
extern float math_vector_heading(const void *);
extern void math_heading_to_scaled_vector(Vector *, float, float);
extern void math_matrix_rotate_y(Matrix *, const Matrix *, float);
extern int math_random_int(void);
extern float math_random_float(void);
extern int collision_add_body(Request *, Request *, Motion_293a10 *, void (*)(void), int);
extern void collision_ray_test(Contact *, void *, const Vector *, const Vector *, unsigned);
extern void *character_get_animation_data(void *);
extern void character_set_update_callback(void *, void (*)(Actor_291370 *));
extern void character_start_animation(void *, int, int, const void *, void *);
extern void character_set_animation_speed(void *, int);
extern int character_is_animation_finished(void *);
extern unsigned short character_get_animation_frame(Motion2 *actor);
extern void character_set_animation_position(void *,int);
extern void battle_clear_hit(void *);
extern void battle_attack_clear(void *, int);
extern void battle_collect_hits(Entity_291770 *);
extern void enemy_clear_hit_result(Hit *);
extern void enemy_set_flags(void *, int);
extern void enemy_clear_flags(void *, int);
extern int enemy_turn_toward_angle(float *, float, float, float);
extern void enemy_save_previous_transform(Pose *);
extern int enemy_can_see_player_past_open_walls(Motion2 *, const Vector *, float, float, float);
extern int enemy_can_see_player_unobstructed(Motion2 *, const Vector *, float, float, float);
extern void enemy_set_state(void *, int);
extern void enemy_set_action(void *, int);
extern int enemy_offset_target_from_walls(Vector *, Motion2 *, const Vector *, const Vector *, float);
extern int enemy_find_detour_by_angle(Vector *, Motion2 *, const Vector *, const Vector *, float, float, float);
extern int enemy_find_detour_eight_way(Vector *, Motion2 *, const Vector *, const Vector *, float);
extern int enemy_find_detour_eight_way_fly(Vector *, Motion2 *, const Vector *, const Vector *, float);
extern void enemy_set_update_callback(Event *,void (*)(Event *));
extern float enemy_get_down_time(void *, float);
extern void effect_request_hit_impact(Hit *,Vector *,int);
extern void *fly_get_params(Obj *obj);
extern void fly_update_initial_animation(Actor_291370 *p);
extern void fly_update(Obj *a0);
static int fly_check_hit_reaction(Controller *ctrl, const Parameters *params);
static int fly_check_stagger(Controller_291720 *ctrl, const Parameters *params);
extern void fly_handle_damage(Controller_291770 *ctrl, const Parameters *params);
extern void fly_start_loop_sound_ground(S *p);
extern void fly_start_loop_sound_air(S *p);
extern void fly_start_loop_sound_down(S *p);
extern void fly_update_loop_sound(Obj_293720 *a0);
extern void fly_stop_loop_sound(Controller2 *ctrl);
extern void fly_clear_shared_flag_6(Controller_291770 *ctrl);
extern void fly_update_height(Actor_293930 *actor, const void *unused2);
extern void fly_update_center_point(Pose *pose, float height);
extern void fly_update_collision(Object *object);
extern void fly_follow_player_height(Obj_293be0 *obj);
extern void fly_snap_to_ground(Actor_293ca0 *actor);
extern int fly_can_land(Actor2 *actor, const void *unused2);
extern int fly_has_landing_room(const Actor_293f90 *actor);
extern int fly_get_ground_point(Actor2 *actor, Vector *out);
extern float fly_get_body_heading(const Motion2 *object);
extern int fly_is_player_close(const Object_29ab40 *object);
extern void effect_request_blood_pool(void *, void *, int);
extern Entry enemy_animation_table[];
extern char fly_initial_animation_clip[];
extern char fly_first_pose_corpse_animation_clip[];
extern char fly_second_pose_corpse_animation_clip[];
extern int fly_type_15_low_action_level_params;
extern int fly_type_15_action_level_two_params;
extern int fly_type_15_high_action_level_params;
extern int fly_type_17_low_action_level_params;
extern int fly_type_17_action_level_two_params;
extern int fly_type_17_high_action_level_params;
extern Vector fly_attack_ray_axis;
extern float fly_contact_attack_ray_length;
extern void (*fly_action_handlers[])(Obj *, int);
extern float fly_center_point_height;
extern const char fly_debug_mode_title_text[];
extern float fly_airborne_body_height;
extern float fly_hit_cylinder_radius_scale;
extern float fly_follow_height_weight;
extern const Vector fly_landing_probe_offset;
extern unsigned int fly_landing_floor_hit_limit;
extern float fly_knockdown_fall_gravity_scale;
extern float fly_knockdown_floor_probe_height;
extern float fly_death_fall_gravity_scale;
extern short fly_death_fall_animation_speed;
extern int fly_debug_toggle_is_on;
extern Vector fly_charge_near_initial_lookahead;
extern Vector fly_charge_far_initial_lookahead;
extern Vector fly_charge_far_initial_angles;
extern float sqrtf(float);

static int fly_check_hit_reaction(Controller *ctrl, const Parameters *params)
{
    State *state = &ctrl->stateData;
    unsigned short mode = ctrl->state;
    int result = 0;
    if (mode != 3 && mode != 4 && mode != 7 && mode != 8 &&
        (ctrl->character->health <= 0.0f || !(state->knockdown_damage < params->stagger) ||
         !(state->stagger_damage < params->force))) {
        state->stagger_damage = 0.0f;
        result = 1;
    }
    return result;
}

static int fly_check_stagger(Controller_291720 *ctrl, const Parameters *params)
{
    State *state = &ctrl->stateData;
    int result = 0;
    if (ctrl->character->health <= 0.0f || !(state->knockdown_damage < params->stagger)) {
        state->knockdown_damage = 0.0f;
        result = 1;
        state->stagger_damage = 0.0f;
    }
    return result;
}

/* SH3_RODATA 0x003c63d0 */
/* SH3_RODATA 0x003c6400 */
/* SH3_RODATA 0x003c6430 */
/* SH3_RODATA 0x003c6460 */
/* SH3_RODATA 0x003c6490 */
/* SH3_RODATA 0x003c64c0 */
static inline void takeDamage(Hit *hit)
{
    hit->health -= hit->damage_amount;
}
static inline void emit(Entity_291770 *actor, int id)
{
    float range = 10000.0f;
    sound_se_play_at(id, &actor->position, 0, 0, 1.0f, range);
}
void fly_handle_damage(Controller_291770 *ctrl, const Parameters *params)
{
    State_291770 *state;
    Entity_291770 *actor;
    Hit *hit;
    Vector delta;
    float step, value, distance;
    int type, result;
    actor = ctrl->character;
    state = &ctrl->stateData;
    hit = &actor->hit;
    step = frame_get_seconds();
    distance = enemy_get_distance_to_player(&actor->position);
    battle_collect_hits(actor);
    type = battle_attack_get_hit_type(hit->hit_attack);
    state->hurt_sound_timer += frame_get_seconds();
    switch (ctrl->state) {
    case 0:
        if (state->knockdown_damage > step) {
            state->knockdown_damage -= step;
        }
        else {
            state->knockdown_damage = 0;
        }
        /* fall through */
    case 3:
    case 4:
    case 5:
        switch (type) {
        case 1:
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            state->knockdown_damage += hit->hit_force;
            state->stagger_damage += hit->hit_force;
            value = math_vector_heading(&hit->hit_direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            result = fly_check_hit_reaction((Controller *)ctrl,params);
            if (result != 0) {
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_action(ctrl,0x13);
                }
                else {
                    enemy_set_action(ctrl,0x15);
                }
            }
            enemy_set_state(ctrl, 3);
            fly_stop_loop_sound((Controller2 *)ctrl);
            sound_se_play_at(0x428b, &actor->position, 0, 0, 1.0f, 10000.0f);
            fly_play_hurt_sound(&actor->position,1.0f);
            state->hurt_sound_timer = 0.0f;
            state->flinch_speed_offset = 0;
            state->get_up_speed_offset = 0;
            player_get_position(&ctrl->target_position);
            if (hit->hit_attack == 0x25) {
                effect_request_hit_impact(hit,&hit->hit_direction,0);
            }
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            break;
        case 2:
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            state->knockdown_damage += hit->hit_force;
            state->stagger_damage += hit->hit_force;
            value = math_vector_heading(&hit->hit_direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            result = fly_check_hit_reaction((Controller *)ctrl,params);
            if (result != 0) {
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_action(ctrl,0x16);
                }
                else {
                    enemy_set_action(ctrl,0x17);
                }
            }
            enemy_set_state(ctrl, 4);
            if (state->hurt_sound_timer > 1.0f) {
                fly_stop_loop_sound((Controller2 *)ctrl);
                fly_play_hurt_sound_alt((void *)(&actor->position), 1.0f);
                state->hurt_sound_timer = 0.0f;
            }
            state->flinch_speed_offset = 0;
            state->get_up_speed_offset = 0;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            break;
        case 3:
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            state->knockdown_damage += hit->hit_force;
            state->stagger_damage += hit->hit_force;
            value = math_vector_heading(&hit->hit_direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            result = fly_check_hit_reaction((Controller *)ctrl,params);
            if (result != 0) {
                value = cosf(value);
                if (value <= 0.0f) {
                    if (distance > params->farLimit) {
                        enemy_set_action(ctrl,0x14);
                        state->flinch_speed_offset = 0;
                    }
                    else {
                        enemy_set_action(ctrl,0x1d);
                        state->get_up_speed_offset = 0;
                    }
                }
                else if (distance > params->farLimit) {
                    enemy_set_action(ctrl,0x15);
                    state->flinch_speed_offset = 0;
                }
                else {
                    enemy_set_action(ctrl,0x1e);
                    state->get_up_speed_offset = 0;
                }
            }
            enemy_set_state(ctrl, 3);
            fly_stop_loop_sound((Controller2 *)ctrl);
            fly_play_hurt_sound(&actor->position,1.0f);
            state->hurt_sound_timer = 0.0f;
            state->get_up_speed_offset = 0;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            break;
        case 4:
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            state->knockdown_damage += hit->hit_force;
            state->stagger_damage += hit->hit_force;
            value = math_vector_heading(&hit->hit_direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            result = fly_check_hit_reaction((Controller *)ctrl,params);
            if (result != 0) {
                if (value >= 0.0f) {
                    enemy_set_action(ctrl,0x16);
                }
                else {
                    enemy_set_action(ctrl,0x17);
                }
            }
            enemy_set_state(ctrl, 3);
            fly_stop_loop_sound((Controller2 *)ctrl);
            fly_play_hurt_sound(&actor->position,1.0f);
            state->hurt_sound_timer = 0.0f;
            state->get_up_speed_offset = 0;
            state->flinch_speed_offset = 0;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            break;
        case 5:
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            state->knockdown_damage += hit->hit_force;
            state->stagger_damage += hit->hit_force;
            value = math_vector_heading(&hit->hit_direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            result = fly_check_hit_reaction((Controller *)ctrl,params);
            if (result != 0) {
                if (value >= 0.0f) {
                    enemy_set_action(ctrl,0x16);
                }
                else {
                    enemy_set_action(ctrl,0x17);
                }
            }
            enemy_set_state(ctrl, 4);
            if (state->hurt_sound_timer > 1.0f) {
                fly_stop_loop_sound((Controller2 *)ctrl);
                fly_play_hurt_sound_alt((void *)(&actor->position), 1.0f);
                state->hurt_sound_timer = 0.0f;
            }
            state->get_up_speed_offset = 0;
            state->flinch_speed_offset = 0;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            break;
        case 6:
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            state->knockdown_damage += hit->hit_force;
            state->stagger_damage += hit->hit_force;
            result = fly_check_hit_reaction((Controller *)ctrl,params);
            if (result != 0) {
                enemy_set_action(ctrl,0x18);
                enemy_set_state(ctrl, 3);
            }
            if (hit->hit_attack == 0x24) {
                state->get_up_speed_offset = 0;
                state->flinch_speed_offset = 0;
            }
            else {
                state->get_up_speed_offset = 0;
                state->flinch_speed_offset = 0;
            }
            fly_stop_loop_sound((Controller2 *)ctrl);
            fly_play_hurt_sound(&actor->position,1.0f);
            state->hurt_sound_timer = 0.0f;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            break;
        case 7:
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            state->knockdown_damage += hit->hit_force;
            state->stagger_damage += hit->hit_force;
            result = fly_check_hit_reaction((Controller *)ctrl,params);
            if (result != 0) {
                enemy_set_action(ctrl,0x18);
                enemy_set_state(ctrl, 4);
            }
            if (state->hurt_sound_timer > 1.0f) {
                fly_stop_loop_sound((Controller2 *)ctrl);
                fly_play_hurt_sound_alt((void *)(&actor->position), 1.0f);
                state->hurt_sound_timer = 0.0f;
            }
            state->get_up_speed_offset = 0;
            state->flinch_speed_offset = 0;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            break;
        case 8:
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            state->knockdown_damage += hit->hit_force * 0.2f;
            state->stagger_damage += hit->hit_force;
            value = math_vector_heading(&hit->hit_direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            result = fly_check_stagger((Controller_291720 *)ctrl,params);
            if (result != 0) {
                enemy_set_action(ctrl,0x1c);
                enemy_set_state(ctrl, 5);
            }
            else {
                if (ctrl->state != 5) {
                    value = cosf(value);
                    if (value <= 0.0f) {
                        enemy_set_action(ctrl,0x19);
                    }
                    else {
                        enemy_set_action(ctrl,0x1a);
                    }
                }
            }
            if (state->hurt_sound_timer > 0.5f) {
                fly_stop_loop_sound((Controller2 *)ctrl);
                fly_play_hurt_sound(&actor->position,1.0f);
                state->hurt_sound_timer = 0.0f;
            }
            state->get_up_speed_offset = 0;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            state->rapid_hit_count++;
        }
        break;
    case 6:
    case 7:
    case 8:
        switch (type) {
        case 1:
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            state->knockdown_damage += hit->hit_force;
            state->stagger_damage += hit->hit_force;
            value = math_vector_heading(&hit->hit_direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            if (hit->health <= 0.0f) {
                hit->health = -1.0f;
                enemy_set_action(ctrl,0x21);
                fly_stop_loop_sound((Controller2 *)ctrl);
                sound_se_play_at(0x428d, &actor->position, 0, 0, 1.0f, 10000.0f);
                state->hurt_sound_timer = 0.0f;
            }
            else if (state->knockdown_damage >= params->stagger) {
                enemy_set_action(ctrl,0x20);
                fly_stop_loop_sound((Controller2 *)ctrl);
                fly_play_hurt_sound(&actor->position,1.0f);
                state->hurt_sound_timer = 0.0f;
            }
            else {
                player_get_position(&delta);

                if (sh3_distance3(actor->position.v, delta.v) > 1000.0f) {
                    enemy_set_action(ctrl,0xc);
                }
                else {
                    enemy_set_action(ctrl,0xb);
                }
                fly_stop_loop_sound((Controller2 *)ctrl);
                fly_play_hurt_sound(&actor->position,1.0f);
                state->hurt_sound_timer = 0.0f;
            }
            enemy_set_state(ctrl, 7);
            state->flinch_speed_offset = 0;
            state->get_up_speed_offset = 0;
            state->charges_after_flinch |= 1;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            break;
        case 2:
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            state->knockdown_damage += hit->hit_force;
            state->stagger_damage += hit->hit_force;
            value = math_vector_heading(&hit->hit_direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            if (hit->health <= 0.0f) {
                hit->health = -1.0f;
                enemy_set_action(ctrl,0x21);
                if (state->hurt_sound_timer > 1.0f) {
                    fly_stop_loop_sound((Controller2 *)ctrl);
                    sound_se_play_at(0x428d, &actor->position, 0, 0, 1.0f, 10000.0f);
                    state->hurt_sound_timer = 0.0f;
                }
            }
            else if (state->knockdown_damage >= params->stagger) {
                enemy_set_action(ctrl,0x20);
                if (state->hurt_sound_timer > 1.0f) {
                    fly_stop_loop_sound((Controller2 *)ctrl);
                    fly_play_hurt_sound_alt((void *)(&actor->position), 1.0f);
                    state->hurt_sound_timer = 0.0f;
                }
            }
            else {
                value = cosf(value);
                if (value <= 0.0f) {
                    enemy_set_action(ctrl,0x10);
                }
                else {
                    enemy_set_action(ctrl,0x10);
                }
                if (state->hurt_sound_timer > 1.0f) {
                    fly_stop_loop_sound((Controller2 *)ctrl);
                    fly_play_hurt_sound_alt((void *)(&actor->position), 1.0f);
                    state->hurt_sound_timer = 0.0f;
                }
            }
            enemy_set_state(ctrl, 8);
            state->flinch_speed_offset = 0;
            state->get_up_speed_offset = 0;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            break;
        case 3:
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            state->knockdown_damage += hit->hit_force;
            state->stagger_damage += hit->hit_force;
            value = math_vector_heading(&hit->hit_direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            if (hit->health <= 0.0f) {
                hit->health = -1.0f;
                enemy_set_action(ctrl,0x21);
                fly_stop_loop_sound((Controller2 *)ctrl);
                sound_se_play_at(0x428d, &actor->position, 0, 0, 1.0f, 10000.0f);
                state->hurt_sound_timer = 0.0f;
            }
            else if (state->knockdown_damage >= params->stagger) {
                enemy_set_action(ctrl,0x20);
                fly_stop_loop_sound((Controller2 *)ctrl);
                fly_play_hurt_sound(&actor->position,1.0f);
                state->hurt_sound_timer = 0.0f;
            }
            else {
                if (distance < params->nearLimit) {
                    enemy_set_action(ctrl,0x20);
                    state->flinch_speed_offset = 0;
                }
                else {
                    enemy_set_action(ctrl,0xb);
                }
                fly_stop_loop_sound((Controller2 *)ctrl);
                fly_play_hurt_sound(&actor->position,1.0f);
                state->hurt_sound_timer = 0.0f;
            }
            enemy_set_state(ctrl, 7);
            state->get_up_speed_offset = 0;
            state->charges_after_flinch |= 1;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            break;
        case 4:
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            state->knockdown_damage += hit->hit_force;
            state->stagger_damage += hit->hit_force;
            value = math_vector_heading(&hit->hit_direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            if (hit->health <= 0.0f) {
                hit->health = -1.0f;
                enemy_set_action(ctrl,0x21);
                fly_stop_loop_sound((Controller2 *)ctrl);
                sound_se_play_at(0x428d, &actor->position, 0, 0, 1.0f, 10000.0f);
                state->hurt_sound_timer = 0.0f;
            }
            else if (state->knockdown_damage >= params->stagger) {
                enemy_set_action(ctrl,0x20);
                fly_stop_loop_sound((Controller2 *)ctrl);
                fly_play_hurt_sound(&actor->position,1.0f);
                state->hurt_sound_timer = 0.0f;
            }
            else {
                enemy_set_action(ctrl,0x11);
                fly_stop_loop_sound((Controller2 *)ctrl);
                fly_play_hurt_sound(&actor->position,1.0f);
                state->hurt_sound_timer = 0.0f;
            }
            enemy_set_state(ctrl, 7);
            state->get_up_speed_offset = 0;
            state->flinch_speed_offset = 0;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            break;
        case 5:
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            state->knockdown_damage += hit->hit_force;
            state->stagger_damage += hit->hit_force;
            value = math_vector_heading(&hit->hit_direction);
            value = math_wrap_angle(value - actor->rotation.v[1]);
            if (hit->health <= 0.0f) {
                hit->health = -1.0f;
                enemy_set_action(ctrl,0x21);
                if (state->hurt_sound_timer > 1.0f) {
                    fly_stop_loop_sound((Controller2 *)ctrl);
                    emit(actor, 0x428d);
                    state->hurt_sound_timer = 0.0f;
                }
            }
            else if (state->knockdown_damage >= params->stagger) {
                enemy_set_action(ctrl,0x20);
                if (state->hurt_sound_timer > 1.0f) {
                    fly_stop_loop_sound((Controller2 *)ctrl);
                    fly_play_hurt_sound_alt((void *)(&actor->position), 1.0f);
                    state->hurt_sound_timer = 0.0f;
                }
            }
            else {
                enemy_set_action(ctrl,0x11);
                if (state->hurt_sound_timer > 1.0f) {
                    fly_stop_loop_sound((Controller2 *)ctrl);
                    fly_play_hurt_sound_alt((void *)(&actor->position), 1.0f);
                    state->hurt_sound_timer = 0.0f;
                }
            }
            enemy_set_state(ctrl, 8);
            state->get_up_speed_offset = 0;
            state->flinch_speed_offset = 0;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            break;
        case 6:
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            state->knockdown_damage += hit->hit_force;
            state->stagger_damage += hit->hit_force;
            if (hit->health <= 0.0f) {
                hit->health = -1.0f;
                enemy_set_action(ctrl,0x21);
                fly_stop_loop_sound((Controller2 *)ctrl);
                sound_se_play_at(0x428d, &actor->position, 0, 0, 1.0f, 10000.0f);
                state->hurt_sound_timer = 0.0f;
            }
            else if (state->knockdown_damage >= params->stagger) {
                enemy_set_action(ctrl,0x20);
                fly_stop_loop_sound((Controller2 *)ctrl);
                fly_play_hurt_sound(&actor->position,1.0f);
                state->hurt_sound_timer = 0.0f;
            }
            else {
                enemy_set_action(ctrl,0x11);
                fly_stop_loop_sound((Controller2 *)ctrl);
                fly_play_hurt_sound(&actor->position,1.0f);
                state->hurt_sound_timer = 0.0f;
            }
            if (hit->hit_attack == 0x24) {
                state->get_up_speed_offset = 0;
                state->flinch_speed_offset = 0;
            }
            else {
                state->get_up_speed_offset = 0;
                state->flinch_speed_offset = 0;
            }
            enemy_set_state(ctrl, 7);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            break;
        case 7:
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            state->knockdown_damage += hit->hit_force;
            state->stagger_damage += hit->hit_force;
            if (hit->health <= 0.0f) {
                hit->health = -1.0f;
                enemy_set_action(ctrl,0x21);
                if (state->hurt_sound_timer > 1.0f) {
                    fly_stop_loop_sound((Controller2 *)ctrl);
                    sound_se_play_at(0x428d, &actor->position, 0, 0, 1.0f, 10000.0f);
                    state->hurt_sound_timer = 0.0f;
                }
            }
            else if (state->knockdown_damage >= params->stagger) {
                enemy_set_action(ctrl,0x20);
                if (state->hurt_sound_timer > 1.0f) {
                    fly_stop_loop_sound((Controller2 *)ctrl);
                    fly_play_hurt_sound_alt((void *)(&actor->position), 1.0f);
                    state->hurt_sound_timer = 0.0f;
                }
            }
            else {
                enemy_set_action(ctrl,0x11);
                if (state->hurt_sound_timer > 1.0f) {
                    fly_stop_loop_sound((Controller2 *)ctrl);
                    fly_play_hurt_sound_alt((void *)(&actor->position), 1.0f);
                    state->hurt_sound_timer = 0.0f;
                }
            }
            enemy_set_state(ctrl, 8);
            state->get_up_speed_offset = 0;
            state->flinch_speed_offset = 0;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            break;
        case 8:
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            state->knockdown_damage += hit->hit_force * 0.2f;
            state->stagger_damage += hit->hit_force;
            if (hit->health <= 0.0f) {
                hit->health = -1.0f;
                enemy_set_action(ctrl,0x21);
                if (state->hurt_sound_timer > 1.0f) {
                    fly_stop_loop_sound((Controller2 *)ctrl);
                    sound_se_play_at(0x428d, &actor->position, 0, 0, 1.0f, 10000.0f);
                    state->hurt_sound_timer = 0.0f;
                }
            }
            else if (state->knockdown_damage >= params->stagger) {
                enemy_set_action(ctrl,0x20);
                if (state->hurt_sound_timer > 1.0f) {
                    fly_stop_loop_sound((Controller2 *)ctrl);
                    fly_play_hurt_sound(&actor->position,1.0f);
                    state->hurt_sound_timer = 0.0f;
                }
            }
            else {
                enemy_set_action(ctrl,0x12);
                if (state->hurt_sound_timer > 1.0f) {
                    fly_stop_loop_sound((Controller2 *)ctrl);
                    fly_play_hurt_sound(&actor->position,1.0f);
                    state->hurt_sound_timer = 0.0f;
                }
            }
            enemy_set_state(ctrl, 9);
            state->get_up_speed_offset = 0;
            state->charges_after_flinch |= 1;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            state->rapid_hit_count++;
        }
        break;
    case 9:
        state->charges_after_flinch |= 1;
        fly_clear_shared_flag_6(ctrl);
        takeDamage(hit);
        state->knockdown_damage += hit->hit_force * 0.2f;
        state->stagger_damage += hit->hit_force;
        state->rapid_hit_count++;
        if ((state->knockdown_damage >= params->stagger) ||
              (hit->health <= 0.0f)) {
            enemy_set_action(ctrl,0x20);
            if (state->hurt_sound_timer > 0.5f) {
                fly_stop_loop_sound((Controller2 *)ctrl);
                fly_play_hurt_sound(&actor->position,1.0f);
                state->hurt_sound_timer = 0.0f;
            }
        }
        else if ((ctrl->action != 0x12) &&
                        (enemy_set_action(ctrl,0x12), state->hurt_sound_timer > 0.5f)) {
            fly_stop_loop_sound((Controller2 *)ctrl);
            fly_play_hurt_sound(&actor->position,1.0f);
            state->hurt_sound_timer = 0.0f;
        }
        enemy_set_state(ctrl, 9);
        if (state->rapid_hit_count >= 3) {
            state->rapid_hit_count = 0;
            state->get_up_speed_offset = 0;
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
        }
        break;
    case 10:
    case 0xc:
        switch (type) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
            state->down_seconds *= 0.5f;
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            fly_stop_loop_sound((Controller2 *)ctrl);
            fly_play_hurt_sound(&actor->position,1.0f);
            state->hurt_sound_timer = 0.0f;
            enemy_set_action(ctrl,0x28);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            break;
        case 9:
            state->down_timer = params->timer;
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            fly_stop_loop_sound((Controller2 *)ctrl);
            fly_play_hurt_sound(&actor->position,1.0f);
            state->hurt_sound_timer = 0.0f;
            enemy_set_action(ctrl,0x28);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            break;
        case 5:
        case 7:
            fly_clear_shared_flag_6(ctrl);
            state->down_seconds *= 0.5f;
            takeDamage(hit);
            fly_stop_loop_sound((Controller2 *)ctrl);
            fly_play_hurt_sound_alt((void *)(&actor->position), 1.0f);
            state->hurt_sound_timer = 0.0f;
            enemy_set_action(ctrl,0x28);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            break;
        case 8:
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            state->rapid_hit_count++;
            if (state->hurt_sound_timer > 0.5f) {
                fly_stop_loop_sound((Controller2 *)ctrl);
                fly_play_hurt_sound(&actor->position,1.0f);
                state->hurt_sound_timer = 0.0f;
            }
            if (ctrl->state != 0xc) {
                if (actor->hit.health <= 0.0f) {
                    enemy_set_action(ctrl,0x2c);
                    enemy_set_state(ctrl, 0x11);
                }
                else {
                    state->rapid_hit_count = 0;
                    enemy_set_action(ctrl,0x2a);
                    enemy_set_state(ctrl, 0xc);
                    state->get_up_speed_offset = 0;
                    player_get_position(&ctrl->target_position);
                    effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
                }
            }
            break;
        }
        break;
    case 0xd:
    case 0xf:
        switch (type) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
            state->down_seconds *= 0.5f;
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            if (state->hurt_sound_timer > 1.0f) {
                fly_stop_loop_sound((Controller2 *)ctrl);
                fly_play_hurt_sound(&actor->position,1.0f);
                state->hurt_sound_timer = 0.0f;
            }
            enemy_set_action(ctrl,0x29);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            break;
        case 9:
            state->down_timer = params->timer;
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            fly_stop_loop_sound((Controller2 *)ctrl);
            fly_play_hurt_sound(&actor->position,1.0f);
            state->hurt_sound_timer = 0.0f;
            enemy_set_action(ctrl,0x29);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            break;
        case 5:
        case 7:
            fly_clear_shared_flag_6(ctrl);
            state->down_seconds *= 0.5f;
            takeDamage(hit);
            if (state->hurt_sound_timer > 1.0f) {
                fly_stop_loop_sound((Controller2 *)ctrl);
                fly_play_hurt_sound_alt((void *)(&actor->position), 1.0f);
                state->hurt_sound_timer = 0.0f;
            }
            enemy_set_action(ctrl,0x29);
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
            break;
        case 8:
            fly_clear_shared_flag_6(ctrl);
            hit->health -= hit->damage_amount * 0.2f;
            state->rapid_hit_count++;
            if (state->hurt_sound_timer > 0.5f) {
                fly_stop_loop_sound((Controller2 *)ctrl);
                fly_play_hurt_sound(&actor->position,1.0f);
                state->hurt_sound_timer = 0.0f;
            }
            if (ctrl->state != 0xf) {
                if (actor->hit.health <= 0.0f) {
                    enemy_set_action(ctrl,0x2c);
                    enemy_set_state(ctrl, 0x11);
                }
                else {
                    state->rapid_hit_count = 0;
                    enemy_set_action(ctrl,0x2b);
                    enemy_set_state(ctrl, 0xf);
                    state->get_up_speed_offset = 0;
                    player_get_position(&ctrl->target_position);
                    effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
                }
            }
            break;
        }
        break;
    case 1:
    case 0xb:
    case 0xe:
        switch (type) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            fly_clear_shared_flag_6(ctrl);
            takeDamage(hit);
            state->knockdown_damage += hit->hit_force;
            if (state->hurt_sound_timer > 0.5f) {
                fly_stop_loop_sound((Controller2 *)ctrl);
                fly_play_hurt_sound(&actor->position,1.0f);
                state->hurt_sound_timer = 0.0f;
            }
            player_get_position(&ctrl->target_position);
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
        }
        break;
    case 0x11:
        if (((type != 0) && (ctrl->action != 0x1b)) &&
              (ctrl->dying_seconds > 0.0f)) {
            enemy_set_action(ctrl,0x1b);
            fly_clear_shared_flag_6(ctrl);
            ctrl->dying_seconds *= 0.5f;
            effect_request_blood_hit(hit,&hit->hit_direction,actor,0);
        }
        break;
    case 2:
        fly_clear_shared_flag_6(ctrl);
        break;
    }
    if (type != 0) state->last_hit_type = hit->hit_attack;
    enemy_clear_hit_result(hit);
    hit->status = 0;
}

void fly_action_charge_far(Actor_296da0 *actor, const Config_296da0 *config)
{
    extern void fly_update_height(Actor_296da0 *, const Config_296da0 *);
    Vector delta, hit, point, escape, offset;
    Matrix rotation;
    Vector angles;
    State_296da0 *state;
    Motion2 *motion;
    float acceleration, increment, limit;

    point = fly_charge_far_initial_lookahead;
    motion = actor->character;
    state = &actor->state;
    limit = config->limit * frame_get_seconds();
    state->action_timer += frame_get_seconds();

    switch (actor->action_step) {
    case 0:
        fly_play_animation((char *)actor, 0x1442, 1);
        enemy_set_state(actor, 6);
        player_get_position(&actor->target_position);
        sceVu0CopyVector(&actor->action_start_position, &motion->position);
        sh3_vec_direction(&motion->position, &actor->target_position, &delta);
        sceVu0ScaleVectorXYZ(&delta, &delta, 1.5f);
        sceVu0AddVector(&actor->target_position, &motion->position, &delta);
        motion->heading = math_vector_heading(&delta);
        character_set_animation_speed(motion, 0x1000);
        fly_stop_loop_sound((Controller2 *)actor);
        fly_start_loop_sound_air((S *)actor);
        state->action_timer = 0.0f;
        ++actor->action_step;
        break;
    case 1: {
        acceleration = config->acceleration * frame_get_seconds();
        increment = acceleration * frame_get_seconds();
        motion->speed += increment;
        if (!(motion->speed <= limit))
            motion->speed = limit;

        point.v[0] += motion->speed * sinf(motion->move_angle);
        point.v[2] += motion->speed * cosf(motion->move_angle);
        sceVu0AddVector(&point, &point, &motion->position);
        if (enemy_find_detour_by_angle(&hit, motion, &motion->position, &point, 0.008726646f, 0.08726646f,
                       sh3_distance3(motion->position.v, point.v))) {
            float moved;
            motion->move_angle = motion->heading;
            fly_apply_velocity((char *)actor);
            sh3_vec_direction(&motion->position, &actor->target_position, &escape);
            sceVu0ScaleVectorXYZ(&escape, &escape, 1.5f);
            moved = sh3_distance3(motion->position.v, actor->action_start_position.v);
            if (!(moved <= sh3_unary_sqrt(sceVu0InnerProduct(&escape, &escape)))) {
                float sign;
                if (rand() % 2 != 0)
                    sign = -1.0f;
                else
                    sign = 1.0f;
                state->charge_angle_step = 0.08726646f * sign;
                state->charge_swept_angle = 0.0f;
                motion->move_angle = motion->heading;
                player_get_position(&actor->target_position);
                enemy_set_action(actor, 8);
            } else if (!(state->action_timer <= 7.0f)) {
                player_get_position(&actor->target_position);
                enemy_set_action(actor, 8);
            }
        } else {
            player_get_position(&actor->target_position);
            enemy_set_action(actor, 8);
        }
        break;
    }
    case 2: {
        float zero, height, sign, facing, wrapped, broad, narrow;
        zero = 0.0f;
        acceleration = config->radial_acceleration * frame_get_seconds();
        increment = acceleration * frame_get_seconds();
        increment += 4.0f;
        motion->speed += increment;
        if (motion->speed < zero)
            motion->speed = zero;

        height = actor->action_start_position.v[1];
        angles = fly_charge_far_initial_angles;
        sceVu0UnitMatrix(&rotation);
        sceVu0SubVector(&offset, &actor->target_position, &actor->action_start_position);
        offset.v[1] = 0.0f;
        offset.v[3] = 1.0f;
        state->charge_swept_angle += state->charge_angle_step;
        sign = state->charge_angle_step > 0.0f ? 1.0f : -1.0f;
        facing = motion->move_angle + (state->charge_swept_angle + 1.5707964f * sign);
        if (!(facing <= 0.0f)) {
            facing = fmodf(facing, 6.2831855f);
            if (!(facing <= 3.1415927f))
                facing -= 6.2831855f;
        } else {
            facing = fmodf(facing, -6.2831855f);
            if (facing < -3.1415927f)
                facing += 6.2831855f;
        }
        motion->heading = facing;

        wrapped = state->charge_swept_angle;
        if (!(wrapped <= 0.0f)) {
            wrapped = fmodf(wrapped, 6.2831855f);
            if (!(wrapped <= 3.1415927f))
                wrapped -= 6.2831855f;
        } else {
            wrapped = fmodf(wrapped, -6.2831855f);
            if (wrapped < -3.1415927f)
                wrapped += 6.2831855f;
        }
        angles.v[1] = wrapped;
        sceVu0RotMatrix(&rotation, &rotation, &angles);
        sceVu0ApplyMatrix(&point, &rotation, &offset);
        if ((broad = 0.008726646f, narrow = 0.08726646f,
             enemy_find_detour_by_angle(&hit, motion, &motion->position, &point, broad, narrow,
                        sh3_distance3(motion->position.v, point.v)))) {
            sceVu0AddVector(&motion->position, &point, &actor->action_start_position);
            motion->position.v[1] = height;
        } else {
            player_get_position(&actor->target_position);
            enemy_set_action(actor, 8);
        }
        if (!(-6.2831855f <= state->charge_swept_angle && state->charge_swept_angle <= 6.2831855f)) {
            player_get_position(&actor->target_position);
            enemy_set_action(actor, 8);
        }
        break;
    }
    }

    battle_clear_hit(motion);
    switch (config->variant) {
    case 0:
        battle_queue_attack(motion, 0, 0x82, 0);
        battle_queue_attack(motion, 0, 0x83, 1);
        break;
    case 1:
    default:
        battle_queue_attack(motion, 0, 0x88, 0);
        battle_queue_attack(motion, 0, 0x89, 1);
        break;
    }
    fly_update_height(actor, config);
    fly_update_collision((Object *)actor);
}

void *fly_get_params(Obj *obj) {
    switch (obj->character->type_variant) {
    case 0xf:
    case 0x10:
        switch (game_data_get_action_level()) {
        case 0:
        case 1:
            return &fly_type_15_low_action_level_params;
        case 2:
            return &fly_type_15_action_level_two_params;
        case 3:
        case 4:
        default:
            return &fly_type_15_high_action_level_params;
        }
    case 0x11:
    case 0x12:
    default:
        switch (game_data_get_action_level()) {
        case 0:
        case 1:
            return &fly_type_17_low_action_level_params;
        case 2:
            return &fly_type_17_action_level_two_params;
        case 3:
        case 4:
        default:
            return &fly_type_17_high_action_level_params;
        }
    }
}

void fly_init(Event *e)
{
    extern void fly_update(Event *);
    Work *w = &e->work;
    Params *p = (Params *)fly_get_params((Obj *)e);
    Battle *b = &e->character->battle;
    float sign = 1.0f;
    if (rand() % 2) sign = -1.0f;
    enemy_set_update_callback(e,fly_update);
    e->character->battle.health = e->character->battle.max_health = p->health + 100.0f * sign * math_random_float();
    e->dying_seconds = 0.0f;
    character_set_update_callback(e->character,fly_update_initial_animation);
    w->height_scale = w->width_scale = p->size + p->spread * math_random_float();
    switch (map_get_room()) {
    case 103: w->height_scale = w->width_scale = 0.5f; break;
    }
    w->size_ratio = w->height_scale / p->size;
    w->body_height = 500.0f * w->height_scale;
    w->body_radius = 300.0f * w->width_scale;
    e->dying_seconds = p->timer;
    switch (e->character->type_variant) {
    case 15: case 17:
        if (b->health <= 0.0f) {
            enemy_set_action(e,44);
            ++e->action_step;
        } else enemy_set_action(e,0);
        break;
    case 16: case 18: default:
        if (b->health <= 0.0f) {
            enemy_set_action(e,45);
            ++e->action_step;
        } else enemy_set_action(e,1);
        break;
    }
    e->character->pose_variant = 0;
}

/* SH3_RODATA 0x003c6350 */
/* Callers must supply a marker in the range 0x82 through 0x8d. */
void fly_get_attack_ray(Vector *origin, Vector *direction, const Actor_291150 *actor, int marker)
{
    Vector first, second, delta;
    Matrix base, bone;
    int count;
    int i;
    JointView *joint;

    sceVu0CopyMatrix(&base, &actor->world_matrix);
    joint = actor->first_joint;
    switch (marker) {
    case 0x82: case 0x88:
        count = 13;
        fly_attack_ray_axis.v[0] = fly_contact_attack_ray_length;
        break;
    case 0x83: case 0x89:
        count = 14;
        fly_attack_ray_axis.v[0] = fly_contact_attack_ray_length;
        break;
    case 0x84: case 0x8a:
        count = 3;
        break;
    case 0x85: case 0x8b:
        count = 4;
        break;
    case 0x86: case 0x8c:
        count = 13;
        break;
    case 0x87: case 0x8d:
        count = 14;
        break;
    }

    for (i = 0; i < count; ++i)
        joint = joint->next;

    sceVu0CopyMatrix(&bone, &joint->world);
    sh3_copy_quad(&first, &joint->world.row[3]);
    bone.row[3].v[3] = 1.0f;
    bone.row[3].v[2] = 0.0f;
    bone.row[3].v[1] = 0.0f;
    bone.row[3].v[0] = 0.0f;
    sceVu0ApplyMatrix(&first, &base, &first);
    sh3_copy_quad(origin, &first);
    sceVu0ApplyMatrix(&second, &bone, &fly_attack_ray_axis);
    second.v[0] += joint->world.row[3].v[0];
    second.v[1] += joint->world.row[3].v[1];
    second.v[2] += joint->world.row[3].v[2];
    second.v[3] = joint->world.row[3].v[3];
    sceVu0ApplyMatrix(&second, &base, &second);
    sh3_vec_direction(&first, &second, &delta);
    sh3_vu_normalize3(direction, &delta);
}

/* SH3_RODATA 0x003c6380 */
void fly_update_initial_animation(Actor_291370 *p)
{
    const void *animation;
    switch(p->update_step){
    case 0:
        if(p->status_flags&0x2000){
            if(p->health<=0.0f){
                switch(p->pose_variant){
                case 0x1431:
                case 0x1432:
                case 0x1433:
                case 0x1434:
                case 0x1435:
                case 0x1436:
                case 0x1437:
                case 0x1439:
                case 0x143b:
                case 0x143e:
                case 0x1440:
                case 0x1442:
                    animation=fly_first_pose_corpse_animation_clip;
                    character_start_animation(p,0,0,animation,character_get_animation_data(p));
                    character_set_animation_position(p,0x1a);
                    break;
                case 0x1438:
                case 0x143a:
                case 0x143f:
                case 0x1441:
                    animation=fly_second_pose_corpse_animation_clip;
                    character_start_animation(p,0,0,animation,character_get_animation_data(p));
                    character_set_animation_position(p,0x1d);
                    break;
                case 0x143c:
                case 0x143d:
                default:
                    break;
                }
            } else {
                animation=fly_initial_animation_clip;
                character_start_animation(p,0,0,animation,character_get_animation_data(p));
            }
            ++p->update_step;
        }
        break;
    case 1:
        break;
    }
}

void fly_update(Obj *a0) {
    int mode = (int)fly_get_params(a0);
    Inner *in = &a0->inner;
    char buf[0x8c];
    int val;
    enemy_save_previous_transform(a0->character);
    fly_handle_damage((Controller_291770 *)a0, (const Parameters *)mode);
    fly_snap_to_ground((Actor_293ca0 *)a0);
    character_set_scale_by_id(a0->character->kind, a0->character->id, in->width_scale, in->height_scale, in->width_scale);
    fly_action_handlers[a0->action](a0, mode);
    fly_update_center_point(a0->character, in->size_ratio * fly_center_point_height);
    if (a0->action == 0x2c || a0->action == 0x2d) {
        fly_stop_loop_sound((Controller2 *)a0);
    }
    fly_update_loop_sound((Obj_293720 *)a0);
    pad_get_mode(1, &val);
    if (val == 0xc) {
        sprintf(buf, fly_debug_mode_title_text);
        if (fly_debug_is_pad_on(0x20)) {
            fly_debug_toggle_is_on = fly_debug_toggle_is_on ? 0 : 1;
        }
        if (fly_debug_is_pad_on(0x200)) {
            in->width_scale += 0.01f;
            in->height_scale += 0.01f;
        }
        if (fly_debug_is_pad_on(0x400)) {
            in->width_scale -= 0.01f;
            in->height_scale -= 0.01f;
        }
        in->body_height = 500.0f * in->height_scale;
        in->body_radius = 250.0f * in->width_scale;
    }
}

int fly_play_sound(int id, float volume, void *position)
{
    extern int sound_se_play_at(int, Vector *, int, int, float, float);
    return sound_se_play_at(id, position, 0, 0, volume, 10000.0f);
}

void fly_play_hurt_sound(void *position, float volume)
{
    fly_play_sound(0x428b, volume, position);
}

void fly_play_hurt_sound_alt(char *position, float volume)
{
    fly_play_sound(0x428c, volume, position);
}

void fly_start_loop_sound_ground(S *p) { Inner_2935f0 *q=&p->data_50; if (p->data_50.loop_sound_state != 1) q->loop_sound_state=0; }

void fly_start_loop_sound_air(S *p) { Inner_2935f0 *q=&p->data_50; if (p->data_50.loop_sound_state != 3) q->loop_sound_state=2; }

void fly_start_loop_sound_down(S *p) { Inner_2935f0 *q=&p->data_50; if (p->data_50.loop_sound_state != 5) q->loop_sound_state=4; }

void fly_resume_loop_sound(State_293650 *state)
{
    Control *control = &state->control;
    switch (control->loop_sound_state) {
    case 1: control->loop_sound_state = 0; break;
    case 3: control->loop_sound_state = 2; break;
    case 5: control->loop_sound_state = 4; break;
    }
}

void fly_suspend_loop_sound(Obj_2936a0 *a0) {
    char *s = (char *)a0 + 0x50;
    switch (a0->loop_sound_state) {
    case 1: sound_se_stop(0x4286, *(int *)(s + 0x60)); break;
    case 3: sound_se_stop(0x4287, *(int *)(s + 0x60)); break;
    case 5: sound_se_stop(0x428a, *(int *)(s + 0x60)); break;
    }
}

/* SH3_RODATA 0x003c6510 */
void fly_update_loop_sound(Obj_293720 *a0) {
    Sub_293720 *s = &a0->s;
    switch (*(int *)((char *)a0 + 0xa8)) {
    case 0:
        s->loop_sound_handle = fly_play_sound(0x4286, 1.0f, a0->character + 0x20);
        s->loop_sound_state = 1;
        break;
    case 1:
        sound_se_update_at(0x4286, 1.0f, a0->character + 0x20, 0, 0, s->loop_sound_handle, 10000.0f);
        break;
    case 2:
        s->loop_sound_handle = fly_play_sound(0x4287, 0.8f, a0->character + 0x20);
        s->loop_sound_state = 3;
        break;
    case 3:
        sound_se_update_at(0x4287, 1.0f, a0->character + 0x20, 0, 0, s->loop_sound_handle, 10000.0f);
        break;
    case 4:
        s->loop_sound_handle = fly_play_sound(0x428a, 1.0f, a0->character + 0x20);
        s->loop_sound_state = 5;
        break;
    case 5:
        sound_se_update_at(0x428a, 1.0f, a0->character + 0x20, 0, 0, s->loop_sound_handle, 10000.0f);
        break;
    case 6:
        break;
    }
}

void fly_stop_loop_sound(Controller2 *ctrl)
{
    State_293890 *state = &ctrl->stateData;
    switch (state->loop_sound_state) {
    case 1:
        sound_se_stop(0x4286, state->loop_sound_handle);
        break;
    case 3:
        sound_se_stop(0x4287, state->loop_sound_handle);
        break;
    case 5:
        sound_se_stop(0x428a, state->loop_sound_handle);
        break;
    }
    state->loop_sound_state = 6;
}

void fly_clear_shared_flag_6(Controller_291770 *ctrl) { enemy_clear_shared_flag_6(ctrl); }

void fly_update_height(Actor_293930 *actor, const void *unused2)
{
    Motion *motion = &actor->motion;
    int i = 0;
    const Joint_293930 *node = actor->character->first_joint;
    Vector_293930 point;
    for (; i < 10; ++i)
        node = node->next;
    sh3_transfer_quad(&node->position, &point);
    if (actor->state != 6)
        motion->body_height = -point[1];
    else
        motion->body_height = fly_airborne_body_height;
    motion->body_height *= motion->height_scale;
}

void fly_update_center_point(Pose *pose, float height)
{
    sh3_copy_quad(pose->body_center, pose->position);
    pose->body_center[1] -= height;
}

/* SH3_RODATA 0x003c6530 */
void fly_update_collision(Object *object)
{
    Request from;
    Request to;
    Matrix rotation;
    Vector local;
    Config *config = &object->config;

    sh3_vu_identity4(&rotation);
    math_matrix_rotate_y(&rotation, &rotation, object->character->angle);
    to.command = from.command = 1;
    to.type = from.type = 3;
    to.mode = from.mode = 2;
    to.flags = from.flags = 0x1000;

    local.v[0] = 0.0f;
    local.v[2] = -100.0f * config->width_scale;
    local.v[3] = 1.0f;
    local.v[1] = -200.0f;
    sh3_vu_transform4(&local, &rotation, &local);
    sh3_vec_add(&local, &object->character->position, &from.position);
    from.parameters.v[1] = from.position.v[1] - config->body_height;
    from.parameters.v[3] = config->body_radius;

    switch (object->state) {
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 17:
    case 18:
        sh3_copy_quad(&to.position, &object->character->position);
        break;
    default:
        local.v[1] = -100.0f;
        sh3_vec_add(&local, &object->character->position, &to.position);
        break;
    }

    to.parameters.v[1] = to.position.v[1] - config->body_height;
    to.parameters.v[3] = config->body_radius * fly_hit_cylinder_radius_scale;
    collision_add_body(&from, &to, object->character, fly_collision_callback, 0);
}

void fly_follow_player_height(Obj_293be0 *obj)
{
    float buf[4];
    Target *target;
    float goal;
    float current;
    float difference;
    float *destination;
    float weight;

    player_get_position(buf);
    target = obj->character;
    goal = buf[1];
    goal += -600.0f;
    destination = &target->y;
    current = target->y;
    difference = goal - current;
    if (difference < 0.0f)
        difference *= -1.0f;
    if (difference <= 2.5f)
        return;
    weight = fly_follow_height_weight;
    *destination = weight * goal + current * (1.0f - weight);
}

void fly_collision_callback(void) {}

static inline void apply_contact(const Vector *normal, const float *height, Actor_293ca0 *actor)
{
    sh3_copy_quad(&actor->character->ground_normal, normal);
    actor->character->ground_height = *height;
}
void fly_snap_to_ground(Actor_293ca0 *actor)
{
    State_293ca0 *state = &actor->state;
    int check;
    unsigned action;
    Vector below, above, delta;
    Contact hit;
    Motion2 *motion;
    float *current_height, *height;
    float ground_height;

    action = actor->action;
    check = 1;
    switch (action) {
    case 1:
    case 6:
    case 5:
    case 8:
    case 3:
    case 0x0b:
    case 0x0c:
    case 0x0d:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x2c:
    case 0x2d:
        check = 0;
        break;
    }
    if (!check)
        return;
    if (action == 0x2e)
        return;
    {
        sh3_copy_quad(&below, &actor->character->position);
        sh3_copy_quad(&above, &actor->character->position);
        below.v[1] -= 100.0f;
        above.v[1] += 5500.0f;
        collision_ray_test(&hit, 0, &below, &above, 0x108);
        motion = actor->character;
        height = &hit.point.v[1];
        current_height = &motion->position.v[1];
        ground_height = *height;
        if (!(ground_height - *current_height <= 150.0f)) {
            fly_play_animation((char *)actor, 0x1437, 1);
            character_set_animation_speed(actor->character, 0x2000);
            state->pending = 0;
            motion = actor->character;
            sh3_vu_sub4(&delta, &motion->position, &motion->previous_position);
            sh3_spatial_normalize3(&delta, &actor->fall_direction);
            enemy_set_action(actor, 0x2e);
            enemy_set_state(actor, 3);
            return;
        }
        *current_height = ground_height;
        apply_contact(&hit.normal, height, actor);
    }
}

int fly_can_land(Actor2 *actor, const void *unused2)
{
    register int found = 0;
    if (actor->action != 0x2e) {
        Vector begin, end;
        Contact collision;
        sh3_transfer_quad(&actor->character->position, &begin);
        sh3_transfer_quad(&actor->character->position, &end);
        begin.v[1] -= 100.0f;
        end.v[1] += 5500.0f;
        collision_ray_test(&collision, 0, &begin, &end, 0x108);
        if (collision.kind != 1)
            goto done;
        if (collision.material->flags != 0x20000)
            found = 1;
    }
done:
    return found;
}

int fly_has_landing_room(const Actor_293f90 *actor)
{
    register int found = 0;
    const Settings *settings = &actor->settings;

    if (actor->action != 0x2e) {
        Vector begin, end;
        Contact collision;
        Vector radial, position;
        Matrix rotation;
        register unsigned int step;
        register unsigned int hits = 0;
        float radius = settings->body_radius;
        radial = fly_landing_probe_offset;
        radial.v[0] = radius;
        sceVu0UnitMatrix(&rotation);
        step = 0;
        do {
            sceVu0RotMatrixY(&rotation, &rotation, 0.7853981852531433f);
            sceVu0ApplyMatrix(&position, &rotation, &radial);
            sceVu0AddVector(&position, &position, &actor->character->position);
            position.v[3] = 1.0f;
            sh3_transfer_quad(&position, &begin);
            sh3_transfer_quad(&position, &end);
            begin.v[1] -= 100.0f;
            end.v[1] += 5500.0f;
            collision_ray_test(&collision, 0, &begin, &end, 0x108);
            if (collision.kind == 1 && collision.material->flags != 0x20000)
                ++hits;
        } while (++step < 8);
        if (hits <= fly_landing_floor_hit_limit)
            goto done;
        found = 1;
    }
done:
    return found;
}

int fly_get_ground_point(Actor2 *actor, Vector *out)
{
    register int found = 0;
    if (actor->action != 0x2e) {
        Vector begin, end;
        Contact collision;
        sh3_transfer_quad(&actor->character->position, &begin);
        sh3_transfer_quad(&actor->character->position, &end);
        begin.v[1] -= 100.0f;
        end.v[1] += 5500.0f;
        collision_ray_test(&collision, 0, &begin, &end, 0x108);
        if (collision.kind != 1)
            goto done;
        sceVu0CopyVector(out, &collision.point);
        found = 1;
    }
done:
    return found;
}

void fly_action_start_ground(int arg0)
{
    enemy_set_action((void *)arg0,2);
    enemy_set_state((void *)arg0, 0);
    enemy_clear_flags((void *)(*(int *)((int)arg0 + 4)), 0x4000);
    fly_start_loop_sound_ground((S *)arg0);
}

void fly_action_start_air(int arg0,int arg1)
{
    int iVar1;

    iVar1 = *(int *)(arg0 + 4);
    if (*(unsigned short *)(iVar1 + 0x10) == 0) {
        *(float *)(iVar1 + 0x24) += *(float *)(arg1 + 0xb0);
    }
    enemy_set_action((void *)arg0,3);
    enemy_set_state((void *)arg0, 6);
    enemy_set_flags((void *)(*(int *)(arg0 + 4)), 0x4000);
    fly_start_loop_sound_air((S *)arg0);
}

void fly_action_idle_ground(Entity_294280 *p,void *context)
{
    extern void fly_update_height(Entity_294280 *,void *);
    Frame *frame=&p->frame;
    float delta;
    switch(p->action_step){
    case 0:
        frame->phase_timer=0.0f;
        fly_play_animation((char *)p,0x1427,1);
        p->character[0x104/4]=0.0f;
        ++p->action_step;
        break;
    case 1:
        if(!(frame->phase_timer<=3.0f)) enemy_set_action(p,4);
        break;
    }
    delta=frame_get_seconds();
    frame->phase_timer=frame->phase_timer+delta;
    fly_update_height(p,context);
    fly_update_collision((Object *)p);
}

void fly_action_idle_air(Entity_294280 *p,void *context)
{
    extern void fly_update_height(Entity_294280 *,void *);
    Frame *frame=&p->frame;
    float delta;
    switch(p->action_step){
    case 0:
        if(frame->current_animation!=0x1442) fly_play_animation((char *)p,0x1442,1);
        enemy_set_state(p, 6);
        p->character[0x104/4]=0.0f;
        frame->phase_timer=0.0f;
        ++p->action_step;
        break;
    case 1:
        if(!(frame->phase_timer<=3.0f)) enemy_set_action(p,5);
        break;
    }
    delta=frame_get_seconds();
    frame->phase_timer=frame->phase_timer+delta;
    fly_update_height(p,context);
    fly_update_collision((Object *)p);
}

void fly_action_wander_ground(Enemy *enemy, const Settings_294440 *settings)
{
    extern void fly_update_height(Enemy *, const Settings_294440 *);
    Behavior *behavior;
    Motion2 *motion;
    Vector delta, hit, from, to;
    float limit, fast_turn, slow_turn, brake, minimum, acceleration, heading;

    motion = enemy->character;
    behavior = &enemy->behavior;
    limit = settings->speed * frame_get_seconds();
    fast_turn = settings->fast_turn * frame_get_seconds();
    minimum = 30.0f * frame_get_seconds();
    slow_turn = settings->slow_turn * frame_get_seconds();
    acceleration = (500.0f * frame_get_seconds()) * frame_get_seconds();
    brake = 1000.0f * frame_get_seconds();
    brake *= frame_get_seconds();
    behavior->action_timer += frame_get_seconds();

    switch (enemy->action_step) {
    case 0:
        if (behavior->current_animation != 0x1428)
            fly_play_animation((char *)enemy, 0x1428, 1);
        enemy_set_state(enemy, 0);
        enemy_clear_flags(motion, 0x4000);
        behavior->phase_timer = 0.0f;
        fly_stop_loop_sound((Controller2 *)enemy);
        fly_start_loop_sound_ground((S *)enemy);
        ++enemy->action_step;
        break;
    case 1:
        motion->speed += acceleration;
        if (!(motion->speed <= limit))
            motion->speed = limit;
        sh3_copy_quad(&from, &motion->position);
        from.v[1] -= 150.0f;
        behavior->phase_timer += frame_get_seconds();
        if (!(behavior->phase_timer < 5.0f)) {
            float side;
            if ((math_random_int() >> 10) & 1) {
                side = 1.5707964f + motion->heading;
                if (!(side <= 3.1415927f))
                    side -= 6.2831855f;
            } else {
                side = motion->heading - 1.5707964f;
                if (side <= -3.1415927f)
                    side += 6.2831855f;
            }
            math_heading_to_scaled_vector(&to, side, 2000.0f);
            sh3_vu_add4(&to, &from, &to);
            if (enemy_find_detour_eight_way(&hit, motion, &from, &to, 2000.0f)) {
                sh3_copy_quad(&to, &hit);
                enemy_offset_target_from_walls(&hit, motion, &from, &to, behavior->body_radius);
                sh3_vec_direction(&from, &hit, &delta);
                behavior->target_yaw = heading = math_vector_heading(&delta);
                if (!enemy_turn_toward_angle(&heading, motion->heading, heading, slow_turn))
                    enemy->action_step = 2;
                motion->heading = heading;
            }
            behavior->phase_timer = 0.0f;
        } else {
            math_heading_to_scaled_vector(&to, motion->heading, 2000.0f);
            sh3_vu_add4(&to, &from, &to);
            switch (enemy_find_detour_eight_way(&hit, motion, &from, &to, 1500.0f)) {
            case 0:
                behavior->phase_timer = 0.0f;
                behavior->target_yaw = math_wrap_angle(motion->heading + 3.1415927f * (0.9f + 0.2f * math_random_float()));
                enemy_turn_toward_angle(&heading, motion->heading, behavior->target_yaw, fast_turn);
                motion->heading = heading;
                enemy->action_step = 2;
                break;
            case 1:
                sh3_copy_quad(&enemy->target_position, &hit);
                enemy->target_position.v[1] = motion->position.v[1];
                enemy->action_step = 3;
                break;
            case 2:
                sh3_vec_direction(&from, &hit, &delta);
                behavior->target_yaw = heading = math_vector_heading(&delta);
                enemy_turn_toward_angle(&heading, motion->heading, heading, fast_turn);
                motion->heading = heading;
                break;
            }
        }
        break;
    case 2:
        motion->speed -= brake;
        if (motion->speed < minimum)
            motion->speed = minimum;
        if (enemy_turn_toward_angle(&heading, motion->heading, behavior->target_yaw, slow_turn))
            enemy->action_step = 1;
        motion->heading = heading;
        break;
    case 3:
        motion->speed += acceleration;
        if (!(motion->speed <= limit))
            motion->speed = limit;
        sh3_copy_quad(&from, &motion->position);
        from.v[1] -= 150.0f;
        sh3_copy_quad(&to, &enemy->target_position);
        to.v[1] -= 150.0f;
        switch (enemy_find_detour_eight_way(&hit, motion, &from, &to, 2000.0f)) {
        case 0:
            behavior->phase_timer = 0.0f;
            behavior->target_yaw = math_wrap_angle(motion->heading + 3.1415927f * (0.9f + 0.2f * math_random_float()));
            enemy_turn_toward_angle(&heading, motion->heading, behavior->target_yaw, fast_turn);
            motion->heading = heading;
            enemy->action_step = 2;
            break;
        case 1:
            sh3_vec_direction(&from, &hit, &delta);
            enemy_turn_toward_angle(&heading, motion->heading, math_vector_heading(&delta), fast_turn);
            motion->heading = heading;
            break;
        case 2:
            sh3_vec_direction(&from, &hit, &delta);
            behavior->target_yaw = math_vector_heading(&delta);
            enemy_turn_toward_angle(&heading, motion->heading, behavior->target_yaw, fast_turn);
            motion->heading = heading;
            if (sh3_distance3(motion->position.v, enemy->target_position.v) <= 500.0f)
                enemy->action_step = 1;
            break;
        }
        break;
    }

    fly_update_animation_speed((int)motion, (int)settings);
    motion->move_angle = motion->heading;
    fly_apply_velocity((char *)enemy);
    if (!(behavior->action_timer <= settings->age_limit)) {
        if (rand() % 4 != 0)
            enemy_set_action(enemy, 0x22);
        else
            enemy_set_action(enemy, 2);
        behavior->action_timer = 0.0f;
    }
    if (enemy_can_see_player_past_open_walls(motion, &motion->position, motion->heading, 0.7853982f, 2000.0f) ||
        fly_is_player_close((const Object_29ab40 *)enemy)) {
        enemy_set_action(enemy, 7);
        player_get_position(&enemy->target_position);
    }
    fly_update_height(enemy, settings);
    fly_update_collision((Object *)enemy);
}

void fly_action_wander_air(Actor_294bc0 *actor, Params_294bc0 *params)
{
    extern void fly_update_height(Actor_294bc0 *, Params_294bc0 *);
    State_294bc0 *state;
    Motion2 *motion;
    Vector delta, hit, start, end, probe;
    float maxSpeed, turn, turnSearch, deceleration, minSpeed, acceleration, yaw;
    motion = actor->character;
    state = &actor->state;
    maxSpeed = params->topSpeed * frame_get_seconds();
    turn = params->turnRate * frame_get_seconds();
    minSpeed = 30.0f * frame_get_seconds();
    turnSearch = params->searchTurn * frame_get_seconds();
    acceleration = (500.0f * frame_get_seconds()) * frame_get_seconds();
    deceleration = 1000.0f * frame_get_seconds();
    deceleration *= frame_get_seconds();
    state->action_timer += frame_get_seconds();

    switch (actor->action_step) {
    case 0:
        battle_clear_hit(motion);
        if (state->current_animation != 0x1442)
            fly_play_animation((char *)actor, 0x1442, 1);
        enemy_set_state(actor, 6);
        enemy_set_flags(motion, 0x4000);
        state->phase_timer = 0;
        fly_stop_loop_sound((Controller2 *)actor);
        fly_start_loop_sound_air((S *)actor);
        ++actor->action_step;
        break;
    case 1: {
        motion->speed += acceleration;
        if (!(motion->speed <= maxSpeed))
            motion->speed = maxSpeed;
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 150.0f;
        state->phase_timer += frame_get_seconds();
        if (!(state->phase_timer < 5.0f)) {
            float side;
            if ((math_random_int() >> 10) & 1) {
                side = 1.5707964f + motion->heading;
                if (!(side <= 3.1415927f))
                    side -= 6.2831855f;
            } else {
                side = motion->heading - 1.5707964f;
                if (side <= -3.1415927f)
                    side += 6.2831855f;
            }
            math_heading_to_scaled_vector(&end, side, 2000.0f);
            sh3_vu_add4(&end, &start, &end);
            if (enemy_find_detour_eight_way_fly(&hit, motion, &start, &end, 2000.0f)) {
                sh3_copy_quad(&end, &hit);
                enemy_offset_target_from_walls(&hit, motion, &start, &end, state->body_radius);
                sh3_vec_direction(&start, &hit, &delta);
                state->target_yaw = yaw = math_vector_heading(&delta);
                if (!enemy_turn_toward_angle(&yaw, motion->heading, yaw, turnSearch))
                    actor->action_step = 2;
                motion->heading = yaw;
            }
            state->phase_timer = 0;
        } else {
            math_heading_to_scaled_vector(&end, motion->heading, 2000.0f);
            sh3_vu_add4(&end, &start, &end);
            switch (enemy_find_detour_eight_way_fly(&hit, motion, &start, &end, 1500.0f)) {
            case 0:
                state->phase_timer = 0;
                state->target_yaw = math_wrap_angle(motion->heading + 3.1415927f * (0.9f + 0.2f * math_random_float()));
                enemy_turn_toward_angle(&yaw, motion->heading, state->target_yaw, turn);
                motion->heading = yaw;
                actor->action_step = 2;
                break;
            case 1:
                sh3_copy_quad(&actor->target_position, &hit);
                actor->target_position.v[1] = motion->position.v[1];
                actor->action_step = 3;
                break;
            case 2:
                sh3_vec_direction(&start, &hit, &delta);
                state->target_yaw = yaw = math_vector_heading(&delta);
                enemy_turn_toward_angle(&yaw, motion->heading, yaw, turn);
                motion->heading = yaw;
                break;
            }
        }
        break;
    }
    case 2:
        motion->speed -= deceleration;
        if (motion->speed < minSpeed)
            motion->speed = minSpeed;
        if (enemy_turn_toward_angle(&yaw, motion->heading, state->target_yaw, turnSearch))
            actor->action_step = 1;
        motion->heading = yaw;
        break;
    case 3: {
        motion->speed += acceleration;
        if (!(motion->speed <= maxSpeed))
            motion->speed = maxSpeed;
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 150.0f;
        sh3_copy_quad(&end, &actor->target_position);
        end.v[1] -= 150.0f;
        switch (enemy_find_detour_eight_way_fly(&hit, motion, &start, &end, 2000.0f)) {
        case 0:
            state->phase_timer = 0;
            state->target_yaw = math_wrap_angle(motion->heading + 3.1415927f * (0.9f + 0.2f * math_random_float()));
            enemy_turn_toward_angle(&yaw, motion->heading, state->target_yaw, turn);
            motion->heading = yaw;
            actor->action_step = 2;
            break;
        case 1: {
            float destination;
            sh3_vec_direction(&start, &hit, &delta);
            destination = math_vector_heading(&delta);
            enemy_turn_toward_angle(&yaw, motion->heading, destination, turn);
            motion->heading = yaw;
            break;
        }
        case 2:
            sh3_vec_direction(&start, &hit, &delta);
            state->target_yaw = math_vector_heading(&delta);
            enemy_turn_toward_angle(&yaw, motion->heading, state->target_yaw, turn);
            motion->heading = yaw;
            if (sh3_distance3(motion->position.v, actor->target_position.v) <= 500.0f)
                actor->action_step = 1;
            break;
        }
        break;
    }
    }

    switch (params->variant) {
    case 0:
        battle_queue_attack(motion, 0, 0x82, 0);
        battle_queue_attack(motion, 0, 0x83, 1);
        break;
    case 1:
    default:
        battle_queue_attack(motion, 0, 0x88, 0);
        battle_queue_attack(motion, 0, 0x89, 1);
        break;
    }
    fly_update_animation_speed((int)motion, (int)params);
    motion->move_angle = motion->heading;
    fly_apply_velocity((char *)actor);

    if (!(state->action_timer <= 30.0f)) {
        if (rand() % 4 != 0) {
            enemy_set_action(actor, 3);
            state->action_timer = 0;
        } else {
            enemy_set_action(actor, 0x23);
            state->action_timer = 0;
        }
    }
    if (!enemy_test_shared_flags(0x96) && !enemy_test_shared_flags(8)) {
        sceVu0CopyVector(&probe, &motion->position);
        probe.v[1] -= params->probeDrop;
        if (enemy_can_see_player_unobstructed(motion, &probe, motion->heading, params->attackAngle, params->attackSpeed)) {
            player_get_position(&actor->target_position);
            enemy_set_action(actor, 8);
            return;
        }
    }
    fly_update_height(actor, params);
    fly_update_collision((Object *)actor);
}

void fly_action_wander_ground_unused(Actor_2953f0 *actor, const Tuning *tuning)
{
    extern void enemy_set_action(Actor_2953f0 *, int);
    extern void fly_update_height(Actor_2953f0 *, const Tuning *);
    register State_2953f0 *state;
    register Motion_2953f0 *motion;
    Vector direction, hit, start, end;
    float yaw;
    register float maxSpeed;
    register float turn;
    register float slowTurn;
    register float minimum;
    register float accelerate;
    float decelerate;

    motion = actor->character;
    state = &actor->state;
    maxSpeed = 1500.0f * frame_get_seconds();
    turn = tuning->turn * frame_get_seconds();
    minimum = 30.0f * frame_get_seconds();
    slowTurn = tuning->slowTurn * frame_get_seconds();
    accelerate = (700.0f * frame_get_seconds()) * frame_get_seconds();
    decelerate = (1000.0f * frame_get_seconds()) * frame_get_seconds();

    switch (actor->action_step) {
    case 0:
        if (state->current_animation != 0x1428)
            fly_play_animation((char *)actor, 0x1428, 1);
        state->phase_timer = 0.0f;
        ++actor->action_step;
        /* Fall through. */
    case 1:
        if (!((motion->speed += accelerate) <= maxSpeed))
            motion->speed = maxSpeed;
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 150.0f;
        if ((state->phase_timer += frame_get_seconds()) >= 5.0f) {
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
            if (enemy_find_detour_eight_way((Vector *)&hit, (Motion2 *)motion, (const Vector *)&start, (const Vector *)&end, 2000.0f)) {
                sh3_copy_quad(&end, &hit);
                enemy_offset_target_from_walls((Vector *)&hit, (Motion2 *)motion, (const Vector *)&start, (const Vector *)&end, state->body_radius);
                sh3_vec_direction(&start, &hit, &direction);
                state->target_yaw = yaw = math_vector_heading((const void *)&direction);
                if (!enemy_turn_toward_angle(&yaw, motion->yaw, yaw, slowTurn))
                    actor->action_step = 2;
                motion->yaw = yaw;
            }
            state->phase_timer = 0.0f;
        } else {
            math_heading_to_scaled_vector((Vector *)&end, motion->yaw, 2000.0f);
            sh3_vu_add4(&end, &start, &end);
            switch (enemy_find_detour_eight_way((Vector *)&hit, (Motion2 *)motion, (const Vector *)&start, (const Vector *)&end, 1500.0f)) {
            case 0:
                state->phase_timer = 0.0f;
                state->target_yaw = math_wrap_angle(motion->yaw + 3.1415927f * (0.9f + 0.2f * math_random_float()));
                enemy_turn_toward_angle(&yaw, motion->yaw, state->target_yaw, turn);
                motion->yaw = yaw;
                actor->action_step = 2;
                break;
            case 1:
                sh3_copy_quad(&actor->target_position, &hit);
                actor->target_position.v[1] = motion->position.v[1];
                actor->action_step = 3;
                break;
            case 2:
                sh3_vec_direction(&start, &hit, &direction);
                state->target_yaw = yaw = math_vector_heading((const void *)&direction);
                enemy_turn_toward_angle(&yaw, motion->yaw, yaw, turn);
                motion->yaw = yaw;
                break;
            }
        }
        break;

    case 2:
        if ((motion->speed -= decelerate) < minimum)
            motion->speed = minimum;
        if (enemy_turn_toward_angle(&yaw, motion->yaw, state->target_yaw, slowTurn))
            actor->action_step = 1;
        motion->yaw = yaw;
        break;

    case 3:
        if (!((motion->speed += accelerate) <= maxSpeed))
            motion->speed = maxSpeed;
        sh3_copy_quad(&start, &motion->position);
        start.v[1] -= 150.0f;
        sh3_copy_quad(&end, &actor->target_position);
        end.v[1] -= 150.0f;
        switch (enemy_find_detour_eight_way((Vector *)&hit, (Motion2 *)motion, (const Vector *)&start, (const Vector *)&end, 2000.0f)) {
        case 0:
            state->phase_timer = 0.0f;
            state->target_yaw = math_wrap_angle(motion->yaw + 3.1415927f * (0.9f + 0.2f * math_random_float()));
            enemy_turn_toward_angle(&yaw, motion->yaw, state->target_yaw, turn);
            motion->yaw = yaw;
            actor->action_step = 2;
            break;
        case 1:
            sh3_vec_direction(&start, &hit, &direction);
            enemy_turn_toward_angle(&yaw, motion->yaw, math_vector_heading((const void *)&direction), turn);
            motion->yaw = yaw;
            break;
        case 2:
            sh3_vec_direction(&start, &hit, &direction);
            state->target_yaw = math_vector_heading((const void *)&direction);
            enemy_turn_toward_angle(&yaw, motion->yaw, state->target_yaw, turn);
            motion->yaw = yaw;
            if (sh3_spatial_distance(actor->target_position.v, motion->position.v) <= 500.0f)
                actor->action_step = 1;
            break;
        }
        break;
    }

    if (sh3_spatial_distance(actor->target_position.v, motion->position.v) <= 500.0f)
        enemy_set_action(actor, 7);

    fly_update_animation_speed((int)motion, (int)tuning);
    motion->move_angle = motion->yaw;
    fly_apply_velocity((char *)actor);
    if (!enemy_test_shared_flags(150) && !enemy_test_shared_flags(8)) {
        if (enemy_can_see_player_unobstructed((Motion2 *)motion, (const Vector *)&motion->position, motion->yaw, 0.7853982f, 600.0f)) {
            enemy_set_action(actor, 14);
            return;
        }
        if (enemy_can_see_player_unobstructed((Motion2 *)motion, (const Vector *)&motion->position, motion->yaw, 0.15707964f, 1000.0f)) {
            if (math_random_float() > 0.7f)
                enemy_set_action(actor, 15);
            return;
        }
    }

    {
        float heading = motion->yaw;
        float range = 2000.0f;
        float angle = 0.7853982f;
        if (enemy_can_see_player_past_open_walls((Motion2 *)motion, (const Vector *)&motion->position, heading, angle, range) ||
            fly_is_player_close((const Object_29ab40 *)actor)) {
            enemy_set_action(actor, 8);
            player_get_position((void *)&actor->target_position);
        }
    }
    fly_update_height(actor, tuning);
    fly_update_collision((Object *)actor);
}

void fly_action_pursue_ground(Enemy *enemy, const Settings_295c20 *settings)
{
    extern void fly_update_height(Enemy *, const Settings_295c20 *);
    Behavior *behavior;
    Motion2 *actor;
    Vector player, delta, hit, from, to;
    float increment, turn, top_rate, heading, degrees, radians, attack_speed;

    actor = enemy->character;
    behavior = &enemy->behavior;
    top_rate = settings->max_rate * frame_get_seconds();
    turn = settings->turn * frame_get_seconds();
    increment = settings->acceleration * frame_get_seconds();

    increment *= frame_get_seconds();
    behavior->action_timer += frame_get_seconds();

    switch (enemy->action_step) {
    case 0:
        if (behavior->current_animation != 0x1428)
            fly_play_animation((char *)enemy, 0x1428, 1);
        enemy_set_state(enemy, 0);
        enemy_clear_flags(actor, 0x4000);
        behavior->action_timer = 0.0f;
        fly_stop_loop_sound((Controller2 *)enemy);
        fly_start_loop_sound_ground((S *)enemy);
        ++enemy->action_step;
        break;
    case 1:
        actor->speed += increment;
        if (!(actor->speed <= top_rate))
            actor->speed = top_rate;
        if (enemy_can_see_player_past_open_walls(actor, &actor->position, actor->heading,
                         settings->angle, settings->speed * behavior->size_ratio)) {
            player_get_position(&player);
            sh3_vec_direction(&actor->position, &player, &delta);
            enemy_turn_toward_angle(&heading, actor->heading, math_vector_heading(&delta), turn);
            actor->heading = heading;
            ++enemy->action_step;
        } else {
            sh3_copy_quad(&from, &actor->position);
            from.v[1] -= 150.0f;
            sh3_copy_quad(&to, &enemy->target_position);
            to.v[1] -= 150.0f;
            if (enemy_find_detour_eight_way(&hit, actor, &from, &to, settings->probe_range)) {
                sh3_vec_direction(&actor->position, &hit, &delta);
                enemy_turn_toward_angle(&heading, actor->heading, math_vector_heading(&delta), turn);
                actor->heading = heading;
            }
            if (sh3_distance3(actor->position.v, enemy->target_position.v) <= 500.0f)
                enemy_set_action(enemy, 4);
        }
        break;
    case 2:
        actor->speed += increment;
        if (!(actor->speed <= top_rate))
            actor->speed = top_rate;
        sh3_copy_quad(&from, &actor->position);
        from.v[1] -= 150.0f;
        player_get_position(&player);
        sh3_copy_quad(&to, &player);
        to.v[1] -= 150.0f;
        if (enemy_find_detour_eight_way(&hit, actor, &from, &to, settings->probe_range)) {
            sh3_vec_direction(&actor->position, &hit, &delta);
            enemy_turn_toward_angle(&heading, actor->heading, math_vector_heading(&delta), turn);
            actor->heading = heading;
        }
        break;
    }
    fly_update_animation_speed((int)actor, (int)settings);
    actor->move_angle = actor->heading;
    fly_apply_velocity((char *)enemy);
    if (!enemy_test_shared_flags(0x96) && !enemy_test_shared_flags(8) &&
        (degrees = settings->attack_angle, radians = 0.017453292f,
         attack_speed = settings->attack_range * behavior->size_ratio,
         enemy_can_see_player_unobstructed(actor, &actor->position, actor->heading,
                     radians * degrees,
                     attack_speed))) {
        if (!(math_random_float() <= 0.3f))
            enemy_set_action(enemy, 14);
        else
            enemy_set_action(enemy, 15);
    }
    if (!(behavior->action_timer <= settings->time_limit)) {
        if (enemy_can_see_player_past_open_walls(actor, &hit, actor->heading, settings->angle, settings->speed))
            enemy_set_action(enemy, 0x22);
        else
            enemy_set_action(enemy, 4);
    }
    fly_update_height(enemy, settings);
    fly_update_collision((Object *)enemy);
}

void fly_action_pursue_air(Enemy *enemy, const Settings_2960a0 *settings)
{
    extern void fly_update_height(Enemy *, const Settings_2960a0 *);
    Behavior *behavior;
    Motion2 *actor;
    Vector player, delta, second_hit, from, to, first_hit, attack;
    float increment, turn, top_rate, heading, difference, degrees, radians;

    actor = enemy->character;
    behavior = &enemy->behavior;
    top_rate = settings->max_rate * frame_get_seconds();
    turn = settings->turn * frame_get_seconds();
    increment = settings->acceleration * frame_get_seconds();
    increment *= frame_get_seconds();
    behavior->action_timer += frame_get_seconds();

    switch (enemy->action_step) {
    case 0:
        if (behavior->current_animation != 0x1442)
            fly_play_animation((char *)enemy, 0x1442, 1);
        enemy_set_state(enemy, 6);
        enemy_set_flags(actor, 0x4000);
        behavior->action_timer = 0.0f;
        fly_stop_loop_sound((Controller2 *)enemy);
        fly_start_loop_sound_air((S *)enemy);
        ++enemy->action_step;
        break;
    case 1:
        actor->speed += increment;
        if (!(actor->speed <= top_rate))
            actor->speed = top_rate;
        sceVu0CopyVector(&first_hit, &actor->position);
        first_hit.v[1] -= settings->probe_drop;
        if (enemy_can_see_player_past_open_walls(actor, &first_hit, actor->heading, settings->angle, settings->speed)) {
            player_get_position(&player);
            sh3_vec_direction(&actor->position, &player, &delta);
            enemy_turn_toward_angle(&heading, actor->heading, math_vector_heading(&delta), turn);
            actor->heading = heading;
            ++enemy->action_step;
        } else {
            sh3_copy_quad(&from, &actor->position);
            from.v[1] -= 150.0f;
            sh3_copy_quad(&to, &enemy->target_position);
            to.v[1] -= 150.0f;
            if (enemy_find_detour_eight_way_fly(&first_hit, actor, &from, &to, settings->probe_range)) {
                sh3_vec_direction(&actor->position, &first_hit, &delta);
                enemy_turn_toward_angle(&heading, actor->heading, math_vector_heading(&delta), turn);
                actor->heading = heading;
            }
            if (sh3_distance3(actor->position.v, enemy->target_position.v) <= 500.0f)
                enemy_set_action(enemy, 5);
        }
        break;
    case 2:
        actor->speed += increment;
        if (!(actor->speed <= top_rate))
            actor->speed = top_rate;
        sh3_copy_quad(&from, &actor->position);
        from.v[1] -= 150.0f;
        player_get_position(&player);
        sh3_copy_quad(&to, &player);
        to.v[1] -= 150.0f;
        if (enemy_find_detour_eight_way_fly(&second_hit, actor, &from, &to, settings->probe_range)) {
            sh3_vec_direction(&actor->position, &second_hit, &delta);
            enemy_turn_toward_angle(&heading, actor->heading, math_vector_heading(&delta), turn);
            actor->heading = heading;
        }
        break;
    }
    battle_clear_hit(actor);
    switch (settings->variant) {
    case 0:
        battle_queue_attack(actor, 0, 0x82, 0);
        battle_queue_attack(actor, 0, 0x83, 1);
        break;
    case 1:
    default:
        battle_queue_attack(actor, 0, 0x88, 0);
        battle_queue_attack(actor, 0, 0x89, 1);
        break;
    }
    fly_update_animation_speed((int)actor, (int)settings);
    actor->move_angle = actor->heading;
    fly_apply_velocity((char *)enemy);

    if (!enemy_test_shared_flags(0x96) && !enemy_test_shared_flags(8)) {
        sceVu0CopyVector(&attack, &actor->position);
        attack.v[1] -= settings->probe_drop;
        if ((degrees = settings->attack_angle, radians = 0.017453292f,
             enemy_can_see_player_unobstructed(actor, &attack, actor->heading,
                         radians * degrees,
                         settings->attack_range * behavior->size_ratio))) {
            player_get_position(&player);
            difference = actor->position.v[1] - player.v[1];
            if (!(0.9f * settings->probe_drop < difference) &&
                !(difference < 1.1f * settings->probe_drop))
                enemy_set_action(enemy, 13);
        }
    }
    if (!(behavior->action_timer <= settings->time_limit)) {
        if (!enemy_can_see_player_past_open_walls(actor, &second_hit, actor->heading,
                          settings->fallback_angle, settings->fallback_speed))
            enemy_set_action(enemy, 5);
    }
    fly_follow_player_height((Obj_293be0 *)enemy);
    fly_update_height(enemy, settings);
    fly_update_collision((Object *)enemy);
}

void fly_action_take_off(Controller2 *a0, Arg *a1) {
    extern unsigned int character_get_animation_frame(Ent *);
    extern void fly_update_height(Controller2 *, Arg *);
    Ent *ent = a0->character;
    float dec = 1000.0f * frame_get_seconds() * frame_get_seconds();
    switch (a0->action_step) {
    case 0:
        fly_play_animation((char *)a0, 0x142a, 1);
        enemy_set_state(a0, 6);
        sceVu0CopyVector(&a0->action_start_position, &ent->position);
        a0->action_step++;
        break;
    case 1:
        if ((unsigned short)character_get_animation_frame(ent) >= a1->fc8) {
            a0->action_step++;
        }
        break;
    case 2:
        ent->speed -= dec;
        if (ent->speed < 0.0f) {
            ent->speed = 0.0f;
        }
        ent->position.y += a1->fac;
        if (ent->position.y - a0->action_start_position.y < a1->fb0) {
            ent->position.y = a0->action_start_position.y + a1->fb0;
        }
        if (character_is_animation_finished(ent)) {
            a0->action_step++;
        }
        break;
    case 3:
        ent->speed -= dec;
        if (ent->speed < 0.0f) {
            ent->speed = 0.0f;
        }
        ent->position.y += a1->fac;
        if (ent->position.y - a0->action_start_position.y < a1->fb0) {
            ent->position.y = a0->action_start_position.y + a1->fb0;
            enemy_set_action(a0, 5);
            enemy_set_flags(ent, 0x4000);
            fly_stop_loop_sound(a0);
            fly_start_loop_sound_air((S *)a0);
        }
        break;
    }
    fly_update_height(a0, a1);
    fly_update_collision((Object *)a0);
}

void fly_action_land(S *s, Params_2967d0 *p)
{
    extern int fly_can_land(S *, Params_2967d0 *);
    extern int fly_has_landing_room(S *, Params_2967d0 *);
    extern void fly_update_height(S *,Params_2967d0 *);
    Character *a = s->character;
    float drop = 1000.0f * frame_get_seconds() * frame_get_seconds();
    Vector point;
    switch (s->action_step) {
    case 0:
        if (fly_can_land(s,p) && fly_has_landing_room(s,p)) {
            fly_play_animation((char *)s,0x142b,1);
            enemy_set_state(s, 6);
            sceVu0CopyVector(s->action_start_position,a->position.v);
            s->action_step++;
        } else {
            enemy_set_action(s,5);
            break;
        }
    case 1:
        if ((a->speed -= drop) < 0.0f) a->speed = 0.0f;
        a->position.v[1] += p->rise;
        fly_get_ground_point((Actor2 *)s,&point);
        if (a->position.v[1] > point.v[1]) a->position.v[1] = point.v[1];
        if (character_is_animation_finished(a)) ++s->action_step;
        break;
    case 2:
        if ((a->speed -= drop) < 0.0f) a->speed = 0.0f;
        a->position.v[1] += p->rise;
        fly_get_ground_point((Actor2 *)s,&point);
        if (a->position.v[1] > point.v[1]) {
            a->position.v[1] = point.v[1];
            enemy_set_action(s,4);
            enemy_set_state(s, 0);
            enemy_clear_flags(a, 0x4000);
            fly_stop_loop_sound((Controller2 *)s);
            fly_start_loop_sound_ground(s);
        }
        break;
    }
    fly_update_height(s,p);
    fly_update_collision((Object *)s);
}

void fly_action_charge_near(Actor_2969e0 *actor, const Config_2969e0 *config)
{
    extern float math_vector_heading(const Vector *);
    extern void fly_update_height(Actor_2969e0 *, const Config_2969e0 *);
    Vector delta, hit, point;
    State_2969e0 *state;
    Motion2 *motion;
    float acceleration, limit;

    point = fly_charge_near_initial_lookahead;
    motion = actor->character;
    state = &actor->state;
    limit = config->limit * frame_get_seconds();
    state->action_timer += frame_get_seconds();

    switch (actor->action_step) {
    case 0:
        fly_play_animation((char *)actor, 0x1442, 1);
        enemy_set_state(actor, 6);
        player_get_position(&actor->target_position);
        sceVu0CopyVector(&actor->action_start_position, &motion->position);
        sh3_vec_direction(&motion->position, &actor->target_position, &delta);
        sh3_vec_add(&actor->target_position, &delta, &actor->target_position);
        motion->heading = math_vector_heading(&delta);
        character_set_animation_speed(motion, 0x1000);
        fly_stop_loop_sound((Controller2 *)actor);
        fly_start_loop_sound_air((S *)actor);
        state->action_timer = 0.0f;
        ++actor->action_step;
        break;
    case 1: {
        float increment;
        acceleration = config->acceleration * frame_get_seconds();
        increment = acceleration * frame_get_seconds();
        increment += 4.0f;
        motion->speed += increment;
        if (!(motion->speed <= limit))
            motion->speed = limit;

        point.v[0] += motion->speed * sinf(motion->move_angle);
        point.v[2] += motion->speed * cosf(motion->move_angle);
        sceVu0AddVector(&point, &point, &motion->position);
        if (enemy_find_detour_by_angle(&hit, motion, &motion->position, &point, 0.34906584f, 0.08726646f,
                       sh3_distance3(motion->position.v, point.v))) {
            float moved, initial;
            motion->move_angle = motion->heading;
            fly_apply_velocity((char *)actor);
            moved = sh3_distance3(motion->position.v, actor->action_start_position.v);
            initial = sh3_distance3(actor->target_position.v, actor->action_start_position.v);
            if (!(moved <= 2.0f * initial)) {
                player_get_position(&actor->target_position);
                enemy_set_action(actor, 8);
            } else if (!(state->action_timer <= 7.0f)) {
                player_get_position(&actor->target_position);
                enemy_set_action(actor, 8);
            }
        } else {
            player_get_position(&actor->target_position);
            enemy_set_action(actor, 8);
        }
        break;
    }
    }

    battle_clear_hit(motion);
    switch (config->variant) {
    case 0:
        battle_queue_attack(motion, 0, 0x82, 0);
        battle_queue_attack(motion, 0, 0x83, 1);
        break;
    case 1:
    default:
        battle_queue_attack(motion, 0, 0x88, 0);
        battle_queue_attack(motion, 0, 0x89, 1);
        break;
    }
    fly_update_height(actor, config);
    fly_update_collision((Object *)actor);
}

void fly_action_attack_air(Obj_297520 *a0, Arg_297520 *a1) {
    extern void fly_update_height(Obj_297520 *, Arg_297520 *);
    Sub_297520 *s = &a0->s;
    Motion2 *ent = a0->character;
    float dec = 1000.0f * frame_get_seconds() * frame_get_seconds();
    switch (a0->action_step) {
    case 0:
        fly_play_animation((char *)a0, 0x142c, 1);
        enemy_set_state(a0, 6);
        battle_clear_hit(ent);
        s->f20 = 0;
        character_set_animation_speed(ent, a1->fe0);
        a0->action_step++;
        break;
    case 1:
        ent->speed -= dec;
        if (ent->speed < 0.0f) {
            ent->speed = 0.0f;
        }
        if (character_is_animation_finished(ent)) {
            enemy_set_action(a0, 8);
            player_get_position(&a0->target_position);
            ent->speed = 0.0f;
        }
        break;
    }
    battle_attack_clear(ent, 0);
    switch (a1->f30) {
    case 0:
        battle_queue_attack(ent, 0, 0x84, 0);
        battle_queue_attack(ent, 0, 0x85, 1);
        break;
    case 1:
    default:
        battle_queue_attack(ent, 0, 0x8a, 0);
        battle_queue_attack(ent, 0, 0x8b, 1);
        break;
    }
    fly_update_height(a0, a1);
    fly_update_collision((Object *)a0);
}

void fly_action_attack_ground_1(Entity_2976c0 *p,Config_2976c0 *config)
{
    extern void fly_update_height(Entity_2976c0 *,Config_2976c0 *);
    float *a=p->character;
    Step *s=&p->step;
    float speed=1000.0f*frame_get_seconds();
    float change=speed*frame_get_seconds();
    switch(p->action_step){
    case 0:
        fly_play_animation((char *)p,0x142d,1);
        enemy_set_state(p, 0);
        battle_clear_hit(a);
        character_set_animation_speed(a,config->action);
        s->counter=0;
        ++p->action_step;
        break;
    case 1:
        a[0x104/4] -= change;
        if (a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if (character_is_animation_finished(a)) {
            enemy_set_action(p,7);
            player_get_position(p->target_position);
        }
        break;
    }
    battle_attack_clear(a,0);
    switch(config->mode){
    case 0: battle_queue_attack(a, 0, 0x86, 0); break;
    case 1:
    default: battle_queue_attack(a, 0, 0x8c, 0); break;
    }
    fly_update_height(p,config);
    fly_update_collision((Object *)p);
}

void fly_action_attack_ground_2(Entity_2976c0 *p,Config_297830 *config)
{
    extern void fly_update_height(Entity_2976c0 *,Config_297830 *);
    float *a=p->character;
    Step *s=&p->step;
    float speed=1000.0f*frame_get_seconds();
    float change=speed*frame_get_seconds();
    switch(p->action_step){
    case 0:
        fly_play_animation((char *)p,0x142e,1);
        enemy_set_state(p, 0);
        battle_clear_hit(a);
        character_set_animation_speed(a,config->action);
        s->counter=0;
        ++p->action_step;
        break;
    case 1:
        a[0x104/4] -= change;
        if (a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if (character_is_animation_finished(a)) {
            enemy_set_action(p,7);
            player_get_position(p->target_position);
        }
        break;
    }
    battle_attack_clear(a,0);
    switch(config->mode){
    case 0: battle_queue_attack(a, 0, 0x87, 0); break;
    case 1:
    default: battle_queue_attack(a, 0, 0x8d, 0); break;
    }
    fly_update_height(p,config);
    fly_update_collision((Object *)p);
}

void fly_action_flinch_air(Obj2 *a0, Arg_2979a0 *a1) {
    extern unsigned int character_get_animation_frame(Motion2 *);
    extern void fly_update_height(Obj2 *, Arg_2979a0 *);
    Sub2 *s = &a0->s;
    Motion2 *ent = a0->character;
    float dec = 1000.0f * frame_get_seconds() * frame_get_seconds();
    switch (a0->action_step) {
    case 0:
        fly_play_animation((char *)a0, 0x142f, 1);
        enemy_set_state(a0, 7);
        character_set_animation_speed(ent, 0x1000);
        a0->action_step++;
    case 1:
        ent->speed -= dec;
        if (ent->speed < 0.0f) {
            ent->speed = 0.0f;
        }
        if ((unsigned short)character_get_animation_frame(ent) >= a1->f8c) {
            a0->action_step++;
        }
        break;
    case 2:
        ent->speed -= dec;
        if (ent->speed < 0.0f) {
            ent->speed = 0.0f;
        }
        if (character_is_animation_finished(ent)) {
            if (s->charges_after_flinch & 1) {
                enemy_set_action(a0, 0xb);
            } else {
                enemy_set_action(a0, 8);
            }
            s->charges_after_flinch &= ~1;
            enemy_set_state(a0, 6);
            s->flinch_speed_offset = 0;
        }
        break;
    }
    fly_update_height(a0, a1);
    fly_update_collision((Object *)a0);
}

void fly_action_flinch_air_alt(Obj2 *a0, Arg_2979a0 *a1) {
    extern unsigned int character_get_animation_frame(Motion2 *);
    extern void fly_update_height(Obj2 *, Arg_2979a0 *);
    Sub2 *s = &a0->s;
    Motion2 *ent = a0->character;
    float dec = 1000.0f * frame_get_seconds() * frame_get_seconds();
    switch (a0->action_step) {
    case 0:
        fly_play_animation((char *)a0, 0x1430, 1);
        enemy_set_state(a0, 7);
        a0->action_step++;
    case 1:
        ent->speed -= dec;
        if (ent->speed < 0.0f) {
            ent->speed = 0.0f;
        }
        if ((unsigned short)character_get_animation_frame(ent) >= a1->f8c) {
            a0->action_step++;
        }
        break;
    case 2:
        ent->speed -= dec;
        if (ent->speed < 0.0f) {
            ent->speed = 0.0f;
        }
        if (character_is_animation_finished(ent)) {
            if (s->charges_after_flinch & 1) {
                enemy_set_action(a0, 0xb);
            } else {
                enemy_set_action(a0, 8);
            }
            s->charges_after_flinch &= ~1;
            enemy_set_state(a0, 6);
            s->flinch_speed_offset = 0;
            fly_stop_loop_sound((Controller2 *)a0);
            fly_start_loop_sound_air((S *)a0);
        }
        break;
    }
    fly_update_height(a0, a1);
    fly_update_collision((Object *)a0);
}

void fly_action_flinch_air_rapid(Obj2 *a0, void *a1) {
    extern void fly_update_height(Obj2 *, void *);
    Sub2 *s = &a0->s;
    Motion2 *ent = a0->character;
    float dec = 1000.0f * frame_get_seconds() * frame_get_seconds();
    s->action_timer += frame_get_seconds();
    switch (a0->action_step) {
    case 0:
        fly_play_animation((char *)a0, 0x142f, 1);
        enemy_set_state(a0, 9);
        ent->speed -= dec;
        character_set_animation_speed(ent, 0xfa0);
        s->action_timer = 0.0f;
        a0->action_step++;
        break;
    case 1:
        ent->speed -= dec;
        if (ent->speed < 0.0f) {
            ent->speed = 0.0f;
        }
        if (s->action_timer > 0.1f) {
            enemy_set_state(a0, 6);
            a0->action_step++;
        }
        break;
    case 2:
        ent->speed -= dec;
        if (ent->speed < 0.0f) {
            ent->speed = 0.0f;
        }
        if (character_is_animation_finished(ent)) {
            if (s->charges_after_flinch & 1) {
                enemy_set_action(a0, 0xb);
            } else {
                enemy_set_action(a0, 8);
            }
            s->charges_after_flinch &= ~1;
            enemy_set_state(a0, 6);
            s->flinch_speed_offset = 0;
            fly_stop_loop_sound((Controller2 *)a0);
            fly_start_loop_sound_air((S *)a0);
        }
        break;
    }
    fly_update_height(a0, a1);
    fly_update_collision((Object *)a0);
}

void fly_action_flinch_front(Object2 *object, Input *input)
{
    extern void fly_update_height(Object2 *object, Input *input);
    State_297ec0 *state = &object->state;
    Motion2 *actor = object->character;
    float step = 1000.0f * frame_get_seconds();
    step *= frame_get_seconds();
    switch (object->action_step) {
    case 0:
        fly_play_animation((char *)object, 0x1431, 1);
        ++object->action_step;
        /* Fall through. */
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
        character_set_animation_speed(actor, state->flinch_speed_offset.angle);
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x1c);
            } else {
                if (!(state->knockdown_damage < input->threshold)) {
                    enemy_set_action(object, 0x1c);
                } else {
                    enemy_set_action(object, 7);
                    enemy_set_state(object, 0);
                    state->flinch_speed_offset.word = 0;
                }
            }
            fly_stop_loop_sound((Controller2 *)object);
            fly_start_loop_sound_ground((S *)object);
        }
        break;
    }
    fly_update_height(object, input);
    fly_update_collision((Object *)object);
}

void fly_action_flinch_front_strong(Object2 *object, Input *input)
{
    extern void fly_update_height(Object2 *object, Input *input);
    State_297ec0 *state = &object->state;
    Motion2 *actor = object->character;
    float step = 1000.0f * frame_get_seconds();
    step *= frame_get_seconds();
    switch (object->action_step) {
    case 0:
        fly_play_animation((char *)object, 0x1432, 1);
        ++object->action_step;
        /* Fall through. */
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
        character_set_animation_speed(actor, state->flinch_speed_offset.angle);
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x1c);
            } else {
                if (!(state->knockdown_damage < input->threshold)) {
                    enemy_set_action(object, 0x1c);
                } else {
                    enemy_set_action(object, 7);
                    enemy_set_state(object, 0);
                    state->flinch_speed_offset.word = 0;
                }
            }
            fly_stop_loop_sound((Controller2 *)object);
            fly_start_loop_sound_ground((S *)object);
        }
        break;
    }
    fly_update_height(object, input);
    fly_update_collision((Object *)object);
}

void fly_action_flinch_back(Object2 *object, Input *input)
{
    extern void fly_update_height(Object2 *object, Input *input);
    State_297ec0 *state = &object->state;
    Motion2 *actor = object->character;
    float step = 1000.0f * frame_get_seconds();
    step *= frame_get_seconds();
    switch (object->action_step) {
    case 0:
        fly_play_animation((char *)object, 0x1433, 1);
        ++object->action_step;
        /* Fall through. */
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
        character_set_animation_speed(actor, state->flinch_speed_offset.angle);
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x1c);
            } else {
                if (!(state->knockdown_damage < input->threshold)) {
                    enemy_set_action(object, 0x1c);
                } else {
                    enemy_set_action(object, 7);
                    enemy_set_state(object, 0);
                    state->flinch_speed_offset.word = 0;
                }
            }
            fly_stop_loop_sound((Controller2 *)object);
            fly_start_loop_sound_ground((S *)object);
        }
        break;
    }
    fly_update_height(object, input);
    fly_update_collision((Object *)object);
}

void fly_action_flinch_melee_1(Object2 *object, Input *input)
{
    extern void fly_update_height(Object2 *object, Input *input);
    State_297ec0 *state = &object->state;
    Motion2 *actor = object->character;
    float step = 1000.0f * frame_get_seconds();
    step *= frame_get_seconds();
    switch (object->action_step) {
    case 0:
        fly_play_animation((char *)object, 0x1434, 1);
        ++object->action_step;
        /* Fall through. */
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
        character_set_animation_speed(actor, state->flinch_speed_offset.angle);
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x1c);
            } else {
                if (!(state->knockdown_damage < input->threshold)) {
                    enemy_set_action(object, 0x1c);
                } else {
                    enemy_set_action(object, 7);
                    enemy_set_state(object, 0);
                    state->flinch_speed_offset.word = 0;
                }
            }
            fly_stop_loop_sound((Controller2 *)object);
            fly_start_loop_sound_ground((S *)object);
        }
        break;
    }
    fly_update_height(object, input);
    fly_update_collision((Object *)object);
}

void fly_action_flinch_melee_2(Object2 *object, Input *input)
{
    extern void fly_update_height(Object2 *object, Input *input);
    State_297ec0 *state = &object->state;
    Motion2 *actor = object->character;
    float step = 1000.0f * frame_get_seconds();
    step *= frame_get_seconds();
    switch (object->action_step) {
    case 0:
        fly_play_animation((char *)object, 0x1435, 1);
        ++object->action_step;
        /* Fall through. */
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
        character_set_animation_speed(actor, state->flinch_speed_offset.angle);
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x1c);
            } else {
                if (!(state->knockdown_damage < input->threshold)) {
                    enemy_set_action(object, 0x1c);
                } else {
                    enemy_set_action(object, 7);
                    enemy_set_state(object, 0);
                    state->flinch_speed_offset.word = 0;
                }
            }
            fly_stop_loop_sound((Controller2 *)object);
            fly_start_loop_sound_ground((S *)object);
        }
        break;
    }
    fly_update_height(object, input);
    fly_update_collision((Object *)object);
}

void fly_action_flinch_undirected(Object2 *object, Input *input)
{
    extern void fly_update_height(Object2 *object, Input *input);
    State_297ec0 *state = &object->state;
    Motion2 *actor = object->character;
    float step = 1000.0f * frame_get_seconds();
    step *= frame_get_seconds();
    switch (object->action_step) {
    case 0:
        fly_play_animation((char *)object, 0x1436, 1);
        ++object->action_step;
        /* Fall through. */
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
        character_set_animation_speed(actor, state->flinch_speed_offset.angle);
        if (character_is_animation_finished(actor)) {
            if (actor->health <= 0.0f) {
                enemy_set_action(object, 0x1c);
            } else {
                if (!(state->knockdown_damage < input->threshold)) {
                    enemy_set_action(object, 0x1c);
                } else {
                    enemy_set_action(object, 7);
                    enemy_set_state(object, 0);
                    state->flinch_speed_offset.word = 0;
                }
            }
            fly_stop_loop_sound((Controller2 *)object);
            fly_start_loop_sound_ground((S *)object);
        }
        break;
    }
    fly_update_height(object, input);
    fly_update_collision((Object *)object);
}

void fly_action_flinch_rapid_front(Actor_2989a0 *actor, float *target)
{
    extern void fly_update_height(Actor_2989a0 *, float *);
    Work_2989a0 *w = &actor->work;
    float *owner = actor->character;
    float decay = 1000.0f * frame_get_seconds() * frame_get_seconds();
    w->data[18] += frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        fly_play_animation((char *)actor, 0x1431, 0);
        enemy_set_state(actor, 5);
        w->data[18] = 0;
        ++actor->action_step;
        break;
    case 1:
        owner[65] -= decay;
        if (owner[65] < 0.0f) owner[65] = 0.0f;
        if (w->data[18] > 0.01f) {
            enemy_set_state(actor, 0);
            ++actor->action_step;
        }
        break;
    case 2:
        owner[65] -= decay;
        if (owner[65] < 0.0f) owner[65] = 0.0f;
        if (character_is_animation_finished(owner)) {
            if (owner[103] <= 0.0f) {
                enemy_set_action(actor, 28);
                enemy_set_state(actor, 3);
            } else {
                if (w->data[2] >= target[5]) {
                    enemy_set_action(actor, 28);
                    enemy_set_state(actor, 3);
                } else {
                    enemy_set_action(actor, 7);
                    enemy_set_state(actor, 0);
                    w->data[5] = 0;
                }
            }
            fly_stop_loop_sound((Controller2 *)actor);
            fly_start_loop_sound_ground((S *)actor);
        }
        break;
    }
    fly_update_height(actor, target);
    fly_update_collision((Object *)actor);
}

void fly_action_flinch_rapid_back(Actor_2989a0 *actor, float *target)
{
    extern void fly_update_height(Actor_2989a0 *, float *);
    Work_2989a0 *w = &actor->work;
    float *owner = actor->character;
    float decay = 1000.0f * frame_get_seconds() * frame_get_seconds();
    w->data[18] += frame_get_seconds();
    switch (actor->action_step) {
    case 0:
        fly_play_animation((char *)actor, 0x1433, 0);
        enemy_set_state(actor, 5);
        w->data[18] = 0;
        ++actor->action_step;
        break;
    case 1:
        owner[65] -= decay;
        if (owner[65] < 0.0f) owner[65] = 0.0f;
        if (w->data[18] > 0.01f) {
            enemy_set_state(actor, 0);
            ++actor->action_step;
        }
        break;
    case 2:
        owner[65] -= decay;
        if (owner[65] < 0.0f) owner[65] = 0.0f;
        if (character_is_animation_finished(owner)) {
            if (owner[103] <= 0.0f) {
                enemy_set_action(actor, 28);
                enemy_set_state(actor, 3);
            } else {
                if (w->data[2] >= target[5]) {
                    enemy_set_action(actor, 28);
                    enemy_set_state(actor, 3);
                } else {
                    enemy_set_action(actor, 7);
                    enemy_set_state(actor, 0);
                    w->data[5] = 0;
                }
            }
            fly_stop_loop_sound((Controller2 *)actor);
            fly_start_loop_sound_ground((S *)actor);
        }
        break;
    }
    fly_update_height(actor, target);
    fly_update_collision((Object *)actor);
}

void fly_action_twitch_dying(struct Obj298 *a0, void *a1) {
    extern void fly_update_height(struct Obj298 *, void *);
    void *sub = a0->character;
    frame_get_seconds();
    frame_get_seconds();
    switch (a0->action_step) {
    case 0:
        if (rand() % 2 != 0) {
            fly_play_animation((char *)a0, 0x1440, 1);
        } else {
            fly_play_animation((char *)a0, 0x1441, 1);
        }
        enemy_set_state(a0, 0x11);
        a0->action_step++;
        break;
    case 1:
        a0->dying_seconds -= frame_get_seconds();
        if (character_is_animation_finished(sub) != 0) {
            enemy_set_action(a0, 0x2c);
            a0->action_step++;
        }
        break;
    }
    fly_update_height(a0, a1);
    fly_update_collision((Object *)a0);
}

void fly_action_knockdown(Entity_298ee0 *p,char *ctx)
{
    extern void fly_update_height(Entity_298ee0 *,void *);
    float *a=p->character;
    char *extra=(char *)p+0x50;
    float amount=1000.0f*frame_get_seconds();
    amount*=frame_get_seconds();
    switch(p->action_step){
    case 0:
        fly_play_animation((char *)p,0x1437,1);
        enemy_set_state(p, 0x2);
        ++p->action_step;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        ++p->action_step;
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(character_is_animation_finished(a)){
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p,0x2c);
                enemy_set_state(p, 0x11);
            } else {
                *(float *)(extra+0x7c)=enemy_get_down_time(a,*(float *)(ctx+0x28));
                enemy_set_action(p,0x27);
            }
        }
        break;
    }
    fly_update_height(p,ctx);
    fly_update_collision((Object *)p);
}

void fly_action_knockdown_front(Entity_298ee0 *p,char *ctx)
{
    extern void fly_update_height(Entity_298ee0 *,void *);
    float *a=p->character;
    char *extra=(char *)p+0x50;
    float amount=1000.0f*frame_get_seconds();
    amount*=frame_get_seconds();
    switch(p->action_step){
    case 0:
        fly_play_animation((char *)p,0x1438,1);
        enemy_set_state(p, 0x2);
        ++p->action_step;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        ++p->action_step;
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(character_is_animation_finished(a)){
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p,0x2c);
                enemy_set_state(p, 0x11);
            } else {
                *(float *)(extra+0x7c)=enemy_get_down_time(a,*(float *)(ctx+0x28));
                enemy_set_action(p,0x27);
            }
        }
        break;
    }
    fly_update_height(p,ctx);
    fly_update_collision((Object *)p);
}

void fly_action_knockdown_back(Entity_298ee0 *p,char *ctx)
{
    extern void fly_update_height(Entity_298ee0 *,void *);
    float *a=p->character;
    char *extra=(char *)p+0x50;
    float amount=1000.0f*frame_get_seconds();
    amount*=frame_get_seconds();
    switch(p->action_step){
    case 0:
        fly_play_animation((char *)p,0x1439,1);
        enemy_set_state(p, 0x2);
        ++p->action_step;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        ++p->action_step;
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(character_is_animation_finished(a)){
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p,0x2c);
                enemy_set_state(p, 0x11);
            } else {
                *(float *)(extra+0x7c)=enemy_get_down_time(a,*(float *)(ctx+0x28));
                enemy_set_action(p,0x27);
            }
        }
        break;
    }
    fly_update_height(p,ctx);
    fly_update_collision((Object *)p);
}

void fly_action_knockdown_unused(Entity_298ee0 *p,char *ctx)
{
    extern void fly_update_height(Entity_298ee0 *,void *);
    float *a=p->character;
    char *extra=(char *)p+0x50;
    float amount=1000.0f*frame_get_seconds();
    amount*=frame_get_seconds();
    switch(p->action_step){
    case 0:
        fly_play_animation((char *)p,0x143a,1);
        enemy_set_state(p, 0x2);
        ++p->action_step;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        ++p->action_step;
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        if(character_is_animation_finished(a)){
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p,0x2c);
                enemy_set_state(p, 0x11);
            } else {
                *(float *)(extra+0x7c)=enemy_get_down_time(a,*(float *)(ctx+0x28));
                enemy_set_action(p,0x27);
            }
        }
        break;
    }
    fly_update_height(p,ctx);
    fly_update_collision((Object *)p);
}

static inline void apply_drift(float *height, Vector *delta, Actor2 *actor, float rise)
{
    *height += rise;
    sh3_vu_add4(&actor->character->position, &actor->character->position, delta);
    actor->character->ground_height = *height;
}
void fly_action_knockdown_air(Actor2 *actor, const Config_2994e0 *config)
{
    extern int fly_has_landing_room(Actor2 *, const Config_2994e0 *);
    extern void fly_update_height(Actor2 *, const Config_2994e0 *);
    Character *motion = actor->character;
    State_2994e0 *state = &actor->state;

    switch (actor->action_step) {
    case 0:
        if (fly_can_land(actor, config) && fly_has_landing_room(actor, config)) {
            fly_play_animation((char *)actor, 0x143b, 1);
            enemy_set_state(actor, 2);
            state->fall_speed = 0.0f;
            ++actor->action_step;
        } else {
            enemy_set_action(actor, 5);
            enemy_set_state(actor, 6);
        }
        break;
    case 1: {
        Vector delta;
        Contact hit;
        Vector below, above;
        state->fall_speed += fly_knockdown_fall_gravity_scale * (0.5f * (2450.0f * frame_get_seconds()));
        sh3_copy_quad(&delta, &actor->fall_direction);
        sh3_vu_scale4(&delta, &delta, 1000.0f * frame_get_seconds());
        apply_drift(&delta.v[1], &delta, actor, state->fall_speed);
        sh3_copy_quad(&below, &actor->character->position);
        sh3_copy_quad(&above, &actor->character->position);
        below.v[1] -= fly_knockdown_floor_probe_height;
        collision_ray_test(&hit, 0, &below, &above, 0x108);
        if (hit.kind == 1) {
            float *height = &hit.point.v[1];
            ++actor->action_step;
            actor->character->position.v[1] = *height;
            actor->character->ground_height = *height;
        }
        break;
    }
    case 2:
        if (character_is_animation_finished(motion)) {
            enemy_clear_flags(motion, 0x4000);
            if (motion->damage.health <= 0.0f) {
                enemy_set_action(actor, 0x2c);
                enemy_set_state(actor, 0x11);
            } else {
                state->down_seconds = enemy_get_down_time(motion, config->descent);
                enemy_set_action(actor, 0x26);
            }
        }
        break;
    }

    fly_update_height(actor, config);
    fly_update_collision((Object *)actor);
}

static inline void apply_motion(float *height, Vec4 *offset, Character *body, Obj_299770 *object, float descent)
{
    *height += descent;
    sceVu0AddVector(&(*(Vec4 *)&body->position), &(*(Vec4 *)&body->position), offset);
    object->character->ground_height = *height;
}
void fly_action_die_air(Obj_299770 *a0, Arg_299770 *a1) {
    extern void fly_update_height(Obj_299770 *, Arg_299770 *);
    Sub_299770 *s = &a0->s;
    Character *ent = a0->character;
    Vec4 v;
    switch (a0->action_step) {
    case 0:
        if (fly_can_land((Actor2 *)a0, a1)) {
            enemy_set_action(a0, 0x20);
        } else {
            fly_play_animation((char *)a0, 0x143b, 1);
            enemy_set_state(a0, 2);
            character_set_animation_speed(ent, fly_death_fall_animation_speed);
            a0->action_step++;
        }
        break;
    case 1: {
        s->fall_speed += fly_death_fall_gravity_scale * (0.5f * (2450.0f * frame_get_seconds()));
        sceVu0CopyVector(&v, &a0->fall_direction);
        sceVu0ScaleVector(&v, &v, 1000.0f * frame_get_seconds());
        apply_motion(&v.y, &v, ent, a0, s->fall_speed);
        if (!(sh3_distance3(&(*(Vec4 *)&ent->position).x, &a0->target_position.x) <= a1->fcc)) {
            a0->action_step++;
        }
        break;
    }
    case 2:
        enemy_set_action(a0, 0x2d);
        enemy_set_state(a0, 0x11);
        enemy_clear_flags(ent, 0x4000);
        break;
    }
    fly_update_height(a0, a1);
    fly_update_collision((Object *)a0);
}

void fly_action_down_fallen(Obj_299970 *a0, void *a1) {
    extern void fly_update_height(Obj_299970 *, void *);
    Sub_299970 *s = &a0->s;
    Motion2 *ent = a0->character;
    float min_spd = 75.0f * frame_get_seconds();
    float dec = 1000.0f * frame_get_seconds() * frame_get_seconds();
    switch (a0->action_step) {
    case 0:
        fly_play_animation((char *)a0, 0x143e, 1);
        enemy_set_state(a0, 10);
        enemy_set_flags(ent, 8);
        fly_stop_loop_sound((Controller2 *)a0);
        fly_start_loop_sound_down((S *)a0);
        a0->action_step++;
        break;
    case 1:
        ent->speed -= dec;
        if (ent->speed < min_spd) {
            ent->speed = min_spd;
        }
        ent->move_angle = fly_get_body_heading(ent);
        s->down_timer += frame_get_seconds();
        if (s->down_timer >= s->down_seconds) {
            fly_stop_loop_sound((Controller2 *)a0);
            fly_start_loop_sound_ground((S *)a0);
            enemy_set_action(a0, 0x24);
            enemy_set_state(a0, 0x10);
            s->down_timer = 0.0f;
            enemy_clear_flags(ent, 8);
        }
        break;
    }
    fly_update_height(a0, a1);
    fly_update_collision((Object *)a0);
}

void fly_action_down_knocked(Obj_299970 *a0, void *a1) {
    extern void fly_update_height(Obj_299970 *, void *);
    Sub_299970 *s = &a0->s;
    Motion2 *ent = a0->character;
    float min_spd = 75.0f * frame_get_seconds();
    float dec = 1000.0f * frame_get_seconds() * frame_get_seconds();
    switch (a0->action_step) {
    case 0:
        fly_play_animation((char *)a0, 0x143f, 1);
        enemy_set_state(a0, 0xd);
        fly_stop_loop_sound((Controller2 *)a0);
        fly_start_loop_sound_down((S *)a0);
        enemy_set_flags(ent, 8);
        a0->action_step++;
        break;
    case 1:
        ent->speed -= dec;
        if (ent->speed < min_spd) {
            ent->speed = min_spd;
        }
        ent->move_angle = fly_get_body_heading(ent);
        s->down_timer += frame_get_seconds();
        if (s->down_timer >= s->down_seconds) {
            fly_stop_loop_sound((Controller2 *)a0);
            fly_start_loop_sound_ground((S *)a0);
            enemy_set_action(a0, 0x25);
            enemy_set_state(a0, 0x10);
            s->down_timer = 0.0f;
            enemy_clear_flags(ent, 8);
        }
        break;
    }
    fly_update_height(a0, a1);
    fly_update_collision((Object *)a0);
}

float fly_get_body_heading(const Motion2 *object)
{
    Vector position;
    Vector delta;
    Matrix transform;
    Matrix part;
    int index;
    Joint *node;

    sceVu0CopyMatrix(&transform, &object->world_matrix);
    node = object->first_joint;
    for (index = 0; index < 10; ++index)
        node = node->next;
    sceVu0CopyMatrix(&part, &node->world);
    sh3_copy_quad(&position, &node->world.row[3]);
    part.row[3].v[3] = 1.0f;
    part.row[3].v[2] = 0.0f;
    part.row[3].v[1] = 0.0f;
    part.row[3].v[0] = 0.0f;
    sceVu0ApplyMatrix(&position, &transform, &position);
    sh3_vec_direction(&object->position, &position, &delta);
    return math_vector_heading(&delta);
}

void fly_action_get_up_fallen(Entity_299d40 *p,void *context)
{
    extern void fly_update_height(Entity_299d40 *,void *);
    Frame_299d40 *f=&p->frame;
    float *a=p->character;
    float amount=1000.0f*frame_get_seconds();
    amount*=frame_get_seconds();
    switch(p->action_step){
    case 0:
        fly_play_animation((char *)p,5180,1);
        enemy_set_state(p, 1);
        enemy_clear_flags(a, 0x4000);
        ++p->action_step;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,f->get_up_speed_offset.blend);
        ++p->action_step;
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,f->get_up_speed_offset.blend);
        if(character_is_animation_finished(a)){
            enemy_set_action(p,7);
            f->knockdown_damage=0.0f;
            f->flinch_speed_offset=0;
            f->get_up_speed_offset.state=0;
        }
        break;
    }
    fly_update_height(p,context);
    fly_update_collision((Object *)p);
}

void fly_action_get_up_knocked(Entity_299d40 *p,void *context)
{
    extern void fly_update_height(Entity_299d40 *,void *);
    Frame_299d40 *f=&p->frame;
    float *a=p->character;
    float amount=1000.0f*frame_get_seconds();
    amount*=frame_get_seconds();
    switch(p->action_step){
    case 0:
        fly_play_animation((char *)p,5181,1);
        enemy_set_state(p, 1);
        enemy_clear_flags(a, 0x4000);
        ++p->action_step;
    case 1:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,f->get_up_speed_offset.blend);
        ++p->action_step;
        break;
    case 2:
        a[0x104/4]-=amount;
        if(a[0x104/4]<0.0f) a[0x104/4]=0.0f;
        character_set_animation_speed(a,f->get_up_speed_offset.blend);
        if(character_is_animation_finished(a)){
            enemy_set_action(p,7);
            f->knockdown_damage=0.0f;
            f->flinch_speed_offset=0;
            f->get_up_speed_offset.state=0;
        }
        break;
    }
    fly_update_height(p,context);
    fly_update_collision((Object *)p);
}

void fly_action_down_hit_fallen(Object2 *a0, void *a1) {
    extern void fly_update_height(Object2 *, void *);
    Motion2 *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        fly_play_animation((char *)a0, 0x1440, 1);
        enemy_set_state(a0, 0xb);
        a0->action_step++;
    case 1:
        a0->action_step++;
        break;
    case 2:
        if (character_is_animation_finished(ent)) {
            if (ent->health <= 0.0f) {
                enemy_set_action(a0, 0x2c);
                enemy_set_state(a0, 0x11);
            } else {
                enemy_set_action(a0, 0x26);
            }
        }
        break;
    }
    fly_update_height(a0, a1);
    fly_update_collision((Object *)a0);
}

void fly_action_down_rapid_hit_fallen(Entity_299d40 *p,void *context)
{
    extern void fly_update_height(Entity_299d40 *,void *);
    Frame_299d40 *f=&p->frame;
    float *a=p->character;
    f->action_timer+=frame_get_seconds();
    switch(p->action_step){
    case 0:
        fly_play_animation((char *)p,5184,0);
        enemy_set_state(p, 12);
        f->action_timer=0.0f;
        ++p->action_step;
        break;
    case 1:
        if(!(f->action_timer<=0.05f)){
            enemy_set_state(p, 10);
            ++p->action_step;
        }
        break;
    case 2:
        if(character_is_animation_finished(a)){
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p,44);
                enemy_set_state(p, 17);
            } else enemy_set_action(p,38);
        }
        break;
    }
    fly_update_height(p,context);
    fly_update_collision((Object *)p);
}

void fly_action_down_hit_knocked(Object2 *a0, void *a1) {
    extern void fly_update_height(Object2 *, void *);
    Motion2 *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        fly_play_animation((char *)a0, 0x1441, 1);
        enemy_set_state(a0, 0xe);
        a0->action_step++;
        break;
    case 1:
        if (character_is_animation_finished(ent)) {
            if (ent->health <= 0.0f) {
                enemy_set_action(a0, 0x2c);
                enemy_set_state(a0, 0x11);
            } else {
                enemy_set_action(a0, 0x27);
            }
        }
        break;
    }
    fly_update_height(a0, a1);
    fly_update_collision((Object *)a0);
}

void fly_action_down_rapid_hit_knocked(Entity_299d40 *p,void *context)
{
    extern void fly_update_height(Entity_299d40 *,void *);
    Frame_299d40 *f=&p->frame;
    float *a=p->character;
    f->action_timer+=frame_get_seconds();
    switch(p->action_step){
    case 0:
        fly_play_animation((char *)p,5185,0);
        enemy_set_state(p, 15);
        f->action_timer=0.0f;
        ++p->action_step;
        break;
    case 1:
        if(!(f->action_timer<=0.05f)){
            enemy_set_state(p, 13);
            ++p->action_step;
        }
        break;
    case 2:
        if(character_is_animation_finished(a)){
            if(a[0x19c/4]<=0.0f){
                enemy_set_action(p,44);
                enemy_set_state(p, 17);
            } else enemy_set_action(p,39);
        }
        break;
    }
    fly_update_height(p,context);
    fly_update_collision((Object *)p);
}

/* SH3_RODATA 0x003c6560 */
void fly_action_die(Obj_29a480 *a0, void *a1) {
    extern void fly_update_height(Obj_29a480 *, void *);
    Sub_29a480 *s = &a0->s;
    void *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        switch (s->current_animation) {
        case 5177: case 5179: case 5182:
            fly_play_animation((char *)a0, 0x1440, 1);
            break;
        case 5175: case 5176: case 5178: case 5180: case 5181: case 5183:
        default:
            fly_play_animation((char *)a0, 0x1441, 1);
            break;
        case 5184: case 5185:
            break;
        }
        enemy_set_state(a0, 0x11);
        enemy_set_flags(ent, 8);
        enemy_set_flags(ent, 4);
        *(int *)((char *)ent + 0x104) = 0;
        *(int *)((char *)ent + 0x110) = 0;
        effect_request_blood_pool((char *)ent + 0x20, ent, 0);
        game_data_count_enemy_kill(0x205, s->f68);
        a0->action_step++;
    case 1:
        a0->dying_seconds -= frame_get_seconds();
        if (a0->dying_seconds <= 0.0f) {
            enemy_clear_flags(ent, 8);
            enemy_clear_flags(ent, 4);
            enemy_clear_flags(ent, 0x4000);
            enemy_set_flags(ent, 2);
            enemy_set_state(a0, 0x12);
            a0->action_step++;
        }
        fly_update_height(a0, a1);
        fly_update_collision((Object *)a0);
        break;
    case 2:
    default:
        fly_stop_loop_sound((Controller2 *)a0);
        break;
    }
}

/* SH3_RODATA 0x003c6590 */
void fly_action_die_no_blood(Obj_29a480 *a0) {
    Sub_29a480 *s = &a0->s;
    void *ent = a0->character;
    switch (a0->action_step) {
    case 0:
        switch (s->current_animation) {
        case 5177: case 5179: case 5182:
            fly_play_animation((char *)a0, 0x1440, 1);
            break;
        case 5175: case 5176: case 5178: case 5180: case 5181: case 5183:
        default:
            fly_play_animation((char *)a0, 0x1441, 1);
            break;
        case 5184: case 5185:
            break;
        }
        enemy_set_state(a0, 0x11);
        enemy_set_flags(ent, 8);
        enemy_set_flags(ent, 4);
        *(int *)((char *)ent + 0x104) = 0;
        *(int *)((char *)ent + 0x110) = 0;
        game_data_count_enemy_kill(0x205, s->f68);
        a0->action_step++;
    case 1:
        a0->dying_seconds -= frame_get_seconds();
        if (a0->dying_seconds <= 0.0f) {
            enemy_clear_flags(ent, 8);
            enemy_clear_flags(ent, 4);
            enemy_clear_flags(ent, 0x4000);
            enemy_set_flags(ent, 2);
            enemy_set_state(a0, 0x12);
            a0->action_step++;
        }
        break;
    case 2:
    default:
        fly_stop_loop_sound((Controller2 *)a0);
        break;
    }
}

static inline void apply_motion_29a7a0(float *vertical, Vector *delta, Actor_29a7a0 *actor, float rise)
{
    *vertical = rise;
    sh3_vu_add4(&actor->character->position, &actor->character->position, delta);
    actor->character->ground_height = *vertical;
}
void fly_action_fall(Actor_29a7a0 *actor)
{
    State_29a7a0 *state = &actor->state;

    switch (actor->action_step) {
    case 0: {
        Vector delta;
        Contact hit;
        Vector below;
        Vector above;
        float rate;

        state->fall_speed += (4900.0f * frame_get_seconds()) / 2.0f;
        sh3_copy_quad(&delta, &actor->fall_direction);
        rate = 1000.0f;
        sh3_vu_scale4(&delta, &delta, rate * frame_get_seconds());
        apply_motion_29a7a0(&delta.v[1], &delta, actor, state->fall_speed);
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
        fly_play_animation((char *)actor, 0x143d, 1);
        character_set_animation_speed(actor->character, state->get_up_speed_offset.part.track);
        ++actor->action_step;
        break;
    case 3:
        character_set_animation_speed(actor->character, state->get_up_speed_offset.part.track);
        if (character_is_animation_finished(actor->character)) {
            enemy_set_action(actor, 7);
            enemy_set_state(actor, 0);
            state->get_up_speed_offset.word = 0;
        }
        break;
    }
}

void fly_action_none_9(void) {}

void fly_action_none_10(void) {}

void fly_apply_velocity(char *p)
{
    float *a=*(float **)(p+4);
    float s=sinf(a[0x110/4]);
    a[8]+=a[0x104/4]*s;
    s=cosf(a[0x110/4]);
    a[10]+=a[0x104/4]*s;
}

void fly_play_animation(char *p,int id,int repeat)
{
    void *result;
    Entry *entry=&enemy_animation_table[id-5000];
    char *state=p+80;
    result=character_get_animation_data(*(void **)(p+4));
    character_start_animation(*(void **)(p+4),0,repeat?4:2,entry,result);
    *(int *)(state+16)=id;
}

void fly_update_animation_speed(int arg0,int arg1)
{
    int iVar1;
    float fVar2;

    fVar2 = (float)frame_get_seconds();
    iVar1 = (int)(*(float *)(arg1 + 4) *
                              (*(float *)((int)arg0 + 0x104) / (*(float *)(arg1 + 8) * fVar2))) + -0x400;
    if (iVar1 < -0x3ff) {
        iVar1 = -0x3ff;
    }
    character_set_animation_speed((void *)arg0,(short)iVar1);
}

int fly_debug_is_pad_on(int arg0)
{
    return pad_is_button_on(1, 0, arg0);
}

int fly_is_player_close(const Object_29ab40 *object)
{
    Vector delta;

    player_get_position(&delta);
    sh3_vu_sub4(&delta, &object->character->position, &delta);
    sh3_geo_square4(&delta, &delta);
    if (sqrtf(delta.v[0] + delta.v[2]) < object->horizontalRange) {
        if (delta.v[1] < 1000000.0f)
            return 1;
    }
    return 0;
}

/* SH3_RODATA 0x003c65c0 */
void fly_restore_dead(Obj_29abf0 *a0) {
    Sub_29abf0 *s = a0->character;
    if (s->health <= 0.0f) {
        switch (s->pose_variant) {
        case 0x1431: case 0x1432: case 0x1433: case 0x1434: case 0x1435: case 0x1436:
        case 0x1437: case 0x1438: case 0x1439: case 0x143a: case 0x143b: case 0x143c:
        case 0x143d: case 0x143e: case 0x143f: case 0x1440: case 0x1441:
            break;
        }
        enemy_set_action(a0, 0x2c);
        a0->action_step = 2;
    }
}
