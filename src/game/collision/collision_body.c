/* collision/collision_body: 0x0019f750 to 0x001a27a0. The grouping is well supported. */

#include "hit.h"
#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-length-v1.h"
#include "ps2-helpers/ee-magnitude-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "ps2-helpers/ee-zero-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-offset-v1.h"
#include "ps2-helpers/vu-quantize-volatile-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/collision/collision_body.h"
#include "game/collision/collision_kernel.h"
#include "game/main/frame_time.h"

typedef struct Entry2 Entry2;
typedef struct Result Result;

typedef struct Cell Cell;
typedef struct {
    int count;
    unsigned char reserved[0x80];
} LargeBuffer;
typedef struct {
    int count;
    unsigned char reserved[0x40];
} SmallBuffer;
/* These records and actor fields are named by their use in this update. */
/* Provisional collision buffers, tags and object layout. Caller provides a valid slot and count. */

typedef struct {
    unsigned char reserved00[4];
    unsigned flags;
    unsigned char reserved08[0x18];
    Vector position;
    unsigned char reserved30[0x40];
    Vector previous;
    unsigned char reserved80[0x54];
    float floor;
} Actor;
typedef struct {
    Vector unknown00;
    Vector position;
    Vector unknown20[2];
    Vector accumulated;
    Vector unknown50;
    Actor *actor;
    unsigned char reserved64[0x1c];
    Vector origin;
    Vector unknown90[7];
    Vector delta;
    short active;
    short follow;
    int source_index;
    int unknown118;
    void (*update)(Actor *);
} Entry;
/* Registers a moving collision body. The repeated expression
 * collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]]
 * is the record being filled in the active bank, probably a macro originally.
 * Layouts are inferred from access widths and offsets. */

typedef struct {
    Vec4 axis, center, extent;
} Shape;
typedef struct {
    char beforeOrigin[0x20];
    Vec4 position;
    char beforeDestination[0xa0];
    Vec4 previous_position;
} State;
typedef void (*BodyCallback)(void);
typedef struct {
    Shape first, second;
    State *state;
    char unused64[12];
    Vec4 midpoint, reference;
    char unused90[16];
    Vec4 previous, motion, halfMotion, correction;
    float heading;
    int hasCorrection;
    char unusede8[8];
    Vec4 pending;
    char unused100[16];
    short firstActive, secondActive;
    int group;
    unsigned char options;
    char unused119[3];
    BodyCallback callback;
} Body;
typedef float Vec4_1a04a0[4] __attribute__((aligned(16)));
typedef struct {
    char beforePosition[0x10];
    Vec4_1a04a0 position;
    char beforeMidpoint[0x50];
    Vec4_1a04a0 midpoint, reference, previous, initial, motion, halfMotion, correction;
    float heading;
    int hasCorrection;
    char beforePending[8];
    Vec4_1a04a0 pending;
    char trailing[0x20];
} Body_1a04a0;
typedef struct { int first, second; } Pair;
typedef struct {
    char pad0[0x60];
    int field60;
    char pad64[0xBC];
} Item;
typedef struct {int count;int items[32];} List;
typedef struct {int count;int items[16];} List_1a0740;
typedef struct {
    char pad0[4];
    int priority;
    char pad1[8];
    Vec4 position;
    char pad2[12];
    float limit;
    char pad3[0x30];
    int id;
    char pad4[0x3c];
    Vec4 previous;
    Vec4 motion;
    char pad5[16];
    Vec4 correction;
    float heading;
    int hasCorrection;
    char pad6[8];
    Vec4 pending;
    char pad7[16];
    short active;
    char pad8[14];
} Body_1a09b0;
typedef struct { float values[5]; } Weights;
/* Adds a displacement to a base vector, then limits X and Z of the sum to
   the range spanned by the two inputs. Vector layout is provisional. */

/* The bytes need one volatile operation. Which one is uncertain. */
typedef union { __int128 q; float axis[4]; int fixed[4]; } Vector_1a11a0;
typedef struct {
    char reserved00[0x10];
    Vector_1a11a0 position;
    char reserved20[0x40];
    struct Object *object;
    char reserved64[0x1c];
    Vector_1a11a0 previous, limit;
    char reserveda0[0x30];
    Vector_1a11a0 correction;
    int reservede0, hitKind;
    char reservede8[0x38];
} Slot;
typedef struct Object {
    char reserved00[0x20];
    Vector_1a11a0 position;
    char reserved30[0xa0];
    Vector_1a11a0 previous;
} Object;
typedef struct {
    char reserved00[0x60];
    int first[32], second[16], third[17];
    int firstOffset;
    int reserved168;
    int secondOffset, thirdOffset;
} Resource;
typedef struct {
    const Resource *resource;
    unsigned char index;
    char reserved[3];
} Model;
typedef float Vector_1a1630[4] __attribute__((aligned(16)));
struct Entry2 {
    unsigned char active;
    unsigned char info[7];
    int tag;
    int data[17];
};
typedef struct { int data[3]; unsigned short type; char state[434]; int flags; } Actor_1a1630;
typedef struct { int data[24]; Actor_1a1630 *actor; int extra[47]; } Slot_1a1630;
typedef struct { int hit, unknown[7]; Vector_1a1630 point; int id, fields[3]; } HitView;
struct Result {
    int type;
    unsigned char pad04[12];
    float point[4];
    int id;
    int fields[11];
};
typedef struct { int n; Entry2 *list[32]; } Group;
typedef struct { int hit, unknown[7]; Vector point; int id, fields[3]; } Hit_1a1830;
typedef struct { int hit, unknown[3]; Vector point; int id, fields[11]; } Result_1a1830;
typedef struct {
    int kind;
    char pad0[12];
    Vec4 offset;
    const void *polygon;
    char pad1[12];
    Vec4 normal;
    float heading;
    char pad2[12];
} Hit_1a1a50;
typedef struct {
    char pad0[0x20];
    Vec4 origin;
    char pad1[0xa0];
    Vec4 destination;
    char pad2[0xe0];
    unsigned flags;
} State_1a1a50;
typedef struct { Vector_1a1630 vectors[3]; } Entry_1a2370;
typedef struct {
    unsigned char unknown[0x20];
    Vector_1a1630 point;
    unsigned char pad30[0x10];
} Hit_1a2370;
typedef struct {
    unsigned char reserved[0x20];
    Vector_1a1630 position;
    unsigned char pad30[0xf0];
    Vector_1a1630 surface;
    float groundHeight;
} Actor_1a2460;

