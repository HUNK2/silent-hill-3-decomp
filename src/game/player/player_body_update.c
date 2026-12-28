/* player/player_body_update: 0x00135140 to 0x001385e0. The grouping is likely. */

#include "character.h"
#include "hit.h"
#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-length-v1.h"
#include "ps2-helpers/ee-position-v1.h"
#include "ps2-helpers/ee-product-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-spatial-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "ps2-helpers/vu-relative-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/player/player_body_update.h"
#include "game/collision/collision_map.h"
#include "game/combat/battle_interface.h"
#include "game/combat/difficulty_scale.h"
#include "game/event/event_main.h"
#include "game/inventory/inventory.h"
#include "game/main/frame_time.h"
#include "game/main/result_statistics.h"
#include "game/map/room_lookup.h"
#include "game/player/player_access.h"
#include "game/player/player_action_requests.h"
#include "game/player/player_animation.h"
#include "game/player/player_value_helpers.h"

typedef struct Surface Surface;

typedef struct Object Object;

/* Inferred paired limb correction. Each half has five joint vectors. */

/* Ground check of an actor: settles small height differences and starts a
   ledge drop for larger ones. Names inferred from use. */

struct Surface {
    char pad00[8];
    int flags;
};
typedef struct {
    Character *character;
    int frame_step;
    float frame_seconds;
    int early[35];
    int lower_action;
    int middle[121];
    struct {
        int active;
        float values[4],height,rest[3],normal,other[2];
        Surface *surface;
        int extra[3];
    } foot[2];
    char unknown[279];
    signed char lower_ground_foot;
    int other,is_slowed_by_armor;
    int tail[4];
    Vec4 joint[10];
} Player;

typedef struct { Vector stage[19]; } FramingTable;
typedef struct {
    char reserved00[0x10];
    Vector target;
    float pitch, reserved24, roll, extent;
} Framing;
typedef struct {
    char reserved00[0x20];
    Vector position;
    char reserved30[0x190];
    unsigned status_flags;
} Actor;
typedef struct {
    Vector reserved;
    Vector nearPoint;
    Vector farPoint;
} Sample;
typedef struct {
    unsigned char reserved[0x34];
    float heading;
} Actor_1367c0;

struct Object {
    unsigned char reserved00[32];
    Vector position;
    float reserved30;
    float yaw;
    unsigned char reserved38[152];
    Vector previous_position;
    unsigned char reservedE0[44];
    unsigned int falling;
    unsigned char reserved110[16];
    Vector ground_normal;
    float ground_height;
};

typedef struct {
    unsigned char reserved[11];
    unsigned char parameter;
} SlotState;
typedef struct {
    unsigned char reserved00[8];
    unsigned flags;
} Ground;
typedef struct {
    char pad00[0x20];
    Vector position;
    char pad30[0x60];
    Vector body_center;
} Object_1375b0;

typedef struct Player_137bf0 {
    char pad0[0x110];
    float move_angle;
    char pad1[0xac];
    int status_flags;
} Player_137bf0;

extern void player_get_joint_matrix(Matrix *, unsigned);
extern void player_get_joint_local_matrix(Matrix *, unsigned);
extern void player_update_head_turn(void*);
extern void player_update_aim_pitch(Character *);
extern void player_update_upper_body_turn(void*);
static int math_get_line_side_xz(const volatile float *origin, const volatile float *edge, const volatile float *point);
extern void player_get_collision_shapes(Framing *primary, Framing *secondary, float *xOffset, float *zOffset);
extern void player_smooth_collision_shapes(const Sample *left, const Sample *right, const float *sideTarget, const float *forwardTarget);
extern void player_probe_ground(const Object *object);
extern void player_probe_foot_ground(Object *actor);
extern void player_update_ground(Object *actor);
extern void player_add_collision_body(Object_1375b0 *object);
extern int option_get_control_type(void);
extern int game_data_is_fall_enabled(void);
extern float math_wrap_angle(float);
extern float math_atan2_xy(float,float);
extern float math_sin(float);
extern float math_cos(float);
extern int memory_clear(int, int);
extern int collision_add_body(Vector *, Vector *, Object_1375b0 *, void (*)(void), int);
extern int collision_find_floor_edge(Vector *, Vector *, const Vector *, Vector *, Vector *, Vector *);
extern void collision_ray_test(void *, const void *, const void *, const void *, int);
extern void character_build_transform(Character *, const Vector *, const Vector *);
extern void character_set_airborne(Object *, int);
extern void character_set_animation_speed(Character *, int);
extern short character_get_slot_animation_frame(Actor *, int);
extern unsigned short *character_get_slot_animation_entry(Character *,int);
extern SlotState *character_get_slot_previous_animation(Character *, int);
extern int battle_collect_targets(void *);
extern void *battle_select_target(void *);
extern void *battle_select_next_target(void *, int);
extern void battle_get_look_targets(void *, void *, void *);
extern void *battle_find_downed_enemy(void *, void *);
extern const FramingTable player_weapon_collision_shape_table;
extern int player_frame_step;
extern float player_frame_seconds;
extern float player_wall_approach_dot;
extern float player_low_wall_distance;
extern unsigned char player_room_class;
extern unsigned char player_room_class;
extern int player_upper_action_alt;
extern int player_previous_lower_action;
extern char player_event_action_has_finished;
extern int player_room_number;
extern int player_room_number;
extern Hit player_center_wall_hit;
extern int player_right_wall_hit;
extern int player_left_wall_hit;
extern Hit player_low_wall_hit;
extern Vector player_low_wall_hit_position;
extern Vector player_low_wall_hit_normal;
extern char player_ground_hit[];
extern Vector player_ground_hit_position;
extern float player_probed_ground_height;
extern Ground *player_probed_ground_surface;
extern Vector player_push_cylinder[];
extern int player_push_cylinder_priority;
extern Vector player_push_cylinder_position;
extern Vector player_push_cylinder_top;
extern float player_push_cylinder_radius;
extern Vector player_hit_cylinder[];
extern int player_hit_cylinder_priority;
extern Vector player_hit_cylinder_position;
extern Vector player_hit_cylinder_top;
extern float player_hit_cylinder_radius;
extern float player_collision_right_offset;
extern float player_collision_forward_offset;
extern unsigned short player_lower_clip_id;
extern short player_animation_speed_change;
extern unsigned char player_weapon_animation_group;
extern char player_was_hit_while_guarding;
extern signed char player_lower_ground_foot;
extern Vector player_joint_5_angles;
extern Vector player_joint_8_angles;
extern Vector player_joint_14_angles;
extern Vector player_joint_27_angles;
extern Vector player_joint_35_angles;
extern Vector player_joint_3_angles;
extern Vector player_joint_7_angles;
extern Vector player_joint_10_angles;
extern Vector player_joint_21_angles;
extern Vector player_joint_33_angles;
extern Vector player_joint_27_offset;
extern Vector player_joint_21_offset;
extern Vector player_joint_35_local_position;
extern Vector player_joint_33_local_position;
extern int player_battle_target;
extern unsigned char player_look_point[];
extern int player_downed_enemy;
extern unsigned char player_downed_enemy_position[];
extern Vector player_ledge_edge_position;
extern float player_ledge_heading;
extern float player_auto_ready_delay_seconds;
extern volatile float player_invulnerability_seconds;
extern unsigned short player_attack_id;
extern unsigned short player_event_action;
extern signed char player_is_aiming_at_target;
extern unsigned char player_wall_is_close_ahead;
extern unsigned char player_ledge_state;
extern unsigned char player_has_back_to_ledge;
extern unsigned char player_weapon_type;
extern unsigned char player_worn_item_flags;
extern signed char player_attack_target_state;
extern signed char player_melee_swing_side;
extern unsigned char player_was_reacting_to_damage;
extern unsigned char player_damage_reaction;
extern char player_is_damage_immune;
extern unsigned char player_beam_weapon_is_readying;
extern unsigned player_upper_action;
extern int player_lower_action;
extern Vector player_probed_ground_normal;
extern Vector player_footing_position;

