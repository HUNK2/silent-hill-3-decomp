/* player/player_animation: 0x00131000 to 0x00135120. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-length-v1.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-pair-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-store-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "ps2-helpers/vu-offset-v1.h"
#include "ps2-helpers/vu-transform-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "ps2-helpers/vu-xyz-v1.h"
#include "game/player/player_animation.h"
#include "game/player/player_access.h"
#include "game/player/player_action_requests.h"
#include "game/player/player_status.h"
#include "game/player/player_value_helpers.h"

typedef struct Focus Focus;

typedef struct { unsigned short v[3][3]; } Map;
typedef struct { unsigned short v[3]; } Row;
/* The 19-way table and the three halfwords at 00350490 select IDs. Case 2 uses an index in 0..2. */
typedef struct { unsigned short value[3]; } Table;
typedef struct Tbl {
    unsigned short values[3];
} Tbl;
typedef struct {
    short selection[18];
} Table_1317a0;
typedef struct {
    char reserved[0x110];
    float move_angle;
} Player;
/* Load each named transform and keep its final vector. */

typedef struct { Vector basis[3], translation; } Transform;

typedef struct {
    unsigned char reserved[0x20];
    Vector position;
    Vector rotation;
    Matrix world_matrix;
    unsigned char reserved80[0x1c0];
    Vector torso_follow_angles;
    Vector upper_body_angles;
} Actor;

typedef struct {
    unsigned char reserved[0xfd0];
    Matrix transform;
} Model;
typedef struct {
    unsigned char reserved[0x40];
    Matrix world_matrix;
    Model *first_joint;
} Context;
typedef struct Node { int field; struct Node *next; char reserved[8]; float matrix[4][4]; } Node;
typedef struct { char pad[0x40]; float world_matrix[4][4]; Node *first_joint; } Actor_132500;
typedef struct { __int128 row[4]; } Transform_132580;
typedef struct Node_132580 Node_132580;
struct Node_132580 {
    int kind;
    Node_132580 *next;
    char pad[8];
    Transform_132580 transform;
};
typedef struct {
    char reserved[0x80];
    Node_132580 *first_joint;
} Model_132580;
typedef struct Node_132620 {
    int pad00;
    struct Node_132620 *next;
} Node_132620;
typedef struct {
    char pad00[0x80];
    Node_132620 *first_joint;
} Root;
typedef struct { unsigned short id; char rest[10]; } Item;
/* Inferred sequence lookup. The equipment subtype is 0, 1, 2 or 255. */
typedef unsigned short ID;
typedef struct { unsigned char data[11],flags; } Entry;
typedef struct { ID v[46]; } Lookup;
typedef struct {
    int frame, extra[3],progress,more[3];
    struct { short start,end; } range;
    ID index,value;
} Track;
typedef struct { char data[0x1d8]; Track a; char work[0x68]; Track b; } Work;
typedef struct {
    unsigned char reserved00[0x34];
    float heading;
    unsigned char reserved38[0x58];
    Vector body_center;
    unsigned char reservedA0[0x180];
    float pitch, yaw;
    unsigned char reserved228[0x18];
    float pitchOffset, yawOffset;
    unsigned char reserved248[8];
    float scriptedPitch, scriptedYaw;
    unsigned char reserved254[0x78];
    float finalPitch, finalYaw;
} Actor_133d10;
struct Focus {
    unsigned char reserved00[144];
    Vector body_center;
};
typedef struct {
    unsigned char reserved00[0x20];
    Vector position;
} Target;
typedef struct {
    unsigned char reserved00[0x30];
    float right_stick_angle, right_stick_tilt;
} Controller;
typedef struct {
    unsigned char reserved00[0x20];
    Vector position;
    unsigned char reserved30[0x200];
    float pitch;
} Actor_134230;
typedef struct {
    char pad0[0x38];
    float move_angle;
    float move_strength;
} Sub;
typedef struct {
    char pad0[0x250];
    float f250;
    float f254;
} Obj;

extern void player_get_joint_matrix(float *out, unsigned index);
extern Item *player_find_animation_entry(unsigned int id);
extern float math_wrap_angle(float);
extern float math_atan2_xy(float, float);
extern float math_sin(float);
extern float math_cos(float);
extern float math_random_float(void);
extern void memory_clear(void *,int);
extern void math_matrix_multiply(void *, const void *, const void *);
extern long long model_set_visible_parts(void *, int, int, int, int);
extern void *character_get_animation_data(void *);
extern void character_start_animation(void *, int, int, const void *, void *);
extern int character_get_slot_animation_mode(void *, int);
extern int character_is_slot_animation_finished(void *, int);
extern int character_get_slot_animation_frame(void *, int);
extern void *character_get_slot_animation_entry(void *,int);
extern void math_angles_to_matrix(Matrix *, const Vector *);
extern char player_special_clip_table;
extern Entry player_basic_clip_table[];
extern Entry player_unlisted_event_clip_table[];
extern Entry player_weapon_clip_table[];
extern Map player_aim_level_change_animations;
extern Row player_aim_level_hold_animations;
extern const Table player_aim_level_ready_animations;
extern Tbl player_aim_level_put_down_animations;
extern const Table_1317a0 player_damage_reaction_animations;
extern Map player_unarmed_attack_animations;
extern Row player_aim_level_attack_animations;
extern const Vector player_eye_forward_vector;
extern const Vector player_drip_point_offset;
extern Lookup player_upper_action_animations;
extern Lookup player_lower_action_animations;
extern const Vector player_head_turn_zero_vector;
extern unsigned inventory_owned_items_32;
extern Controller *player_current_input;
extern Sub *player_current_input_alt;
extern unsigned char player_lower_action_step;
extern unsigned char player_action_substep;
extern int player_upper_action;
extern int player_upper_action;
extern int player_lower_action;
extern int player_lower_action;
extern int player_previous_upper_action;
extern int player_previous_lower_action;
extern int player_previous_lower_action;
extern unsigned char player_approach_mode;
extern unsigned char player_previous_approach_mode;
extern unsigned char player_event_action_has_finished;
extern const Vector player_joint_27_ground_normal;
extern const Vector player_joint_21_ground_normal;
extern ID player_shell_casing_was_ejected;
extern int D_01d87d28;
extern int D_01d87d34;
extern unsigned short player_previous_lower_clip_id;
extern unsigned short player_lower_clip_id;
extern ID player_previous_upper_clip_id;
extern unsigned short player_previous_upper_clip_id;
extern unsigned short player_upper_clip_id;
extern float player_upper_body_pitch_goal;
extern float player_upper_body_yaw_goal;
extern float player_head_pitch_goal;
extern float player_head_yaw_goal;
extern float player_aim_pitch_goal;
extern unsigned char player_aim_level;
extern unsigned char player_previous_aim_level;
extern signed char player_lower_ground_foot;
extern int player_visible_flashlight_part;
extern int player_visible_weapon_hand_part;
extern int player_visible_other_hand_part;
extern int player_visible_body_part;
extern float player_seconds_since_room_load;
extern Node_132620 *player_detached_extra_joints;
extern Focus *player_look_target_character;
extern Target *player_look_point;
extern float player_idle_seconds;
extern unsigned short player_weapon_loaded_rounds;
extern unsigned short player_attack_id;
extern unsigned char player_is_aiming_at_target;
extern unsigned char player_has_back_to_ledge;
extern unsigned char player_weapon_type;
extern unsigned char player_weapon_type;
extern signed char player_attack_contact_state;
extern unsigned char player_attack_kind;
extern signed char player_attack_target_state;
extern signed char player_melee_swing_side;
extern volatile unsigned char player_damage_reaction;
extern unsigned char player_special_weapon_mode;
extern Item *player_searched_clip_table;
extern Focus *player_battle_target;