typedef struct {
    unsigned char fields[0x50];
} Item_1a2530;
typedef struct {
    unsigned char fields0[0x20];
    int indexOffsets[80];
    int itemOffset;
} Group_1a2530;
typedef struct {
    Group_1a2530 *group;
    unsigned char index;
} Entry_1a2530;
typedef struct {
    unsigned char flag;
    char pad[0x4F];
} Item_1a2690;
typedef struct {
    int count;
    Item_1a2690 *lists[16];
} Group_1a2690;
typedef struct {
    unsigned char active;
    unsigned char is_quad;
    char reserved[14];
    Vector vertex[4];
} Polygon;

extern void memcpy(void *, const void *, int);
extern float math_wrap_angle(float);
extern float math_atan2_xy(float, float);
extern void collision_polygon_plane(const void *, void *);
extern int collision_cylinder_cylinder_test(void *, const void *, const void *);
extern int FUN_0019fd50(const Shape *first, const Shape *second, State *state, BodyCallback callback, int group, int options);
extern void collision_body_gather_mesh_contacts(void *context, volatile int *count, Entry2 *entries, const int *indices, int slot);
extern int collision_body_resolve_contacts(const State_1a1a50 *state, void *output, int *hitKind, int count, float heading);
extern void collision_body_test_wall_polygon(void *, Entry2 *, void *);
extern void collision_body_gather_cylinder_contacts(const Entry_1a2370 *origin, volatile int *count, const Entry_1a2370 *entries, const int *indices);
extern void collision_body_snap_to_ground(Actor_1a2460 *actor);
extern void collision_find_floor_edge_dynamic(const Vec4_1a04a0 *a0, const Vec4_1a04a0 *a1, Vec4_1a04a0 *a2, Vec4_1a04a0 *a3, Vec4_1a04a0 *t0, float *t1, Vec4_1a04a0 *t2);
extern void collision_find_floor_edge_polygon(const Polygon *polygon, const Vector *start, const Vector *end, Vector *out_a, Vector *out_b, Vector *out_point, float *best, Vector *out_plane);
extern int collision_segments_cross_xz(const Vector *, const Vector *, const Vector *, const Vector *);
extern void *collision_map_get_cells_near(const void *);
extern void collision_ray_test_floor(Hit *, void *, const Vector_1a1630 *, const Vector_1a1630 *);
extern const Weights collision_body_push_priority_weights;
extern int collision_hit_empty_record_kind;
extern int collision_hit_count;
extern int collision_attack_queue_count;
extern int collision_dynamic_extra_second_count;
extern int collision_dynamic_extra_write_bank;
extern int collision_moved_floor_buffer;
extern Group_1a2690 collision_dynamic_floor_lists_alt[2];
extern int collision_dynamic_floor_second_count;
extern int collision_dynamic_floor_write_bank;
extern int collision_dynamic_floor_write_bank;
extern int collision_dynamic_wall_second_count;
extern int collision_dynamic_wall_write_bank;
extern Pair collision_body_excluded_pairs[];
extern Item collision_bodies_alt[2][32];
extern int collision_body_counts_alt[2];
extern int collision_body_second_count;
extern int collision_body_write_bank;
extern int collision_map_is_enabled;
extern Cell *collision_map_data_slots[16];
extern int collision_body_excluded_pair_count;
extern int collision_body_write_bank;

void collision_init(void)
{
    extern int collision_body_counts;
    extern int collision_dynamic_wall_lists;
    extern int collision_dynamic_floor_lists;
    extern int collision_dynamic_extra_lists;
    int i;
    collision_body_write_bank = 0;
    collision_dynamic_wall_write_bank = 0;
    collision_map_is_enabled = 1;
    collision_dynamic_floor_write_bank = 0;
    collision_body_counts = 0;
    collision_body_second_count = 0;
    collision_dynamic_wall_lists = 0;
    collision_dynamic_wall_second_count = 0;
    collision_dynamic_floor_lists = 0;
    collision_dynamic_floor_second_count = 0;
    collision_dynamic_extra_lists = 0;
    collision_dynamic_extra_second_count = 0;
    collision_moved_floor_buffer = 0;
    collision_hit_empty_record_kind = 0;
    collision_hit_count = 0;
    for (i = 0; i < 16; ++i)
        collision_map_data_slots[i] = 0;
}

