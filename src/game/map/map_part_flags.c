/* map/map_part_flags: 0x001c2bd0 to 0x001c2c10. The grouping is a guess. */

#include "game/map/map_part_flags.h"

/* Resource subrecord offsets follow the original encoded layout. */
typedef struct { char reserved[0x34]; int offset; } ResourceData;
typedef struct { ResourceData *data; } Resource;
typedef struct { char reserved[0x10]; int value; } Subrecord;

extern void memset(void *, int, int);
extern Resource *background_get_slot(int);
extern ResourceData *background_slot_get_data(const Resource *);
extern unsigned char background_part_flags[];

void background_reset_part_flags(void)
{
    memset(background_part_flags, 0, 4);
}

/* Signature and global addresses provisional. */  void background_set_part_flags(int x) { *(int *)0x1ea61d8 = x; }

/* Signature and global addresses provisional. */  int background_get_part_flags(void) { return *(int *)0x1ea61d8; }

int background_get_locator_matrices(Subrecord **records, int *values)
{
    int i = 0;
    int count = 0;

    do {
        Resource *resource = background_get_slot(i);
        Subrecord *entry = 0;
        if (background_slot_get_data(resource)) {
            entry = (Subrecord *)((char *)resource->data + resource->data->offset);
        }
        if (entry) {
            int *out = &values[i];
            records[i] = entry;
            *out = entry->value;
            ++count;
        } else {
            records[i] = 0;
            values[i] = 0;
        }
        ++i;
    } while (i < 4);
    return count;
}
