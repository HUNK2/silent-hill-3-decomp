/* cutscene/demo_light: 0x0019cb60 to 0x0019d240. The grouping is well supported. */

#include "game/cutscene/demo_light.h"
#include "game/cutscene/cutscene_stream.h"

typedef struct Item Item;
typedef struct Sample Sample;

struct Item {
    int value;
    int b;
    char pad[12];
};
typedef struct {
    int track_indices;
    int track_kinds;
} Out;
typedef struct {
    int count;
    Out items[16];
} Table;
/* Blend three triplets and four scalar channels. Field roles inferred. */
struct Sample {
    float a[3];
    float b[3];
    float c;
    float d;
    float c_20[3];
    float z;
    float w;
};
typedef struct {
    float a[3];
    float b[3];
    float c[3];
} Data_19d090;
typedef struct { int track_index, light_kind; } Entry;
struct S { int x,y; };

extern int debug_printf(int, ...);
extern int cutscene_blend_angles(float *, float *, float *, float);
extern void demo_interpolate_vector(float *, float *, float *, float);
extern void cutscene_stream_get_frame_pair(int, void *, void *);
extern unsigned char cutscene_light_old_type_warning_text[];
extern Table cutscene_light_tracks;
extern int cutscene_light_track_indices_alt[];
extern struct S cutscene_light_track_kinds[];

int cutscene_light_is_light_type(int x) { return (x == 6 || x == 7) || x == 5; }

int cutscene_light_get_kind(int arg0,int arg1)
{
    int lVar1;

    lVar1 = (int)((int)arg1 >> 0x10);
    if (lVar1 == 0) {
        debug_printf((int)cutscene_light_old_type_warning_text);
        if ((int)arg0 == 5) {
            lVar1 = 1;
        }
        else if ((int)arg0 == 7) {
            lVar1 = 0xd;
        }
        else if ((int)arg0 == 6) {
            lVar1 = 10;
        }
    }
    return lVar1;
}

void cutscene_light_collect(void) {
    int out;
    Item *it;
    int n;
    int i;

    out = 0;
    n = cutscene_stream_get_track_count();
    it = cutscene_stream_get_entries();
    for (i = 0; i < n; i++) {
        if (cutscene_light_is_light_type(it->value)) {
            cutscene_light_tracks.items[out].track_indices = i;
            cutscene_light_tracks.items[out].track_kinds = cutscene_light_get_kind(it->value, it->b);
            out++;
        }
        it++;
    }
    cutscene_light_tracks.count = out;
}

static inline void copyVec(volatile float *destination, const volatile float *source)
{
    destination[0] = source[0];
    destination[1] = source[1];
    destination[2] = source[2];
}
void cutscene_light_get_point(int idx, float *a0, float *a1, float *a2, float *a3) {
    Sample *d1;
    Sample *d2;
    float t;
    float inv;

    cutscene_stream_get_frame_pair(cutscene_light_track_indices_alt[idx * 2], &d1, &d2);
    t = cutscene_stream_get_fraction();
    if (t < 0.01f) {
        copyVec(a0, d1->a);
        copyVec(a1, d1->b);
        *a2 = d1->c;
        *a3 = d1->d;
        return;
    }
    if (cutscene_stream_is_at_cut() != 0) {
        t = 1.0f;
    }
    inv = 1.0f - t;
    demo_interpolate_vector(a0, d1->a, d2->a, t);
    demo_interpolate_vector(a1, d1->b, d2->b, t);
    *a2 = d1->c * inv + d2->c * t;
    *a3 = d1->d * inv + d2->d * t;
}

void cutscene_light_get_spot(int id, float *a, float *b, float *c, float *x, float *y, float *z, float *w)
{
    extern struct { int track_index, light_kind; } cutscene_light_track_indices[];
    Sample *s, *t;
    float f, inv;
    cutscene_stream_get_frame_pair(cutscene_light_track_indices[id].track_index,&s,&t);
    f = cutscene_stream_get_fraction();
    if (f < 0.01f) {
        {
            float *src = s->a;
            a[0] = src[0];
            a[1] = src[1];
            a[2] = src[2];
        }
        {
            float *src = s->b;
            b[0] = src[0];
            b[1] = src[1];
            b[2] = src[2];
        }
        {
            float *src = s->c_20;
            c[0] = src[0];
            c[1] = src[1];
            c[2] = src[2];
        }
        *x = s->c;
        *y = s->d;
        *z = s->z;
        *w = s->w;
    } else {
        if (cutscene_stream_is_at_cut()) f = 1.0f;
        inv = 1.0f - f;
        demo_interpolate_vector(a,s->a,t->a,f);
        demo_interpolate_vector(b,s->b,t->b,f);
        demo_interpolate_vector(c,s->c_20,t->c_20,f);
        *x = s->c * inv + t->c * f;
        *y = s->d * inv + t->d * f;
        *z = s->z * inv + t->z * f;
        *w = s->w * inv + t->w * f;
    }
}

void cutscene_light_get_directional(int idx, float *a0, float *a1, float *a2) {
    Data_19d090 *d1;
    Data_19d090 *d2;
    float t;

    cutscene_stream_get_frame_pair(cutscene_light_track_indices_alt[idx * 2], &d1, &d2);
    t = cutscene_stream_get_fraction();
    if (t < 0.01f) {
        copyVec(a0, d1->a);
        copyVec(a1, d1->b);
        copyVec(a2, d1->c);
        return;
    }
    if (cutscene_stream_is_at_cut() != 0) {
        t = 1.0f;
    }
    demo_interpolate_vector(a0, d1->a, d2->a, t);
    demo_interpolate_vector(a1, d1->b, d2->b, t);
    cutscene_blend_angles(a2, d1->c, d2->c, t);
}

/* Signature and global addresses provisional. */ int cutscene_light_get_count(void) { return *(int *)0x1d8c570; }

int cutscene_light_get_track_type(int index)
{
    extern Entry cutscene_light_track_indices[];
    Item *items=cutscene_stream_get_entries();
    return items[cutscene_light_track_indices[index].track_index].value;
}

int cutscene_light_get_stored_kind(int i) { return cutscene_light_track_kinds[i].x; }