/* The indices select alternating buffers. Counter meanings are provisional. */
void collision_begin_frame(void)
{
    extern int collision_body_counts[];
    extern LargeBuffer collision_dynamic_wall_lists[];
    extern SmallBuffer collision_dynamic_floor_lists[];
    extern SmallBuffer collision_dynamic_extra_lists[];
    int index0, index1, index2, index3;

    index0 = collision_body_write_bank ? 0 : 1;
    collision_body_write_bank = index0;
    collision_body_counts[index0] = 0;
    collision_attack_queue_count = 0;

    index1 = collision_dynamic_wall_write_bank ? 0 : 1;
    collision_dynamic_wall_write_bank = index1;
    collision_dynamic_wall_lists[index1].count = 0;

    index2 = collision_dynamic_floor_write_bank ? 0 : 1;
    collision_dynamic_floor_write_bank = index2;
    collision_dynamic_floor_lists[index2].count = 0;
    collision_moved_floor_buffer = 0;

    index3 = collision_dynamic_extra_write_bank ? 0 : 1;
    collision_dynamic_extra_write_bank = index3;
    collision_dynamic_extra_lists[index3].count = 0;
    collision_body_excluded_pair_count = 0;
}

void collision_body_update_all(void)
{
    extern Entry collision_bodies[][32];
    extern int collision_body_counts[];
    Vector difference;
    int i;
    int j;

    collision_body_resolve_all();
    for (i = 0; i < collision_body_counts[collision_body_write_bank]; ++i) {
        if (!collision_bodies[collision_body_write_bank][i].active) {
            if (collision_bodies[collision_body_write_bank][i].follow == 1)
                sh3_vu_add4(&collision_bodies[collision_body_write_bank][i].accumulated, &collision_bodies[collision_body_write_bank][i].accumulated,
                           &collision_bodies[collision_body_write_bank][collision_bodies[collision_body_write_bank][i].source_index].delta);
        } else {
            for (j = i + 1; j < collision_body_counts[collision_body_write_bank]; ++j) {
                if (collision_bodies[collision_body_write_bank][i].actor != collision_bodies[collision_body_write_bank][j].actor)
                    break;
                sh3_vu_sub4(&difference, &collision_bodies[collision_body_write_bank][j].position,
                           &collision_bodies[collision_body_write_bank][j].origin);
                sh3_vu_add4(&collision_bodies[collision_body_write_bank][i].position, &collision_bodies[collision_body_write_bank][i].position, &difference);
            }
            if (collision_bodies[collision_body_write_bank][i].source_index == 0) {
                collision_bodies[collision_body_write_bank][i].position.v[3] = 1.0f;
                sh3_vu_sub4(&difference, &collision_bodies[collision_body_write_bank][i].position, &collision_bodies[collision_body_write_bank][i].origin);
                collision_bodies[collision_body_write_bank][i].actor->position.v[0] += difference.v[0];
                collision_bodies[collision_body_write_bank][i].actor->position.v[2] += difference.v[2];
                collision_bodies[collision_body_write_bank][i].actor->previous.v[0] += difference.v[0];
                collision_bodies[collision_body_write_bank][i].actor->previous.v[2] += difference.v[2];
                sh3_vu_add4(&collision_bodies[collision_body_write_bank][i].accumulated, &collision_bodies[collision_body_write_bank][i].accumulated, &difference);
                collision_bodies[collision_body_write_bank][i].accumulated.v[3] = 1.0f;
                collision_bodies[collision_body_write_bank][i].update(collision_bodies[collision_body_write_bank][i].actor);
                difference.v[1] = collision_bodies[collision_body_write_bank][i].actor->floor - collision_bodies[collision_body_write_bank][i].actor->position.v[1];
                if (!(sh3_magnitude_abs(difference.v[1]) <= 600.0f / frame_time_get_rate())) {
                    if (!(collision_bodies[collision_body_write_bank][i].actor->flags & 10u)) {
                        difference.v[1] /= 2.0f;
                        collision_bodies[collision_body_write_bank][i].actor->position.v[1] += difference.v[1];
                        collision_bodies[collision_body_write_bank][i].actor->previous.v[1] += difference.v[1];
                        collision_bodies[collision_body_write_bank][i].accumulated.v[1] += difference.v[1];
                    }
                }
                sh3_copy_quad(&collision_bodies[collision_body_write_bank][i].delta, &difference);
                i = j - 1;
            }
        }
    }
}