int player_get_upper_change_type(void) {
    if (player_previous_upper_action == -1) {
        return 0;
    }
    else {
        long long enabled;
        if (player_upper_has_action_flags(8)) {
            enabled = (player_get_upper_late_actions(player_previous_upper_action) & (1LL << player_upper_action)) != 0 ||
                      player_previous_upper_clip_id == player_upper_clip_id;
        } else {
            enabled = 0;
        }
        if (enabled != 0)
            return 2;
        else
            return 1;
    }
}

int player_get_lower_change_type(void) {
    if (player_previous_lower_action == -1) {
        return 0;
    }
    else {
        long long enabled;
        if (player_lower_has_action_flags(8)) {
            enabled = (player_get_lower_late_actions(player_previous_lower_action) & (1LL << player_lower_action)) != 0 ||
                      player_previous_lower_clip_id == player_lower_clip_id;
        } else {
            enabled = 0;
        }
        if (enabled != 0)
            return 2;
        else
            return 1;
    }
}

int player_get_reload_animation(void)
{
    switch (player_weapon_type) {
    case 1:
    case 15:
        return 249;
    case 2:
        return 269;
    case 3:
    case 16:
        return 275;
    case 8:
        return 342;
    default:
        return 0;
    }
}

int player_get_ladder_bottom_animation(void)
{
    switch (player_action_substep) {
    case 0:
        return 532;
    case 3:
        return 536;
    case 4:
        return 535;
    case 5:
        return 534;
    case 6:
        return 533;
    default:
        return 0;
    }
}

int player_get_ladder_top_animation(void)
{
    switch (player_action_substep) {
    case 0:
        return 531;
    case 3:
        return 536;
    case 4:
        return 535;
    case 5:
        return 534;
    case 6:
        return 533;
    default:
        return 0;
    }
}

int player_get_ledge_balance_animation(void) { return player_has_back_to_ledge == 0 ? 126 : 129; }

/* SH3_RODATA 0x003bd610 */
int player_get_aim_animation(void)
{
    extern void *player_character;
    unsigned short *info;
    int index,result;
    switch(player_weapon_type){
    case 0: return 0xcb;
    case 1: case 15:
        info=character_get_slot_animation_entry(player_character,1);
        if(player_is_aiming_at_target==1){
            switch(*info){
            case 0xf8: return 0xea;
            default: return 0xe4;
            }
        } else {
            switch(*info){
            case 0xe4: case 0xeb: case 0xec: return 0xed;
            default: return 0xe2;
            }
        }
    case 2:
        info=character_get_slot_animation_entry(player_character,1);
        switch(*info){
        case 0xfa: index=0; break;
        case 0xfb: index=1; break;
        case 0xfc: index=2; break;
        default: index=player_aim_level; break;
        }
        if(player_previous_aim_level!=player_aim_level || player_aim_level!=index){
            Map table=player_aim_level_change_animations;
            if(player_previous_aim_level!=player_aim_level) result=table.v[player_previous_aim_level][player_aim_level];
            else result=table.v[index][player_aim_level];
            return result;
        } else {
            Row table=player_aim_level_hold_animations;
            return table.v[player_aim_level];
        }
    case 3: case 16: case 17: case 18: return 0x10f;
    case 4: return 0x115;
    case 5: case 13: case 14: return 0x124;
    case 6: return 0x135;
    case 7: return 0x146;
    case 8: return 0x14f;
    case 9: return 0x158;
    case 10: return 0x166;
    case 11: return 0;
    default: return 0;
    }
}

/* SH3_RODATA 0x003bd660 */
int player_get_ready_weapon_animation(int mode)
{
    extern unsigned short player_lower_clip_id;
    extern unsigned short player_upper_clip_id;
    int result;
    switch (player_weapon_type) {
    case 0: result = 201; break;
    case 1: case 15:
        if (player_is_aiming_at_target == 1) result = 222;
        else result = 218;
        break;
    case 2: {
        Table table = player_aim_level_ready_animations;
        result = table.value[player_aim_level];
        break;
    }
    case 3: case 16: case 17: case 18: result = 270; break;
    case 4: result = 276; break;
    case 5: case 13: case 14: result = 291; break;
    case 6: result = 308; break;
    case 7: result = 325; break;
    case 8: result = 334; break;
    case 9:
        switch (mode) {
        case 2:
            if (player_upper_action == 7) {
                result = player_upper_clip_id == 343 ? 343 : 356;
            } else result = 343;
            break;
        case 1:
            result = player_lower_clip_id == 356 ? 356 : 343;
            break;
        default: goto zero;
        }
        break;
    case 10: result = 357; break;
    case 11: result = 0; break;
    default:
zero:
        result = 0; break;
    }
    return result;
}