/* SH3_RODATA 0x003bd960 */
int player_update_foot_placement(void)
{
    extern Player player_character;
    int mode=0;
    float height,side,delta,angle,speed;
    if(player_character.foot[0].normal>-0.95f || player_character.foot[1].normal>-0.95f) player_character.is_slowed_by_armor=1;
    if(!player_character.foot[0].active || !player_character.foot[1].active) return 0;
    if(player_character.foot[1].height>player_character.foot[0].height) {
        if(player_character.lower_ground_foot!=1) player_character.lower_ground_foot=1;
        delta=player_character.foot[1].height-player_character.foot[0].height;
    } else {
        if(player_character.lower_ground_foot!=-1) player_character.lower_ground_foot=-1;
        delta=player_character.foot[0].height-player_character.foot[1].height;
    }
    switch(player_character.lower_action) {
    case 26: case 27: case 28: case 30: mode=0; break;
    case 11: case 16: case 19: mode=2; break;
    case 12: case 17: case 20: mode=3; break;
    case 40: case 36: mode=0; break;
    case 35:
        switch(*character_get_slot_animation_entry(player_character.character,2)) {
        case 510: case 511: case 512: case 513: case 514: case 515: case 516: case 517:
        case 524: case 525: case 526: case 527: case 528: case 529:
            mode=0;
            break;
        }
        break;
    default: mode=1; break;
    }
    if(player_character.foot[0].surface->flags==0x20000 || player_character.foot[1].surface->flags==0x20000) mode=0;
    if(delta>328.0f) mode=0;
    if(mode) {
        height=328.0f-delta;
        side=sh3_unary_sqrt(328.f*328.f-height*height);
        if(0>math_atan2_xy(height,side)-0.15f) angle=0;
        else angle=math_atan2_xy(height,side)-0.15f;
        if(player_character.character->speed>0) {
            switch(mode) {
            case 1: if(angle>0.796875f) angle=0.796875f; break;
            case 2: angle=-angle; if(angle< -0.45f) angle=-0.45f; break;
            case 3: if(angle>0.45f) angle=0.45f; break;
            }
        } else if(angle>1.0625f) angle=1.0625f;
        switch(mode) {

        case 1:
            speed=18.0f*player_character.frame_seconds;
            switch(player_character.lower_ground_foot) {
            case 1:
                player_step_value(&player_character.joint[0].x,angle,speed*(__s_abs(angle-player_character.joint[0].x)/1.0625f));
                player_step_value(&player_character.joint[5].x,0,speed*(__s_abs(-player_character.joint[5].x)/1.0625f));
                break;
            case -1:
                player_step_value(&player_character.joint[5].x,angle,speed*(__s_abs(angle-player_character.joint[5].x)/1.0625f));
                player_step_value(&player_character.joint[0].x,0,speed*(__s_abs(-player_character.joint[0].x)/1.0625f));
                break;
            }
            player_character.joint[0].z=0;
            player_character.joint[1].z=0;
            player_character.joint[2].z=0;
            player_character.joint[3].z=0;
            player_character.joint[4].z=0;
            player_character.joint[5].z=0;
            player_character.joint[6].z=0;
            player_character.joint[7].z=0;
            player_character.joint[8].z=0;
            player_character.joint[9].z=0;
            player_character.joint[1].x=-0.88235295f*player_character.joint[0].x;
            player_character.joint[2].x=player_character.joint[1].x;
            player_character.joint[6].x=-0.88235295f*player_character.joint[5].x;
            player_character.joint[7].x=player_character.joint[6].x;
            player_character.joint[3].x=sh3_product(0.11764706f,player_character.joint[0].x);
            player_character.joint[4].x=0.64705884f*player_character.joint[0].x;
            player_character.joint[8].x=0.11764706f*player_character.joint[5].x;
            player_character.joint[9].x=0.64705884f*player_character.joint[5].x;
            break;
        case 2:
            speed=player_character.frame_seconds;
            switch(player_character.lower_ground_foot) {
            case 1:
                player_step_value(&player_character.joint[0].z,angle,speed*(__s_abs(angle-player_character.joint[0].z)/0.45f));
                player_step_value(&player_character.joint[5].z,0,speed*(__s_abs(-player_character.joint[5].z)/0.45f));
                break;
            case -1:
                player_step_value(&player_character.joint[5].z,angle,speed*(__s_abs(angle-player_character.joint[5].z)/0.45f));
                player_step_value(&player_character.joint[0].z,0,speed*(__s_abs(-player_character.joint[0].z)/0.45f));
                break;
            }
            player_step_value(&player_character.joint[0].x,0,speed);
            player_step_value(&player_character.joint[1].x,0,speed);
            player_step_value(&player_character.joint[2].x,0,speed);
            player_step_value(&player_character.joint[3].x,0,speed);
            player_step_value(&player_character.joint[4].x,0,speed);
            player_step_value(&player_character.joint[5].x,0,speed);
            player_step_value(&player_character.joint[6].x,0,speed);
            player_step_value(&player_character.joint[7].x,0,speed);
            player_step_value(&player_character.joint[8].x,0,speed);
            player_step_value(&player_character.joint[9].x,0,speed);
            player_character.joint[3].z=0;
            player_character.joint[4].z=0;
            player_character.joint[8].z=0;
            player_character.joint[9].z=0;
            player_character.joint[1].z=-1.2222223f*player_character.joint[0].z;
            player_character.joint[2].z=player_character.joint[1].z;
            player_character.joint[6].z=-1.2222223f*player_character.joint[5].z;
            player_character.joint[7].z=player_character.joint[6].z;
            break;
        case 3:
            speed=player_character.frame_seconds;
            switch(player_character.lower_ground_foot) {
            case 1:
                player_step_value(&player_character.joint[0].z,angle,speed*(__s_abs(angle-player_character.joint[0].z)/0.45f));
                player_step_value(&player_character.joint[5].z,0,speed*(__s_abs(-player_character.joint[5].z)/0.45f));
                break;
            case -1:
                player_step_value(&player_character.joint[5].z,angle,speed*(__s_abs(angle-player_character.joint[5].z)/0.45f));
                player_step_value(&player_character.joint[0].z,0,speed*(__s_abs(-player_character.joint[0].z)/0.45f));
                break;
            }
            player_step_value(&player_character.joint[0].x,0,speed);
            player_step_value(&player_character.joint[1].x,0,speed);
            player_step_value(&player_character.joint[2].x,0,speed);
            player_step_value(&player_character.joint[3].x,0,speed);
            player_step_value(&player_character.joint[4].x,0,speed);
            player_step_value(&player_character.joint[5].x,0,speed);
            player_step_value(&player_character.joint[6].x,0,speed);
            player_step_value(&player_character.joint[7].x,0,speed);
            player_step_value(&player_character.joint[8].x,0,speed);
            player_step_value(&player_character.joint[9].x,0,speed);
            player_character.joint[3].z=0;
            player_character.joint[4].z=0;
            player_character.joint[8].z=0;
            player_character.joint[9].z=0;
            player_character.joint[1].z=-1.2222223f*player_character.joint[0].z;
            player_character.joint[2].z=player_character.joint[1].z;
            player_character.joint[6].z=-1.2222223f*player_character.joint[5].z;
            player_character.joint[7].z=player_character.joint[6].z;
            break;
        }
    } else {
        player_character.joint[0].x=player_character.joint[1].x=player_character.joint[2].x=player_character.joint[3].x=player_character.joint[4].x=0;
        player_character.joint[5].x=player_character.joint[6].x=player_character.joint[7].x=player_character.joint[8].x=player_character.joint[9].x=0;
        player_character.joint[0].z=player_character.joint[1].z=player_character.joint[2].z=player_character.joint[3].z=player_character.joint[4].z=0;
        player_character.joint[5].z=player_character.joint[6].z=player_character.joint[7].z=player_character.joint[8].z=player_character.joint[9].z=0;
    }
    return 0;
}

