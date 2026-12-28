/* character/actor_joint_points: 0x00143420 to 0x00143660. The grouping is a guess. */

#include "vector.h"
#include "ps2-helpers/ee-store-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/character/actor_joint_points.h"

typedef struct {
    unsigned char reserved00[0x10];
    Matrix local;
} Joint;
typedef struct {
    unsigned char reserved00[0x40];
    Matrix world_matrix;
    unsigned char reserved80[0x1e0];
    Joint *body_joints;
} Object;
/* Vector fields and parameter direction based on the call to 00143420. */

extern void sceVu0ApplyMatrix(Vector *, const Matrix *, const Vector *);
extern Object *character_find(short, short);
extern Vector event_handgun_muzzle_offset;
extern Vector event_handgun_muzzle_step;
extern Vector event_match_tip_offset;
extern Vector event_match_tip_step;

void character_get_joint_ray(int id, Vector *point, Vector *direction, const Vector *offset, const Vector *step)
{
    Matrix rotation;
    Vector local;
    Object *object = character_find((short)id, -1);
    Joint *joint = object->body_joints;
    float *y = &local.v[1];
    float *z = &local.v[2];
    float *w;

    local.v[0] = offset->v[0];
    *y = offset->v[1];
    *z = offset->v[2];
    sh3_store_matrix4(&joint->local, &rotation);
    rotation.row[3].v[3] = 1.0f;
    rotation.row[3].v[2] = 0.0f;
    rotation.row[3].v[1] = 0.0f;
    rotation.row[3].v[0] = 0.0f;
    sceVu0ApplyMatrix(&local, &rotation, &local);

    w = &local.v[3];
    local.v[0] += joint->local.row[3].v[0];
    *y += joint->local.row[3].v[1];
    *z += joint->local.row[3].v[2];
    *w = joint->local.row[3].v[3];
    sceVu0ApplyMatrix(point, &object->world_matrix, &local);

    local.v[0] = offset->v[0] + step->v[0];
    *y = offset->v[1] + step->v[1];
    *z = offset->v[2] + step->v[2];
    sceVu0ApplyMatrix(&local, &rotation, &local);
    local.v[0] += joint->local.row[3].v[0];
    *y += joint->local.row[3].v[1];
    *z += joint->local.row[3].v[2];
    *w = joint->local.row[3].v[3];
    sceVu0ApplyMatrix(direction, &object->world_matrix, &local);
    sh3_vu_sub4(direction, direction, point);
    sh3_vu_normalize3(direction, direction);
}

void event_handgun_get_muzzle_ray(void *actor, Vector *out)
{
    Vector a = event_handgun_muzzle_offset;
    Vector b = event_handgun_muzzle_step;
    character_get_joint_ray(0x1007, (Vector *)actor, (Vector *)out, (const Vector *)&a, (const Vector *)&b);
}

void event_match_get_tip_position(void *actor)
{
    Vector out;
    Vector a = event_match_tip_offset;
    Vector b = event_match_tip_step;
    character_get_joint_ray(0x102c, (Vector *)actor, (Vector *)&out, (const Vector *)&a, (const Vector *)&b);
}
