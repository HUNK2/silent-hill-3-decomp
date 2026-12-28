/* enemy/enemy_common: 0x00213e70 to 0x00215f90. The grouping is well supported. */

#include "hit.h"
#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-offset-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/enemy/enemy_common.h"
#include "game/enemy/enemy_manager.h"
#include "game/event/event_main.h"
#include "game/inventory/inventory.h"
#include "game/lighting/flashlight_position.h"
#include "game/player/player_access.h"
#include "game/save/game_data.h"

#ifndef NULL
#define NULL ((void *)0)
#endif

/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: enemy_clear_hit_result @ 0x00213e70 (20 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): cf041a5c79fe726f20fc447d1497f8d4e483e7a1ded1b17e17a9c1112fadfd5b
 */

typedef unsigned long ulong;

typedef int bool;
/* Measures the distance from the player position to the aligned input vector. */
/* Object fields before its position are provisional. */

typedef struct {
    unsigned char kind, flags;
    unsigned short unknown;
    int type, group, reserved;
    Vector start, end;
} Shape;

typedef float Vector_214450[4] __attribute__((aligned(16)));
typedef struct {
    int type;
    Vector_214450 a;
    Vector_214450 b;
    void *shape;
} Result;
/* Ray hit tags and result fields are provisional. */

typedef struct { int reserved[3]; unsigned short flags; } Surface;

typedef struct {
    unsigned char prefix[12];
    unsigned short flags;
    Vector_214450 position;
    Vector_214450 alternate;
} Surface_214bf0;
typedef struct {
    int kind;
    union {
        Vector_214450 position;
        Surface_214bf0 *surface;
    } first;
    Vector_214450 alternate, normal;
} Hit_214bf0;
typedef struct {
    int kind;
    Vector_214450 position, alternate;
    void *surface;
} Hit_214fc0;
typedef struct {
    unsigned char reserved, type;
} Surface_215320;
typedef struct {
    int kind;
    Vector_214450 position, normal;
    Surface_215320 *surface;
} Hit_215320;
typedef struct {
    int kind;
    Vector_214450 position, normal;
    void *surface;
} Hit_215770;
typedef struct {
    char pad0[0xE];
    unsigned short fE;
} Obj;
typedef struct {
    unsigned char reserved[32];
    Vector position;
} Obj_215ec0;

extern void player_get_position(void *);
extern float math_wrap_angle(float);
extern float math_vector_heading(const void *);
extern void math_heading_to_scaled_vector(Vector_214450 *, float, float);
extern void math_rotate_vector_y(void *, const void *, float);
extern int collision_add_body(Shape *, Shape *, void *, void (*)(void), int);
extern void collision_ray_test(void *, void *, const void *, const void *, int);
extern void collision_ray_test_floor(void *, void *, const Vector_214450 *, const Vector_214450 *);
extern int battle_is_character_lit(const Obj_215ec0 *);
extern int enemy_test_sector(const Vector *point, const Vector *origin, float heading, float halfAngle, float maxDistance);
extern float enemy_trace_to_player(void *object, const Vector *position);

#define true 1
#define false 0
void enemy_clear_hit_result(u8 *a0) {
    *(u16 *)(a0 + 0x20) = 0;
    *(u16 *)(a0 + 0x22) = 0;
    *(u32 *)(a0 + 0x28) = 0;
    *(u32 *)(a0 + 0x2c) = 0;
}
#undef true
#undef false

#define true 1
#define false 0
void enemy_set_flags (char *addr, u32 val) { ((*(volatile u32 *)(addr + 0x1C0)) |= (val)); }
#undef true
#undef false

#define true 1
#define false 0
void enemy_clear_flags(char *ChipID, u32 reg_mask)

{
 (*( (u32 *) ((ChipID) + 0x1C0) )) &= (~reg_mask);
    return;
}
#undef true
#undef false

