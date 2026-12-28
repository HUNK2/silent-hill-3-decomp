/* combat/battle_targets: 0x001e0d00 to 0x001e1b50. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-spatial-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "game/combat/battle_targets.h"
#include "game/combat/battle_interface.h"
#include "game/event/event_main.h"
#include "game/player/player_access.h"

typedef struct Object Object;
typedef struct ModeSlot ModeSlot;
typedef struct ObjectSlot ObjectSlot;
typedef struct Entry Entry;

typedef __int128 VectorView;
struct Object {
    signed char category;
    char gap[11];
    unsigned short kind;
    __int128 near_position;
    float f20;
    float f24;
    float f28;
    char pad2c[8];
    float f34;
    char reserved38[0x58];
    __int128 body_center;
    char reserveda0[0xfc];
    float health;
    unsigned char pad1a0[32];
    int status_flags;
};
struct ModeSlot {
    int mode;
    char padding[16];
};
struct ObjectSlot {
    Object *object;
    unsigned char fields[16];
};
typedef struct {
    unsigned char prefix[0x1b4];
    float front_search_radius;
    float around_search_offset;
    float around_search_radius;
} Limits;
typedef struct Channels {
    unsigned char is_in_first_range, is_in_second_range, reserved, priority;
} Channels;
typedef struct Actor {
    char header[12];
    unsigned short kind;
    char before_base[0x16];
    float base_y;
    char before_angle[12];
    float angle;
    char before_position[0x58];
    float body_center[4];
    char before_link[0x1c];
    struct Actor *next;
    char before_limits[0xf0];
    float front_search_offset, front_search_radius, around_search_offset, around_search_radius;
    unsigned int status_flags;
} Actor;
typedef struct Region {
    signed char category;
    char pad[15];
    float center[4];
    float end[4];
} Region;
typedef struct Record {
    void *object;
    int kind;
    float distance, weighted_distance;
    Channels channel;
} Record;
struct Entry {
    Object *object;
    int kind;
    unsigned char pad8[8];
    unsigned char is_in_first_range;
    unsigned char is_in_second_range;
    unsigned char pad12[2];
};
/* Table entries have an inferred stride of twenty bytes. */
typedef struct {
    void *object;
    int kind;
    char reserved[8];
    unsigned char flags[2];
    char tail[2];
} Entry_1e15c0;
typedef struct { unsigned char value; char gap[19]; } FlagSlot;

typedef struct {
    char before_position[0x20];
    Vector position;
} Query;
typedef struct {
    char before_kind[0xc];
    unsigned short kind;
    char before_flags[0x1b2];
    unsigned int flags;
} Actor_1e1b50;
typedef struct {
    Actor_1e1b50 *owner;
    int active, aux1, aux2;
    unsigned char visible;
    char rest[3];
} Slot_1e1b50;
typedef struct {
    char before_center[0x40];
    Vector center, bounds;
} Body;
typedef struct { int state; char data[60]; } Reply;

extern float math_sin(float), math_cos(float);
extern Actor *character_get_first(void);
extern void memcpy(void *, const void *, int);
extern float math_wrap_angle(float);
extern float math_atan2_xy(float, float);
extern void collision_body_find_by_owner(Body **, Actor_1e1b50 *);
extern void collision_ray_test(void *, void *, void *, void *, int);
extern void battle_test_line_to_target(void *destination, const Object *source, int index, int high_flag, int low_flag);
extern void *player_character;
extern void *player_battle_target;
extern Object *player_battle_target_alt;
extern int battle_target_free_count;
extern FlagSlot battle_target_list_is_in_first_range[];
extern FlagSlot battle_target_list_is_in_second_range[];
extern int battle_target_free_count;
extern ModeSlot battle_target_list_kind[];

void battle_test_line_to_point(int arg0, int arg1, int arg2)
{
    collision_ray_test((void *)arg0, (void *)arg1, (void *)((arg1 + 0x90)), (void *)arg2, 0x23f);
}