int collision_add_body(const Shape *first, const Shape *second, State *state,
                 void (*callback)(void), int group)
{
    return FUN_0019fd50(first, second, state, callback, group, 0);
}
int FUN_0019fd50(const Shape *first, const Shape *second, State *state,
                 BodyCallback callback, int group, int options)
{
    extern Body collision_bodies[2][32];
    extern int collision_body_counts[2];
    Vec4 relative;

    if (first->extent.w == 0.0f)
        collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].firstActive = 0;
    else
        collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].firstActive = 1;
    if (second->extent.w == 0.0f)
        collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].secondActive = 0;
    else
        collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].secondActive = 1;

    memcpy(&collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].first, first, sizeof(Shape));
    memcpy(&collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].second, second, sizeof(Shape));
    sh3_vec_direction(&state->previous_position, &state->position, &relative);
    sh3_vec_sub(&first->center, &relative, &collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].previous);
    sh3_vec_sub(&first->center, &relative, &collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].first.center);
    sh3_vu_scale4(&relative, &relative, 0.5f);
    sh3_vu_add4(&collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].midpoint, &collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].first.center, &relative);
    sh3_copy_quad(&collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].reference, &first->center);
    collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].state = state;
    sh3_vec_direction(&state->previous_position, &state->position, &collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].motion);

    if (collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].motion.x == 0.0f && collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].motion.z == 0.0f)
        collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].heading = 3.402823466e38f;
    else
        collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].heading = math_atan2_xy(collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].motion.x, collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].motion.z);

    sh3_vu_scale4(&collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].motion, &collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].motion, 0.5f);
    sh3_copy_quad(&collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].halfMotion, &collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].motion);
    sh3_zero_quad(&collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].pending);
    if (callback == 0)
        collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].callback = (BodyCallback)collision_body_snap_to_ground;
    else
        collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].callback = callback;
    sh3_zero_quad(&collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].correction);
    collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].hasCorrection = 0;
    collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].group = group;
    collision_bodies[collision_body_write_bank][collision_body_counts[collision_body_write_bank]].options = options;
    ++collision_body_counts[collision_body_write_bank];
    if (group == 0)
        return collision_body_counts[collision_body_write_bank] - 1;
    return 0;
}

void collision_body_start_second_half(void)
{
    extern Body_1a04a0 collision_bodies[2][32];
    extern int collision_body_counts[2];
    int bank;
    int index = 0;
    int offset = 0;

    for (; index < collision_body_counts[bank = collision_body_write_bank]; offset += sizeof(Body_1a04a0)) {
        Body_1a04a0 *body = (Body_1a04a0 *)((char *)collision_bodies[bank] + offset);
        sh3_copy_quad(&body->previous, &body->position);
        body = (Body_1a04a0 *)((char *)collision_bodies[collision_body_write_bank] + offset);
        sh3_copy_quad(&body->initial, &body->position);
        body = (Body_1a04a0 *)((char *)collision_bodies[collision_body_write_bank] + offset);
        sh3_vu_add4(&body->midpoint, &body->position, &body->motion);
        body = (Body_1a04a0 *)((char *)collision_bodies[collision_body_write_bank] + offset);
        sh3_copy_quad(&body->motion, &body->halfMotion);
        body = (Body_1a04a0 *)((char *)collision_bodies[collision_body_write_bank] + offset);
        sh3_zero_quad(&body->pending);
        body = (Body_1a04a0 *)((char *)collision_bodies[collision_body_write_bank] + offset);
        sh3_zero_quad(&body->correction);
        body = (Body_1a04a0 *)((char *)collision_bodies[collision_body_write_bank] + offset);
        ++index;
        body->hasCorrection = 0;
    }
}

int collision_body_is_pair_excluded(int first, int second)
{
    unsigned int i, offset;
    const Pair *pair;
    for (i = 0, offset = 0;
         pair = (const Pair *)((const unsigned char *)collision_body_excluded_pairs + offset), i < ((unsigned int)collision_body_excluded_pair_count);
         offset += sizeof(Pair), ++i) {
        if ((pair->first == first && pair->second == second) ||
            (pair->second == first && pair->first == second))
            return 1;
    }
    return 0;
}

void collision_body_find_by_owner(Item **out, char *val) {
    int idx;
    int i;
    Item *p;

    idx = (collision_body_write_bank != 0) ? 0 : 1;
    for (i = 0; i < collision_body_counts_alt[idx]; i++) {
        p = &collision_bodies_alt[idx][i];
        if (p->field60 == (int)val) {
            *out++ = p;
        }
    }
    *out = 0;
}

void collision_add_dynamic_walls(char *v){
    extern List collision_dynamic_wall_lists[];int i=collision_dynamic_wall_write_bank;collision_dynamic_wall_lists[i].items[collision_dynamic_wall_lists[i].count]=(int)v;++collision_dynamic_wall_lists[i].count;}

void collision_add_dynamic_floors(char *v){
    extern List_1a0740 collision_dynamic_floor_lists[];int i=collision_dynamic_floor_write_bank;collision_dynamic_floor_lists[i].items[collision_dynamic_floor_lists[i].count]=(int)v;++collision_dynamic_floor_lists[i].count;}