int enemy_turn_toward_angle(char *arg0, float arg1, float arg2, float arg3)
{
    int uVar1;
    float fVar2;

    fVar2 = math_wrap_angle(arg2 - arg1);
    if (fVar2 < -arg3) {
        arg2 = arg1 - arg3;
        uVar1 = 0;
    }
    else {
        uVar1 = 1;
        if (!(fVar2 <= arg3)) {
            arg2 = arg1 + arg3;
            uVar1 = 0;
        }
    }
    fVar2 = math_wrap_angle(arg2);
    *(float *)arg0 = fVar2;
    return uVar1;
}

void enemy_save_previous_transform(unsigned char *object)
{
    sh3_copy_quad(object + 0xd0, object + 0x20);
    sh3_copy_quad(object + 0xe0, object + 0x30);
}

void enemy_submit_body_collision(void *actor, const Vector *from, int fromType,
                 const Vector *to, int toType, void (*callback)(void),
                 float fromHeight, float fromW, float toHeight, float toW)
{
    Shape first, second;

    first.type = fromType;
    first.kind = 1;
    first.flags = 3;
    first.group = 0x1000;
    sh3_copy_quad(&first.start, from);
    first.end.v[0] = 0.0f;
    first.start.v[3] = 1.0f;
    first.end.v[1] = from->v[1] - fromHeight;
    first.end.v[2] = 0.0f;
    first.end.v[3] = fromW;

    second.kind = 1;
    second.flags = 3;
    second.group = 0x1000;
    second.type = toType;
    sh3_copy_quad(&second.start, to);
    second.start.v[3] = 1.0f;
    second.end.v[0] = 0.0f;
    second.end.v[1] = to->v[1] - toHeight;
    second.end.v[2] = 0.0f;
    second.end.v[3] = toW;
    collision_add_body(&first, &second, actor, callback, 0);
}

float enemy_get_distance_to_player(const Vector *point)
{
    Vector player;
    player_get_position(&player);
    return sh3_distance3(player.v, point->v);
}

float enemy_get_distance_to_player_xz(const Vector *point)
{
    Vector player;
    player_get_position(&player);
    return sh3_fpu_distance_xz(player.v, point->v);
}

float enemy_get_angle_to_player(const Vector *point)
{
    Vector player, direction;
    player_get_position(&player);
    sh3_vu_sub4(&direction, &player, point);
    return math_vector_heading(&direction);
}

int enemy_test_sector(const Vector *point, const Vector *origin, float heading, float halfAngle, float maxDistance)
{
    return enemy_is_in_sector(point, origin, heading, halfAngle, maxDistance);
}

int enemy_test_ring_sector(const Vector *point, const Vector *origin, float heading, float halfAngle, float minDistance, float maxDistance)
{
    return enemy_is_in_ring_sector(point, origin, heading, halfAngle, minDistance, maxDistance);
}

int enemy_is_player_in_cone(const float *position, void *unused2, float angle, float arc, float range)
{
    extern int enemy_test_sector(const float *, const float *, float, float, float);
    float reference[4];
    player_get_position(reference);
    return enemy_test_sector(reference, position, angle, arc, range);
}

int enemy_can_see_player_past_open_walls(void *entity,void *query,float x,float y,float z)
{
    extern int enemy_test_sector(float *,void *,float,float,float);
    float position[4];
    if (!(enemy_trace_to_player_past_open_walls(entity,(const Vector *)query) <= 0.0f)) return 0;
    player_get_position(position);
    return enemy_test_sector(position,query,x,y,z);
}

int enemy_can_see_player_unobstructed(void *entity,void *query,float x,float y,float z)
{
    extern int enemy_test_sector(float *,void *,float,float,float);
    float position[4];
    if (!(enemy_trace_to_player(entity,(const Vector *)query) <= 0.0f)) return 0;
    player_get_position(position);
    return enemy_test_sector(position,query,x,y,z);
}

int enemy_can_see_player_in_ring(char *a0, char *a1, float f12, float f13, float f14, float f15) {
    Vector v;
    if (enemy_trace_to_player(a0, (const Vector *)a1) > 0.0f) {
        return 0;
    }
    player_get_position(&v);
    return enemy_test_ring_sector(&v, (const Vector *)a1, f12, f13, f14, f15);
}

