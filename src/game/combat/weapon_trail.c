/* combat/weapon_trail: 0x0018bb80 to 0x0018c5b0. The grouping is likely. */

#include "character.h"
#include "vector.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/vu-transform-v1.h"
#include "game/combat/weapon_trail.h"
#include "game/effect/effect_requests.h"
#include "game/effect/effect_system.h"
#include "game/effect/shell_casing.h"
#include "game/effect/special_weapon_effects.h"
#include "game/effect/water_surface_29ac70.h"


typedef struct {
    char reserved[16];
    Matrix transform;
} JointView;
typedef struct {
    char reserved[0x1ce0];
    JointView first;
    char unknown[0x170];
    JointView second;
} Skeleton;
/* Field names and callback types inferred. 001ddaf0 selects an internal pointer for mode 1, so no third argument is supplied. */

typedef struct {
    Vector point[2];
} LocalPoints;
typedef float Vector_18bce0[4] __attribute__((aligned(16)));
typedef Vector_18bce0 Matrix_18bce0[4];
typedef struct {
    char header[0x10];
    Matrix_18bce0 pose;
    char trailing[0x90];
} Joint_18bce0;
typedef struct {
    char reserved00[0x12];
    short cutscene_track;
    char reserved14[0x2c];
    Matrix_18bce0 world_matrix;
    Joint_18bce0 *first_joint;
} Model;
typedef struct { int ids[22]; } Selection;
typedef struct {
    int id;
    char reserved[12];
    Vector start, end, previousStart, previousEnd;
    int first, second, flags;
} Segment;
typedef struct {
    int id;
    char reserved[12];
    Vector now, before;
    int joint, flags;
} JointTrace;
typedef struct { int start, end; } JointPair;
typedef struct { JointPair pair[6]; } Selection_18bfb0;

extern void math_matrix_multiply(Matrix_18bce0 *, const Matrix_18bce0 *, const Matrix_18bce0 *);
extern void player_weapon_get_blade_segment(Vector_18bce0 *, Vector_18bce0 *);
extern int character_get_slot_animation_frame(Character *,int);
extern void *character_get_slot_animation_entry(Character *, int);
extern float effect_get_ground_height(float *,float,float);
extern void water_contact_test_point(JointTrace *, int);
extern void water_contact_test_segment(Segment *, int);
extern int player_contact_history_bank;
extern const LocalPoints player_extra_contact_point_offsets;
extern const Selection player_contact_joint_table;
extern const Selection_18bfb0 player_contact_segment_table;
extern int player_upper_action;
extern int player_lower_action;
extern float player_floor_or_water_height;
extern float player_is_over_water[];
extern unsigned char player_weapon_blade_is_underwater;
extern unsigned short player_shell_casing_was_ejected;
extern unsigned short player_mirror_axis;
extern unsigned char player_weapon_type;
extern unsigned char player_is_reacting_to_damage;
extern unsigned char player_special_weapon_mode;
extern Character *player_character;

/* Callers must select joint 0 or 1. */
void player_get_extra_contact_point(Vector *out, int jointIndex)
{
    LocalPoints local = player_extra_contact_point_offsets;
    Vector position;
    Matrix transform;
    const JointView *joint;
    const Matrix *world;

    switch (jointIndex) {
    case 0:
        joint = &(*(Skeleton **)&player_character->first_joint)->first;
        sh3_copy_matrix4(&transform, &joint->transform);
        break;
    case 1:
        joint = &(*(Skeleton **)&player_character->first_joint)->second;
        sh3_copy_matrix4(&transform, &joint->transform);
        break;
    }
    transform.row[3].v[2] = 0.0f;
    transform.row[3].v[1] = 0.0f;
    transform.row[3].v[0] = 0.0f;
    sh3_transform_vector(&local.point[jointIndex], &transform, &position);
    world = &player_character->world_matrix;
    position.v[0] += joint->transform.row[3].v[0];
    position.v[1] += joint->transform.row[3].v[1];
    position.v[2] += joint->transform.row[3].v[2];
    sh3_transform_vector(&position, world, out);
}

