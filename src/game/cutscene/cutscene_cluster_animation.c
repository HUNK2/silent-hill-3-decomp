/* cutscene/cutscene_cluster_animation: 0x0020edd0 to 0x0020f130. The grouping is likely. */

#include "game/cutscene/cutscene_cluster_animation.h"
#include "game/animation/cluster_animation.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/memory/elmalloc.h"

typedef struct S S;
typedef struct Entry2 Entry2;

struct S {
    unsigned int unknown;
    unsigned short id;
    char reserved06[0x12];
    int value;
};
typedef struct {
    int f0;
    int f4;
    int f8;
} Header;
typedef struct { int a; void *b; void *c; int d, e, f, pad; } Entry;
/* Timeline table types and field meanings are provisional. */
typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
} Key;
typedef struct {
    int f0;
    int f4;
    int count;
    int fC;
} Header_20efa0;
struct Entry2 {
    int f0;
    int id;
    Header_20efa0 *hdr;
    Key *keys;
    int cur;
    int curTime;
    int prev;
};

extern float ceilf(float);
extern void demo_file_read(int, int, int);
extern void cutscene_file_seek(int, int, int);
extern int demo_file_is_read_done(int);
extern Entry cutscene_cluster_first_track_id[];
extern int cutscene_cluster_track_count_alt;
extern int cutscene_cluster_loading_file;
extern int cutscene_cluster_loading_file;
extern int cutscene_cluster_loading_buffer;
extern int cutscene_cluster_loading_buffer;
extern Entry2 cutscene_cluster_tracks[];
extern S cutscene_cluster_tracks_alt[];

void cutscene_cluster_init(void)
{
    extern int cutscene_cluster_track_count;
    cutscene_cluster_track_count = 0;
    cutscene_cluster_loading_buffer = 0;
    cutscene_cluster_loading_file = -1;
}

void cutscene_cluster_reset_current(void) {
    extern volatile int cutscene_cluster_track_count; int i; for (i=0;i<cutscene_cluster_track_count;i++) cutscene_cluster_tracks_alt[i].value=0; }

void cutscene_cluster_begin_load(int arg0, Header *arg1) {
    int size;
    int buf;
    cutscene_cluster_loading_file = arg0;
    size = ((arg1->f8 + 0x7FF) / 0x800) * 0x800;
    cutscene_file_seek(arg0, arg1->f0, 0);
    buf = (int)elmalloc_alloc_aligned(6, size);
    demo_file_read(buf, size, arg0);
    cutscene_cluster_loading_buffer = buf;
}

void cutscene_cluster_add_track(int *arg0) {
    extern int cutscene_cluster_track_count;
    int i = cutscene_cluster_track_count++;
    cutscene_cluster_first_track_id[i].b = arg0;
    cutscene_cluster_first_track_id[i].c = (char *)arg0 + 0xc;
    cutscene_cluster_first_track_id[i].a = *arg0;
    cutscene_cluster_first_track_id[i].e = 0;
    cutscene_cluster_first_track_id[i].d = 0;
    cutscene_cluster_first_track_id[i].f = 0;
}

void cutscene_cluster_poll_load(void)
{
    int value0;
    int result1;
    int value3;

    value0 = cutscene_cluster_loading_file;
    result1 = demo_file_is_read_done(value0);
    if (result1 != 0) {
        value3 = cutscene_cluster_loading_buffer;
        cutscene_cluster_add_track((int *)value3);
        cutscene_cluster_loading_buffer = 0;
        cutscene_cluster_loading_file = -1;
    }
}

void cutscene_cluster_update(void)
{
    int t, i, j, count;
    Key *key;
    unsigned int offset;
    Entry2 *entry;
    Header_20efa0 *header;
    t = (int)ceilf(cutscene_stream_get_frame());
    for (i = 0, offset = 0; i < cutscene_cluster_track_count_alt; offset += sizeof(*entry), ++i) {
        entry = (Entry2 *)((char *)cutscene_cluster_tracks + offset);
        header = entry->hdr;
        key = entry->keys;
        count = header->count;
        j = 0;
        if (j < count) {
            do {
                if (key->f4 >= t) {
                    if (key->f8 != 0) {
                        entry->cur = (int)((char *)header + key->fC);
                        entry->curTime = key->f0;
                    } else {
                        entry->cur = 0;
                    }
                    break;
                }
                ++j;
                ++key;
            } while (j < count);
        }
    }
}

void cutscene_cluster_get_animation(int id, int a1, int *out1, float *out2) {
    Entry2 *e;
    Entry2 *end;

    end = &cutscene_cluster_tracks[cutscene_cluster_track_count_alt];
    for (e = cutscene_cluster_tracks; e != end; e++) {
        if (e->id == id) {
            break;
        }
    }
    if (e == end) {
        *out1 = 0;
        *out2 = 0.0f;
        return;
    }
    if (e->prev != e->cur) {
        e->prev = e->cur;
        cluster_anim_set_by_id((unsigned short)id, a1, e->cur);
    }
    *out1 = e->cur;
    *out2 = cutscene_stream_get_frame() - (float)e->curTime;
}

void cutscene_cluster_release(void)
{
    extern int cutscene_cluster_track_count;
    int i;
    int offset = 0;
    for (i = 0; i < cutscene_cluster_track_count; ++i) {
        S *entry = (S *)((unsigned char *)cutscene_cluster_tracks_alt + offset);
        cluster_anim_clear_by_id(entry->id);
        offset += sizeof(S);
    }
}