int enemy_can_see_player(void *entity,void *query,float x,float y,float z)
{
    extern int enemy_test_sector(float *,void *,float,float,float);
    float position[4];
    if (!(enemy_trace_to_player_no_bodies(entity,(const Vector *)query) <= 0.0f)) return 0;
    player_get_position(position);
    return enemy_test_sector(position,query,x,y,z);
}

/* Field types and callback signatures are inferred from register use. */

void enemy_set_state(unsigned char * object0, int arg1)
{
    *(short *)(object0 + 0x156) = arg1;
    *(short *)(object0 + 0x158) = 0;
}

/* Field types and callback signatures are inferred from register use. */

void enemy_set_action(unsigned char * object0, int arg1)
{
    *(short *)(object0 + 0x15a) = arg1;
    *(short *)(object0 + 0x15c) = 0;
}

void enemy_trace_line(char *arg0, char *arg1, char *arg2, char *arg3)
{
    collision_ray_test((void *)arg0, (void *)arg1, (void *)arg2, (void *)arg3, 0x83f);
}

void enemy_trace_line_no_bodies(char *arg0, char *arg1, char *arg2, char *arg3)
{
    collision_ray_test((void *)arg0, (void *)arg1, (void *)arg2, (void *)arg3, 0x83e);
}

float enemy_get_trace_distance(void *object, const Vector_214450 *start, const Vector_214450 *end)
{
    Result result;
    collision_ray_test(&result, object, start, end, 0x83e);
    if (result.type == 0)
        return -sh3_distance3(*start, *end);
    if (result.type == 3)
        return sh3_distance3(*start, result.b);
    return sh3_distance3(*start, result.a);
}

float enemy_trace_to_player_past_open_walls(void *object, const Vector *position)
{
    float height;
    Vector origin, adjusted;
    Hit hit;
    player_get_position(&origin);
    sh3_transfer_quad(&origin, &adjusted);
    player_get_ground_height(&height);
    adjusted.v[1] = height;
    collision_ray_test(&hit, object, position, &adjusted, 0x413);
    if (hit.kind == 0)
        return -sh3_distance3(position->v, origin.v);
    if (hit.kind == 3) {
        if ((*(union { Vector position; Surface *surface; } *)&hit.point).surface->flags == 0x100)
            return -sh3_distance3(position->v, origin.v);
        return sh3_distance3(position->v, hit.normal.v);
    }
    return sh3_distance3(position->v, (*(union { Vector position; Surface *surface; } *)&hit.point).position.v);
}

float enemy_trace_to_player(void *object, const Vector *position)
{
    float height;
    Vector origin, adjusted;
    Hit hit;
    player_get_position(&origin);
    sh3_transfer_quad(&origin, &adjusted);
    player_get_ground_height(&height);
    adjusted.v[1] = height;
    collision_ray_test(&hit, object, position, &adjusted, 0x83f);
    if (hit.kind == 0)
        return -sh3_distance3(position->v, origin.v);
    if (hit.kind == 3) {
        if ((*(union { Vector position; Surface *surface; } *)&hit.point).surface->flags == 0x100)
            return -sh3_distance3(position->v, origin.v);
        return sh3_distance3(position->v, hit.normal.v);
    }
    return sh3_distance3(position->v, (*(union { Vector position; Surface *surface; } *)&hit.point).position.v);
}

float enemy_trace_to_player_no_bodies(void *object, const Vector *position)
{
    float height;
    Vector origin, adjusted;
    Hit hit;
    player_get_position(&origin);
    sh3_transfer_quad(&origin, &adjusted);
    player_get_ground_height(&height);
    adjusted.v[1] = height;
    collision_ray_test(&hit, object, position, &adjusted, 0x83e);
    if (hit.kind == 0)
        return -sh3_distance3(position->v, origin.v);
    if (hit.kind == 3) {
        if ((*(union { Vector position; Surface *surface; } *)&hit.point).surface->flags == 0x100)
            return -sh3_distance3(position->v, origin.v);
        return sh3_distance3(position->v, hit.normal.v);
    }
    return sh3_distance3(position->v, (*(union { Vector position; Surface *surface; } *)&hit.point).position.v);
}

