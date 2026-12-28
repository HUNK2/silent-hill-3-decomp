/* cutscene/demo_character: 0x0019d620 to 0x0019e140. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-distance-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "game/cutscene/demo_character.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/cutscene/demo_interpolate.h"

typedef struct Entry Entry;

struct Entry {
    int track_index;
    int number;
    int character_kind;
    int extra;
};
typedef struct {
    int pad0;
    int id;
    int pad8;
    int padC;
    int pad10;
} Item;
typedef struct {
    int f0;
    int f4;
    unsigned char pad8[0xC];
} Src;
/* Provisional vector tracks. Output fourth components remain unchanged. */
typedef struct { float a[3],b[3]; } Sample;
typedef struct { float a[4],b[4],c[4],d[4],e[4],f[4]; } Frame;
/* Copy the current vectors into the update slots before refreshing the transform. */

typedef struct {
    Vector position[4];
    Vector work;
} State;
typedef struct {
    Vector saved, previous, current, applied, transform, source;
} Object;
typedef float Vector_19dcd0[4] __attribute__((aligned(16)));
typedef struct {
    Vector_19dcd0 orientation, previous, current, applied, transform, source;
} State_19dcd0;
typedef void (*Fn)(char *, float);

struct Pair19 {
    Vec3 pos;
    Vec3 rot;
};

struct S { int x,a,b,c; };

extern int cutscene_blend_angles_if_small(Vector_19dcd0 *, Vector_19dcd0 *, const Vector_19dcd0 *, float);
extern void demo_interpolate_vector(void *, const void *, const void *, float);
extern void cutscene_blend_position_curve(Vec4 *, Vec3 *, Vec3 *, Vec3 *, Vec3 *, float);
extern void cutscene_bone_use_current_key(State *state, float unused2);
extern void cutscene_bone_use_next_key(Object *p, float unused2);
extern void cutscene_bone_blend_keys(State_19dcd0 *state, float weight);
extern void cutscene_stream_get_frame_pair(int, void *, void *);
extern int cutscene_stream_get_four_keys(int, void *, void *, void *, void *);
extern void math_angles_to_matrix(void *, void *);
extern int cutscene_character_bone_keys_index;
extern struct S cutscene_character_numbers[];
extern struct S cutscene_character_kinds[];
extern int cutscene_character_track_count;
extern int cutscene_character_track_count;
extern Entry cutscene_character_tracks_alt[];

int cutscene_character_count_same_id(int target, int count) {
    extern Entry cutscene_character_tracks[];
    Item *items;

    items = cutscene_stream_get_entries();
    while (count != 0) {
        count--;
        if (target == items[cutscene_character_tracks[count].track_index].id) {
            return cutscene_character_tracks[count].number + 1;
        }
    }
    return 0;
}

/* Signature provisional. */ void cutscene_character_release_hook_empty(void) {  }

void cutscene_character_collect(void) {
    extern Entry cutscene_character_tracks[];
    int count = 0;
    Src *src;
    int n = cutscene_stream_get_track_count();
    int i;
    src = (Src *)cutscene_stream_get_entries();
    for (i = 0; i < n; i++, src++) {
        if (src->f0 == 1 && (src->f4 & 0xFFFF) == 0) {
            cutscene_character_tracks[count].track_index = i;
            cutscene_character_tracks[count].character_kind = (src->f4 >> 16) & 0xFFFF;
            cutscene_character_tracks[count].number = cutscene_character_count_same_id(src->f4, count);
            count++;
        }
    }
    cutscene_character_track_count = count;
}

static inline void copy3(float *out,float *in)
{
    out[0]=in[0];
    out[1]=in[1];
    out[2]=in[2];
}
int cutscene_character_get_bone_keys(Frame *out,int id,int start,int count)
{
    Sample *a,*b,*c,*d;
    int extra,i;
    cutscene_character_bone_keys_index=id;
    id=cutscene_character_tracks_alt[id].track_index;
    extra=cutscene_stream_get_four_keys(id,&a,&b,&c,&d);
    b+=start;
    for(i=0;i<count;i++){
        copy3(out[i].e,b[i].a);
        copy3(out[i].b,b[i].b);
    }
    c+=start;
    for(i=0;i<count;i++){
        copy3(out[i].f,c[i].a);
        copy3(out[i].c,c[i].b);
    }
    if(extra){
        a+=start;
        d+=start;
        for(i=0;i<count;i++) copy3(out[i].a,a[i].b);
        for (i = 0; i < count; ++i) {
            const volatile float *source = d[i].b;
            volatile float *dest = out[i].d;
            dest[0] = source[0];
            dest[1] = source[1];
            dest[2] = source[2];
        }
    }
    return extra; /* Caller ignores result, tentative. */
}