int player_get_leg_joint_angles(Vector *out, int room)
{
    switch (room) {
    case 3:
        sh3_copy_quad(out, &player_joint_3_angles);
        break;
    case 7:
        sh3_copy_quad(out, &player_joint_7_angles);
        break;
    case 10:
        sh3_copy_quad(out, &player_joint_10_angles);
        break;
    case 21:
        sh3_copy_quad(out, &player_joint_21_angles);
        break;
    case 33:
        sh3_copy_quad(out, &player_joint_33_angles);
        break;
    case 5:
        sh3_copy_quad(out, &player_joint_5_angles);
        break;
    case 8:
        sh3_copy_quad(out, &player_joint_8_angles);
        break;
    case 14:
        sh3_copy_quad(out, &player_joint_14_angles);
        break;
    case 27:
        sh3_copy_quad(out, &player_joint_27_angles);
        break;
    case 35:
        sh3_copy_quad(out, &player_joint_35_angles);
        break;
    default:
        return 0;
    }
    return 1;
}

void player_reset_body_turns(void)
{
    extern int player_character;
    int iVar1;

    iVar1 = player_character;
    memory_clear(player_character + 0x220,0x10);
    memory_clear(iVar1 + 0x230,0x10);
    memory_clear(iVar1 + 0x240,0x10);
    memory_clear(iVar1 + 0x250,0x10);
}

/* Sign test for the ordered pair of edges in the XZ plane. */
static int math_get_line_side_xz(const volatile float *origin, const volatile float *edge, const volatile float *point)
{
    float cx, bz, cz, bx, az, ax;
    int outside;
    az = origin[2];
    ax = origin[0];
    bx = edge[0];
    bz = edge[2];
    cz = point[2];
    cx = point[0];
    bx -= ax;
    cz -= az;
    cx -= ax;
    bz -= az;
    cz = bx * cz;
    cx = bz * cx;
    outside = 1;
    if (cz <= cx)
        outside = 0;
    return outside != 0 ? 0 : 1;
}