int enemy_offset_target_from_walls(Vector *output, void *object, const Vector *start, const Vector *end, float width)
{
    Vector difference, side, opposite;
    Hit hit;
    sh3_vu_sub4(&difference, end, start);
    difference.v[1] = 0.0f;
    sh3_vu_normalize3(&difference, &difference);
    math_rotate_vector_y(&side, &difference, 1.5707964f);
    sh3_vu_scale3(&side, &side, width);
    opposite.v[0] = -side.v[0];
    opposite.v[1] = 0.0f;
    opposite.v[2] = -side.v[2];
    side.v[3] = 0.0f;
    opposite.v[3] = 0.0f;
    sh3_vu_add4(&side, end, &side);
    sh3_vu_add4(&opposite, end, &opposite);

    collision_ray_test(&hit, object, end, &side, 0x83e);
    if (hit.kind != 0) {
        sh3_vec_direction(&side, &hit.point, &difference);
        sh3_vu_add4(output, end, &difference);
        return 1;
    }
    collision_ray_test(&hit, object, end, &opposite, 0x83e);
    if (hit.kind != 0) {
        sh3_vec_direction(&opposite, &hit.point, &difference);
        sh3_vu_add4(output, end, &difference);
        return 1;
    }
    sh3_copy_quad(output, end);
    return 0;
}

int enemy_find_detour_by_angle(Vector_214450 *out, char *object, const Vector_214450 *from, const Vector_214450 *to, float angle, float step, float distance)
{
    const Vector_214450 *start = from;
    const Vector_214450 *end = to;
    void *scene = (void *)object;
    Vector_214450 candidate, clipped;
    Hit_214bf0 hit;
    float heading;

    collision_ray_test(&hit, scene, start, end, 0x837);
    if (hit.kind == 0) {
        collision_ray_test_floor(&hit, scene, start, end);
        if (hit.kind == 0) {
            sh3_transfer_quad(end, out);
            (*out)[3] = 1.0f;
            return 2;
        }
        sh3_transfer_quad(&hit.first.position, out);
        (*out)[3] = 1.0f;
        return 1;
    }
    if (hit.kind == 3) {
        const Vector_214450 *position = &hit.first.position;
        Surface_214bf0 *surface = hit.first.surface;
        if (surface->flags == 0x100) {
            sh3_transfer_quad(&surface->alternate, &clipped);
            collision_ray_test_floor(&hit, scene, start, &clipped);
            if (hit.kind == 0) {
                sh3_transfer_quad(&clipped, out);
                (*out)[3] = 1.0f;
                return 2;
            }
            sh3_transfer_quad(position, out);
            (*out)[3] = 1.0f;
            return 1;
        }
        sh3_transfer_quad(&hit.alternate, &clipped);
    } else {
        sh3_transfer_quad(&hit.first.position, &clipped);
    }

    collision_ray_test_floor(&hit, scene, start, &clipped);
    if (hit.kind != 0) {
        sh3_transfer_quad(&hit.first.position, out);
        (*out)[3] = 1.0f;
        return 1;
    }
    sh3_vec_sub(end, start, &candidate);
    heading = math_vector_heading(&candidate);

    while (!(angle <= 0.0f)) {
        math_heading_to_scaled_vector(&candidate, heading + angle, distance);
        sh3_vec_add(start, &candidate, &candidate);
        collision_ray_test(&hit, scene, start, &candidate, 0x837);
        if (hit.kind == 0) {
            collision_ray_test_floor(&hit, scene, start, &candidate);
            if (hit.kind == 0)
                sh3_transfer_quad(&candidate, out);
            else
                sh3_transfer_quad(&hit.first.position, out);
            (*out)[3] = 1.0f;
            return 1;
        }
        if (hit.kind == 3)
            sh3_transfer_quad(&hit.alternate, &clipped);
        else
            sh3_transfer_quad(&hit.first.position, &clipped);
        collision_ray_test_floor(&hit, scene, start, &clipped);
        if (hit.kind != 0) {
            sh3_transfer_quad(&hit.first.position, out);
            (*out)[3] = 1.0f;
            return 1;
        }

        math_heading_to_scaled_vector(&candidate, heading - angle, distance);
        sh3_vec_add(start, &candidate, &candidate);
        collision_ray_test(&hit, scene, start, &candidate, 0x837);
        if (hit.kind == 0) {
            collision_ray_test_floor(&hit, scene, start, &candidate);
            if (hit.kind == 0)
                sh3_transfer_quad(&candidate, out);
            else
                sh3_transfer_quad(&hit.first.position, out);
            (*out)[3] = 1.0f;
            return 1;
        }
        if (hit.kind == 3)
            sh3_transfer_quad(&hit.alternate, &clipped);
        else
            sh3_transfer_quad(&hit.first.position, &clipped);
        collision_ray_test_floor(&hit, scene, start, &clipped);
        if (hit.kind != 0) {
            sh3_transfer_quad(&hit.first.position, out);
            (*out)[3] = 1.0f;
            return 1;
        }
        angle -= step;
    }
    return 0;
}