/* SH3_RODATA 0x003bd6b0 */
int player_get_put_down_animation(void) {
    extern void *player_character;
    switch (player_weapon_type) {
    case 0:
        return 0xca;
    case 1:
    case 15:
        switch (*(unsigned short *)character_get_slot_animation_entry(player_character, 1)) {
        case 0xf8:
        case 0xda:
        case 0xe2:
        case 0x8c:
            return 0xdb;
        default:
            return 0xdf;
        }
    case 2:
        {
            Tbl t = player_aim_level_put_down_animations;
            return t.values[player_aim_level];
        }
    case 3:
    case 16:
    case 17:
    case 18:
        return 0x110;
    case 4:
        return 0x116;
    case 5:
    case 13:
    case 14:
        return 0x125;
    case 6:
        return 0x136;
    case 7:
        return 0x147;
    case 8:
        return 0x150;
    case 9:
        return 0x159;
    case 10:
        return 0x167;
    case 11:
        return 0;
    default:
        return 0;
    }
}

/* SH3_RODATA 0x003bd700 */
/* SH3_RODATA 0x003bd740 */
unsigned short player_get_damage_animation(void)
{
    extern Player *player_character;
    extern unsigned short player_previous_lower_clip_id;
    Table_1317a0 table __attribute__((aligned(16))) = player_damage_reaction_animations;
    int variant;
    player_damage_reaction = player_pick_damage_reaction();
    switch (player_damage_reaction) {
    case 1:
    case 2:
    case 16: {
        float angle = player_character->move_angle;
        if (angle < -2.3561945f)
            variant = 0;
        else if (angle < -0.7853982f)
            variant = 2;
        else if (angle < 0.7853982f)
            variant = 1;
        else if (angle < 2.3561945f)
            variant = 3;
        else
            variant = 0;
        break;
    }
    case 5:
    case 9:
    case 12:
    case 13:
        variant = __s_abs(player_character->move_angle) < 1.5707964f ? 1 : 0;
        player_has_back_to_ledge = variant == 0 ? 1 : 0;
        break;
    case 6:
    case 7:
    case 8:
    case 10:
    case 11:
    case 14:
        switch (player_previous_lower_clip_id) {
        case 0x1fe:
        case 0x200:
        case 0x202:
        case 0x206:
        case 0x208:
        case 0x20c:
            variant = 0;
            break;
        case 0x1ff:
        case 0x201:
        case 0x203:
        case 0x207:
        case 0x209:
        case 0x20d:
            variant = 1;
            break;
        }
        break;
    case 3:
    case 4:
    case 15:
    case 17:
        variant = 0;
    }
    return table.selection[player_damage_reaction] + variant;
}

/* SH3_RODATA 0x003bd790 */
/* SH3_RODATA 0x003bd7c0 */
/* SH3_RODATA 0x003bd7f0 */
/* SH3_RODATA 0x003bd820 */
int player_get_attack_animation(int mode)
{
    extern void *player_character;
    switch(player_weapon_type){
    case 0:{
        Map table=player_unarmed_attack_animations;
        int row,col;
        switch(player_action_substep){
        case 12: row=2; break;
        case 11: row=1; break;
        default: row=0;
        }
        switch(player_special_weapon_mode){
        case 2: col=2; break;
        case 1: if(player_attack_kind==4) col=0; else col=1; break;
        }
        return table.v[row][col];
    }
    case 1: case 15:
        switch(mode){
        case 1:
            if(player_weapon_loaded_rounds){
                switch(*(unsigned short *)character_get_slot_animation_entry(player_character,1)){
                case 0xeb: case 0xec: case 0xe4: case 0xde: case 0xea: return 0xeb;
                default: return 0xec;
                }
            }
            return 0xf8;
        case 2:
            switch(player_action_substep){
            case 4: return 0xf8;
            }
            if(player_weapon_loaded_rounds || player_action_substep==1){
                switch(*(unsigned short *)character_get_slot_animation_entry(player_character,1)){
                case 0xeb: case 0xec: case 0xe4: case 0xde: case 0xea: return 0xeb;
                default: return 0xec;
                }
            }
            return 0xf8;
        }
        break;
    case 2:{
        Row table=player_aim_level_attack_animations;
        return player_weapon_loaded_rounds?table.v[player_aim_level]:0x10c;
    }
    case 3: case 16: case 17: case 18: return player_weapon_loaded_rounds?0x111:0x112;
    case 4:
        switch(player_action_substep){
        case 0: case 2:
            switch(player_attack_kind){
            case 4: return player_melee_swing_side==1?0x118:0x11c;
            case 5: return 0x11f;
            }
            break;
        case 5: case 7:
            switch(player_attack_kind){
            case 5: return 0x122;
            }
            return player_melee_swing_side==1?0x120:0x121;
        case 3: return player_melee_swing_side==1?0x119:0x11d;
        case 6: case 9: case 8: return player_melee_swing_side==1?0x11a:0x11e;
        }
        break;
    case 5: case 13: case 14:
        switch(player_action_substep){
        case 0: case 2:
            switch(player_attack_kind){
            case 4: return player_melee_swing_side==1?0x127:0x12b;
            case 5: return 0x12e;
            case 6: return 0x12f;
            }
            break;
        case 5: case 7:
            switch(player_attack_kind){
            case 5: return 0x132;
            case 6: return 0x133;
            }
            return player_melee_swing_side==1?0x130:0x131;
        case 3: return player_melee_swing_side==1?0x128:0x12c;
        case 6: case 9: case 8: return player_melee_swing_side==1?0x129:0x12d;
        }
        break;
    case 6:
        switch(player_action_substep){
        case 0: case 2:
            switch(player_attack_kind){
            case 4: return player_melee_swing_side==1?0x138:0x13c;
            case 5: return 0x143;
            case 6: return 0x13f;
            }
            break;
        case 5: case 7:
            switch(player_attack_kind){
            case 5: return 0x144;
            case 6: return 0x142;
            }
            return player_melee_swing_side==1?0x140:0x141;
        case 3: return player_melee_swing_side==1?0x139:0x13d;
        case 6: case 9: case 8: return player_melee_swing_side==1?0x13a:0x13e;
        }
        break;
    case 7:
        switch(player_action_substep){
        case 0: case 2:
            switch(player_attack_kind){
            case 4: return player_melee_swing_side==1?0x148:0x149;
            case 5: return 0x14a;
            }
            break;
        case 5: case 7:
            switch(player_attack_kind){
            case 5: return 0x14d;
            }
            return player_melee_swing_side==1?0x14b:0x14c;
        }
        break;
    case 8:
        switch(player_action_substep){
        case 6: return player_attack_contact_state==1?0x153:0x154;
        case 1: case 4: return 0x152;
        default: return 0x151;
        }
    case 9:
        switch(player_action_substep){
        case 0: case 2:
            switch(player_attack_kind){
            case 4: return player_melee_swing_side==1?0x15b:0x15f;
            case 5: return 0x162;
            case 6: return 0x163;
            }
            break;
        case 3: return player_melee_swing_side==1?0x15c:0x160;
        case 6: case 9: case 8: return player_melee_swing_side==1?0x15d:0x161;
        }
        break;
    case 10: return 0x168;
    case 11: return 0;
    default: return 0;
    }
    return 0;
}

