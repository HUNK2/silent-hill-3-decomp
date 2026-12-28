/* cutscene/demo_track_type8: 0x0024da90 to 0x0024dbc0. The grouping is likely. */

#include "game/cutscene/demo_track_type8.h"
#include "game/cutscene/cutscene_stream.h"

typedef struct {
    int f0;
    int f4;
    unsigned char pad8[0xC];
} Src;
typedef struct {
    int track_indices;
    int track_id_words;
} Dst;
typedef struct {
    int count;
    Dst items[1];
} List;
typedef struct {
    int words[5];
} Entry;
typedef struct {
    int index;
    int unknown;
} Lookup;

extern void cutscene_stream_get_frame_pair(int, int *, int *);
extern List cutscene_map_flags_tracks;
extern Lookup cutscene_map_flags_track_indices[];
extern unsigned char cutscene_map_flags_track_id_words[];

void cutscene_map_flags_collect(void) {
    int n;
    int count = 0;
    Src *src;
    int i;
    n = cutscene_stream_get_track_count();
    src = (Src *)cutscene_stream_get_entries();
    for (i = 0; i < n; i++, src++) {
        if (src->f0 == 8) {
            cutscene_map_flags_tracks.items[count].track_indices = i;
            cutscene_map_flags_tracks.items[count].track_id_words = src->f4;
            count++;
        }
    }
    cutscene_map_flags_tracks.count = count;
}

/* Signature and global addresses provisional. */  int cutscene_map_flags_get_count(void) { return *(int *)0x1f31230; }

int cutscene_map_flags_get_entry_word_2(int slot)
{
    Entry *entries = cutscene_stream_get_entries();
    return entries[cutscene_map_flags_track_indices[slot].index].words[2];
}

int cutscene_map_flags_get_id_high_half(int arg0)
{
    int value2;

    cutscene_stream_get_entries();
    value2 = *(int *)((cutscene_map_flags_track_id_words + ((unsigned)arg0 * 8)));
    return (value2 >> 16);
}

void cutscene_map_flags_get_value(int *result, int slot)
{
    int first;
    int second;
    float value;

    cutscene_stream_get_frame_pair(cutscene_map_flags_track_indices[slot].index, &first, &second);
    value = cutscene_stream_get_fraction();
    *result = first;
    if (value > 0.01f && cutscene_stream_is_at_cut() != 0)
        *result = second;
}