/* SH3_RODATA 0x003bd9b0 */
void player_get_collision_shapes(Framing *primary, Framing *secondary, float *xOffset, float *zOffset)
{
    extern Actor *volatile player_character;
    extern int player_look_target_character;
    unsigned stage = player_weapon_type;
    FramingTable table = player_weapon_collision_shape_table;
    Vector ankle, hip;
    Matrix joint;
    Vector *position;
    short frame = character_get_slot_animation_frame(player_character, 2);
    unsigned mode;
    float zero = 0.0f;

    secondary->target.v[3] = 1.0f;
    primary->target.v[3] = 1.0f;
    secondary->pitch = 0.0f;
    primary->pitch = 0.0f;
    secondary->roll = 0.0f;
    primary->roll = 0.0f;
    primary->target.v[0] = player_character->position.v[0];
    primary->target.v[1] = -50.0f + player_character->position.v[1];
    primary->target.v[2] = player_character->position.v[2];
    primary->reserved24 = -775.0f + player_character->position.v[1];
    primary->extent = 175.0f;
    *xOffset = 0.0f;
    *zOffset = 0.0f;

    switch (player_upper_action) {
    case 0x24:
        switch (player_lower_clip_id) {
        case 0x20e:
        case 0x210:
            *zOffset = -110.0f;
            break;
        case 0x20f:
        case 0x211:
            *zOffset = 110.0f;
            break;
        }
        break;
    case 0x23:
        switch (player_lower_clip_id) {
        case 0x1fe:
        case 0x202:
        case 0x200:
        case 0x20c:
            *zOffset = -110.0f;
            break;
        case 0x1ff:
        case 0x203:
        case 0x201:
        case 0x20d:
            *zOffset = 110.0f;
            break;
        case 0x1f4:
            *zOffset = -100.0f;
            break;
        case 0x1f5:
            *zOffset = 100.0f;
            break;
        case 0x1f6:
            *xOffset = -100.0f;
            break;
        case 0x1f7:
            *xOffset = 100.0f;
            break;
        case 0x208:
            primary->extent = 200.0f;
            *zOffset = -190.0f;
            break;
        case 0x209:
            primary->extent = 200.0f;
            *zOffset = 190.0f;
            break;
        case 0x20a:
        case 0x20b:
            primary->extent = 200.0f;
            break;
        }
        break;
    case 1:
    case 0x29:
        if (player_weapon_animation_group == 2)
            *zOffset = -75.0f;
        break;
    case 7:
    case 8:
        primary->extent = 500.0f * table.stage[stage].v[0];
        *zOffset = 500.0f * table.stage[stage].v[1];
        switch (player_weapon_type) {
        case 1:
        case 15:
            if (player_attack_target_state == 1) {
                *zOffset = 90.0f;
                primary->extent = 210.0f;
            }
            break;
        case 9:
            if (player_beam_weapon_is_readying) {
                *zOffset = 75.0f;
                primary->extent = 225.0f;
            }
            break;
        }
        break;
    case 0x25:
        primary->extent = 500.0f * table.stage[stage].v[2];
        *zOffset = 500.0f * table.stage[stage].v[3];
        switch (player_attack_id) {
        case 3:
        case 5:
        case 7:
            primary->extent = 175.0f;
            *zOffset = 0.0f;
            break;
        case 0x08: case 0x09: case 0x0a: case 0x0b: case 0x0c: case 0x0d:
        case 0x0f: case 0x10: case 0x11: case 0x12: case 0x13: case 0x14:
        case 0x36: case 0x37: case 0x38: case 0x39: case 0x3a: case 0x3b:
        case 0x3e: case 0x3f: case 0x40: case 0x41: case 0x42: case 0x43:
            *zOffset = 90.0f;
            break;
        case 0x15:
        case 0x3c:
        case 0x44:
            *zOffset = 130.0f;
            break;
        case 0x16:
        case 0x3d:
        case 0x45:
            primary->extent = 225.0f;
            *zOffset = 150.0f;
            break;
        case 0x21:
            if (player_lower_has_action_flags(2))
                break;
            if (frame > 5 && frame <= 13)
                *zOffset = -100.0f;
            else
                *zOffset = 125.0f;
            break;
        case 0x0e:
            primary->extent = 250.0f;
            *zOffset = 75.0f;
            break;
        case 0x1e:
        case 0x17:
        case 0x18:
        case 0x19:
        case 0x1a:
        case 0x1b:
        case 0x1c:
            *zOffset = 100.0f;
            break;
        case 0x1d:
            primary->extent = 250.0f;
            *zOffset = 75.0f;
            break;
        }
        break;
    case 0x0b:
    case 0x10:
        *xOffset = 50.0f;
        break;
    case 0x0c:
    case 0x11:
        *xOffset = -50.0f;
        break;
    case 0x1c:
        primary->extent = 100.0f;
        break;
    case 0x28:
        switch (player_lower_clip_id) {
        case 0x213:
        case 0x214:
        case 0x215:
        case 0x216:
        case 0x217:
        case 0x218:
        case 0x219:
            primary->extent = zero;
            break;
        }
        break;
    case 0x1b:
        if (player_has_back_to_ledge == 0)
            *zOffset = -75.0f;
        else
            *zOffset = 75.0f;
        break;
    }

    switch (((unsigned int)player_lower_action)) {
    case 0x13:
    case 0x10:
        *xOffset = 50.0f;
        break;
    case 0x14:
    case 0x11:
        *xOffset = -50.0f;
        break;
    }
    if (player_room_class == 2)
        primary->extent = 175.0f;
    player_get_joint_matrix(&joint, 9);
    position = &joint.row[3];
    sh3_copy_quad(&ankle, position);
    player_get_joint_matrix(&joint, 1);
    sh3_copy_quad(&hip, position);

    if (player_character->status_flags & 8) {
        secondary->target.v[0] = 1.25f * hip.v[0] + -0.25f * ankle.v[0];
        secondary->target.v[2] = 1.25f * hip.v[2] + -0.25f * ankle.v[2];
    } else {
        secondary->target.v[0] = 0.5f * hip.v[0] + 0.5f * ankle.v[0];
        secondary->target.v[2] = 0.5f * hip.v[2] + 0.5f * ankle.v[2];
    }
    secondary->target.v[1] = player_character->position.v[1];
    secondary->reserved24 = ankle.v[1] - 50.0f;
    secondary->extent = 100.0f + 0.5f * sh3_fpu_distance_xz(ankle.v, hip.v) > 250.0f ? 250.0f : 100.0f + 0.5f * sh3_fpu_distance_xz(ankle.v, hip.v);
    switch (((unsigned int)player_lower_action)) {
    case 0x1a:
    case 0x1b:
        player_hit_cylinder_priority = 4;
        player_push_cylinder_priority = 4;
        break;
    default:
        if (player_look_target_character) {
            player_hit_cylinder_priority = 3;
            player_push_cylinder_priority = 3;
        } else {
            player_hit_cylinder_priority = 2;
            player_push_cylinder_priority = 2;
        }
        break;
    }
}

