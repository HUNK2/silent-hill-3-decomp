/* combat/player_weapon: 0x001a7af0 to 0x001a9030. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-position-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-rigid-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/combat/player_weapon.h"
#include "game/inventory/inventory.h"
#include "game/main/frame_time.h"
#include "game/player/player_mirror.h"
#include "game/save/game_data.h"

typedef struct Node Node;
typedef struct Entity Entity;

/* Field meaning and linked declarations are provisional. */
typedef struct { int unknown[2]; int phase; } Object;
/* Matrix and scene fields are provisional. The vector outputs are 16-byte aligned. */
/* The mode selects a joint in the current actor's linked joint array. */

struct Node {
    unsigned int unused;
    Node *parent;
    unsigned char pad8[8];
    Matrix matrix;
    Vector translation;
    Matrix world;
};
struct Entity {
    char pad0[8];
    int update_step;
    char reserved0c[0x14];
    Vector position;
    char reserved30[0x4];
    float f34;
    Matrix world_matrix;
    Node *first_joint;
};
typedef struct { Vector defaults, alternate, second; } DirectionTable;
typedef struct Joint Joint;
struct Joint {
    int reserved;
    const Joint *next;
    Matrix transform;
};
typedef struct {
    unsigned char reserved[64];
    Matrix world_matrix;
    const Joint *first_joint;
} Actor;
/* The caller selects a 32-bit entry from the 76-byte table. */
typedef union {
    int value[19];
    struct { int words[18]; float final; } layout;
} Table;

typedef union {
    __int128 quads[4];
    float factors[16];
} Factors;
typedef struct {
    float factors[16];
    unsigned long long middle __attribute__((aligned(4)));
    float last;
} Table_1a8e10;

extern void sceVu0ApplyMatrix(Vector *, const Matrix *, const Vector *);
extern Entity *character_find(short, short);
extern void player_get_joint_local_matrix(Matrix *, int);
extern void skeleton_copy_source_pose(Object *, float);
extern unsigned char player_get_weapon(void);
extern void math_matrix_multiply(Matrix *, const Matrix *, const Matrix *);
extern void player_weapon_get_point(Vector *position, Vector *direction, int mode);
extern void character_set_animation_disabled(Object *, int);
extern void character_set_mirrored(Entity *, int);
extern void character_set_update_callback(void *, void (*)(void *));
extern void character_set_cutscene_callback(void *, void (*)(void *));
extern const DirectionTable player_weapon_point_offsets;
extern const Matrix player_limb_attack_ray_offsets;
extern const Table player_weapon_item_id_table;
extern Table_1a8e10 player_weapon_blade_length_table;
extern const Actor *player_character;
extern float player_weapon_beam_extension;
extern unsigned short player_weapon_loaded_rounds;
extern unsigned char player_weapon_type_alt;
extern volatile unsigned char player_weapon_type;
extern unsigned char player_melee_chain_step;
extern signed char player_attack_target_state;
extern signed char player_melee_swing_side;
extern Vector player_weapon_line_end;
extern Vector player_weapon_joint_position;
extern float player_weapon_muzzle_flash;
extern float player_weapon_muzzle_flash;

void player_weapon_model_update(void *input)
{
    Object *object = input;
    switch (object->phase) {
    case 0:
        character_set_animation_disabled(object, 1);
        skeleton_copy_source_pose(object, 1.0f);
        ++object->phase;
        break;
    case 1:
        break;
    }
}

void player_weapon_attach_to_hand(Entity *object, int id)
{
    Matrix local, inverse, product, saved;
    Entity *reference;

    if (!object)
        return;

    player_get_joint_local_matrix(&local, 41);
    sh3_copy_matrix4(&object->first_joint->matrix, &local);
    sh3_copy_quad(&object->first_joint->translation, &local.row[3]);

    reference = character_find((short)id, -1);
    sh3_position_copy_transform(&object->world_matrix, &reference->world_matrix, &object->position);

    sh3_copy_matrix4(&saved, &object->first_joint->parent->world);
    sh3_vu_scale4(&object->first_joint->parent->world.row[0], &object->first_joint->parent->world.row[0], player_weapon_beam_extension);
    sh3_copy_matrix4(&local, &object->first_joint->world);
    sh3_rigid_inverse(&inverse, &local);

    sh3_copy_matrix4(&local, &object->first_joint->parent->world);
    math_matrix_multiply(&product, &inverse, &local);
    math_matrix_multiply(&object->first_joint->parent->matrix, &object->first_joint->matrix, &product);
    sh3_copy_quad(&object->first_joint->parent->translation, &object->first_joint->parent->matrix.row[3]);
    sh3_copy_matrix4(&object->first_joint->parent->world, &saved);
}