void player_record_contact_points(void)
{
    extern Vector_18bce0 player_contact_point_history[2][24];
    extern Vector_18bce0 player_weapon_blade_history[2][2];
    Matrix_18bce0 world;
    Selection selection __attribute__((aligned(16))) = player_contact_joint_table;
    int joint, idOffset, jointOffset;
    int currentJoint, currentIdOffset, currentJointOffset, currentDestOffset;
    int bank = player_contact_history_bank;

    if (bank == -1) {
        player_contact_history_bank = 0;

        for (joint = 0, idOffset = 0, jointOffset = 0, currentJoint = 0;
             joint < 43; ++joint, jointOffset += sizeof(Joint_18bce0)) {
            if (joint == *(int *)((char *)&selection + idOffset)) {
                Model *model = ((Model *)player_character);
                const Joint_18bce0 *bone = (const Joint_18bce0 *)((const char *)model->first_joint + jointOffset);
                math_matrix_multiply(&world, &model->world_matrix, &bone->pose);
                sh3_copy_quad((char *)player_contact_point_history + currentJoint + sizeof(player_contact_point_history[0]), &world[3]);
                idOffset += sizeof(int);
                currentJoint += sizeof(Vector_18bce0);

            }
        }
        player_get_extra_contact_point((Vector *)(&player_contact_point_history[1][22]), 0);
        player_get_extra_contact_point((Vector *)(&player_contact_point_history[1][23]), 1);
        if (((Model *)player_character)->cutscene_track == -1) {
            switch (player_weapon_type) {
            case 0:
            case 11:
            case 12:
                break;
            default:
                player_weapon_get_blade_segment(&player_weapon_blade_history[1][0], &player_weapon_blade_history[1][1]);
                break;
            }
        }
    } else {
        player_contact_history_bank = !bank;
    }

    for (currentJoint = 0, currentIdOffset = 0, currentJointOffset = 0, currentDestOffset = 0;
         currentJoint < 43; ++currentJoint, currentJointOffset += sizeof(Joint_18bce0)) {
        if (currentJoint == *(int *)((char *)&selection + currentIdOffset)) {
            Model *model = ((Model *)player_character);
            const Joint_18bce0 *bone = (const Joint_18bce0 *)((const char *)model->first_joint + currentJointOffset);
            math_matrix_multiply(&world, &model->world_matrix, &bone->pose);
            sh3_copy_quad((char *)player_contact_point_history[player_contact_history_bank] + currentDestOffset, &world[3]);
            currentIdOffset += sizeof(int);
            currentDestOffset += sizeof(Vector_18bce0);
        }
    }
    player_get_extra_contact_point((Vector *)(&player_contact_point_history[player_contact_history_bank][22]), 0);
    player_get_extra_contact_point((Vector *)(&player_contact_point_history[player_contact_history_bank][23]), 1);
    if (((Model *)player_character)->cutscene_track == -1) {
        switch (player_weapon_type) {
        case 0:
        case 11:
        case 12:
            break;
        default:
            player_weapon_get_blade_segment(&player_weapon_blade_history[player_contact_history_bank][0], &player_weapon_blade_history[player_contact_history_bank][1]);
            break;
        }
    }
}