void player_smooth_collision_shapes(const Sample *left, const Sample *right,
                  const float *sideTarget, const float *forwardTarget)
{
    extern Actor_1367c0 *player_character;
    float cosine, sine, side, forward, dx, dz;

    sh3_position_copy(&player_push_cylinder_position, &left->nearPoint);
    sh3_position_copy(&player_push_cylinder_top, &left->farPoint);
    sh3_position_copy(&player_hit_cylinder_position, &right->nearPoint);
    sh3_position_copy(&player_hit_cylinder_top, &right->farPoint);
    player_step_value(&player_push_cylinder_radius, left->farPoint.v[3], 10.0f);
    player_step_value(&player_collision_right_offset, *sideTarget, 10.0f);
    player_step_value(&player_collision_forward_offset, *forwardTarget, 10.0f);
    player_step_value(&player_hit_cylinder_radius, right->farPoint.v[3], 10.0f);

    cosine = math_sin(player_character->heading);
    sine = math_cos(player_character->heading);
    side = player_collision_right_offset;
    forward = player_collision_forward_offset;
    dx = side * sine + forward * cosine;
    dz = -side * cosine + forward * sine;
    player_push_cylinder_position.v[0] += dx;
    player_push_cylinder_position.v[2] += dz;
}

void player_probe_side_walls(Character *o) {
    Vec3 a;
    Vec3 b;

    if (player_upper_action_alt != 0x25) {
        a.x = (*(Vec3 *)&o->position).x;
        a.z = (*(Vec3 *)&o->position).z;
        a.y = b.y = -675.0f + (*(Vec3 *)&o->position).y;

        b.x = a.x + 600.0f * math_sin(1.5707964f + o->rotation.v[1]);
        b.z = a.z + 600.0f * math_cos(1.5707964f + o->rotation.v[1]);
        collision_ray_test(&player_right_wall_hit, o, &a, &b, 0x132);

        b.x = a.x + 600.0f * math_sin(o->rotation.v[1] - 1.5707964f);
        b.z = a.z + 600.0f * math_cos(o->rotation.v[1] - 1.5707964f);
        collision_ray_test(&player_left_wall_hit, o, &a, &b, 0x132);

        if (player_right_wall_hit == 1 && player_left_wall_hit != 1) {
            player_melee_swing_side = -1;
        } else {
            player_melee_swing_side = 1;
        }
    }
}

void player_probe_ground(const Object *object)
{
    Vector low, high;
    sh3_copy_quad(&low, &object->position);
    sh3_copy_quad(&high, &low);
    low.v[1] -= 150.0f;
    high.v[1] += 6000.0f;
    collision_ray_test(player_ground_hit, 0, &low, &high, 0x108);
    sh3_vu_normalize3(&player_probed_ground_normal, &player_probed_ground_normal);
}

void player_probe_foot_ground(Object *actor)
{
    extern Hit player_joint_27_ground_hit;
    extern Hit player_joint_21_ground_hit;
    Vector *position;
    float *lowY, *highY;
    Matrix bone;
    Vector low, high;

    player_get_joint_matrix(&bone, 27);
    position = &bone.row[3];
    sh3_relative3(position, &actor->position, &player_joint_27_offset);
    sh3_transfer_quad(position, &low);
    sh3_transfer_quad(&low, &high);
    low.v[1] -= 150.0f;
    high.v[1] += 6000.0f;
    collision_ray_test(&player_joint_27_ground_hit, 0, &low, &high, 0x108);
    sh3_vu_normalize3(&player_joint_27_ground_hit.normal, &player_joint_27_ground_hit.normal);

    player_get_joint_matrix(&bone, 21);
    sh3_relative3(position, &actor->position, &player_joint_21_offset);
    sh3_transfer_quad(position, &low);
    sh3_transfer_quad(&low, &high);
    *(lowY = &low.v[1]) -= 150.0f;
    *(highY = &high.v[1]) += 6000.0f;
    collision_ray_test(&player_joint_21_ground_hit, 0, &low, &high, 0x108);
    sh3_vu_normalize3(&player_joint_21_ground_hit.normal, &player_joint_21_ground_hit.normal);
    player_probe_ground(actor);
}

/* SH3_RODATA 0x003bd9d0 */
void player_apply_foot_motion(Character *actor)
{
    extern SlotState *character_get_slot_animation_entry(Character *, int);
    SlotState *primary = character_get_slot_animation_entry(actor, 2);
    SlotState *secondary = character_get_slot_previous_animation(actor, 2);
    int selected;
    Matrix bone;
    Vector beforePrimary, beforeSecondary;
    const Vector *point;
    int mode, restricted;
    unsigned rawAction;
    signed char action;
    float dx, dy, dz, xpart, zpart;

    sh3_transfer_quad(&player_joint_35_local_position, &beforePrimary);
    sh3_transfer_quad(&player_joint_33_local_position, &beforeSecondary);
    mode = player_previous_lower_action;
    selected = 0;
    if ((10 <= mode && mode <= 23) || mode == 0)
        restricted = 1;
    else
        restricted = 0;

    player_get_joint_local_matrix(&bone, 35);
    point = &bone.row[3];
    sh3_transfer_quad(point, &player_joint_35_local_position);
    player_get_joint_local_matrix(&bone, 33);
    sh3_transfer_quad(point, &player_joint_33_local_position);

    if ((!player_lower_has_action_flags(2) || !restricted) && primary->parameter)
        selected = 1;
    else if (secondary->parameter && !player_lower_has_action_flags(2))
        selected = 2;

    if (selected != 0) {
        if (selected == 1)
            rawAction = primary->parameter;
        else
            rawAction = secondary->parameter;

        dz = 0.0f;
        dy = dz;
        dx = dz;
        action = (signed char)rawAction;
        switch (action & 15) {
        case 3: case 4:
            dx = beforeSecondary.v[0] - player_joint_33_local_position.v[0];
            dz = beforeSecondary.v[2] - player_joint_33_local_position.v[2];
            break;
        case 1: case 2:
            dx = beforePrimary.v[0] - player_joint_35_local_position.v[0];
            dz = beforePrimary.v[2] - player_joint_35_local_position.v[2];
            break;
        case 7: case 8:
            dy = beforeSecondary.v[1] - player_joint_33_local_position.v[1];
            break;
        case 5: case 6:
            dy = beforePrimary.v[1] - player_joint_35_local_position.v[1];
            break;
        }

        xpart = dx * math_cos(actor->rotation.v[1]);
        actor->position.v[0] += xpart + dz * math_sin(actor->rotation.v[1]);
        actor->position.v[1] += dy;
        zpart = -dx * math_sin(actor->rotation.v[1]);
        actor->position.v[2] += zpart + dz * math_cos(actor->rotation.v[1]);

        switch (action & 0xf0) {
        case 0x20: {
            float first, angle;
            float x = -player_joint_27_offset.v[0];
            float z = -player_joint_27_offset.v[2];
            angle = math_wrap_angle(actor->rotation.v[1] - actor->previous_rotation.v[1]);
            first = x * math_cos(angle);
            actor->position.v[0] += first + z * math_sin(angle) - x;
            first = -x * math_sin(angle);
            actor->position.v[2] += first + z * math_cos(angle) - z;
            break;
        }
        case 0x10: {
            float first, angle;
            float x = -player_joint_21_offset.v[0];
            float z = -player_joint_21_offset.v[2];
            angle = math_wrap_angle(actor->rotation.v[1] - actor->previous_rotation.v[1]);
            first = x * math_cos(angle);
            actor->position.v[0] += first + z * math_sin(angle) - x;
            first = -x * math_sin(angle);
            actor->position.v[2] += first + z * math_cos(angle) - z;
            break;
        }
        }
        character_build_transform(actor, &actor->rotation, &actor->position);
    }
}

