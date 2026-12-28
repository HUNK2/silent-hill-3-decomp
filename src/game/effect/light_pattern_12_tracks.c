/* effect/light_pattern_12_tracks: 0x00311840 to 0x00311890. The grouping is likely. */

#include "game/effect/light_pattern_12_tracks.h"

/* Twelve animated entries, each stepping through a table of strips. Names are provisional. */
typedef struct {
    unsigned char **strips;
    int count;
} StripTable;
typedef struct {
    float position, speed;
    unsigned char *strip;
    StripTable *table;
} Entry;
typedef struct {
    char reserved0[16];
    unsigned char started;
    char reserved1[75];
    void *data;
    int active;
    Entry entries[12];
} Scroller;

extern int rand(void);
extern StripTable *light_pattern_12_track_banks[12];
extern char light_pattern_12_texture_ids[];
extern unsigned char light_sprite_show_bits[];

int light_pattern_12_get_length(const unsigned char *p) { int n=0; while (*p++ != 0xff) n++; return n; }

void FUN_003004e0(unsigned char mask, unsigned int index)
{
    light_sprite_show_bits[index] |= mask;
}
void light_pattern_12_show_sprite(unsigned int flag)
{
    FUN_003004e0(1U << (flag & 7), flag >> 3);
}

#pragma divbyzerocheck on
void light_pattern_12_update(Scroller *scroller)
{
    if (scroller->started == 0) {
        Entry *entry;
        int i;

        scroller->data = light_pattern_12_texture_ids;
        scroller->active = 1;
        entry = scroller->entries;
        for (i = 0; i < 12; i++, entry++) {
            entry->table = light_pattern_12_track_banks[i];
            entry->strip = entry->table->strips[rand() % entry->table->count];
            entry->speed = 0.6f;
            entry->position = rand() % light_pattern_12_get_length(entry->strip);
        }
    } else {
        int i;
        Entry *entry;

        entry = scroller->entries;
        for (i = 0; i < 12; i++, entry++) {
            int value = entry->strip[(int)entry->position];
            if (value == 255) {
                entry->strip = entry->table->strips[rand() % entry->table->count];
                entry->position = 0.0f;
                value = entry->strip[0];
            }
            light_pattern_12_show_sprite(value & 0xff);
            entry->position += entry->speed;
        }
    }
}
#pragma divbyzerocheck reset
