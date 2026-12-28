/* cutscene/demo_map_object: 0x0019d260 to 0x0019d600. The grouping is likely. */

#include "vector.h"
#include "game/cutscene/demo_map_object.h"
#include "game/cutscene/cutscene_stream.h"

typedef struct {
    int type;
    int val;
    int pad08[3];
} Src;
typedef struct {
    int track_index;
    int map_part_number;
} Dst;

typedef struct {
    Vec3 a;
    Vec3 b;
} Pair;
typedef struct {
    int track_index;
    int map_part_number;
} Entry;
typedef struct {
    float values[3];
} Vec3_19d410;
typedef struct {
    Vec3_19d410 pos;
    Vec3_19d410 rot;
} Key;
typedef struct {
    char pad0[0x30];
    Vec3_19d410 rot;
    float f3C;
} Obj;
typedef struct {
    Vec3_19d410 xyz;
    float w;
} Vec4View;
struct S { int x,y; };

extern void cutscene_blend_angles_quaternion(Obj *, Vec3_19d410 *, Vec3_19d410 *, float);
extern int cutscene_blend_angles(Vec3_19d410 *, Vec3_19d410 *, Vec3_19d410 *, float);
extern void demo_interpolate_vector(Vec3_19d410 *, Vec3_19d410 *, Vec3_19d410 *, float);
extern void cutscene_stream_get_frame_pair(int, Key **, Key **);
extern void math_angles_to_matrix(Obj *, Vec3_19d410 *);
extern Dst cutscene_map_part_tracks_alt[];
extern struct S cutscene_map_part_numbers[];
extern int cutscene_map_part_count;

void cutscene_map_part_collect(void) {
    int count = 0;
    int n = cutscene_stream_get_track_count();
    Src *p = cutscene_stream_get_entries();
    int i;
    for (i = 0; i < n; i++, p++) {
        if (p->type == 2) {
            cutscene_map_part_tracks_alt[count].track_index = i;
            cutscene_map_part_tracks_alt[count].map_part_number = p->val;
            count++;
        }
    }
    cutscene_map_part_count = count;
}

/* Signature and global addresses provisional. */ int cutscene_map_part_get_count(void) { return *(int *)0x1d8c690; }

static inline void copyVec(volatile Vec3 *destination, const volatile Vec3 *source)
{
    destination->x = source->x;
    destination->y = source->y;
    destination->z = source->z;
}
void cutscene_map_part_get_keys(Vec3 *arg0, Vec3 *arg1, Vec3 *arg2, Vec3 *arg3, int arg4, int arg5) {
    extern Entry cutscene_map_part_tracks[];
    Pair *p0;
    Pair *p1;
    cutscene_stream_get_frame_pair(cutscene_map_part_tracks[arg4].track_index, (Key **)&p0, (Key **)&p1);
    p0 += arg5;
    p1 += arg5;
    copyVec(arg0, &p0->a);
    copyVec(arg1, &p0->b);
    copyVec(arg2, &p1->a);
    copyVec(arg3, &p1->b);
}

static inline Vec3_19d410 *copyVec_19d410(Vec3_19d410 *destination, const volatile Vec3_19d410 *source)
{
    volatile float *d = destination->values;
    const volatile float *s = source->values;
    destination->values[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    return destination;
}
void cutscene_map_part_get_matrix(Obj *o, int a1, int a2) {
    extern int cutscene_map_part_tracks[];
    Key *k0;
    Key *k1;
    Vec4View out;
    Vec4View v0;
    Vec4View v1;
    float t;

    cutscene_stream_get_frame_pair(cutscene_map_part_tracks[a1 * 2], &k0, &k1);
    k0 = &k0[a2];
    k1 = &k1[a2];
    t = cutscene_stream_get_fraction();
    if (t < 0.01f) {
        copyVec_19d410(&o->rot, &k0->rot);
        math_angles_to_matrix(o, copyVec_19d410(&out.xyz, &k0->pos));
    } else if (cutscene_stream_is_at_cut() != 0) {
        copyVec_19d410(&o->rot, &k1->rot);
        math_angles_to_matrix(o, copyVec_19d410(&out.xyz, &k1->pos));
    } else {
        Vec3_19d410 *first = copyVec_19d410(&v0.xyz, &k0->pos);
        Vec3_19d410 *second = copyVec_19d410(&v1.xyz, &k1->pos);
        if (cutscene_blend_angles(&out.xyz, first, second, t) == 0) {
            cutscene_blend_angles_quaternion(o, &v0.xyz, &v1.xyz, t);
        } else {
            math_angles_to_matrix(o, &out.xyz);
        }
        demo_interpolate_vector(&o->rot, &k0->rot, &k1->rot, t);
    }
    o->f3C = 1.0f;
}

int cutscene_map_part_get_number(int i) { return cutscene_map_part_numbers[i].x; }