/* SH3_RODATA 0x003bd870 */
int player_get_downed_attack_animation(void)
{
    int iVar1;

    switch(player_attack_id) {
    case 0x4d:
    case 0x4e:
    case 0x4f:
        iVar1 = 0x93;
        break;
    case 0x50:
    case 0x51:
    case 0x52:
        iVar1 = 0x94;
        break;
    default:
        iVar1 = 0;
    }
    return iVar1;
}

void player_store_eye_positions(void)
{
    extern Vector player_joint_29_eye_position;
    extern Vector player_joint_23_eye_position;
    Transform m;
    player_get_joint_matrix((float *)&m, 29);
    sh3_copy_quad(&player_joint_29_eye_position, &m.translation);
    player_get_joint_matrix((float *)&m, 23);
    sh3_copy_quad(&player_joint_23_eye_position, &m.translation);
}

void player_get_eye_matrices(Matrix *out, Matrix *other, Vector *direction, Vector *angles)
{
    extern Actor *volatile player_character;
    extern const Vector player_joint_29_eye_position;
    extern const Vector player_joint_23_eye_position;
    Vector localDirection;
    /* Untyped argument locals: their declaration order only selects address
       registers. The same applies to the small blocks below. */
    const void *reference;
    void *result;
    const void *from;
    Actor *actor;
    Matrix rotation;
    Vector offset, otherOffset;

    reference = &player_joint_29_eye_position;
    result = &offset;
    actor = player_character;
    from = &actor->position;
    localDirection = player_eye_forward_vector;
    sh3_xyz_sub(result, reference, from);
    {
        const void *other_reference;
        other_reference = &player_joint_23_eye_position;
        sh3_xyz_sub(&otherOffset, other_reference, &player_character->position);
    }
    sh3_offset4(&actor->torso_follow_angles, &actor->upper_body_angles, angles);
    sh3_vu_identity4(&rotation);
    math_angles_to_matrix(&rotation, angles);
    math_matrix_multiply(out, &player_character->world_matrix, &rotation);
    sh3_copy_matrix4(other, out);
    {
        const void *added;
        added = &offset;
        sh3_xyz_add(&out->row[3], &out->row[3], added);
    }
    {
        const void *added;
        added = &otherOffset;
        sh3_xyz_add(&other->row[3], &other->row[3], added);
    }
    angles->v[1] = math_wrap_angle(angles->v[1] + player_character->rotation.v[1]);
    sh3_vu_identity4(&rotation);
    math_angles_to_matrix(&rotation, angles);
    sh3_transform_vector(&localDirection, &rotation, direction);
}

void player_get_upper_body_angles(Vector *out)
{
    extern Vector *player_character;
    sh3_copy_quad(out, &player_character[37]);
}

void player_get_drip_point(Vector *dst)
{
    extern Context *player_character;
    Matrix rotation;
    Vector point = player_drip_point_offset;
    Matrix *model = &player_character->first_joint->transform;

    sh3_store_matrix4(model, &rotation);
    rotation.row[3].v[2] = 0.0f;
    rotation.row[3].v[1] = 0.0f;
    rotation.row[3].v[0] = 0.0f;
    sh3_vu_transform4(&point, &rotation, &point);
    point.v[0] += model->row[3].v[0];
    point.v[1] += model->row[3].v[1];
    point.v[2] += model->row[3].v[2];
    sh3_vu_transform4(dst, &player_character->world_matrix, &point);
}

void player_get_joint_matrix(float *out, unsigned index)
{
    extern Actor_132500 *player_character;
    int i;
    Actor_132500 *actor = player_character;
    Node *p = actor->first_joint;
    for (i = 0; i < index; ++i) p = p->next;
    math_matrix_multiply(out, &actor->world_matrix[0][0], &p->matrix[0][0]);
}

void player_get_joint_local_matrix(Transform_132580 *out, unsigned index)
{
    extern Model_132580 *player_character;
    int i;
    Node_132580 *node = player_character->first_joint;
    for (i = 0; i < index; ++i)
        node = node->next;
    sh3_copy_pair(&out->row[0], &node->transform.row[0]);
    sh3_copy_pair(&out->row[2], &node->transform.row[2]);
}

void player_attach_extra_joints(void) {
    extern Root *player_character;
    int i;
    Node_132620 *p = player_character->first_joint;
    for (i = 0; i < 0x2a; i++) {
        p = p->next;
    }
    if (player_detached_extra_joints != 0) {
        p->next = player_detached_extra_joints;
    }
}

void player_detach_extra_joints(void) {
    extern Root *player_character;
    int i;
    Node_132620 *p = player_character->first_joint;
    for (i = 0; i < 0x2a; i++) {
        p = p->next;
    }
    if (p->next != 0) {
        player_detached_extra_joints = p->next;
    }
    p->next = 0;
}

Item *player_find_animation_entry(unsigned int id) {
    int i;
    for (i = 0; player_searched_clip_table[i].id != 0; ++i) {
        if (player_searched_clip_table[i].id == id) {
            return &player_searched_clip_table[i];
        }
    }
    return 0;
}