int enemy_find_detour_by_angle_solid(Vector_214450 *out, char *object, const Vector_214450 *from, const Vector_214450 *to, float angle, float step, float distance)
{
    const Vector_214450 *start = from;
    const Vector_214450 *end = to;
    void *scene = (void *)object;
    Vector_214450 candidate, clipped;
    Hit_214fc0 hit;
    float heading;

    collision_ray_test(&hit, scene, start, end, 0x837);
    if (hit.kind == 0) {
        collision_ray_test_floor(&hit, scene, start, end);
        if (hit.kind == 0) {
            sh3_transfer_quad(end, out);
            (*out)[3] = 1.0f;
            return 2;
        }
        sh3_transfer_quad(&hit.position, out);
        (*out)[3] = 1.0f;
        return 1;
    }
    if (hit.kind == 3)
        sh3_transfer_quad(&hit.alternate, &clipped);
    else
        sh3_transfer_quad(&hit.position, &clipped);

    collision_ray_test_floor(&hit, scene, start, &clipped);
    if (hit.kind != 0) {
        sh3_transfer_quad(&hit.position, out);
        (*out)[3] = 1.0f;
        return 1;
    }
    sh3_vec_sub(end, start, &candidate);
    heading = math_vector_heading(&candidate);

    while (!(angle <= 0.0f)) {
        math_heading_to_scaled_vector(&candidate, heading + angle, distance);
        sh3_vec_add(start, &candidate, &candidate);
        collision_ray_test(&hit, scene, start, &candidate, 0x837);
        if (hit.kind == 0) {
            collision_ray_test_floor(&hit, scene, start, &candidate);
            if (hit.kind == 0)
                sh3_transfer_quad(&candidate, out);
            else
                sh3_transfer_quad(&hit.position, out);
            (*out)[3] = 1.0f;
            return 1;
        }
        if (hit.kind == 3)
            sh3_transfer_quad(&hit.alternate, &clipped);
        else
            sh3_transfer_quad(&hit.position, &clipped);
        collision_ray_test_floor(&hit, scene, start, &clipped);
        if (hit.kind != 0) {
            sh3_transfer_quad(&hit.position, out);
            (*out)[3] = 1.0f;
            return 1;
        }

        math_heading_to_scaled_vector(&candidate, heading - angle, distance);
        sh3_vec_add(start, &candidate, &candidate);
        collision_ray_test(&hit, scene, start, &candidate, 0x837);
        if (hit.kind == 0) {
            collision_ray_test_floor(&hit, scene, start, &candidate);
            if (hit.kind == 0)
                sh3_transfer_quad(&candidate, out);
            else
                sh3_transfer_quad(&hit.position, out);
            (*out)[3] = 1.0f;
            return 1;
        }
        if (hit.kind == 3)
            sh3_transfer_quad(&hit.alternate, &clipped);
        else
            sh3_transfer_quad(&hit.position, &clipped);
        collision_ray_test_floor(&hit, scene, start, &clipped);
        if (hit.kind != 0) {
            sh3_transfer_quad(&hit.position, out);
            (*out)[3] = 1.0f;
            return 1;
        }
        angle -= step;
    }
    return 0;
}