void player_weapon_get_point(Vector *position, Vector *direction, int mode)
{
    Matrix outer, inner;
    DirectionTable directions = player_weapon_point_offsets;
    Entity *entity = character_find(player_get_weapon() + 0x800, -1);
    Node *node;
    if (!entity)
        return;
    sh3_copy_matrix4(&outer, &entity->world_matrix);
    node = entity->first_joint;
    switch (mode) {
    case 0:
        sh3_copy_matrix4(&inner, &node->matrix);
        sh3_copy_quad(&player_weapon_joint_position, &node->matrix.row[3]);
        break;
    case 1:
        sh3_copy_matrix4(&inner, &node->parent->matrix);
        sh3_copy_quad(&player_weapon_joint_position, &node->parent->matrix.row[3]);
        break;
    }
    inner.row[3].v[2] = 0;
    inner.row[3].v[1] = 0;
    inner.row[3].v[0] = 0;
    inner.row[3].v[3] = 1;
    sceVu0ApplyMatrix(position, &outer, &player_weapon_joint_position);

    switch (mode) {
    case 0:
        sh3_copy_matrix4(&inner, &node->matrix);
        sh3_copy_quad(&player_weapon_line_end, &node->parent->matrix.row[3]);
        inner.row[3].v[2] = 0;
        inner.row[3].v[1] = 0;
        inner.row[3].v[0] = 0;
        inner.row[3].v[3] = 1;
        break;
    case 1: {
        unsigned scene = player_weapon_type_alt;
        if (scene == 2)
            goto second;
        if (scene == 0x12)
            goto alternate;
        if (scene == 0x11)
            goto alternate;
        if (scene == 0x10)
            goto alternate;
        if (scene == 3)
            goto alternate;
        if (scene == 0xf)
            goto alternate;
        switch (scene) {
        case 1:
            goto alternate;
        default:
            goto standard;
        }
alternate:
        sh3_transfer_quad(&directions.alternate, &player_weapon_line_end);
        goto transform;
second:
        sh3_transfer_quad(&directions.second, &player_weapon_line_end);
        goto transform;
standard:
        sh3_transfer_quad(&directions.defaults, &player_weapon_line_end);
transform:
        sh3_vu_transform4(&player_weapon_line_end, &inner, &player_weapon_line_end);
        player_weapon_line_end.v[0] += node->parent->matrix.row[3].v[0];
        player_weapon_line_end.v[1] += node->parent->matrix.row[3].v[1];
        player_weapon_line_end.v[2] += node->parent->matrix.row[3].v[2];
        player_weapon_line_end.v[3] = node->parent->matrix.row[3].v[3];
        break;
    }
    }
    sh3_vu_transform4(&player_weapon_line_end, &outer, &player_weapon_line_end);
    sh3_vu_sub4(direction, &player_weapon_line_end, position);
    sh3_vu_normalize3(direction, direction);
}