void player_start_whole_animation(char *arg0, int arg1)
{
    extern void *player_character;
    void *uVar1;

    uVar1 = character_get_animation_data(player_character);
    character_start_animation(player_character,2,arg1,arg0,uVar1);
    uVar1 = character_get_animation_data(player_character);
    character_start_animation(player_character,1,arg1,arg0,uVar1);
}

void player_start_part_animation(int arg0,int arg1,int arg2)
{
    extern void *player_character;
    void *uVar1;

    uVar1 = character_get_animation_data(player_character);
    character_start_animation(player_character,arg1,arg2,(const void *)arg0,uVar1);
}

/* SH3_RODATA 0x003bd890 */
#define cur player_upper_clip_id
#define base (&player_basic_clip_table[cur-100])
#define alt (&player_weapon_clip_table[cur-200])
void player_update_upper_animation(void)
{
    extern int player_upper_action_flags;
    extern ID player_upper_clip_id;
    extern ID player_event_action;
    extern Work *player_character;
    extern ID player_lower_clip_id;
    Work *w=player_character;
    Entry *entry;
    int speed=4;
    Lookup ids=player_upper_action_animations;
    if(player_upper_has_action_flags(1)){
        player_shell_casing_was_ejected=0;
        player_previous_upper_clip_id=cur;
        memory_clear(&D_01d87d28,4);
        memory_clear(&D_01d87d34,4);
        cur=ids.v[player_upper_action];
        switch(player_upper_action){
        case 41:
            cur=player_lower_clip_id;
            if(!player_weapon_type && player_idle_seconds>=600.0f) entry=alt;
            else entry=base;
            break;
        case 7: cur=player_get_ready_weapon_animation(1); entry=alt; break;
        case 8: cur=player_get_aim_animation(); entry=alt; break;
        case 9: cur=player_get_put_down_animation(); entry=alt; break;
        case 28:
            if(!player_has_back_to_ledge) cur=131;
            else cur=132;
            entry=base;
            entry->flags=0;
            break;
        case 26: cur=player_get_ledge_balance_animation(); entry=base; break;
        case 27:
            if(!player_has_back_to_ledge) cur=127;
            else cur=130;
            entry=base;
            break;
        case 35: case 36:
            entry=(Entry *)player_find_animation_entry(cur=player_lower_clip_id);
            break;
        case 37:
            cur=player_get_attack_animation(1);
            switch(cur){
            case 236: case 235:
                switch(player_previous_upper_clip_id){
                case 226: case 218: case 138: case 139: case 140: case 141:
                    break;
                default: speed=2;
                }
                break;
            case 265: case 266: case 267: case 273:
                speed=2;
                break;
            case 281: case 285: case 282: case 286:
            case 296: case 300: case 297: case 301:
            case 313: case 317: case 314: case 318:
            case 348: case 352: case 349: case 353:
            case 339: case 340:
                speed=2;
                break;
            }
            entry=alt;
            break;
        case 45: cur=player_lower_clip_id; entry=base; break;
        case 40:
            if(player_approach_mode!=255){
                switch(player_approach_mode){
                case 2:
                    if(player_previous_approach_mode==1) speed=6;
                    entry=&player_basic_clip_table[cur=13];
                    break;
                case 1:
                    if(player_previous_approach_mode==2) speed=6;
                    entry=&player_basic_clip_table[cur=9];
                    break;
                case 0:
                    entry=&player_basic_clip_table[cur=1];
                    break;
                }
                player_previous_approach_mode=*(volatile unsigned char *)&player_approach_mode;
                break;
            }else{
                switch(player_event_action){
                case 15: entry=&player_weapon_clip_table[cur=(short)player_lower_clip_id-200]; break;
                case 14:
                    speed=2;
                    entry=(Entry *)player_find_animation_entry(cur=540-player_has_back_to_ledge);
                    break;
                case 1: case 2: case 3: entry=&player_basic_clip_table[cur=1]; break;
                case 4: entry=&player_basic_clip_table[cur=42]; break;
                case 5: entry=&player_basic_clip_table[cur=43]; break;
                case 6: entry=&player_basic_clip_table[cur=44]; break;
                case 7: entry=(Entry *)player_find_animation_entry(cur=537); entry->flags=0; break;
                case 9:
                    cur=player_get_ladder_bottom_animation();
                    entry=(Entry *)player_find_animation_entry(cur);
                    if(cur!=532) speed=2;
                    entry->flags=0;
                    break;
                case 10:
                    cur=player_get_ladder_top_animation();
                    entry=(Entry *)player_find_animation_entry(cur);
                    if(cur!=531) speed=2;
                    entry->flags=0;
                    break;
                default: entry=&player_unlisted_event_clip_table[cur-100];
                }
            }
            break;
        default:
            switch(player_get_upper_change_type()){
            case 0: speed=2; break;
            case 1: break;
            case 2: speed=6; break;
            }
            if(!player_upper_has_action_flags(4) || speed!=6) entry=base;
            else{
                player_upper_action_flags=0;
                flags_set_bits(&player_upper_action_flags, 1);
                return;
            }
        }
        player_start_part_animation((int)entry,1,speed);
    }else{
        switch(player_upper_action){
        case 38: case 18: case 19: case 20: case 23: break;
        case 8: case 9: case 7: case 37:
            if(!player_lower_has_action_flags(2) && player_upper_action==player_lower_action){
                w->b.frame=w->a.frame;
                w->b.progress=w->a.progress;
                w->b.range=w->a.range;
                w->b.index=w->a.index;
                w->b.value=w->a.value;
            }
            break;
        default:
            if(!player_upper_has_action_flags(2) && player_upper_action==player_lower_action){
                w->a.frame=w->b.frame;
                w->a.progress=w->b.progress;
                w->a.range=w->b.range;
                w->a.index=w->b.index;
                w->a.value=w->b.value;
            }
        }
    }
    player_upper_action_flags=0;
}
#undef cur
#undef base
#undef alt