void battle_test_line_to_target(void *destination, const Object *source, int index,
                  int high_flag, int low_flag)
{
    extern ObjectSlot battle_target_list[];
    extern void collision_ray_test(void *, void *, void *, void *, int);
    VectorView start, end;
    unsigned flags = 0;
    sh3_copy_quad(&start, &source->body_center);
    switch (battle_target_list_kind[index].mode) {
    case 1:
        sh3_copy_quad(&end, &battle_target_list[index].object->body_center);
        break;
    case 2:
        sh3_copy_quad(&end, &battle_target_list[index].object->near_position);
        break;
    }
    /* The original only initializes the endpoint for modes 1 and 2. */
    flags |= 0x23e;
    if (high_flag)
        flags |= 0x400;
    if (low_flag)
        flags |= 1;
    collision_ray_test((void *)destination, (void *)source, (void *)&start, (void *)&end, flags);
}

static void battle_rate_target_ranges(volatile Channels *result, const Limits *limits,
                  const float *origin, const float *first, const float *second)
{
    int mask = 4;
    float first_distance = sh3_spatial_distance(origin, first);
    float second_distance = sh3_spatial_distance(origin, second);

    int first_near;
    if (!(first_distance <= limits->front_search_radius))
        first_near = 0;
    else
        first_near = 1;
    result->is_in_first_range = first_near;
    result->is_in_second_range = second_distance <= limits->around_search_radius ? 1 : 0;
    if (result->is_in_first_range)
        mask -= 2;
    if (result->is_in_second_range)
        mask -= 1;
    result->priority = mask;
}

static inline void swapRecords(Record *first, Record *second)
{
    Record swap;

    memcpy(&swap, first, sizeof(Record));
    memcpy(first, second, sizeof(Record));
    memcpy(second, &swap, sizeof(Record));
}

static inline Record *newRecord(int kind, void *object, const Channels *channel)
{
    extern Record battle_target_list[];
    battle_target_list[20 - battle_target_free_count].kind = kind;
    battle_target_list[20 - battle_target_free_count].channel = *channel;
    battle_target_list[20 - battle_target_free_count].object = object;
    return &battle_target_list[20 - battle_target_free_count];
}

/* The counter holds the free slots left out of 20. */
static inline int anyRecorded(void)
{
    if (battle_target_free_count == 20)
        return 0;
    return 1;
}

static inline int isCandidate(Actor *actor)
{
    switch (actor->kind >> 8) {
    case 1:
        return (!player_is_in_combat_action() && !(actor->kind & 0x80)) ? 1 : 0;
    case 2:
        if ((actor->status_flags & 0x2000) && !(actor->status_flags & 2))
            return 1;
        return 0;
    case 16:
        return 1;
    default:
        return 0;
    }
}

int battle_collect_targets(Actor *actor)
{
    extern Record battle_target_list[];
    float first[4], second[4];
    Channels channel;
    Actor *other;
    Region *region;
    float part, base_y;
    int found, count, i, j;

    part = actor->front_search_offset * math_sin(actor->angle);
    first[0] = actor->body_center[0] + part;
    first[1] = 375.0f + actor->body_center[1];
    part = actor->front_search_offset * math_cos(actor->angle);
    first[2] = actor->body_center[2] + part;
    part = actor->around_search_offset * math_sin(actor->angle);
    second[0] = actor->body_center[0] + part;
    base_y = actor->base_y;
    part = actor->body_center[1] - base_y;
    part = .5f * part;
    second[1] = base_y + part;
    part = actor->around_search_offset * math_cos(actor->angle);
    second[2] = actor->body_center[2] + part;

    other = character_get_first();
    for (; other; other = other->next) {
        if (other == actor)
            continue;

        if (isCandidate(other)) {
            battle_rate_target_ranges(&channel, (const Limits *)actor, other->body_center,
                         first, second);
            if (battle_target_free_count) {
                Record *record = newRecord(1, other, &channel);
                float *distance;

                *(distance = &record->distance) = sh3_distance3(actor->body_center, other->body_center);
                record->weighted_distance = *distance * (float)(unsigned int)record->channel.priority;
                --battle_target_free_count;
            }
        }
    }

    found = anyRecorded();
    count = event_list_look_points(region = player_get_look_point_buffer());
    for (i = 0; i < count; ++i) {
        battle_rate_target_ranges(&channel, (const Limits *)actor, region[i].center,
                     first, second);
        channel.priority = 6 - region[i].category;
        if (channel.is_in_first_range && battle_target_free_count) {
            Record *record = newRecord(2, &region[i], &channel);
            float *distance;

            *(distance = &record->distance) = sh3_distance3(actor->body_center, region[i].center);
            record->weighted_distance = *distance * (float)(unsigned int)record->channel.priority;
            --battle_target_free_count;
        }
    }

    for (i = 0; i < 19 - battle_target_free_count; ++i) {
        for (j = i + 1; j < 20 - battle_target_free_count; ++j) {
            if (battle_target_list[i].weighted_distance <= battle_target_list[j].weighted_distance)
                continue;
            swapRecords(&battle_target_list[i], &battle_target_list[j]);
        }
    }
    return found;
}

