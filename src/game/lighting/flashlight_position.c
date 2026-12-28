/* lighting/flashlight_position: 0x00190dd0 to 0x001916a0. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/lighting/flashlight_position.h"
#include "game/combat/battle_interface.h"
#include "game/player/player_value_helpers.h"

typedef struct Joint Joint;
typedef struct Object Object;

/* Provisional model links and camera-vector fields, based on observed offsets. */

struct Joint {
    int reserved;
    Joint *child;
    Matrix matrix;
};
struct Object {
    Matrix reserved;
    Matrix world_matrix;
    Joint *first_joint;
};

extern void sceVu0ApplyMatrix(Vector *, const Matrix *, const Vector *);
extern void sceVu0Normalize(Vector *, const Vector *);
extern int player_is_view_button_held(Vector *);
extern void player_get_head_pitch(float *);
extern void player_get_head_yaw(float *);
extern void math_matrix_rotate_x(Matrix *, const Matrix *, float);
extern void math_matrix_rotate_y(Matrix *, const Matrix *, float);
extern void math_matrix_rotate_z(Matrix *, const Matrix *, float);
extern Vector flashlight_initial_lamp_angles;
extern float player_frame_seconds;
extern int player_lower_action;
extern float flashlight_horizontal_lamp_blend;
extern float flashlight_vertical_lamp_blend;
extern float flashlight_view_pitch;
extern float flashlight_view_yaw;
extern float flashlight_view_pitch_goal;
extern float flashlight_view_yaw_goal;
extern unsigned short player_event_action;
extern unsigned char player_combat_action_is_active;
extern unsigned char player_death_state;
extern Object *player_character;

void flashlight_update_lamp(void)
{
    extern Vector flashlight_lamp_position;
    extern Vector flashlight_lamp_direction;
    Matrix identity, world, local;
    Vector point, end, angles;
    Matrix rotation;
    Object *object = player_character;
    if (object) {
        /* The fifth link of the chain is itself the joint record. How the walk is
           split into steps is a guess that only affects registers. */
        union { Joint *link; Joint *joint; } node;
        Joint *link = object->first_joint;
        sh3_copy_matrix4(&world, &object->world_matrix);
        node.link = link->child->child;
        node.link = node.link->child;
        node.link = node.link->child;
        sh3_copy_matrix4(&local, &node.joint->matrix);
        local.row[3].v[3] = 1.0f;
        local.row[3].v[2] = 0.0f;
        local.row[3].v[1] = 0.0f;
        local.row[3].v[0] = 0.0f;
        point.v[0] = 20.0f;
        point.v[1] = -43.0f;
        point.v[2] = 86.0f;
        point.v[3] = 0.0f;
        sceVu0ApplyMatrix(&point, &local, &point);
        point.v[0] += node.joint->matrix.row[3].v[0];
        point.v[1] += node.joint->matrix.row[3].v[1];
        point.v[2] += node.joint->matrix.row[3].v[2];
        point.v[3] = node.joint->matrix.row[3].v[3];
        sceVu0ApplyMatrix(&flashlight_lamp_position, &world, &point);
        end.v[0] = -481.0f;
        end.v[1] = -10.0f;
        end.v[2] = 1203.0f;
        end.v[3] = 0.0f;
        sceVu0ApplyMatrix(&end, &local, &end);
        end.v[0] += node.joint->matrix.row[3].v[0];
        end.v[1] += node.joint->matrix.row[3].v[1];
        end.v[2] += node.joint->matrix.row[3].v[2];
        end.v[3] = 1.0f;
        sh3_copy_quad(&flashlight_lamp_direction, &end);
        if (player_is_view_button_held(&flashlight_lamp_direction)) {
            player_get_head_pitch(&flashlight_view_pitch_goal);
            flashlight_view_pitch_goal = -flashlight_view_pitch_goal;
            player_get_head_yaw(&flashlight_view_yaw_goal);
        } else {
            flashlight_view_pitch_goal = 0.0f;
            flashlight_view_yaw_goal = 0.0f;
        }
        player_turn_angle_in_range(&flashlight_view_pitch, flashlight_view_pitch_goal, -3.1415927f, 3.1415927f, 30.0f);
        player_turn_angle_in_range(&flashlight_view_yaw, flashlight_view_yaw_goal, -3.1415927f, 3.1415927f, 30.0f);
        angles = flashlight_initial_lamp_angles;
        angles.v[0] = -flashlight_view_pitch;
        angles.v[1] = flashlight_view_yaw;
        sh3_vu_identity4(&identity);
        math_matrix_rotate_z(&rotation, &identity, angles.v[2]);
        math_matrix_rotate_x(&rotation, &rotation, angles.v[0]);
        math_matrix_rotate_y(&rotation, &rotation, angles.v[1]);
        sh3_vu_transform4(&flashlight_lamp_direction, &rotation, &flashlight_lamp_direction);
        sceVu0ApplyMatrix(&flashlight_lamp_direction, &world, &flashlight_lamp_direction);
        flashlight_lamp_direction.v[0] -= flashlight_lamp_position.v[0];
        flashlight_lamp_direction.v[1] -= flashlight_lamp_position.v[1];
        flashlight_lamp_direction.v[2] -= flashlight_lamp_position.v[2];
        sceVu0Normalize(&flashlight_lamp_direction, &flashlight_lamp_direction);
    }
}