int enemy_find_detour_along_wall(Vector_214450 *out, char *object, const Vector_214450 *start, const Vector_214450 *end, float clearance, float sideLength)
{
    Hit_215320 hit;
    Vector_214450 normal, projected, candidate, side, other, forward, clipped;
    unsigned int point;
    void *scene = (void *)object;
    float heading, turn, rotation;
    unsigned int anchor, inverse;

    collision_ray_test(&hit, scene, start, end, 0x836);
    if (hit.kind == 0) {
        collision_ray_test_floor(&hit, scene, start, end);
        if (hit.kind == 0) {
            sh3_transfer_quad(end, out);
            (*out)[3] = 1.0f;
            return 2;
        }
        sh3_transfer_quad(&hit.position, out);
        (*out)[3] = 1.0f;
        return 1;
    }

    point = (unsigned int)&hit.position;
    sh3_transfer_quad((const Vector_214450 *)point, &clipped);
    collision_ray_test_floor(&hit, scene, start, &clipped);
    if (hit.kind != 0) {
        sh3_transfer_quad((const Vector_214450 *)point, out);
        (*out)[3] = 1.0f;
        return 1;
    }

    if (hit.surface->type == 3)
        sh3_vec_sub(start, end, &normal);
    else
        sh3_transfer_quad(&hit.normal, &normal);
    normal[1] = 0.0f;
    normal[3] = 0.0f;
    sh3_vu_normalize3(&normal, &normal);
    sh3_vu_scale3(&projected, &normal, clearance);
    sh3_vec_add((const Vector_214450 *)point, &projected, &projected);
    projected[3] = 1.0f;

    sh3_vec_sub(end, start, &forward);
    forward[1] = 0.0f;
    forward[3] = 0.0f;
    heading = math_vector_heading(&normal);
    turn = math_wrap_angle(heading - math_vector_heading(&forward));
    if (turn >= 0.0f)
        rotation = -1.5707964f;
    else
        rotation = 1.5707964f;
    math_rotate_vector_y(&side, &normal, rotation);
    sh3_vu_scale3(&side, &side, sideLength);

    sh3_vec_add(&projected, &side, &candidate);
    collision_ray_test(&hit, scene, &projected, &candidate, 0x836);
    if (hit.kind == 0) {
        float distance = sh3_fpu_distance_xz(*start, candidate);
        if (!(distance <= 50.0f)) {
            collision_ray_test_floor(&hit, scene, start, &candidate);
            if (hit.kind == 0)
                sh3_transfer_quad(&candidate, out);
            else
                sh3_transfer_quad((const Vector_214450 *)point, out);
            (*out)[3] = 1.0f;
            return 1;
        }
    }
    point = (unsigned int)&hit.position;
    sh3_transfer_quad((const Vector_214450 *)point, &clipped);
    collision_ray_test_floor(&hit, scene, start, &clipped);
    if (hit.kind != 0) {
        sh3_transfer_quad((const Vector_214450 *)point, out);
        (*out)[3] = 1.0f;
        return 1;
    }

    {
        float x = side[0];
        float z = side[2];
        float y = side[1];
        float w = side[3];
        anchor = (unsigned int)&projected;
        other[0] = -x;
        other[1] = y;
        other[2] = -z;
        other[3] = w;
        inverse = (unsigned int)&other;
        sh3_offset4((const Vector_214450 *)inverse, (const Vector_214450 *)anchor, &candidate);
    }
    collision_ray_test(&hit, scene, &projected, &candidate, 0x836);
    if (hit.kind == 0) {
        float distance = sh3_fpu_distance_xz(*start, candidate);
        if (!(distance <= 50.0f)) {
            collision_ray_test_floor(&hit, scene, start, &candidate);
            if (hit.kind == 0)
                sh3_transfer_quad(&candidate, out);
            else
                sh3_transfer_quad((const Vector_214450 *)point, out);
            (*out)[3] = 1.0f;
            return 1;
        }
    }
    point = (unsigned int)&hit.position;
    sh3_transfer_quad((const Vector_214450 *)point, &clipped);
    collision_ray_test_floor(&hit, scene, start, &clipped);
    if (hit.kind != 0) {
        sh3_transfer_quad((const Vector_214450 *)point, out);
        (*out)[3] = 1.0f;
        return 1;
    }
    return 0;
}