/* SH3_RODATA 0x003bd8d0 */
#define cur player_lower_clip_id
#define base (&player_basic_clip_table[cur-100])
#define alt (&player_weapon_clip_table[cur-200])
void player_update_lower_animation(void)
{
    extern int player_lower_action_flags;
    extern ID player_previous_lower_clip_id;
    extern ID player_lower_clip_id;
    extern ID player_event_action;
    Entry *entry;
    int speed=4;
    Lookup ids=player_lower_action_animations;
    if(player_lower_has_action_flags(1)){
        player_previous_lower_clip_id=cur;
        cur=ids.v[player_lower_action];
        switch(player_lower_action){
        case 41:
            if(!player_weapon_type && player_idle_seconds>=600.0f){
                if(player_lower_action_step==2) cur=205;
                else cur=204;
                entry=alt;
            }else{
                cur=103;
                entry=&player_basic_clip_table[((volatile ID *)&cur)[0]-100];
            }
            break;
        case 7: cur=player_get_ready_weapon_animation(2); entry=alt; break;
        case 8: cur=player_get_aim_animation(); entry=alt; break;
        case 9: cur=player_get_put_down_animation(); entry=alt; break;
        case 28:
            if(!player_has_back_to_ledge) cur=131;
            else cur=132;
            entry=base;
            entry->flags=0;
            break;
        case 26: cur=player_get_ledge_balance_animation(); entry=base; break;
        case 27:
            if(!player_has_back_to_ledge) cur=127;
            else cur=130;
            entry=base;
            entry->flags=0;
            break;
        case 35: case 36:
            entry=(Entry *)player_find_animation_entry(cur=player_get_damage_animation());
            break;
        case 37:
            cur=player_get_attack_animation(2);
            switch(cur){
            case 236: case 235:
                switch(player_previous_lower_clip_id){
                case 226: case 218: case 138: case 139: case 140: case 141:
                    break;
                default: speed=2;
                }
                break;
            case 265: case 266: case 267: case 273:
                switch(player_previous_lower_action){
                case 8: case 37: speed=2; break;
                default: speed=4;
                }
                break;
            case 281: case 285: case 282: case 286:
            case 296: case 300: case 297: case 301:
            case 313: case 317: case 314: case 318:
            case 348: case 352: case 349: case 353:
            case 339: case 340:
            case 212: case 213: case 214: case 215: case 216: case 217:
                speed=2;
                break;
            }
            entry=alt;
            break;
        case 45: cur=player_get_downed_attack_animation(); entry=base; break;
        case 40:
            player_event_action_has_finished=0;
            switch(player_approach_mode){
            case 2:
                if(player_previous_approach_mode==1) speed=6;
                entry=&player_basic_clip_table[cur=13];
                break;
            case 1:
                if(player_previous_approach_mode==2) speed=6;
                entry=&player_basic_clip_table[cur=9];
                break;
            case 0:
                entry=&player_basic_clip_table[cur=1];
                break;
            case 255:
                switch(player_event_action){
                case 15: cur=player_get_reload_animation(); entry=alt; break;
                case 14:
                    speed=2;
                    entry=(Entry *)player_find_animation_entry(cur=540-player_has_back_to_ledge);
                    break;
                case 1: case 2: case 3: entry=&player_basic_clip_table[cur=1]; break;
                case 4: entry=&player_basic_clip_table[cur=42]; break;
                case 5: entry=&player_basic_clip_table[cur=43]; break;
                case 6: entry=&player_basic_clip_table[cur=44]; break;
                case 7: entry=(Entry *)player_find_animation_entry(cur=537); break;
                case 9:
                    cur=player_get_ladder_bottom_animation();
                    entry=(Entry *)player_find_animation_entry(cur);
                    if(cur!=532) speed=2;
                    break;
                case 10:
                    cur=player_get_ladder_top_animation();
                    entry=(Entry *)player_find_animation_entry(cur);
                    if(cur!=531) speed=2;
                    break;
                default: entry=&player_unlisted_event_clip_table[cur-100];
                }
                break;
            }
            entry->flags=0;
            break;
        default:
            switch(player_get_lower_change_type()){
            case 0: speed=2; break;
            case 1: break;
            case 2: speed=6; break;
            }
            if(!player_lower_has_action_flags(4) || speed!=6) entry=base;
            else{
                player_lower_action_flags=0;
                flags_set_bits(&player_lower_action_flags, 1);
                return;
            }
        }
        player_start_part_animation((int)entry,2,speed);
    }
    player_lower_action_flags=0;
}
#undef cur
#undef base
#undef alt

void player_update_animation(void)
{
    player_update_lower_animation();
    player_flag_lower_blend();
    player_update_upper_animation();
    player_flag_upper_blend();
}

