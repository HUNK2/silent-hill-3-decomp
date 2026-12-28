/* effect/effect_requests: 0x00213740 to 0x00213e30. The grouping is well supported. */

#include "effect_request.h"
#include "vector.h"
#include "game/effect/effect_requests.h"
#include "game/effect/effect_objects.h"
#include "game/effect/effect_system.h"
#include "game/effect/enemy_214_spray.h"
#include "game/map/room_lookup.h"

/* Request fields inferred from the 64-byte layout passed to 001c20c0. */

/* Request fields are inferred from the template and dispatch layout. */

typedef union {
    __int128 blocks[4];
    struct {
        int id, type, flags, state;
        Vec4 position, direction;
        float strength;
        int reserved, channel, handle;
    } fields;
} Request_213810;
typedef struct {
    int flipX, flipY, flipZ, directionMode;
} Options;
typedef union {
    struct {
        int kind;
        unsigned char reserved[16];
        float height;
        unsigned char other[40];
    } result;
    __int128 align;
} Hit;
typedef struct {
    int w[4];
} __attribute__((aligned(16))) Qw;

typedef struct {
    int id, type, flags;
    const char *payload;
    Vector reserved, position;
    int other[3], index;
} Request_213d40;

extern void *memset(void *, int, unsigned int);
extern void sceVu0Normalize(Vec4 *, const Vec4 *);
extern void sceVu0AddVector(Vector *, const Vector *, const Vector *);
extern void sceVu0CopyVector(void *, const void *);
extern void sceVu0ScaleVectorXYZ(Vec4 *, const Vec4 *, float);
extern float fmodf(float, float);
extern int effect_objects_delete_all_of_class(void *, int);
extern int effect_objects_delete_by_id(void *, int);
extern void *effect_objects_get_state(void *, int);
extern void collision_ray_test_floor(Hit *, void *, const Vector *, const Vector *);
extern int effect_create(void *);
extern void blood_spray_start(void *, void *, void *, int);
extern void blood_spread_start(void *, void *, void *, int);
extern Vector effect_footprint_check_ray_offset;
extern float effect_enemy_214_spray_circle_radius;
extern Vector effect_player_weapon_spray_position;
extern EffectRequest effect_blood_pool_group_request_template;
extern Request_213810 effect_blood_emitter_request_template;
extern EffectRequest effect_footprint_request_template;
extern EffectRequest effect_enemy_214_spray_request_template;
extern Request_213d40 effect_player_weapon_spray_request_template;

void effect_request_blood_pool_group(const Vector *pos, int unused2)
{
    EffectRequest req = effect_blood_pool_group_request_template;
    req.effect_class = 8;
    req.object_id = 0;
    req.id_output = 0;
    req.index = 0;
    sceVu0CopyVector(&req.position, pos);
    effect_create(&req);
}

void effect_request_blood_hit(void *first, void *second, void *third, int unused4)
{
    blood_spray_start(first, second, third, 0);
    blood_spread_start(first, second, third, 0);
}

void effect_request_blood_emitter(const Vec4 *position, const Vec4 *direction, int channel,
                  int handle, const Options *options, float strength, float rotation)
{
    Request_213810 request = effect_blood_emitter_request_template;
    Vec4 vector;
    sceVu0Normalize(&vector, direction);
    request.fields.type = 3;
    request.fields.handle = handle;
    request.fields.flags = 0;
    request.fields.state = 0;
    sceVu0CopyVector(&request.fields.position, position);
    request.fields.strength = strength;
    request.fields.channel = channel;

    if (options->flipY) {
        if (options->directionMode == 1) {
            float *y = &vector.y;
            if (*y > 0.0f)
                *y *= -1.0f;
        } else if (options->directionMode == 2) {
            float *y = &vector.y;
            if (*y < 0.0f)
                *y *= -1.0f;
        } else {
            vector.y *= -1.0f;
        }
    }
    if (options->flipX)
        vector.x *= -1.0f;
    if (options->flipZ)
        vector.z *= -1.0f;
    sceVu0ScaleVectorXYZ(&vector, &vector, rotation);
    sceVu0CopyVector(&request.fields.direction, &vector);
    effect_create(&request);
}