void player_body_collision_noop(void) {}

void player_update_ground(Object *actor)
{
    Vector edgeA, edgeB, surface;
    float height;
    float angle;
    int hit;

    character_set_airborne(actor, 0);
    actor->ground_height = player_probed_ground_height;
    sh3_copy_quad(&actor->ground_normal, &player_probed_ground_normal);
    height = actor->position.v[1];
    if (actor->ground_height <= height) {
        actor->falling = 0;
        actor->position.v[1] = actor->ground_height;
        return;
    }
    if (player_ledge_state > 0) {
        character_set_airborne(actor, 1);
        return;
    }
    if (actor->ground_normal.v[1] < -0.9f && actor->ground_height > 150.0f + height) {
        if (actor->ground_height > 1000.0f + height) {
            if (difficulty_can_fall() != 0 && game_data_is_fall_enabled() != 0) {
                if (player_is_in_combat_action() == 0)
                    player_ledge_state = 3;
            } else {
                return;
            }
        } else {
            if (player_probed_ground_surface->flags == 0x20000)
                return;
            if (player_is_in_combat_action() == 0) {
                if (actor->ground_height > 250.0f + height)
                    player_ledge_state = 2;
                else
                    player_ledge_state = 1;
            }
        }

        if (actor->position.v[0] == player_footing_position.v[0] && actor->position.v[2] == player_footing_position.v[2]) {
            do {
                actor->previous_position.v[0] -= actor->position.v[0] - actor->previous_position.v[0];
                actor->previous_position.v[2] -= actor->position.v[2] - actor->previous_position.v[2];
                hit = collision_find_floor_edge(&actor->previous_position, &actor->position, &player_ledge_edge_position, &edgeA, &edgeB, &surface);
            } while (hit == 0);
        } else {
            do {
                player_footing_position.v[0] -= actor->position.v[0] - player_footing_position.v[0];
                player_footing_position.v[2] -= actor->position.v[2] - player_footing_position.v[2];
                hit = collision_find_floor_edge(&player_footing_position, &actor->position, &player_ledge_edge_position, &edgeA, &edgeB, &surface);
            } while (hit == 0);
        }
        if (hit != 0) {
            angle = math_atan2_xy(edgeB.v[2] - edgeA.v[2], edgeB.v[0] - edgeA.v[0]);
            if (math_get_line_side_xz(actor->position.v, edgeA.v, player_ledge_edge_position.v) != 0)
                player_ledge_heading = math_wrap_angle(1.5707964f + angle);
            else
                player_ledge_heading = math_wrap_angle(angle - 1.5707964f);
            if (sh3_unary_abs(math_wrap_angle(player_ledge_heading - actor->yaw)) < 1.5707964f)
                player_has_back_to_ledge = 0;
            else
                player_has_back_to_ledge = 1;
            if (player_is_in_combat_action() == 1) {
                actor->position.v[0] += 2.0f * (player_ledge_edge_position.v[0] - actor->position.v[0]);
                actor->position.v[2] += 2.0f * (player_ledge_edge_position.v[2] - actor->position.v[2]);
                player_probe_ground(actor);
            }
        } else {
            player_ledge_state = 0;
            sh3_copy_quad(&actor->position, &actor->previous_position);
        }
    } else {
        actor->falling = 0;
        player_step_value(&actor->position.v[1], actor->ground_height,
            5000.0f * player_frame_seconds * (sh3_unary_abs(actor->ground_height - actor->position.v[1]) / 250.0f));
    }
}

int player_has_body_collision(void)
{
    switch (player_lower_action) {
    case 0x28:
        switch (player_event_action) {
        case 14:
        case 7:
        case 9:
        case 10:
            return 0;
        }
        break;
    case 0x1e:
        return 0;
    }
    return 1;
}

void player_add_collision_body(Object_1375b0 *object)
{
    extern int player_joint_21_ground_hit;
    extern int player_joint_27_ground_hit;
    Vector first[3], second[3];
    int firstResult, secondResult;
    firstResult = 0;
    secondResult = 0;
    if (player_has_body_collision()) {
        int mode;
        player_get_collision_shapes((Framing *)first, (Framing *)second, (float *)&firstResult, (float *)&secondResult);
        player_smooth_collision_shapes((const Sample *)first, (const Sample *)second, (const float *)&firstResult, (const float *)&secondResult);
        if (player_lower_ground_foot == 1)
            mode = player_joint_21_ground_hit;
        else
            mode = player_joint_27_ground_hit;
        if (mode == 1)
            collision_add_body(player_push_cylinder, player_hit_cylinder, object, player_body_collision_noop, 0);
        else
            collision_add_body(player_push_cylinder, player_hit_cylinder, object, 0, 0);
    }
    if (player_ledge_state < 2) {
        sh3_transfer_quad(&player_ground_hit_position, &player_footing_position);
        player_footing_position.v[1] = object->position.v[1];
    }
    sh3_copy_quad(&object->body_center, &object->position);
    object->body_center.v[1] += -760.0f;
}