void player_update_water_contact(void)
{
    extern Vector player_contact_point_history[2][24];
    extern Vector player_weapon_blade_history[2][2];
    Segment segment;
    JointTrace trace;
    const unsigned short *action = character_get_slot_animation_entry(player_character, 2);
    Selection_18bfb0 selection __attribute__((aligned(16))) = player_contact_segment_table;
    int index, previous, bank;

    player_record_contact_points();
    if (player_character->cutscene_track == -1) {
        switch (*action) {
        case 0x83:
        case 0x84:
            trace.flags = 4;
            break;
        case 0x1fe:
        case 0x20c:
        case 0x20e:
            trace.flags = 9;
            break;
        case 0x1ff:
        case 0x20d:
        case 0x20f:
            trace.flags = 8;
            break;
        case 0x204:
            trace.flags = 11;
            break;
        case 0x205:
            trace.flags = 10;
            break;
        case 0x219:
            trace.flags = 5;
            break;
        default:
            switch (player_lower_action) {
            case 0xa:
            case 0x12:
                segment.flags = 0;
                break;
            case 0x15:
            case 0x16:
            case 0x17:
                segment.flags = 1;
                break;
            case 0xd:
            case 0xe:
            case 0xf:
                segment.flags = 2;
                break;
            case 0xb:
            case 0xc:
            case 0x10:
            case 0x11:
            case 0x13:
            case 0x14:
                segment.flags = 3;
                break;
            case 1:
            case 2:
            case 3:
            case 7:
            case 8:
            case 9:
            case 0x26:
            case 0x2a:
            case 0x2b:
            case 0x2c:
                segment.flags = 6;
                break;
            case 0x25:
            case 0x2d:
                segment.flags = 7;
                break;
            default:
                segment.flags = 13;
                break;
            }
            break;
        }
    } else {
        segment.flags = 13;
    }

    bank = player_contact_history_bank;
    previous = 1 - bank;
    for (index = 0; index < 6; ++index) {
        segment.first = selection.pair[index].start;
        segment.second = selection.pair[index].end;
        sh3_copy_quad(&segment.start, &player_contact_point_history[bank][segment.first]);
        sh3_copy_quad(&segment.end, &player_contact_point_history[bank][segment.second]);
        sh3_copy_quad(&segment.previousStart, &player_contact_point_history[previous][segment.first]);
        sh3_copy_quad(&segment.previousEnd, &player_contact_point_history[previous][segment.second]);
        water_contact_test_segment(&segment, 1);
    }

    if (player_character->cutscene_track == -1) {
        player_weapon_blade_is_underwater = 0;
        switch (player_weapon_type) {
        case 0:
        case 11:
        case 12:
            break;
        default:
            switch (player_weapon_type) {
            case 4:
            case 8:
            case 6:
            case 5:
            case 13:
            case 14:
            case 7:
                if (player_floor_or_water_height < player_weapon_blade_history[bank][1].v[1]) {
                    player_weapon_blade_is_underwater = 1;
                }
                break;
            }
            segment.flags = 12;
            segment.first = 0;
            segment.second = 1;
            sh3_copy_quad(&segment.start, &player_weapon_blade_history[bank][segment.first]);
            sh3_copy_quad(&segment.end, &player_weapon_blade_history[bank][segment.second]);
            sh3_copy_quad(&segment.previousStart, &player_weapon_blade_history[previous][segment.first]);
            sh3_copy_quad(&segment.previousEnd, &player_weapon_blade_history[previous][segment.second]);
            water_contact_test_segment(&segment, 1);
            break;
        }
    }

    for (index = 0; index < 24; ++index) {
        switch (index) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 10:
        case 13:
            break;
        default:
            sh3_transfer_quad(&player_contact_point_history[bank][index], &trace.now);
            sh3_transfer_quad(&player_contact_point_history[previous][index], &trace.before);
            trace.joint = index;
            water_contact_test_point(&trace, 1);
            break;
        }
    }
}

void player_update_action_effects(Character *actor)
{
    unsigned short *info=character_get_slot_animation_entry(player_character,1);
    short target=-1;
    short frame=character_get_slot_animation_frame(player_character,1);
    switch(player_upper_action){
    case 0x25:
        switch(player_weapon_type){
        case 1: case 0xf:
            switch(*info){
            case 0xec: target=6; break;
            case 0xf0: case 0xe8: case 0xef: case 0xeb: case 0xe7: target=1; break;
            }
            break;
        case 2:
            switch(*info){
            case 0x10c: break;
            default: target=20; break;
            }
            break;
        case 3: case 0x10: case 0x11: case 0x12:
            if(*info==0x111) target=0;
            break;
        }
        break;
    }
    if(target>=0 && frame>=target){
        if(!player_shell_casing_was_ejected) effect_request_shell_casing(player_weapon_type);
        player_shell_casing_was_ejected=1;
    }
    if(actor->damage.attack && player_is_reacting_to_damage){
        switch(actor->damage.attack){
        case 0xd9: case 0xda: case 0xdd: case 0xde: case 0xdf: case 0x64: case 0xc9: break;
        default:
            effect_request_blood_hit(actor->damage.position.v,actor->damage.direction.v,actor,0);
            player_action_effects_hook_empty(0,0,0);
        }
    }
    player_floor_or_water_height=effect_get_ground_height(player_is_over_water,player_character->position.v[0],player_character->position.v[2]);
    if(effect_class_is_available(0x29)) player_update_water_contact();
    special_weapon_reset_draw_flag();
    if(player_special_weapon_mode){
        if(!player_mirror_axis){
            switch(player_upper_action){
            case 7: case 0x12: case 0x17: case 0x13: case 0x14: case 8: case 0x25: case 0x2a: case 0x2c: case 0x2b: case 0x26:
                special_weapon_start_charge(player_special_weapon_mode);
                break;
            default: special_weapon_stop_charge(); break;
            }
            if(player_upper_action!=0x25) special_weapon_stop_attack();
        }
    } else {
        special_weapon_stop_charge();
        special_weapon_stop_attack();
    }
}