void effect_request_footprint_check(const Vector *from, const Vector *to, int group, int index)
{
    EffectRequest request;
    Hit hit;
    Vector endpoint;
    Vector *origin;
    map_get_room();
    request.object_id = 0;
    origin = &request.position;
    request.id_output = 0;
    sceVu0CopyVector(origin, from);
    sceVu0CopyVector(&request.direction, to);
    endpoint = effect_footprint_check_ray_offset;
    memset(&hit, 0, sizeof(hit));
    sceVu0AddVector(&endpoint, &endpoint, origin);
    collision_ray_test_floor(&hit, 0, origin, &endpoint);
    if (hit.result.kind == 1) {
        request.direction.v[1] = hit.result.height;
        request.position.v[1] = hit.result.height;
    }
    request.effect_class = 1;
    request.variant = group;
    request.index = index;
    effect_create(&request);
}

void effect_request_footprint(Qw *pos, int param, float ang) {
    EffectRequest p;
    float a;

    map_get_room();
    p = effect_footprint_request_template;
    p.effect_class = 0xC;
    p.object_id = 0;
    p.id_output = 0;
    sceVu0CopyVector(&(*(Qw *)&p.position), pos);
    if (ang > 0.0f) {
        a = fmodf(ang, 6.2831855f);
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        }
    } else {
        a = fmodf(ang, -6.2831855f);
        if (a < -3.1415927f) {
            a += 6.2831855f;
        }
    }
    p.intensity = a;
    p.scale = 1.0f;
    p.variant = param;
    p.index = 0;
    effect_create(&p);
}

void effect_request_enemy_214_spray(int flag, float x, float y, float z)
{
    EffectRequest request = effect_enemy_214_spray_request_template;
    int group = flag != 0 ? 1 : 2;
    Vector position;

    position.v[0] = x;
    request.effect_class = 0x12;
    position.v[1] = y;
    position.v[3] = 0.0f;
    position.v[2] = z;
    request.object_id = 0;
    request.id_output = 0;
    sceVu0CopyVector(&request.direction, &position);
    request.variant = group;
    (*(int *)&request.scale) = 0;
    request.index = 0;
    request.intensity = effect_enemy_214_spray_circle_radius;
    effect_create(&request);
}

void effect_stop_enemy_214_spray_sounds(void) {
    int mgr;
    unsigned int n;
    unsigned int i;

    mgr = (int)effect_system_get();
    n = effect_objects_count_class((void *)mgr, 0x12);
    for (i = 0; i < n; i++) {
        enemy_214_spray_stop_sound((void *)(effect_objects_get_state((void *)mgr, effect_objects_get_class_object_id((void *)mgr, 0x12, i))));
    }
}

void effect_request_player_weapon_spray(void)
{
    extern char effect_mirrored_weapon_spray_id;
    Request_213d40 request = effect_player_weapon_spray_request_template;
    Vector position = effect_player_weapon_spray_position;
    int flag = 0;
    int *index;
    const char **payload = &request.payload;
    int id;
    request.type = 0x13;
    request.flags = 0;
    *payload = 0;
    sceVu0CopyVector(&request.position, &position);
    index = &request.index;
    *index = 0;
    effect_create(&request);
    id = map_get_room();
    switch (id) {
    case 3:
    case 0xcd:
        flag = 1;
        break;
    }
    if (flag) {
        *index = 1;
        *payload = &effect_mirrored_weapon_spray_id;
        effect_create(&request);
    }
}

void effect_stop_mirrored_weapon_spray(void)
{
    extern int effect_mirrored_weapon_spray_id;
    int result0;
    int value2;
    int result5;

    result0 = (int)effect_system_get();
    value2 = effect_mirrored_weapon_spray_id;
    effect_objects_delete_by_id((void *)result0, value2);
    result5 = (int)effect_system_get();
    effect_objects_delete_all_of_class((void *)result5, 17);
}