void player_update_ground_and_collision(int arg0)
{
    int lVar1;

    lVar1 = player_is_ground_update_off();
    if (lVar1 == 0) {
        player_update_ground((Object *)arg0);
    }
    player_add_collision_body((Object_1375b0 *)arg0);
}

void player_probe_wall_ahead(Character *actor)
{
    extern Character *player_character;
    Vector start, end, offset, direction, normal;
    float threshold, pitch, facing, distance;
    const Vector *from, *to;

    if ((unsigned char)option_get_control_type() == 0) {
        switch (player_lower_action) {
        case 0x0b:
        case 0x10:
        case 0x13:
        case 0x21:
            facing = 1.5707964f + actor->rotation.v[1];
            break;
        case 0x0c:
        case 0x11:
        case 0x14:
        case 0x22:
            facing = actor->rotation.v[1] - 1.5707964f;
            break;
        case 0x15:
        case 0x16:
        case 0x17:
            facing = 3.1415927f + actor->rotation.v[1];
            break;
        default:
            facing = actor->rotation.v[1];
            break;
        }
    } else {
        facing = player_character->rotation.v[1];
    }
    to = &actor->position;
    from = &offset;
    sh3_relative3(to, &actor->previous_position, (Vector *)from);
    pitch = math_wrap_angle(math_atan2_xy(sh3_length_xz(offset.v), offset.v[1]));

    start.v[0] = player_character->position.v[0];
    start.v[2] = player_character->position.v[2];
    end.v[0] = start.v[0] + 500.0f * math_sin(facing);
    end.v[2] = start.v[2] + 500.0f * math_cos(facing);
    start.v[1] = actor->body_center.v[1];
    player_get_speed(&threshold);
    if (threshold < 0.01f)
        end.v[1] = actor->body_center.v[1];
    else
        end.v[1] = actor->body_center.v[1] + 500.0f * math_sin(pitch);
    collision_ray_test(&player_center_wall_hit, actor, &start, &end, 0x136);

    if (player_center_wall_hit.kind == 1) {
        switch ((*(Surface **)&player_center_wall_hit.surface)->flags) {
        case 1:
        case 0x20:
        case 0x200:
        case 0x800:
            break;
        default:
            player_center_wall_hit.kind = 0;
            break;
        }
    }

    start.v[1] = -150.0f + actor->position.v[1];
    if (threshold < 0.01f)
        end.v[1] = start.v[1] + 500.0f * math_sin(-0.5235988f);
    else
        end.v[1] = start.v[1] + 500.0f * math_sin(-0.5235988f + pitch);
    collision_ray_test(&player_low_wall_hit, actor, &start, &end, 0x136);

    if (player_center_wall_hit.kind == 1 || player_low_wall_hit.kind == 1) {
        direction.v[0] = end.v[0] - start.v[0];
        direction.v[1] = 0.0f;
        direction.v[2] = end.v[2] - start.v[2];
        direction.v[3] = 1.0f;
        sh3_spatial_normalize3(from = &direction, &direction);
        sh3_spatial_normalize3(&player_low_wall_hit_normal, &normal);
        player_wall_approach_dot = sh3_fpu_dot3(direction.v, normal.v);
        from = &start;
        to = &player_low_wall_hit_position;
        distance = sh3_fpu_distance_xz(from->v, to->v);
        player_low_wall_distance = distance;
        if (distance < 290.0f)
            player_wall_is_close_ahead = 1;
        else
            player_wall_is_close_ahead = 0;
    } else {
        player_wall_is_close_ahead = 0;
    }
}

/* SH3_RODATA 0x003bda00 */
void player_handle_finished_actions(void) {
    extern char player_is_reacting_to_damage;
    extern Player_137bf0 *player_character;
    if (player_lower_has_action_flags(0x10)) {
        switch (player_lower_action) {
        case 0x23:
            switch (player_damage_reaction) {
            case 16:
                player_is_damage_immune = 0;
                player_is_reacting_to_damage = 0;
                player_damage_reaction = 0;
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 8:
            case 11:
            case 15:
            case 17:
                player_is_reacting_to_damage = 0;
                player_invulnerability_seconds = 1.0f;
                player_damage_reaction = 0;
                break;
            case 5:
            case 12:
                player_is_reacting_to_damage = 0;
                player_invulnerability_seconds = 1.0f;
                player_character->status_flags |= 8;
                player_character->status_flags &= ~0x10;
                break;
            case 7:
                player_is_reacting_to_damage = 0;
                player_invulnerability_seconds = 1.0f;
                break;
            case 0:
            case 6:
            case 9:
            case 10:
            case 13:
            case 14:
                break;
            }
            if (!(player_invulnerability_seconds <= 0.0f)) {
                player_is_damage_immune = 1;
            }
            player_character->move_angle = 0.0f;
            break;
        case 0x28:
            player_event_action_has_finished = 1;
        case 0x1b:
        case 0x1c:
            player_invulnerability_seconds = 0.5f;
            break;
        case 0x2d:
            player_auto_ready_delay_seconds = 0.5f;
            break;
        }
    }
    if (player_upper_has_action_flags(0x10)) {
        switch (player_lower_action) {
        case 0x26:
            player_was_hit_while_guarding = 0;
            break;
        }
    }
}

void player_update_target_search_ranges(void *a0) {
    int flags = 0;
    float f20;
    float f13;
    if (map_room_is_dark(player_room_number) != 0) {
        int r;
        flags |= 8;
        r = inventory_has_light();
        if (r == 1) {
            player_worn_item_flags |= 1;
        } else {
            player_worn_item_flags &= ~1;
        }
        if (r != 0 || room_is_lit_or_flashlight_on() != 0) {
            flags |= 0x20;
        }
    } else {
        switch (map_room_get_area_class(player_room_number)) {
        case 0:
            flags |= 1;
            break;
        case 1:
            flags |= 2;
            break;
        case 2:
            flags |= 4;
            break;
        default:
            flags |= 8;
            break;
        }
    }
    if (player_room_class != 0) {
        flags |= 0x10;
    }
    f20 = difficulty_get_front_target_range(flags) - 0.3f;
    f13 = difficulty_get_front_target_range(flags);
    battle_set_front_search_range(a0, f20, f13);
    f20 = difficulty_get_around_target_offset(flags);
    f13 = difficulty_get_around_target_range(flags);
    battle_set_around_search_range(a0, f20, f13);
}