void player_get_limb_attack_ray(Vector *origin, Vector *direction, int mode)
{
    int jointIndex;
    Vector start, endpoint;
    Matrix actorMatrix, jointMatrix;
    Matrix offsets = player_limb_attack_ray_offsets;
    const Joint *joint;
    int i;

    sh3_copy_matrix4(&actorMatrix, &player_character->world_matrix);
    joint = player_character->first_joint;
    switch (mode) {
    case 0: jointIndex = 0x23; break;
    case 2: jointIndex = 0x1b; break;
    case 1: jointIndex = 0x21; break;
    case 3: jointIndex = 0x15; break;
    }
    for (i = 0; i < jointIndex; ++i)
        joint = joint->next;

    sh3_copy_matrix4(&jointMatrix, &joint->transform);
    sh3_copy_quad(&start, &joint->transform.row[3]);
    jointMatrix.row[3].v[3] = 1.0f;
    jointMatrix.row[3].v[2] = 0.0f;
    jointMatrix.row[3].v[1] = 0.0f;
    jointMatrix.row[3].v[0] = 0.0f;
    sceVu0ApplyMatrix(origin, &actorMatrix, &start);

    sh3_transfer_quad(&offsets.row[mode], &endpoint);
    sceVu0ApplyMatrix(&endpoint, &jointMatrix, &endpoint);
    endpoint.v[0] += joint->transform.row[3].v[0];
    endpoint.v[1] += joint->transform.row[3].v[1];
    endpoint.v[2] += joint->transform.row[3].v[2];
    endpoint.v[3] = joint->transform.row[3].v[3];
    sceVu0ApplyMatrix(&endpoint, &actorMatrix, &endpoint);
    sh3_vec_sub(&endpoint, origin, direction);
    sh3_vu_normalize3(direction, direction);
}

 void player_weapon_model_install(void *p) {
    character_set_update_callback(p, player_weapon_model_update); character_set_cutscene_callback(p, player_weapon_model_update); }

void player_weapon_mirror_update(void *input)
{
    extern Entity *character_find(int, int);
    int state = ((Entity *)input)->update_step;
    Entity *o = input;
    int next;
    if (state == 3)
        return;
    next = 2;
    if (state == next)
        goto advance;
    switch (state) {
    case 0:
        character_set_mirrored(o, 1);
        o->update_step++;
        break;
    case 1:
        if (player_mirror_is_stopped() != 0)
            o->update_step++;
        else
            o->f34 = character_find(0x180, -1)->f34;
        break;
    }
    goto finish;
advance:
    next = state + 1;
    o->update_step = next;
finish:
    return;
}

 void player_weapon_mirror_install(void *p) {
    character_set_update_callback(p, player_weapon_mirror_update); character_set_cutscene_callback(p, player_weapon_mirror_update); }

int player_weapon_get_item_id(int index)
{
    Table table = player_weapon_item_id_table;
    return table.value[(unsigned char)index];
}

/* SH3_RODATA 0x003bf390 */
int player_weapon_select_attack_kind(unsigned char selection, int unused, int mode, int flag)
{
    int result;
    switch (selection) {
    case 0:
        switch (mode) {
        default: result = 4; break;
        case 2: return 5;
        }
        return result;
    case 1: case 15:
        if (flag || !inventory_get_reserve_ammo())
            return (unsigned char)(player_attack_target_state == 1 ? 2 : 1);
        return 3;
    case 8:
        return 4;
    case 2: case 3: case 10: case 11: case 16: case 17: case 18:
        if (flag || !inventory_get_reserve_ammo()) return 2;
        return 3;
    case 4: case 7:
        switch (mode) {
        case 1: return 4;
        case 2: return 5;
        case 3: break;
        }
        break;
    case 5: case 6: case 9: case 13: case 14:
        switch (mode) {
        case 1: return 4;
        case 2: return 5;
        case 3: return 6;
        }
        break;
    }
    return 0;
}