static inline void limit_length(Vec4 *vector, const Body_1a09b0 *body)
{
    float length = sh3_length_xz(&vector->x);
    if (body->limit < length)
        sh3_vu_scale4(vector, vector, body->limit / length);
}
static inline void move_x(Body_1a09b0 *body, const Body_1a09b0 *current)
{
    if (0.0f == current->pending.x) {
        body->position.x += current->motion.x;
    } else if (current->pending.x * current->motion.x < 0.0f) {
        body->position.x += current->pending.x;
    } else if (!(sh3_unary_abs(current->pending.x) <= sh3_unary_abs(current->motion.x))) {
        body->position.x += current->pending.x;
    } else {
        body->position.x += current->motion.x;
    }
}
static inline void move_z(Body_1a09b0 *body, const Body_1a09b0 *current)
{
    if (0.0f == current->pending.z) {
        body->position.z += current->motion.z;
    } else if (current->pending.z * current->motion.z < 0.0f) {
        body->position.z += current->pending.z;
    } else if (!(sh3_unary_abs(current->pending.z) <= sh3_unary_abs(current->motion.z))) {
        body->position.z += current->pending.z;
    } else {
        body->position.z += current->motion.z;
    }
}
static inline void apply_correction(Body_1a09b0 *body, const Body_1a09b0 *current)
{
    if (current->hasCorrection)
        sh3_vu_add4(&body->position, &body->position, &current->correction);
}
void collision_body_resolve_all(void)
{
    extern volatile int collision_body_counts[2];
    extern Body_1a09b0 collision_bodies[2][32];
    int phase;
    int j;
    int bank;
    Body_1a09b0 *current;
    int hits;
    Body_1a09b0 *other;
    Body_1a09b0 *body;
    int i;
    int pass;
    Vec4 contacts[4] __attribute__((aligned(16)));
    Vec4 rebound __attribute__((aligned(16)));
    Weights weights __attribute__((aligned(16)));

    phase = 0;
    hits = 0;
    do {
        if (phase != 0)
            collision_body_start_second_half();
        pass = 0;
        do {
            for (i = 0; i < collision_body_counts[bank = collision_body_write_bank]; ++i) {
                float motion, angle;
                if (!collision_bodies[bank][i].active)
                    continue;
                body = &collision_bodies[bank][i];
                sh3_copy_quad(&body->previous, &body->position);
                move_x(body, &collision_bodies[collision_body_write_bank][i]);
                move_z(body, &collision_bodies[collision_body_write_bank][i]);
                current = &collision_bodies[collision_body_write_bank][i];
                motion = current->motion.x;
                if (0.0f == motion && 0.0f == current->motion.z)
                    current->heading = 3.402823466e38f;
                else {
                    angle = math_atan2_xy(motion, current->motion.z);
                    current = &collision_bodies[collision_body_write_bank][i];
                    current->heading = angle;
                }
                collision_body_push_from_walls(i);
                apply_correction(body, &collision_bodies[collision_body_write_bank][i]);

                sh3_zero_quad(&collision_bodies[collision_body_write_bank][i].pending);
                if (body->priority == 4)
                    continue;
                for (j = 0; j < collision_body_counts[bank = collision_body_write_bank]; ++j) {
                    int firstId, secondId, priorityOffset, priority;
                    float fraction;
                    Vec4 *delta;
                    if (i == j)
                        continue;
                    if (!collision_bodies[bank][j].active)
                        continue;
                    secondId = collision_bodies[bank][j].id;
                    firstId = collision_bodies[bank][i].id;
                    if (firstId == secondId || collision_body_is_pair_excluded(firstId, secondId))
                        continue;

                    other = &collision_bodies[collision_body_write_bank][j];
                    if (!collision_cylinder_cylinder_test(contacts, &other->position, &body->position))
                        continue;

                    contacts[2].y = 0.0f;
                    delta = &contacts[2];
                    limit_length(delta, body);
                    sh3_vu_add4(&body->position, &body->position, delta);
                    weights = collision_body_push_priority_weights;
                    priority = other->priority;
                    /* Priority 4 marks an immovable body. */
                    if (priority != 4) {
                        priorityOffset = body->priority - priority;
                        if (priorityOffset < 0)
                            priorityOffset = 0;
                        else
                            ++priorityOffset;
                        fraction = 1.0f - weights.values[priorityOffset];
                        sh3_vu_scale4(&rebound, delta, fraction);
                    } else {
                        sh3_vu_origin(&rebound);
                    }
                    rebound.x *= -1.0f;
                    rebound.z *= -1.0f;
                    limit_length(&rebound, other);
                    collision_body_merge_push((float *)&collision_bodies[collision_body_write_bank][j].pending, (float *)&rebound);
                    ++hits;
                }
                sh3_zero_quad(&collision_bodies[bank][i].motion);
                collision_body_push_from_walls(i);
                apply_correction(body, &collision_bodies[collision_body_write_bank][i]);
            }
            if (!hits)
                break;
            hits = 0;
        } while (++pass < 3);
        ++phase;
    } while (phase < 2);
}

static inline float limit(float value, float low, float high)
{
    return value < low ? low : (value > high ? high : value);
}
static inline void clamp_between(float *value, float b, float a)
{
    if (a > b) {
        *value = limit(*value, b, a);
    } else {
        *value = limit(*value, a, b);
    }
}
void collision_body_merge_push(float *a, const float *b)
{
    Vector sum;

    sh3_vu_add4(&sum, a, b);
    clamp_between(&sum.v[0], b[0], a[0]);
    clamp_between(&sum.v[2], b[2], a[2]);
    sh3_copy_quad(a, &sum);
}