void player_update_before_actions(Character *object)
{
    extern unsigned char player_is_reacting_to_damage;
    player_frame_step = frame_get_step();
    player_frame_seconds = frame_get_seconds();
    (*(int *)&object->turn_speed) = 0;
    character_set_animation_speed(object, 0);
    player_animation_speed_change = 0;
    player_was_reacting_to_damage = player_is_reacting_to_damage;
    result_add_move_distance(player_lower_action);
    player_probe_wall_ahead((Character *)object);
    sh3_copy_quad(&object->previous_position, &object->position);
    sh3_copy_quad(&object->previous_rotation, &object->rotation);
    player_probe_side_walls((Character *)object);
    player_update_target_search_ranges((void *)object);
    player_update_targets();
    player_update_aim_pitch(object);
    player_flag_animation_loop();
    player_flag_animation_end();
    player_handle_finished_actions();
}

 void player_update_after_actions(void *p){
     player_probe_foot_ground((Object *)p);player_update_foot_placement();player_update_head_turn(p);player_update_upper_body_turn(p);player_update_ground_and_collision((int)p); }

void player_update_targets(void)
{
    extern signed char player_has_target_candidates;
    extern int player_character;
    extern unsigned char player_look_target_character[];
    player_has_target_candidates = battle_collect_targets((void *)player_character);
    battle_get_look_targets((void *)player_character, (void *)player_look_target_character, (void *)player_look_point);
    player_downed_enemy = (int)battle_find_downed_enemy((void *)player_character, (void *)player_downed_enemy_position);
}

void player_select_battle_target(void)
{
    extern unsigned char player_has_target_candidates;
    extern int player_character;
    unsigned char value0;
    int value1;
    int result2;

    value0 = player_has_target_candidates;
    if (value0 != 0) {
        value1 = player_character;
        result2 = (int)battle_select_target((void *)value1);
        player_battle_target = result2;
        if (result2 != 0) {
            player_is_aiming_at_target = 1;
        }
    }
}

void player_select_next_target(int arg0)
{
    extern unsigned char player_has_target_candidates;
    extern int player_character;
    unsigned char value0;
    int value1;
    int result2;

    value0 = player_has_target_candidates;
    if (value0 != 0) {
        value1 = player_character;
        result2 = (int)battle_select_next_target((void *)value1, arg0);
        player_battle_target = result2;
        if (result2 != 0) {
            player_is_aiming_at_target = 1;
        }
    }
}

int player_is_guarding_hit(int unused1)
{
    extern int player_character;
    int check = 0;
    if (((int)player_upper_action) == 38) return 1;
    if (((int)player_upper_action) == 42 || ((int)player_upper_action) == 44) {
        switch (*(unsigned short *)((unsigned char *)player_character + 0x170)) {
        case 0xd9:
        case 0xda:
        case 0xdb:
        case 0xdc:
        case 0xdd:
        case 0xde:
        case 0xdf:
        case 0x57:
        case 0x64:
        case 0x5e:
        case 0x5f:
        case 0x60:
        case 0x61:
        case 0x63:
        case 0x65:
        case 0x66:
        case 0x67:
        case 0x68:
        case 0x69:
        case 0x6a:
        case 0x6b:
        case 0x6c:
        case 0x6d:
        case 0x6e:
        case 0x72:
        case 0x71:
        case 0x73:
        case 0x78:
        case 0x79:
        case 0x7b:
        case 0x91:
        case 0x97:
        case 0x96:
        case 0xa2:
        case 0xa3:
        case 0xbd:
        case 0xbf:
        case 0xc0:
        case 0xc1:
        case 0xc2:
        case 0xc3:
        case 0xc4:
        case 0xc5:
        case 0xc6:
        case 0xc7:
        case 0xc8:
        case 0xc9:
        case 0xca:
        case 0xcb:
        case 0xcc:
        case 0xcd:
        case 0xce:
        case 0xcf:
        case 0xd0:
        case 0xd1:
        case 0xd2:
        case 0xd3:
        case 0xd4:
        case 0xd5:
        case 0xd6:
        case 0xd7:
        case 0xd8:
            break;
        default:
            check = 1;
            break;
        }
        if (check) {
            float angle = math_atan2_xy(*(float *)((unsigned char *)player_character + 0x168), *(float *)((unsigned char *)player_character + 0x160));
            float delta = math_wrap_angle(angle - *(float *)((unsigned char *)player_character + 0x34));
            float limit = 3.14159265f / 3.0f;
            delta = sh3_unary_abs(delta);
            if (!(delta <= limit))
                return 1;
        }
    }
    return 0;
}

void player_set_room_class(void)
{
    if (!collision_room_allows_body_offsets()) {
        player_room_class = 2;
    } else if (map_room_is_in_lit_check_list(player_room_number)) {
        player_room_class = 0;
        switch (player_room_number) {
        case 0xeb:
        case 0xd8:
        case 0xe0:
        case 0xe1:
        case 0xe3:
        case 0xe8:
        case 0xe9:
        case 0xd2:
        case 0xd5:
        case 0xd6:
        case 0xd7:
            player_room_class = 1;
            break;
        case 0x67:
            player_room_class = 2;
            break;
        }
    } else {
        player_room_class = 1;
    }
}

int player_lower_is_moving(void)
{
    int value0;

    value0 = player_lower_action;
    if ((value0 < 10) == 0) {
        if ((value0 < 24) != 0) {
            return 1;
        }
    }
    return 0;
}

int player_is_ground_update_off(void)
{
    switch (player_lower_action) {
    case 0x28:
        switch (player_event_action) {
        case 14:
        case 7:
        case 9:
        case 10:
            return 1;
        }
        break;
    case 0x1e:
    case 0x1a:
        return 1;
    }
    return 0;
}