Object *battle_select_target(void *arg) {
    extern Entry battle_target_list[];
    int i;
    Object *fallback;
    int offset;
    Entry *e;
    fallback = 0;
    if (battle_target_free_count == 0x14) {
        return 0;
    }
    for (i = 0, offset = 0; i < 0x14 - battle_target_free_count; offset += sizeof(Entry), ++i) {
        e = (Entry *)((unsigned char *)battle_target_list + offset);
        if (e->kind == 1) {
            Object *obj = e->object;
            if (obj->kind == 0x103d) {
                if (e->is_in_first_range || e->is_in_second_range) {
                    return battle_target_list[i].object;
                }
            } else if ((obj->kind >> 8) == 2 && !(obj->status_flags & 0x20000)) {
                if (e->is_in_first_range || e->is_in_second_range) {
                    int res[16];
                    battle_test_line_to_target((void *)res, (const Object *)arg, i, 1, 1);
                    if (res[0] == 3 && res[4] == (int)e->object) {
                        Object *o = e->object;
                        if (o->status_flags & 8) {
                            if (o->health > 0.0f && fallback == 0) {
                                fallback = o;
                            }
                        } else {
                            return battle_target_list[i].object;
                        }
                    }
                }
            }
        }
    }
    return fallback;
}

int battle_can_keep_target(void)
{
    extern Entry_1e15c0 battle_target_list[];
    int i;

    if (player_battle_target == 0 || battle_target_free_count == 20)
        return 0;
    for (i = 0; i < 20 - battle_target_free_count; ++i) {
        if (battle_target_list[i].kind == 1 && battle_target_list[i].object == player_battle_target) {
            if (battle_target_list[i].flags[0] || battle_target_list[i].flags[1]) {
                int result[16];
                battle_test_line_to_target((void *)result, (const Object *)player_character, i, 1, 0);
                if (result[0] == 0 && battle_is_character_dead(player_battle_target) == 0)
                    return 1;
            }
            break;
        }
    }
    return 0;
}

Object *battle_select_next_target(Object *a0, int a1) {
    extern Entry battle_target_list[20];
    int i;
    int buf[16];
    if (battle_target_free_count == 0x14) {
        return 0;
    }
    for (i = 0; i < 0x14 - battle_target_free_count; i++) {
        Entry *slot = &battle_target_list[i];
        Object *p;
        float ang;
        if (slot->kind != 1) {
            continue;
        }
        p = slot->object;
        if (player_battle_target_alt == p) {
            continue;
        }
        if ((p->kind >> 8) != 2) {
            continue;
        }
        if (slot->is_in_first_range == 0 && slot->is_in_second_range == 0) {
            continue;
        }
        ang = math_wrap_angle(math_atan2_xy(p->f28 - a0->f28, p->f20 - a0->f20) - a0->f34);
        if ((a1 == 1 && ang > 0.0f) || (a1 == -1 && ang < 0.0f)) {
            battle_test_line_to_target((void *)buf, a0, i, 1, 1);
            if (buf[0] == 3) {
                return battle_target_list[i].object;
            }
        }
    }
    return 0;
}

