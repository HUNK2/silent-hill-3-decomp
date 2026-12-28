/* Consume a ready entry. State names and unchecked record lengths are provisional. */
typedef struct {
    int reserved, active, ready, data[40];
    unsigned begin;
    int gap[26];
    unsigned end;
} Entry;
typedef struct {
    int initial[2];
    unsigned length;
    int data[13];
    Entry *entry;
} Owner;
extern void mpeg_output_pending_picture(Entry *);

int mpeg_flush_last_picture(Owner *owner)
{
    Entry *entry = owner->entry;
    int updated = 0;
    if (entry->active && entry->ready) {
        mpeg_output_pending_picture(entry);
        updated = 1;
        {
            unsigned end = *(volatile unsigned *)&entry->end;
            owner->length = end - entry->begin;
        }
        entry->active = 0;
    }
    return updated;
}