void player_update_head_turn(Actor_133d10 *actor)
{
    extern unsigned short player_event_action;
    Vector point, difference, normal, facing;
    int track = 0;
    switch (player_upper_action) {
    case 1: case 41: case 26: case 27: case 28: case 30: case 35: case 36:
        break;
    case 37: case 38: case 7: case 8: case 9: case 42: case 43: case 44:
        if (player_look_target_character != 0)
            track = 1;
        break;
    case 40:
        switch (player_event_action) {
        case 3: case 1:
            if (player_look_point != 0)
                track = 1;
            break;
        }
        break;
    default:
        track = 1;
        break;
    }

    if (player_seconds_since_room_load < 3.0f)
        player_look_point = 0;
    if (track) {
        if (!player_is_view_button_held()) {
            if (player_look_target_character || player_look_point) {
                Focus *primary = player_battle_target;
                float *vertical;
                if (primary)
                    sh3_copy_quad(&point, &primary->body_center);
                else if (player_look_target_character)
                    sh3_copy_quad(&point, &player_look_target_character->body_center);
                else
                    sh3_copy_quad(&point, &player_look_point->position);

                difference.v[0] = point.v[0] - actor->body_center.v[0];
                *(vertical = &difference.v[1]) = point.v[1] - actor->body_center.v[1];
                difference.v[2] = point.v[2] - actor->body_center.v[2];
                player_head_yaw_goal = math_atan2_xy(difference.v[2], difference.v[0]) - actor->heading;
                player_head_pitch_goal = -math_atan2_xy(sh3_length_xz(difference.v), *vertical);
                player_head_pitch_goal = math_wrap_angle(player_head_pitch_goal);
                player_head_yaw_goal = math_wrap_angle(player_head_yaw_goal);
            } else {
                float projection;
                const float *axis;
                if (player_lower_ground_foot == 1)
                    sh3_transfer_quad(&player_joint_27_ground_normal, &normal);
                else
                    sh3_transfer_quad(&player_joint_21_ground_normal, &normal);
                facing = player_head_turn_zero_vector;
                facing.v[0] = math_sin(actor->heading);
                facing.v[2] = math_cos(actor->heading);
                projection = sh3_unary_abs(sh3_fpu_dot3((axis = normal.v, facing.v), axis));
                player_head_yaw_goal = 0.0f;
                player_head_pitch_goal = 0.4f * -projection;
                player_head_pitch_goal = math_wrap_angle(player_head_pitch_goal);
            }
        } else {
            switch (player_upper_action) {
            case 37:
                track = 0;
                break;
            default: {
            Controller *control;
            float cosine = math_sin(player_current_input->right_stick_angle);
            control = player_current_input;
            player_head_yaw_goal = control->right_stick_tilt * cosine;
            if (sh3_unary_abs(control->right_stick_angle) < 1.5707964f) {
                float sine = math_cos(control->right_stick_angle);
                player_head_pitch_goal = (0.65f * player_current_input->right_stick_tilt) * sine;
            } else {
                float sine = math_cos(control->right_stick_angle);
                player_head_pitch_goal = (0.4f * player_current_input->right_stick_tilt) * sine;
            }
            break;
            }
            }
        }
    }

    if (!track) {
        player_head_yaw_goal = 0.0f;
        player_head_pitch_goal = 0.0f;
    }
    player_turn_angle_in_range(&actor->pitch, player_head_pitch_goal, -0.4f, 0.65f, 10.0f);
    player_turn_angle_in_range(&actor->yaw, player_head_yaw_goal, -1.0f, 1.0f, 10.0f);
    actor->pitchOffset = 0.2f * actor->pitch;
    actor->yawOffset = 0.2f * actor->yaw;
    if (player_can_sweep_attack()) {
        actor->pitchOffset = 0.2f * actor->scriptedPitch;
        actor->yawOffset = 0.2f * actor->scriptedYaw;
    }
    actor->finalPitch = actor->pitchOffset;
    actor->finalYaw = actor->yawOffset;
}

static inline void turn_pitch(float lower, float speed, float target,
                              float upper, float *pitch)
{
    player_turn_angle_in_range(pitch, target, lower, upper, speed);
}
void player_update_aim_pitch(Actor_134230 *actor)
{
    Vector difference;
    Vector position;
    Focus *target;
    int track;

    player_aim_pitch_goal = 0.0f;
    switch (player_weapon_type) {
    case 1:
    case 15: {
        unsigned char tracking = 1;
        float upper, speed, lower;
        target = player_battle_target;
        player_aim_level = tracking;
        player_previous_aim_level = tracking;
        if (target != 0 && player_attack_target_state != -1) {
            const unsigned short *action = character_get_slot_animation_entry(actor, tracking);
            short frame = character_get_slot_animation_frame(actor, 1);
            if (*action != 0xde)
                track = 1;
            else if (5 < frame)
                track = 1;
            else
                track = 0;
            if (player_lower_action == 45)
                track = 0;
            if (track) {
                sh3_copy_quad(&position, &player_battle_target->body_center);
                difference.v[0] = position.v[0] - actor->position.v[0];
                difference.v[1] = position.v[1] - (-700.0f + actor->position.v[1]);
                difference.v[2] = position.v[2] - actor->position.v[2];
                player_aim_pitch_goal = -math_atan2_xy(sh3_length_xz(difference.v), difference.v[1]);
                player_aim_pitch_goal = math_wrap_angle(player_aim_pitch_goal);
            }
        }
        turn_pitch(lower = -1.0f, speed = 30.0f, player_aim_pitch_goal, upper = 1.0f, &actor->pitch);
        break;
    }
    case 2: {
        Focus *focus = player_battle_target;
        if (focus) {
            float *vertical;
            difference.v[0] = focus->body_center.v[0] - actor->position.v[0];
            difference.v[2] = focus->body_center.v[2] - actor->position.v[2];
            difference.v[1] = focus->body_center.v[1] - (-550.0f + actor->position.v[1]);
            player_aim_pitch_goal = -math_atan2_xy(sh3_length_xz(difference.v), *(vertical = &difference.v[1]));
            player_aim_pitch_goal = math_wrap_angle(player_aim_pitch_goal);
        }
        player_previous_aim_level = player_aim_level;
        if (player_aim_pitch_goal > 0.3f)
            player_aim_level = 2;
        else if (player_aim_pitch_goal < -0.48f)
            player_aim_level = 0;
        else
            player_aim_level = 1;
        break;
    }
    }
}

void player_update_upper_body_turn(Obj *o) {
    float s;
    float ang;

    if (player_can_sweep_attack() != 0) {
        float cosine = math_sin(player_current_input_alt->move_angle);
        Sub *sub = player_current_input_alt;
        player_upper_body_yaw_goal = sub->move_strength * cosine;
        ang = sub->move_angle;
        if (sh3_unary_abs(ang) < 1.5707964f) {
            float sine = math_cos(ang);
            player_upper_body_pitch_goal = (0.65f * player_current_input_alt->move_strength) * sine;
        } else {
            float sine = math_cos(ang);
            player_upper_body_pitch_goal = (0.6f * player_current_input_alt->move_strength) * sine;
        }
        if (player_weapon_type != 0) {
            player_upper_body_pitch_goal += 0.2f * math_random_float() - 0.1f;
            player_upper_body_yaw_goal += 0.2f * math_random_float() - 0.175f;
        }
        s = 7.5f;
    } else {
        player_upper_body_pitch_goal = 0.0f;
        player_upper_body_yaw_goal = 0.0f;
        s = 10.0f;
    }
    player_turn_angle_in_range(&o->f250, player_upper_body_pitch_goal, -0.6f, 0.65f, s);
    player_turn_angle_in_range(&o->f254, player_upper_body_yaw_goal, -1.0f, 1.0f, s);
}

