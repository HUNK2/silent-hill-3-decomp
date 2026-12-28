/* enemy/enemy_rod: 0x002d7020 to 0x002d7530. The grouping is well supported. */

#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-matrix-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "game/enemy/enemy_rod.h"
#include "game/effect/water_surface_29ac70.h"
#include "game/main/frame_time.h"

typedef struct Animation Animation;
typedef struct Actor Actor;

/* Field meaning and linked declarations are provisional. */
struct Animation {
    int unknown[2];
    int update_step;
    char reserved0c[0x14];
    Vector position;
    float reserved;
    float initialFrame;
    unsigned char beforeTimer[204];
    float speed;
    unsigned char beforeFrame[8];
    float move_angle;
    unsigned char beforeTimeBounds[136];
    float health;
    float max_health;
    char reserved1a4[0x1c];
    unsigned int status_flags;
};
struct Actor {
    int update_callback;
    Animation *character;
    char reserved08[0x18];
    Vector previous_joint_position;
    char beforeHeight[32];
    float water_height_offset;
    unsigned char beforeHeading[252];
    float heading;
    char reserved154[0x8];
    unsigned short action_step;
};
typedef struct {
    unsigned char kind, flags;
    unsigned short reserved;
    int type, group, extra;
    Vector start, end;
} Shape;

typedef struct Node Node;
struct Node {
    int unknown;
    Node *next;
    char beforeTransform[8];
    Matrix transform;
};
typedef struct {
    char prefix[0x40];
    Matrix world_matrix;
    Node *first_joint;
} Object_2d7530;
typedef struct {
    int unknown;
    Object_2d7530 *object;
} Owner;

extern void sceVu0ApplyMatrix(Vector *, const Matrix *, const Vector *);
extern int collision_add_body(Shape *, Shape *, Animation *, void (*)(void), int);
extern void *character_get_animation_data(Animation *);
extern void character_set_update_callback(Animation *, void (*)(Animation *));
extern void character_start_animation(Animation *, int, int, const char *, void *);
extern void enemy_set_flags(Animation *, int);
extern void enemy_save_previous_transform(Animation *);
extern void enemy_set_update_callback(Actor *, void (*)(Actor *));
extern const float *water_get_surface_height(const Vector *);
extern void rod_start_animation_callback(Animation *object);
extern void rod_update(Actor *actor);
extern void rod_update_collision(Actor *actor);
extern const char rod_start_animation_clip[];

void rod_init(Actor *entity)
{
    Animation *animation = entity->character;
    enemy_set_update_callback(entity, rod_update);
    animation->health = 0.0f;
    animation->max_health = 100000.0f;
    entity->heading = 0.0f;
    character_set_update_callback(animation, rod_start_animation_callback);
    entity->water_height_offset = 200.0f;
    animation->speed = 0.0f;
    animation->move_angle = animation->initialFrame;
}

void rod_start_animation_callback(Animation *object)
{
    switch (object->update_step) {
    case 0:
        if (object->status_flags & 0x2000) {
            character_start_animation(object, 0, 0, rod_start_animation_clip, (void *)(character_get_animation_data(object)));
            ++object->update_step;
        }
        break;
    case 1:
        break;
    }
}

void rod_update(Actor *actor)
{
    Animation *anim = actor->character;
    Vector target;
    float x, z, speed, distance, targetX;
    const float *ground;
    volatile float *targetZ;

    enemy_save_previous_transform(anim);
    switch (actor->action_step) {
    case 0:
        anim->initialFrame = 3.1415927f;
        enemy_set_flags(anim, 2);
        sh3_copy_quad(&actor->previous_joint_position, &anim->position);
        ++actor->action_step;
        /* Fall through. */
    case 1:
        rod_get_joint_position(&target, (const void *)actor);
        ground = water_get_surface_height(&target);
        anim->position.v[1] = *ground + actor->water_height_offset;
        water_get_flow_at(&x, &z, target.v[0], target.v[2]);
        speed = 0.3f * frame_get_seconds();
        x *= speed;
        z *= speed;
        distance = sh3_fpu_distance_xz(target.v, actor->previous_joint_position.v);
        if (distance <= 0.5f * (x + z))
            ++actor->action_step;
        sh3_copy_quad(&actor->previous_joint_position, &target);
        anim->position.v[0] += x;
        anim->position.v[2] += z;
        break;
    case 2:
        rod_get_joint_position(&target, (const void *)actor);
        ground = water_get_surface_height(&target);
        targetZ = &target.v[2];
        anim->position.v[1] = *ground + actor->water_height_offset;
        water_get_flow_at(&x, &z, targetX = target.v[0], *targetZ);
        speed = 0.3f * frame_get_seconds();
        x *= speed;
        z *= speed;
        anim->position.v[0] += x;
        anim->position.v[2] += z;
        distance = sh3_fpu_distance_xz(anim->position.v, target.v);
        anim->initialFrame -= z / distance;
        if (!(anim->position.v[2] < *targetZ))
            ++actor->action_step;
        break;
    case 3:
        rod_get_joint_position(&target, (const void *)actor);
        ground = water_get_surface_height(&target);
        anim->position.v[1] = *ground + actor->water_height_offset;
        break;
    }
    rod_update_collision(actor);
}

void rod_update_collision(Actor *actor)
{
    Animation *anim = actor->character;
    Shape first, second;
    int handle;

    first.kind = 1;
    first.flags = 3;
    first.type = 2;
    first.group = 0x1000;
    sh3_copy_quad(&first.start, &anim->position);
    first.start.v[3] = 1.0f;
    first.end.v[0] = 0.0f;
    first.end.v[1] = anim->position.v[1] - 60.0f;
    first.end.v[2] = 0.0f;
    first.end.v[3] = 60.0f;

    second.kind = 1;
    second.flags = 3;
    second.type = 2;
    second.group = 0x1000;
    sh3_copy_quad(&second.start, &anim->position);
    second.start.v[3] = 1.0f;
    second.end.v[0] = 0.0f;
    second.end.v[1] = anim->position.v[1];
    second.end.v[2] = 0.0f;
    second.end.v[3] = 0.0f;

    handle = collision_add_body(&first, &second, anim, rod_collision_callback, 0);
    rod_get_joint_position(&first.start, (const void *)actor);
    first.end.v[1] = first.start.v[1] - 60.0f;
    sh3_copy_quad(&second.start, &first.start);
    second.end.v[1] = second.start.v[1];
    collision_add_body(&first, &second, anim, rod_collision_callback, handle);
}

void rod_collision_callback(void) {}

void rod_get_joint_position(Vector *result, const void *record)
{
    const Object_2d7530 *object = ((const Owner *)record)->object;
    Matrix matrices[2];
    int i;
    sh3_copy_matrix4(&matrices[0], &object->world_matrix);
    record = object->first_joint;
    for (i = 0; i < 11; ++i)
        record = ((const Node *)record)->next;

    sh3_copy_matrix4(&matrices[1], &((const Node *)record)->transform);
    sh3_copy_quad(result, &((const Node *)record)->transform.row[3]);
    matrices[1].row[3].v[3] = 1.0f;
    matrices[1].row[3].v[2] = 0.0f;
    matrices[1].row[3].v[1] = 0.0f;
    matrices[1].row[3].v[0] = 0.0f;
    sceVu0ApplyMatrix(result, &matrices[0], result);
}