/* SH3_RODATA 0x003bf3e0 */
unsigned char player_weapon_get_attack_id(unsigned char action, unsigned char mode, int side)
{
    switch (action) {
    case 0:
        switch (game_data_get_unarmed_attack()) {
        case 0: return 0;
        case 1: return 50;
        case 2: return 51;
        case 3: return 52;
        default: return 0;
        }
    case 1:
        switch (mode) {
        case 1: return 1;
        case 2: return 2;
        case 3: return 3;
        }
        break;
    case 15:
        switch (mode) {
        default: break;
        case 1: return 70;
        case 2: return 71;
        case 3: return 72;
        }
        break;
    case 2:
        switch (mode) {
        case 2: return 4;
        case 3: return 5;
        }
        break;
    case 3:
        switch (mode) {
        case 2: return 6;
        case 3: return 7;
        }
        break;
    case 16:
        switch (mode) {
        case 2: return 73;
        case 3: return 74;
        }
        break;
    case 17: return 75;
    case 18: return 76;
    case 8: if (player_weapon_loaded_rounds) return 37; else return 38;
    case 10: return 48;
    case 4:
        switch (mode) {
        case 4:
            switch (player_melee_chain_step) {
            case 0: if (player_melee_swing_side == 1) return 8; else return 9;
            case 1: if (player_melee_swing_side == 1) return 10; else return 11;
            case 2: if (player_melee_swing_side == 1) return 12; else return 13;
            }
            break;
        case 5:
        case 6: return 14;
        }
        break;
    case 5:
        switch (mode) {
        case 4:
            switch (player_melee_chain_step) {
            case 0: if (player_melee_swing_side == 1) return 15; else return 16;
            case 1: if (player_melee_swing_side == 1) return 17; else return 18;
            case 2: if (player_melee_swing_side == 1) return 19; else return 20;
            }
            break;
        case 5: return 21;
        case 6: return 22;
        }
        break;
    case 13:
        switch (mode) {
        case 4:
            switch (player_melee_chain_step) {
            case 0: if (player_melee_swing_side == 1) return 54; else return 55;
            case 1: if (player_melee_swing_side == 1) return 56; else return 57;
            case 2: if (player_melee_swing_side == 1) return 58; else return 59;
            }
            break;
        case 5: return 60;
        case 6: return 61;
        }
        break;
    case 14:
        switch (mode) {
        case 4:
            switch (player_melee_chain_step) {
            case 0: if (player_melee_swing_side == 1) return 62; else return 63;
            case 1: if (player_melee_swing_side == 1) return 64; else return 65;
            case 2: if (player_melee_swing_side == 1) return 66; else return 67;
            }
            break;
        case 5: return 68;
        case 6: return 69;
        }
        break;
    case 6:
        switch (mode) {
        case 4:
            switch (player_melee_chain_step) {
            case 0: if (player_melee_swing_side == 1) return 23; else return 24;
            case 1: if (player_melee_swing_side == 1) return 25; else return 26;
            case 2: if (player_melee_swing_side == 1) return 27; else return 28;
            }
            break;
        case 5: return 30;
        case 6: return 29;
        }
        break;
    case 7:
        switch (mode) {
        case 4:
            return (unsigned char)(player_melee_swing_side == 1 ? 31 : 32);
        case 5:
        case 6: return 33;
        }
        break;
    case 9:
        switch (mode) {
        case 4:
            switch (player_melee_chain_step) {
            case 0: if (player_melee_swing_side == 1) return 40; else return 41;
            case 1: if (player_melee_swing_side == 1) return 42; else return 43;
            case 2: if (player_melee_swing_side == 1) return 44; else return 45;
            }
            break;
        case 5: return 47;
        case 6: return 46;
        }
        break;
    case 11: case 12: default: break;
    }
    return 0;
}

void player_weapon_get_blade_segment(Vector *out, Vector *in)
{
    Vector direction;
    Table_1a8e10 table __attribute__((aligned(16)));
    int mode;
    float one;

    table = player_weapon_blade_length_table;
    player_weapon_get_point((Vector *)in, (Vector *)&direction, 1);
    one = 1.0f;
    in->f.w = one;
    mode = player_weapon_type;
    if (mode == 9) {
        out->f.x = in->f.x + direction.f.x * ((float *)&table)[(unsigned char)mode];
        out->f.y = in->f.y + direction.f.y * ((float *)&table)[player_weapon_type];
        out->f.z = in->f.z + direction.f.z * ((float *)&table)[player_weapon_type];
        out->f.w = one;
    } else {
        out->f.x = in->f.x - direction.f.x * ((float *)&table)[(unsigned char)mode];
        out->f.y = in->f.y - direction.f.y * ((float *)&table)[player_weapon_type];
        out->f.z = in->f.z - direction.f.z * ((float *)&table)[player_weapon_type];
        out->f.w = one;
    }
}

void player_weapon_start_muzzle_flash(void) { player_weapon_muzzle_flash = 1.0f; }

/* Signature and global addresses provisional. */ float player_weapon_get_muzzle_flash(void) { return *(float *)0x1d96fe0; }

void player_weapon_fade_muzzle_flash(void) {
    player_weapon_muzzle_flash -= 0.2f * (float)frame_get_step();
    player_weapon_muzzle_flash = (player_weapon_muzzle_flash > 0.0f) ? player_weapon_muzzle_flash : 0.0f;
}

float player_weapon_get_beam_length(void)
{
    float value0;

    value0 = player_weapon_beam_extension;
    return (500.0f * (0.8f * value0));
}