int enemy_find_detour_eight_way(Vector_214450 *out, char *object, const Vector_214450 *start, const Vector_214450 *end, float radius)
{
    Hit_215770 hit;
    Vector_214450 test;
    Vector_214450 choices[8];
    unsigned int point;
    int count, i;
    float heading, best;
    unsigned int offset;
    void *scene = (void *)object;

    collision_ray_test(&hit, scene, start, end, 0x836);
    if (hit.kind == 0) {
        collision_ray_test_floor(&hit, scene, start, end);
        if (hit.kind == 0) {
            sh3_transfer_quad(end, out);
            (*out)[3] = 1.0f;
            return 2;
        }
        sh3_transfer_quad(&hit.position, out);
        (*out)[3] = 1.0f;
        return 1;
    }

    point = (unsigned int)&hit.position;
    sh3_transfer_quad((const Vector_214450 *)point, &test);
    collision_ray_test_floor(&hit, scene, start, &test);
    if (hit.kind != 0) {
        sh3_transfer_quad((const Vector_214450 *)point, out);
        (*out)[3] = 1.0f;
        return 1;
    }

    sh3_vec_sub(start, end, &test);
    heading = math_vector_heading(&test);
    count = 0;
    for (i = 0; i < 8; ++i) {
        math_heading_to_scaled_vector(&test, heading, radius);
        sh3_vec_add(start, &test, &test);
        collision_ray_test(&hit, scene, start, &test, 0x836);
        if (hit.kind == 0) {
            Vector_214450 *choice;
            collision_ray_test_floor(&hit, scene, start, &test);
            if (hit.kind == 0) {
                choice = &choices[count];
                sh3_transfer_quad(&test, choice);
                (*choice)[3] = 1.0f;
                ++count;
            } else {
                choice = &choices[count];
                sh3_transfer_quad((const Vector_214450 *)point, choice);
                (*choice)[3] = 1.0f;
                ++count;
            }
        } else {
            sh3_transfer_quad((const Vector_214450 *)point, &test);
            collision_ray_test_floor(&hit, scene, start, &test);
            if (hit.kind != 0) {
                Vector_214450 *choice = &choices[count];
                sh3_transfer_quad((const Vector_214450 *)point, choice);
                (*choice)[3] = 1.0f;
                ++count;
            }
        }
        {
            float step = 0.7853982f;
            heading = math_wrap_angle(heading + step);
        }
    }
    if (count == 0) {
        sh3_transfer_quad(start, out);
        return 0;
    }
    best = sh3_distance3(choices[0], *end);
    sh3_transfer_quad(&choices[0], out);
    i = 1;
    if (1 < count) {
        offset = sizeof(Vector_214450);
        do {
            const Vector_214450 *choice = (const Vector_214450 *)((const char *)choices + offset);
            float distance = sh3_distance3(*choice, *end);
            if (distance < best) {
                best = distance;
                sh3_transfer_quad(choice, out);
            }
            ++i;
            offset += sizeof(Vector_214450);
        } while (i < count);
    }
    return 1;
}

