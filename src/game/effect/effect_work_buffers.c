/* effect/effect_work_buffers: 0x001421d0 to 0x001424d0. The grouping is likely. */

#include "basic.h"
#include "vector.h"
#include "game/effect/effect_work_buffers.h"
#include "game/map/room_lookup.h"

/* Each 48-byte input record selects one entry of the vector table. */
typedef struct { unsigned int index; unsigned char fields[44]; } Record;

typedef union {
    struct { unsigned width, height, address, reserved; } info;
    __int128 storage;
} Destination;
typedef struct {
    unsigned index, type;
    char reserved[8];
    Destination entry;
    unsigned count;
    unsigned *identifiers;
    char padding[8];
} Source;
#define ALIGN16(x) (((x) & 15) ? (x) - ((x) & 15) + 16 : (x))
typedef struct Tex {
    int w;
    int h;
    void *ptr;
    int pad;
} Tex;
typedef struct Entry {
    int idx;
    char pad[0x2c];
} Entry;
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: effect_work_buffers_has_class @ 0x001424d0 (44 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): 075dcb99970de27ed02d94c3378717584b2d4cce470c616fc6202a94b44d974c
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif

extern void memset(void *, int, int);
static int effect_work_buffers_clear_table(Vector *table, const Record *records, unsigned int count);
extern unsigned effect_work_buffers_assign(Destination *table, const Source *sources, unsigned count, unsigned address);
extern int effect_work_buffers_zero(Tex *a0, Entry *a1, unsigned int a2);
extern const Vector effect_work_buffer_empty_entry;

static int effect_work_buffers_clear_table(Vector *table, const Record *records, unsigned int count)
{
    unsigned int i = 0, offset;
    if (i < count) {
        offset = 0;
        do {
            const Record *record = (const Record *)((const unsigned char *)records + offset);
            unsigned int index = record->index;
            ++i;
            offset += sizeof(Record);
            table[index] = effect_work_buffer_empty_entry;
        } while (i < count);
    }
    return 1;
}

unsigned effect_work_buffers_assign(Destination *table, const Source *sources,
                      unsigned count, unsigned address)
{
    unsigned i, j, n, identifier;

    for (i = 0; i < count; i++) {
        const Source *src = &sources[i];
        Destination *dst = &table[src->index];

        if (src->type == 0)
            continue;
        switch (src->type) {
        case 1:
            *dst = src->entry;
            if (dst->info.address == 0) {
                dst->info.address = ALIGN16(address);
                address = dst->info.width * dst->info.height + ALIGN16(address);
            }
            break;
        case 2:
            identifier = map_get_room();
            for (j = 0; j < src->count; j++) {
                if (identifier == src->identifiers[j]) {
                    *dst = src->entry;
                    dst->info.address = ALIGN16(address);
                    address = dst->info.width * dst->info.height + ALIGN16(address);
                    goto next;
                }
            }
            break;
        }
next:
        ;
    }
    return address;
}

int effect_work_buffers_zero(Tex *a0, Entry *a1, unsigned int a2) {
    int ret = 0;
    unsigned int i;
    for (i = 0; i < a2; i++) {
        Tex *t = &a0[a1[i].idx];
        if (t->ptr != 0) {
            memset(t->ptr, 0, t->w * t->h);
            ret = 1;
        }
    }
    return ret;
}

int effect_work_buffers_init(Vector *table, const Record *records, unsigned int count,
                 void *context)
{
    int result = 0;
    if (effect_work_buffers_clear_table(table, records, count)) {
        if ((result = effect_work_buffers_assign((Destination *)table, (Source *)records, count, (unsigned int)context)) != 0)
            effect_work_buffers_zero((Tex *)table, (Entry *)records, count);
    }
    return result;
}

#define true 1
#define false 0
s32 effect_work_buffers_has_class(u8 *a0, u32 a1, u32 a2) {
    s32 ret = 0;
    if (a2 < a1) {
        if (*(s32 *)(a0 + (a2 << 4) + 8) != 0) {
            ret = 1;
        }
    }
    return ret;
}
#undef true
#undef false