void flashlight_update_light(int keepDirection)
{
    extern Vector flashlight_light_position;
    extern Vector flashlight_light_direction;
    extern Vector flashlight_lamp_direction;
    Matrix world, local;
    Vector point, end;
    float *endY, *endZ, *endW;
    float *y, *z, *w;
    float time, horizontal, vertical, inverse, one;
    Object *model = player_character;
    Joint *joint;
    Joint *link;

    if (!model) {
        return;
    }

    link = model->first_joint;
    sh3_copy_matrix4(&world, &model->world_matrix);
    joint = link->child->child->child->child;
    sh3_copy_matrix4(&local, &joint->matrix);
    local.row[3].v[3] = 1.0f;
    point.v[0] = 78.0f;
    y = &point.v[1];
    z = &point.v[2];
    local.row[3].v[2] = 0.0f;
    local.row[3].v[1] = 0.0f;
    w = &point.v[3];
    local.row[3].v[0] = 0.0f;
    *y = 0.0f;
    *z = -158.0f;
    *w = 0.0f;
    sceVu0ApplyMatrix(&point, &local, &point);
    point.v[0] += joint->matrix.row[3].v[0];
    *y += joint->matrix.row[3].v[1];
    *z += joint->matrix.row[3].v[2];
    *w = joint->matrix.row[3].v[3];
    sceVu0ApplyMatrix(&flashlight_light_position, &world, &point);

    if (keepDirection) {
        sh3_transfer_quad(&flashlight_lamp_direction, &flashlight_light_direction);
        return;
    }

    end.v[0] = 0.0f;
    endY = &end.v[1];
    *endY = 0.0f;
    endW = &end.v[3];
    *(endZ = &end.v[2]) = 146.0f;
    *endW = 0.0f;
    switch (player_lower_action) {
    case 40:
        switch (player_event_action) {
        case 8:
        case 9:
        case 10:
            sceVu0ApplyMatrix(&end, &local, &end);
            end.v[0] += joint->matrix.row[3].v[0];
            *endY += joint->matrix.row[3].v[1];
            *endZ += joint->matrix.row[3].v[2];
            *endW = 1.0f;
            sh3_copy_quad(&flashlight_light_direction, &end);
            sceVu0ApplyMatrix(&flashlight_light_direction, &world, &flashlight_light_direction);
            flashlight_light_direction.v[0] -= flashlight_light_position.v[0];
            flashlight_light_direction.v[1] -= flashlight_light_position.v[1];
            flashlight_light_direction.v[2] -= flashlight_light_position.v[2];
            break;
        default:
            sceVu0ApplyMatrix(&flashlight_light_direction, &player_character->world_matrix, &end);
            flashlight_light_direction.v[3] = 1.0f;
            break;
        }
        break;
    default:
        sceVu0ApplyMatrix(&flashlight_light_direction, &player_character->world_matrix, &end);
        flashlight_light_direction.v[3] = 1.0f;
    }

    sceVu0Normalize(&flashlight_light_direction, &flashlight_light_direction);
    time = 2.0f * player_frame_seconds;
    if (battle_is_player_downed() || battle_is_player_being_knocked_down() || player_death_state) {
        vertical = horizontal = 0.75f;
    } else if (!player_combat_action_is_active) {
        horizontal = 0.4f;
        vertical = 0.6f;
    } else {
        horizontal = 0.2f;
        vertical = 0.15f;
    }
    player_step_value(&flashlight_horizontal_lamp_blend, horizontal, time);
    player_step_value(&flashlight_vertical_lamp_blend, vertical, time);

    flashlight_light_position.v[3] = one = 1.0f;
    inverse = one - flashlight_horizontal_lamp_blend;
    flashlight_light_direction.v[0] = flashlight_light_direction.v[0] * inverse + flashlight_lamp_direction.v[0] * flashlight_horizontal_lamp_blend;
    flashlight_light_direction.v[2] = flashlight_light_direction.v[2] * inverse + flashlight_lamp_direction.v[2] * flashlight_horizontal_lamp_blend;
    flashlight_light_direction.v[1] = flashlight_light_direction.v[1] * (one - flashlight_vertical_lamp_blend) + flashlight_lamp_direction.v[1] * flashlight_vertical_lamp_blend;
    sceVu0Normalize(&flashlight_light_direction, &flashlight_light_direction);
}

/* All four destinations are 16-byte aligned. Callers supply aligned quads. */
void flashlight_set_position(const Quad *first, const Quad *second)
{
    extern Quad flashlight_lamp_position;
    extern Quad flashlight_lamp_direction;
    extern Quad flashlight_light_position;
    extern Quad flashlight_light_direction;
    sh3_copy_quad(&flashlight_lamp_position, first);
    sh3_copy_quad(&flashlight_lamp_direction, second);
    sh3_copy_quad(&flashlight_light_position, first);
    sh3_copy_quad(&flashlight_light_direction, second);
}

/* Both outputs and both static vectors are 16-byte aligned. */
void flashlight_get_light(Vector *first, Vector *second)
{
    extern const Vector flashlight_light_position;
    extern const Vector flashlight_light_direction;
    sh3_copy_quad(first, &flashlight_light_position);
    sh3_copy_quad(second, &flashlight_light_direction);
}

/* Both outputs and both static vectors are 16-byte aligned. */
void flashlight_get_lamp(Vector *first, Vector *second)
{
    extern const Vector flashlight_lamp_position;
    extern const Vector flashlight_lamp_direction;
    sh3_copy_quad(first, &flashlight_lamp_position);
    sh3_copy_quad(second, &flashlight_lamp_direction);
}

void flashlight_update(void)
{
    if ((*(unsigned *)(((int)player_character) + 4) & 0x200) == 0) {
        flashlight_update_lamp();
        flashlight_update_light(0);
    }
}

void flashlight_update_cutscene(void)
{
    if ((*(unsigned *)(((int)player_character) + 4) & 0x200) == 0) {
        flashlight_update_lamp();
        flashlight_update_light(1);
    }
}