/* The state contains 16-byte-aligned vectors. Field roles are provisional. */
void cutscene_bone_use_current_key(State *state, float unused2)
{
    sh3_copy_quad(&state->position[3], &state->position[1]);
    math_angles_to_matrix(state, &state->work);
    state->position[3].v[3] = 1.0f;
}

void cutscene_bone_use_next_key(Object *p, float unused2)
{
    sh3_transfer_quad(&p->source, &p->transform);
    sh3_transfer_both(&p->current, &p->previous, &p->applied);
    math_angles_to_matrix(p, &p->transform);
    p->applied.v[3] = 1.0f;
}

/* Vector and transform field roles are provisional. */
void cutscene_bone_blend_keys(State_19dcd0 *state, float weight)
{
    Vector_19dcd0 *previous = &state->previous;
    Vector_19dcd0 *current = &state->current;
    float distance = sh3_distance3(*previous, *current);
    if (distance < 1000.0f)
        demo_interpolate_vector(&state->applied, previous, current, weight);
    else
        sh3_copy_quad(&state->applied, previous);
    state->applied[3] = 1.0f;

    if (cutscene_blend_angles_if_small(&state->transform, &state->transform, &state->source, weight) == 0)
        cutscene_blend_angles_quaternion(state, &state->transform, &state->source, weight);
    else
        math_angles_to_matrix(state, &state->transform);
}

void cutscene_bone_build_matrices(char *p, int n) {
    extern void cutscene_bone_use_current_key(char *, float);
    extern void cutscene_bone_use_next_key(char *, float);
    extern void cutscene_bone_blend_keys(char *, float);
    float t;
    int i;
    Fn fn;

    t = cutscene_stream_get_fraction();
    if (t < 0.01f) {
        fn = cutscene_bone_use_current_key;
    } else if (cutscene_stream_is_at_cut() != 0) {
        fn = cutscene_bone_use_next_key;
    } else {
        fn = cutscene_bone_blend_keys;
    }
    for (i = 0; i < n; i++, p += 0x60) {
        fn(p, t);
    }
}

static inline void copyPos(volatile Vec4 *destination, const volatile Vec3 *source)
{
    destination->x = source->x;
    destination->y = source->y;
    destination->z = source->z;
}
void cutscene_character_get_transform(Vec4 *a0, Vec4 *a1, int a2, int a3) {
    extern int cutscene_character_tracks[1][4];
    struct Pair19 *p0;
    struct Pair19 *p1;
    float t;
    int offset;
    int s1 = cutscene_character_tracks[a2][0];
    cutscene_stream_get_frame_pair(s1, &p0, &p1);
    offset = a3 * (int)sizeof(struct Pair19);
    p0 = (struct Pair19 *)((unsigned char *)p0 + offset);
    p1 = (struct Pair19 *)((unsigned char *)p1 + offset);
    t = cutscene_stream_get_fraction();
    if (t < 0.01f) {
        copyPos(a0, &p0->pos);
        a0->w = 0.0f;
        copyPos(a1, &p0->rot);
        a1->w = 1.0f;
        return;
    }
    if (cutscene_stream_is_at_cut() != 0) {
        t = 1.0f;
    }
    cutscene_blend_angles(a0, &p0->pos, &p1->pos, t);
    if (cutscene_stream_is_near_cut() != 0) {
        demo_interpolate_vector(a1, &p0->rot, &p1->rot, t);
    } else {
        struct Pair19 *q0;
        struct Pair19 *q1;
        int hasNeighbors = cutscene_stream_get_four_keys(s1, &q0, &p0, &p1, &q1);
        p0 = (struct Pair19 *)((unsigned char *)p0 + offset);
        p1 = (struct Pair19 *)((unsigned char *)p1 + offset);
        if (hasNeighbors) {
            q0 = (struct Pair19 *)((unsigned char *)q0 + offset);
            q1 = (struct Pair19 *)((unsigned char *)q1 + offset);
            cutscene_blend_position_curve(a1, &q0->rot, &p0->rot, &p1->rot, &q1->rot, t);
        } else {
            demo_interpolate_vector(a1, &p0->rot, &p1->rot, t);
        }
    }
}

int cutscene_character_find_track(int first, int second)
{
    int count = cutscene_character_track_count;
    int i;
    for (i = 0; i < count; ++i) {
        if ((short)first == cutscene_character_tracks_alt[i].character_kind && second == cutscene_character_tracks_alt[i].number)
            return i;
    }
    return -1;
}

/* Signature and global addresses provisional. */ int cutscene_character_get_count(void) { return *(int *)0x1d8c7a0; }

int cutscene_character_get_kind(int i) { return cutscene_character_kinds[i].x; }

int cutscene_character_get_number(int i) { return cutscene_character_numbers[i].x; }

/* Signature provisional. */ void cutscene_character_apply_end_empty(void) {  }