void collision_body_push_from_walls(int index)
{
    extern Slot collision_bodies[][32];
    extern void collision_body_gather_mesh_contacts(Slot *, volatile int *, const void *, const void *, int);
    extern int collision_body_resolve_contacts(Object *, Vector_1a11a0 *, volatile int *, int, float);
    /* The declaration order of these locals was chosen to fit the registers. */
    const Model *model;
    const Model *list;
    Vector_1a11a0 displacement;
    volatile int hits = 0;
    float heading;

    collision_bodies[collision_body_write_bank][index].hitKind = 0;
    sh3_zero_quad(&collision_bodies[collision_body_write_bank][index].correction);
    collision_body_gather_dynamic_contacts(&collision_bodies[collision_body_write_bank][index], &hits, index);
    model = collision_map_get_cells_near(&collision_bodies[collision_body_write_bank][index].position);
    list = model;
    if (model->resource) {
        for (; model->resource; ++model) {
            const void *start;
            const void *entry;
            int entryIndex;
            const char *resource;

            /* These locals only affect load order and register choice. */
            resource = (const char *)model->resource;
            entryIndex = model->index;
            start = resource + ((const Resource *)resource)->firstOffset;
            entry = resource + ((const Resource *)resource)->first[entryIndex];
            collision_body_gather_mesh_contacts(&collision_bodies[collision_body_write_bank][index], &hits, start, entry, index);
        }
        for (model = list; model->resource; ++model) {
            const void *start;
            const void *entry;
            int entryIndex;
            const char *resource;

            /* These locals only affect load order and register choice. */
            resource = (const char *)model->resource;
            entryIndex = model->index;
            start = resource + ((const Resource *)resource)->secondOffset;
            entry = resource + ((const Resource *)resource)->second[entryIndex];
            collision_body_gather_mesh_contacts(&collision_bodies[collision_body_write_bank][index], &hits, start, entry, index);
        }
        for (model = list; model->resource; ++model) {
            const void *start;
            const void *entry;
            int entryIndex;
            const char *resource;

            /* These locals only affect load order and register choice. */
            resource = (const char *)model->resource;
            entryIndex = model->index;
            start = resource + ((const Resource *)resource)->thirdOffset;
            entry = resource + ((const Resource *)resource)->third[entryIndex];
            collision_body_gather_cylinder_contacts((Entry_1a2370 *)&collision_bodies[collision_body_write_bank][index], &hits, start, entry);
        }
    }

    sh3_vu_sub4(&displacement, &collision_bodies[collision_body_write_bank][index].position, &collision_bodies[collision_body_write_bank][index].previous);
    sh3_vu_add4(&displacement, &collision_bodies[collision_body_write_bank][index].object->position, &displacement);
    sh3_vu_sub4(&displacement, &displacement, &collision_bodies[collision_body_write_bank][index].object->previous);

    if (0.0f == displacement.axis[0] && 0.0f == displacement.axis[2])
        heading = 3.402823466e+38f;
    else
        heading = math_atan2_xy(displacement.axis[0], displacement.axis[2]);

    if (!collision_body_resolve_contacts(collision_bodies[collision_body_write_bank][index].object, &collision_bodies[collision_body_write_bank][index].correction, &collision_bodies[collision_body_write_bank][index].hitKind, hits, heading)) {
        sh3_vu_add4(&collision_bodies[collision_body_write_bank][index].position, &collision_bodies[collision_body_write_bank][index].position, &collision_bodies[collision_body_write_bank][index].correction);
        sh3_vu_sub4(&collision_bodies[collision_body_write_bank][index].correction, &collision_bodies[collision_body_write_bank][index].limit, &collision_bodies[collision_body_write_bank][index].position);
    }
    sh3_qvec_quantize4_volatile(&collision_bodies[collision_body_write_bank][index].correction);
}

/* Provisional collision tags and registry fields. */
void collision_body_gather_mesh_contacts(void *context, volatile int *count, Entry2 *entries, const int *indices, int slot)
{
    extern Slot_1a1630 collision_bodies[][32];
    extern Result collision_body_contacts[];
    HitView hit;
    int index;
    goto check;
next:
    {
        Entry2 *entry = &entries[index];
        int tag = entry->tag;
        if (tag == 0x8000) {
            Actor_1a1630 *actor = collision_bodies[collision_body_write_bank][slot].actor;
            if (actor->type == 0x100 || (actor->flags & 0x4000))
                goto advance;
        }
        if (tag == 0x80000) {
            if (collision_bodies[collision_body_write_bank][slot].actor->type != 0x100)
                goto advance;
        }
        if (tag == 0x100000) {
            if (collision_bodies[collision_body_write_bank][slot].actor->type == 0x100)
                goto advance;
        }
        collision_body_test_wall_polygon(&hit, entry, context);
        if (hit.hit) {
            collision_body_contacts[*count].type = hit.hit;
            collision_body_contacts[*count].id = hit.id;
            hit.point[1] = 0.0f;
            sh3_copy_quad(&collision_body_contacts[*count].point, &hit.point);
            ++*count;
        }
    }
advance:
    ++indices;
check:
    index = *indices;
    if (index != -1)
        goto next;
}

void collision_body_gather_dynamic_contacts(void *context,volatile int *n,int slot)
{
    extern Group collision_dynamic_wall_lists[];
    extern Slot_1a1630 collision_bodies[][32];
    extern Result_1a1830 collision_body_contacts[];
    int group=collision_dynamic_wall_write_bank ? 0:1;
    int i,j;
    Hit_1a1830 hit;
    for(i=0;i<collision_dynamic_wall_lists[group].n;i++){
        for(j=0;collision_dynamic_wall_lists[group].list[i][j].active;j++){
            Entry2 *e=&collision_dynamic_wall_lists[group].list[i][j];
            unsigned short type=collision_bodies[collision_body_write_bank][slot].actor->type;
            if(type!=256 && e->tag==0x10000) continue;
            if(e->tag==0x8000 && (type==256 || (collision_bodies[collision_body_write_bank][slot].actor->flags&0x4000))) continue;
            if(e->tag==0x80000 && type!=256) continue;
            if(e->tag==0x100000 && type==256) continue;
            collision_body_test_wall_polygon(&hit,e,context);
            if(hit.hit){
                collision_body_contacts[*n].hit=hit.hit;
                collision_body_contacts[*n].id=hit.id;
                hit.point.v[1]=0;
                sh3_copy_quad(&collision_body_contacts[*n].point, &hit.point);
                ++*n;
            }
        }
    }
}