int enemy_find_detour_eight_way_fly(Vector_214450 *out, char *object, const Vector_214450 *start, const Vector_214450 *end, float radius)
{
    Hit_215770 hit;
    Vector_214450 test;
    Vector_214450 choices[8];
    unsigned int point;
    int count, i;
    float heading, best;
    unsigned int offset;
    void *scene = (void *)object;

    collision_ray_test(&hit, scene, start, end, 0x136);
    if (hit.kind == 0) {
        collision_ray_test_floor(&hit, scene, start, end);
        if (hit.kind == 0) {
            sh3_transfer_quad(end, out);
            (*out)[3] = 1.0f;
            return 2;
        }
        sh3_transfer_quad(&hit.position, out);
        (*out)[3] = 1.0f;
        return 1;
    }

    point = (unsigned int)&hit.position;
    sh3_transfer_quad((const Vector_214450 *)point, &test);
    collision_ray_test_floor(&hit, scene, start, &test);
    if (hit.kind != 0) {
        sh3_transfer_quad((const Vector_214450 *)point, out);
        (*out)[3] = 1.0f;
        return 1;
    }

    sh3_vec_sub(start, end, &test);
    heading = math_vector_heading(&test);
    count = 0;
    for (i = 0; i < 8; ++i) {
        math_heading_to_scaled_vector(&test, heading, radius);
        sh3_vec_add(start, &test, &test);
        collision_ray_test(&hit, scene, start, &test, 0x136);
        if (hit.kind == 0) {
            Vector_214450 *choice;
            collision_ray_test_floor(&hit, scene, start, &test);
            if (hit.kind == 0) {
                choice = &choices[count];
                sh3_transfer_quad(&test, choice);
                (*choice)[3] = 1.0f;
                ++count;
            } else {
                choice = &choices[count];
                sh3_transfer_quad((const Vector_214450 *)point, choice);
                (*choice)[3] = 1.0f;
                ++count;
            }
        } else {
            sh3_transfer_quad((const Vector_214450 *)point, &test);
            collision_ray_test_floor(&hit, scene, start, &test);
            if (hit.kind != 0) {
                Vector_214450 *choice = &choices[count];
                sh3_transfer_quad((const Vector_214450 *)point, choice);
                (*choice)[3] = 1.0f;
                ++count;
            }
        }
        {
            float step = 0.7853982f;
            heading = math_wrap_angle(heading + step);
        }
    }
    if (count == 0) {
        sh3_transfer_quad(start, out);
        return 0;
    }
    best = sh3_distance3(choices[0], *end);
    sh3_transfer_quad(&choices[0], out);
    i = 1;
    if (1 < count) {
        offset = sizeof(Vector_214450);
        do {
            const Vector_214450 *choice = (const Vector_214450 *)((const char *)choices + offset);
            float distance = sh3_distance3(*choice, *end);
            if (distance < best) {
                best = distance;
                sh3_transfer_quad(choice, out);
            }
            ++i;
            offset += sizeof(Vector_214450);
        } while (i < count);
    }
    return 1;
}

float enemy_get_sense_scale(Obj *o) {
    float mult;

    switch (game_data_get_action_level()) {
        case 0:
            mult = 0.5f;
            break;
        case 1:
            mult = 0.7f;
            break;
        case 2:
            mult = 1.0f;
            break;
        default:
            mult = 1.2f;
            break;
    }
    if (o->fE != 0x20A || o->fE != 0x20B) {
        if (enemy_is_perfume_used() != 0) {
            mult *= 1.4f;
        }
    } else {
        if (enemy_is_sense_reduced() != 0) {
            mult *= 0.8f;
        }
    }
    return mult;
}

int enemy_notices_flashlight(const Obj_215ec0 *object, float radius)
{
    Vector position, other;
    int result;
    float distance;
    if (room_is_lit_or_flashlight_on())
        return 0;
    if (!inventory_has_light())
        return 0;
    if (!battle_is_character_lit(object))
        return 0;

    flashlight_get_light(&position, &other);
    distance = sh3_fpu_distance_xz(position.v, object->position.v);
    result = 1;
    if (!(distance < radius))
        result = 0;
    return result;
}

 int enemy_is_perfume_used(void) { return inventory_is_item_in_use(0x1a); }

/* Signature provisional. */ int enemy_is_sense_reduced(void) { return 0; }