/* SH3_RODATA 0x003bd910 */
void player_update_visible_parts(void)
{
    extern void *player_character;
    unsigned short *info=character_get_slot_animation_entry(player_character,1);
    unsigned short frame=character_get_slot_animation_frame(player_character,1);
    int flags,x,y,active;
    if(player_upper_has_action_flags(2)) return;
    flags=((inventory_owned_items_32>>2)&1)?32:0;
    x=12;
    y=13;
    active=1;
    switch(player_weapon_type){
    case 0: case 11: case 12: active=0; break;
    case 1: case 15: x=14; break;
    case 2: y=19; x=18; break;
    case 3: case 16: case 17: case 18: y=22; x=21; break;
    case 10: y=38; x=37; break;
    case 4: x=15; break;
    case 5: case 13: case 14: y=31; x=30; break;
    case 6: x=24; break;
    case 9: x=34; break;
    case 7: y=28; x=27; break;
    case 8: x=16; break;
    }
    switch(*info){
    case 0x8e: if(frame>5 && frame<12) y=13; break;
    case 0x8f: if(frame>5) y=13; break;
    case 0x90: if(frame<2) y=13; break;
    case 0x1ff: if(frame>2) y=13; break;
    case 0x205: if(frame<16) y=13; break;
    case 0x204: if(frame<13) y=13; break;
    case 0x201: case 0x203: case 0x1fe: case 0x200: case 0x202:
    case 0x20c: case 0x20d: case 0x20e: case 0x20f: case 0x210: case 0x211:
        y=13; break;
    case 0x8a: case 0x8b: case 0x8d: y=13; break;
    case 0x8c:
        switch(player_weapon_type){
        case 6: case 9: if(frame>1) y=25; break;
        case 5: case 13: case 14: case 7: case 2: case 3: case 16: case 17: case 18:
            if(frame<3) y=13;
            break;
        }
        break;
    case 0x10c:
        if(frame<25) y=13;
    case 0x112: if(frame<28) y=13; break;
    case 0x123: if(frame>0 && frame<7) y=13; break;
    case 0x125: if(frame>0 && frame<7) y=13; break;
    case 0x12f: if((frame>0 && frame<6)||(frame>23 && frame<29)) y=13; break;
    case 0x133: if(frame>6 && frame<13) y=13; break;
    case 0x134: if(frame>=6) y=25; break;
    case 0x136: if(frame<=0) y=25; break;
    case 0x135: case 0x137: case 0x138: case 0x139: case 0x13a: case 0x13b: case 0x13c:
    case 0x13d: case 0x13e: case 0x13f: case 0x140: case 0x141: case 0x142: case 0x143: case 0x144:
        y=25; break;
    case 0x157: if(frame>=6) y=35; break;
    case 0x164: if(frame>=31) y=35; break;
    case 0x159: if(frame<=0) y=35; break;
    case 0x158: case 0x15a: case 0x15b: case 0x15c: case 0x15d: case 0x15e:
    case 0x15f: case 0x160: case 0x161: case 0x163: case 0x162: y=35; break;
    case 0x219: if(frame<23) y=13; break;
    case 0x214:
        if(!active && ((frame>=3 && frame<=8)||frame>=13)) x=30;
        if(frame>=4) y=31;
        break;
    case 0x213:
        if(!active && frame>=14) x=30;
        if((frame>=9 && frame<=24)||frame>=27) y=31;
        break;
    case 0x216:
        if(!active && frame<=21) x=30;
        if(frame<=9 || (frame>=11 && frame<=20)) y=31;
        break;
    case 0x215:
        if(!active && frame>=4 && frame<=11) x=30;
        if(frame<=9) y=31;
        break;
    case 0x218:
        if(!active && (frame<=10 || frame>=17)) x=30;
        if(frame<=2 || frame>=7) y=31;
        break;
    case 0x217:
        if(!active && frame>=5) x=30;
        if(frame<=10 || frame>=16) y=31;
        break;
    case 0x21b: case 0x21c: y=13; break;
    }
    player_visible_other_hand_part=y;
    player_visible_body_part=5;
    player_visible_weapon_hand_part=x;
    player_visible_flashlight_part=flags;
    model_set_visible_parts(player_character, 5, y, x, flags);
}

void player_flag_upper_blend(void)
{
    extern int player_character;
    extern unsigned char player_upper_action_flags[];
    int value0;
    int result1;

    value0 = player_character;
    result1 = character_get_slot_animation_mode((void *)value0, 1);
    switch ((signed char)result1) {
    case 3:
    case 4:
        flags_set_bits(player_upper_action_flags, 2);
        break;
    case 5:
    case 6:
        flags_set_bits(player_upper_action_flags, 4);
        break;
    }
}

void player_flag_lower_blend(void)
{
    extern int player_character;
    extern unsigned char player_lower_action_flags[];
    int value0;
    int result1;

    value0 = player_character;
    result1 = character_get_slot_animation_mode((void *)value0, 2);
    switch ((signed char)result1) {
    case 3:
    case 4:
        flags_set_bits(player_lower_action_flags, 2);
        break;
    case 5:
    case 6:
        flags_set_bits(player_lower_action_flags, 4);
        break;
    }
}

void player_flag_animation_end(void)
{
    extern int player_character;
    extern unsigned char player_lower_action_flags[];
    extern unsigned char player_upper_action_flags[];
    int lVar1;

    lVar1 = character_is_slot_animation_finished((void *)player_character, 2);
    if (lVar1 != 0) {
        flags_set_bits((void *)player_lower_action_flags, 0x10);
    }
    lVar1 = character_is_slot_animation_finished((void *)player_character, 1);
    if (lVar1 != 0) {
        flags_set_bits((void *)player_upper_action_flags, 0x10);
    }
}

void player_flag_animation_loop(void)
{
    extern void *player_character;
    extern unsigned char player_lower_action_flags[];
    extern unsigned char player_upper_action_flags[];
    char *iVar1;

    iVar1 = character_get_slot_animation_entry(player_character,2);
    if (*(unsigned char *)(iVar1 + 10) != '\0') {
        flags_set_bits((void *)player_lower_action_flags, 8);
    }
    iVar1 = character_get_slot_animation_entry(player_character,1);
    if (*(unsigned char *)(iVar1 + 10) != '\0') {
        flags_set_bits((void *)player_upper_action_flags, 8);
    }
}

void player_set_animation_table(int unused1) {
     player_searched_clip_table = (Item *)(&player_special_clip_table); }