int collision_body_resolve_contacts(const State_1a1a50 *state, void *output, int *hitKind, int count, float heading)
{
    extern Hit_1a1a50 collision_body_contacts[];
    Vec4 relative __attribute__((aligned(16)));
    int i, j, offset, secondOffset;
    int n, p;
    Vec4 *second;
    Hit_1a1a50 *hit, *other;
    float angle, otherAngle;
    Vec4 *normal, *local;
    float *surfaceHeading;

    if (count == 0)
        goto complete;
    switch (count) {
    case 1:
        collision_body_add_contact_push(output, &collision_body_contacts[0].offset, hitKind);
        goto complete;
    default:
        break;
    }
    i = 0;
    if (i < count) {
        offset = 0;
        do {
            hit = (Hit_1a1a50 *)((char *)collision_body_contacts + offset);
            if (hit->kind != 3) {
                collision_polygon_plane(hit->polygon, normal = &hit->normal);
                sh3_vu_normalize3(normal, normal);
                hit->heading = math_atan2_xy(hit->normal.x, hit->normal.z);
                surfaceHeading = &hit->heading;
                if (3.402823466e38f != heading) {
                    if (hit->kind == 2 && (j = 0, j < count)) {
                        secondOffset = 0;
                        do {
                            if (i != j) {
                                other = (Hit_1a1a50 *)((char *)collision_body_contacts + secondOffset);
                                if (other->kind == 1) {
                                    sh3_offset4(&state->origin, &other->offset, &relative);
                                    sh3_vec_direction(&state->destination, &relative, &relative);
                                    angle = math_atan2_xy(relative.x, relative.z);
                                    angle = math_wrap_angle(*surfaceHeading - angle);
                                    if (angle < 1.553343f && !(angle <= -1.553343f)) {
                                        hit->kind = -1;
                                        break;
                                    }
                                }
                            }
                            ++j;
                            secondOffset += sizeof(Hit_1a1a50);
                        } while (j < count);
                    }
                    if (hit->kind != -1) {
                        angle = math_wrap_angle(*surfaceHeading - heading);
                        if (angle < 1.3089969f && !(angle <= -1.3089969f))
                            hit->kind = -1;
                    }
                }
            }
            ++i;
            offset += sizeof(Hit_1a1a50);
        } while (i < count);
    }

    j = 0;
    if (j < count) {
        offset = 0;
        do {
            hit = (Hit_1a1a50 *)((char *)collision_body_contacts + offset);
            if (hit->kind == 2 && (n = 0, n < count)) {
                p = 0;
                do {
                    if (j != n) {
                        other = (Hit_1a1a50 *)((char *)collision_body_contacts + p);
                        if (other->kind == 1) {
                            angle = math_wrap_angle(other->heading - hit->heading);
                            if (angle < 0.034906585f && !(angle <= -0.034906585f)) {
                                hit->kind = -1;
                                break;
                            }
                        }
                    }
                    ++n;
                    p += sizeof(Hit_1a1a50);
                } while (n < count);
            }
            ++j;
            offset += sizeof(Hit_1a1a50);
        } while (j < count);
    }

    if ((state->flags & 1) || (state->flags & 3)) {
        for (n = 0; n < count - 1; n++) {
            hit = &collision_body_contacts[n];
            if (hit->kind != -1) {
                for (p = n + 1; p < count; p++) {
                    other = &collision_body_contacts[p];
                    if (other->kind != -1 &&
                        (0.0f != hit->offset.x || 0.0f != hit->offset.z) &&
                        (0.0f != (second = &other->offset)->x || 0.0f != other->offset.z)) {
                        angle = math_atan2_xy(hit->offset.x, hit->offset.z);
                        angle -= math_atan2_xy(second->x, other->offset.z);
                        angle = math_wrap_angle(angle);
                        if (angle > 2.0943952f || angle < -2.0943952f) {
                            hit->kind = -2;
                            other->kind = -2;
                        }
                    }
                }
            }
        }
    }
    j = 0;
    if (j < count) {
        offset = 0;
        do {
            hit = (Hit_1a1a50 *)((char *)collision_body_contacts + offset);
            if (hit->kind >= 0)
                collision_body_add_contact_push(output, &hit->offset, hitKind);
            ++j;
            offset += sizeof(Hit_1a1a50);
        } while (j < count);
    }
complete:
    return 1;
}

static inline float clamp(float value, float low, float high)
{
    return value < low ? low : value > high ? high : value;
}
static inline void clampBetween(float *value, float b, float a)
{
    if (!(a <= b))
        *value = clamp(*value, b, a);
    else
        *value = clamp(*value, a, b);
}
void collision_body_add_contact_push(Vec4 *total, const Vec4 *addend, int *count)
{
    Vec4 sum;

    if (*count == 0) {
        sh3_copy_quad(total, addend);
    } else {
        sh3_vu_add4(&sum, total, addend);
        clampBetween(&sum.x, addend->x, total->x);
        clampBetween(&sum.z, addend->z, total->z);
        sh3_copy_quad(total, &sum);
    }
    ++*count;
}

