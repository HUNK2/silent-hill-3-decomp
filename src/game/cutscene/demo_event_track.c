/* cutscene/demo_event_track: 0x0019c9d0 to 0x0019cb50. The grouping is likely. */

#include "game/cutscene/demo_event_track.h"
#include "game/cutscene/cutscene_stream.h"

typedef struct { int kind, fields[4]; } Source;
typedef struct {
    int count;
    int entries[10];
    int cursor;
    int valid;
} Selection;
typedef struct {
    int words[5];
} Entry;

extern void cutscene_stream_get_frame_pair(int, void *, void *);
extern Selection cutscene_event_tracks;
extern int cutscene_event_track_indices[];
extern int cutscene_event_1_amount;
extern int cutscene_event_2_amount;

void cutscene_event_collect(void)
{
    register int limit;
    int count = 0;
    const Source *source;
    int index;
    int offset;

    limit = cutscene_stream_get_track_count();
    source = cutscene_stream_get_entries();
    index = 0;
    if (0 < limit) {
        offset = 0;
        do {
            if (source->kind == 4) {
                ++count;
                *(int *)((unsigned char *)&cutscene_event_tracks + offset + 4) = index;
                offset += sizeof(int);
            }
            ++index;
            ++source;
        } while (index < limit);
    }
    cutscene_event_tracks.count = count;
    cutscene_event_2_amount = 0;
    cutscene_event_1_amount = 0;
}

void cutscene_event_reset(void) { cutscene_event_2_amount=0; cutscene_event_1_amount=0; }

/* Signature and global addresses provisional. */ int cutscene_event_get_count(void) { return *(int *)0x1d8c530; }

int cutscene_event_get_number(int slot)
{
    Entry *entries = cutscene_stream_get_entries();
    return entries[cutscene_event_track_indices[slot]].words[1] >> 16;
}

void cutscene_event_get_value(int *arg0,int arg1)
{
    int auStack_8;
    int *puStack_4;

    cutscene_stream_get_frame_pair(cutscene_event_track_indices[arg1], &auStack_8, &puStack_4);
    *arg0 = *puStack_4;
}

/* Signature and global addresses provisional. */ void cutscene_event_set_value1(int x) { *(int *)0x1d8c55c = x; }

/* Signature and global addresses provisional. */ void cutscene_event_set_value2(int x) { *(int *)0x1d8c560 = x; }