void battle_get_look_targets(void *query, Object **out1, Object **out2)
{
    extern Entry battle_target_list[];
    int i;
    int offset;
    Entry *e;
    int res[16];
    offset = 0;
    i = 0;
    goto check;
    do {
        e = (Entry *)((char *)battle_target_list + offset);
        if (!e->is_in_first_range && !e->is_in_second_range)
            goto advance;
        battle_test_line_to_target((void *)res, (const Object *)query, i, 1, 1);
        if (res[0] == 1 || res[0] == 2)
            goto advance;

        switch (e->kind) {
        case 1:
            if (e->object->status_flags & 0x20000)
                goto advance;
            *out1 = battle_target_list[i].object;
            *out2 = 0;
            return;
        case 2:
            *out2 = battle_target_list[i].object;
            *out1 = 0;
            return;
        }
    advance:
        offset += sizeof(Entry);
        ++i;
    check:
        ;
    } while (i < 0x14 - battle_target_free_count);
    *out2 = 0;
    *out1 = 0;
}

Object *battle_get_listed_target(int index, int kind)
{
    extern ObjectSlot battle_target_list[];
    Object *result;

    if (index < 20)
        goto inspect;
    return 0;

inspect:
    if (kind != battle_target_list_kind[index].mode)
        goto missing;

    switch (kind) {
    case 1:
        result = battle_target_list[index].object;
        if ((result->kind >> 8) == 2 &&
            (battle_target_list_is_in_first_range[index].value || battle_target_list_is_in_second_range[index].value))
            return result;
        break;
    case 2:
        result = battle_target_list[index].object;
        if (result->category == 3 &&
            (battle_target_list_is_in_first_range[index].value || battle_target_list_is_in_second_range[index].value))
            return result;
        break;
    }

missing:
    return 0;
}

/* The caller supplies a nonnegative slot index. */
Object *battle_get_enemy_target(int index)
{
    extern ObjectSlot battle_target_list[20];
    Object *actor;
    if (index >= 20)
        return 0;
    actor = battle_target_list[index].object;
    if (actor && (actor->kind >> 8) == 2)
        return actor;
    return 0;
}

Actor_1e1b50 *battle_find_downed_enemy(Query *query, Vector *result)
{
    extern Slot_1e1b50 battle_target_list[];
    Reply reply;
    Body *bodies[12];
    Vector point;
    int i, j, body_offset, offset;
    Body **entry;
    Body *body;
    Slot_1e1b50 *slot;
    Actor_1e1b50 *actor;
    unsigned int flags;
    float distance;

    if (battle_target_free_count == 20)
        return 0;
    i = 0;
    offset = 0;
    goto check_slots;
scan:
    slot = (Slot_1e1b50 *)((char *)battle_target_list + offset);
    if (slot->active != 1)
        goto next_slot;
    actor = slot->owner;
    if ((actor->kind >> 8) != 2 || !slot->visible)
        goto next_slot;
    flags = actor->flags;
    if ((flags & 2) || !(flags & 8))
        goto next_slot;
    collision_body_find_by_owner(bodies, actor);
    j = 0;
    body_offset = 0;
    goto check_bodies;
intersect:
    sh3_transfer_quad(&body->center, &point);
    body = *entry;
    point.v[1] = 0.5f * (body->center.v[1] + body->bounds.v[1]);
    battle_test_line_to_point((int)&reply, (int)query, (int)&point);
    if (reply.state != 1) {
        body = *entry;
        distance = sh3_spatial_distance(body->center.v, query->position.v);
        if (distance - body->bounds.v[3] <= 300.0f) {
            sh3_transfer_quad(&bodies[j]->center, result);
            return battle_target_list[i].owner;
        }
    }
    body_offset += sizeof(Body *);
    ++j;
check_bodies:
    entry = (Body **)((char *)bodies + body_offset);
    body = *entry;
    if (body)
        goto intersect;
next_slot:
    offset += sizeof(Slot_1e1b50);
    ++i;
check_slots:
    if (i < 20 - battle_target_free_count)
        goto scan;
    return 0;
}