/* Entry and collision record layouts are provisional. */
void collision_body_gather_cylinder_contacts(const Entry_1a2370 *origin, volatile int *count, const Entry_1a2370 *entries, const int *indices)
{
    extern Result collision_body_contacts[];
    Hit_1a2370 hit;
    int index;
    goto check;
append:
    if (collision_cylinder_cylinder_test(&hit, &entries[index].vectors[1], &origin->vectors[1]) == 1) {
        collision_body_contacts[*count].type = 3;
        hit.point[1] = 0.0f;
        sh3_copy_quad(&collision_body_contacts[*count].point, &hit.point);
        ++*count;
    }
    ++indices;
check:
    index = *indices;
    if (index != -1)
        goto append;
}

/* Ground test output layout is provisional. Both surface vectors are aligned. */
void collision_body_snap_to_ground(Actor_1a2460 *actor)
{
    Vector_1a1630 lower, upper;
    Hit hit;
    volatile float *position = actor->position;
    lower[0] = position[0];
    lower[1] = -500.0f + position[1];
    lower[2] = position[2];
    lower[3] = 1.0f;
    upper[0] = position[0];
    upper[1] = 1500.0f + position[1];
    upper[2] = position[2];
    upper[3] = 1.0f;
    collision_ray_test_floor(&hit, 0, &lower, &upper);
    if (hit.kind == 1) {
        position[1] = hit.point.v[1];
        position[1] = hit.point.v[1];
        sh3_copy_quad(&actor->surface, &hit.normal.v);
        actor->groundHeight = hit.point.v[1];
    }
}

int collision_find_floor_edge(const Vec4_1a04a0 *a0, const Vec4_1a04a0 *a1, Vec4_1a04a0 *a2, Vec4_1a04a0 *a3, Vec4_1a04a0 *a4, Vec4_1a04a0 *a5)
{
    float distance = 3.402823466e+38f;
    Entry_1a2530 *entry;
    Group_1a2530 *group;
    Item_1a2530 *items;
    int *indices;
    int index;

    collision_find_floor_edge_dynamic(a0, a1, a3, a4, a2, &distance, a5);
    entry = collision_map_get_cells_near(a0);
    if (entry->group == 0)
        goto done;
    goto groupCheck;
nextGroup:
    items = (Item_1a2530 *)((unsigned char *)group + group->itemOffset);
    indices = (int *)((unsigned char *)group + group->indexOffsets[entry->index]);
    goto indexCheck;
nextIndex:
    collision_find_floor_edge_polygon((Polygon *)&items[index], (Vector *)a0, (Vector *)a1, (Vector *)a3, (Vector *)a4, (Vector *)a2, &distance, (Vector *)a5);
    ++indices;
indexCheck:
    index = *indices;
    if (index != -1)
        goto nextIndex;
    ++entry;
groupCheck:
    group = entry->group;
    if (group)
        goto nextGroup;
done:
    return 3.402823466e+38f != distance;
}

void collision_find_floor_edge_dynamic(const Vec4_1a04a0 *a0, const Vec4_1a04a0 *a1, Vec4_1a04a0 *a2, Vec4_1a04a0 *a3, Vec4_1a04a0 *t0, float *t1, Vec4_1a04a0 *t2) {
    int idx;
    int i;
    int j;
    Group_1a2690 *g;

    idx = (collision_dynamic_floor_write_bank != 0) ? 0 : 1;
    for (i = 0; i < collision_dynamic_floor_lists_alt[idx].count; i++) {
        g = &collision_dynamic_floor_lists_alt[idx];
        for (j = 0; g->lists[i][j].flag != 0; j++) {
            collision_find_floor_edge_polygon((Polygon *)&g->lists[i][j], (Vector *)a0, (Vector *)a1, (Vector *)a2, (Vector *)a3, (Vector *)t0, t1, (Vector *)t2);
        }
    }
}

void collision_find_floor_edge_polygon(const Polygon *polygon, const Vector *start, const Vector *end,
                  Vector *out_a, Vector *out_b, Vector *out_point,
                  float *best, Vector *out_plane)
{
    Vector point, plane;
    Polygon wall;
    Vector delta;
    int i, count = 4;
    const Vector *a, *b;

    if (polygon->is_quad == 0)
        count = 3;

    for (i = 0; i < count; ++i) {
        int next = (i + 1) % 4;
        float a_height, b_height;
        float height, upper, lower;
        float min_offset;
        float distance;

        height = start->v[1];
        min_offset = 250.0f;
        lower = height - min_offset;
        a_height = polygon->vertex[i].v[1];
        if (!(lower <= a_height))
            continue;
        upper = 400.0f + height;
        if (upper < a_height)
            continue;
        b_height = polygon->vertex[next].v[1];
        if (!(lower <= b_height) || upper < b_height)
            continue;
        a = &polygon->vertex[i];
        b = &polygon->vertex[next];
        if (!collision_segments_cross_xz(start, end, a, b))
            continue;

        sh3_copy_quad(&wall.vertex[0], a);
        sh3_copy_quad(&wall.vertex[1], b);
        sh3_copy_quad(&wall.vertex[2], b);
        wall.vertex[2].v[1] -= 2500.0f;
        collision_polygon_plane(&wall, &plane);
        sh3_vu_sub4(&delta, end, start);
        collision_line_intersect_plane(&wall, &plane, start, &delta, &point);
        distance = sh3_fpu_distance_xz(end->v, point.v);
        if (*best < distance)
            continue;

        *best = distance;
        sh3_copy_quad(out_point, &point);
        sh3_copy_quad(out_a, a);
        sh3_copy_quad(out_b, b);
        collision_polygon_plane(polygon, &plane);
        sh3_copy_quad(out_plane, &plane);
    }
}
