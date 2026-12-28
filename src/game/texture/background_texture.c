/* texture/background_texture: 0x001ab650 to 0x001abaa0. The grouping is likely. */

#include "basic.h"
#include "game/texture/background_texture.h"
#include "game/map/map_draw_records.h"
#include "game/memory/work_buffers.h"

typedef struct Table Table;

/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: texture_file_get_image_and_palette @ 0x001ab650 (36 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): ab8bcf371e1f429532404a285703950aa12c1141c48a67573bcd22571c50355c
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
typedef struct {
    char header[8];
    int firstOffset;
    char fields[8];
    int count;
} Resource;
typedef struct {
    char header[13];
    unsigned char dataOffset;
    char fields[6];
    int blockOffset;
} Record;
struct Table {
    char *data[16];
    struct { Record *record; char fields[12]; } records[16];
    Resource *source;
    int fields[2];
    int count;
};
typedef struct { unsigned char unused[0x14]; int offset; } SlotHeader;
typedef struct { SlotHeader *header; int handle; int pad[2]; } Slot;
typedef struct { unsigned char unused[0x40]; Slot slots[16]; int unused140[3]; int count; } State;
struct S { int transfers,channels,b,c; };
struct S_1ab880 { int x; char pad[12]; };
typedef struct { int id; int info[3]; } Item;
 typedef struct { char work[0x44]; Item item[]; } Owner;

extern int memset(int, int, int);
static void background_texture_parse_table(Resource *resource, Table *table);
extern void background_texture_create_all(State *state);
extern void background_texture_free_all(Table *state);
extern void *texture_create(SlotHeader *, void *, SlotHeader **, unsigned short);
extern void *texture_free(void *);
extern void *texture_get_register_entry(void *, int, int);
extern int texture_upload(void *, int, unsigned char *, unsigned char *);
extern unsigned char background_texture_streamed_local_tables[];
extern struct S_1ab880 background_texture_transparent_handles[];
extern unsigned char background_texture_room_local_table[];
extern struct S background_texture_global_transfers[];
extern struct S_1ab880 background_texture_global_channels[];

#define true 1
#define false 0
void texture_file_get_image_and_palette(u8 *a0, u8 **a1, u8 **a2) {
    *a1 = a0 + a0[0xd] + 0x30;
    *a2 = a0 + *(u32 *)(a0 + 0x14) + 0x30;
}
#undef true
#undef false

static void background_texture_parse_table(Resource *resource, Table *table)
{
    int i = 0;
    Record *record;
    int recordOffset = 0, dataOffset = 0;
    table->source = resource;
    record = (Record *)((char *)resource + resource->firstOffset);
    goto check;
scan:
    ((Table *)((char *)table + recordOffset))->records[0].record = record;
    recordOffset += 16;
    *(char **)((char *)table + dataOffset) = (char *)record + record->dataOffset;
    dataOffset += sizeof(char *);
    ++i;
    {
        char *block = (char *)record + record->blockOffset;
        record = (Record *)(block + (*(int *)block + 0x30));
    }
check:
    if (i < resource->count)
        goto scan;
    table->count = resource->count;
}

void background_texture_create_all(State *state)
{
    int i;
    for (i = 0; i < state->count; ++i)
        state->slots[i].handle = (int)texture_create(state->slots[i].header, (char *)state->slots[i].header + state->slots[i].header->offset, &state->slots[i].header, i + 0x7000);
}

void background_texture_free_all(Table *state)
{
    int i;
    int offset = 0;
    for (i = 0; i < state->count; ++i) {
        texture_free((void *)(*(int *)((unsigned char *)state + offset + 0x44)));
        offset += 0x10;
    }
    state->count = 0;
}

void background_texture_upload(int arg0, unsigned char * object1)
{
    int value0;

    value0 = *(int *)((object1 + ((unsigned)arg0 * 16)) + 0x44);
    texture_upload((void *)value0, 0, ((object1 + ((unsigned)arg0 * 16)) + 0x48), ((object1 + ((unsigned)arg0 * 16)) + 0x4c));
}

int background_texture_get_global_count(void) {
    extern int background_texture_global_table[]; return FUN_001ab800(background_texture_global_table); }

int FUN_001ab800(int *p) { return p[83]; }
int background_texture_get_transparent_count(void) {
    extern int background_texture_transparent_table[]; return FUN_001ab800(background_texture_transparent_table); }

void background_texture_upload_global(int index) {
    extern unsigned char background_texture_global_table[]; background_texture_upload(index, background_texture_global_table); }

void background_texture_upload_local(int index, unsigned char *table) { background_texture_upload(index, table); }

int background_texture_get_global_transfer(int i) { return background_texture_global_transfers[i].transfers; }

unsigned int background_texture_get_local_transfer(int i, unsigned int *p) { return p[i * 4 + 18]; }

 int background_texture_get_global_channel(int i) { return background_texture_global_channels[i].x; }

unsigned int background_texture_get_local_channel(int i, unsigned int *p) { return p[i * 4 + 19]; }

void *background_texture_get_global_entry(int arg0, int arg1)
{
    extern unsigned char background_texture_global_handles[];
    int value0;

    value0 = *(int *)((background_texture_global_handles + ((unsigned)arg0 << 4)));
    return (void *)((int)texture_get_register_entry((void *)value0, arg1, 1));
}

 void *background_texture_get_local_entry(int i, int a, Owner *o) { return (void *)((int)texture_get_register_entry((void *)(o->item[i].id), a, 1)); }

 void *background_texture_get_global_handle(int i) {
    extern struct S_1ab880 background_texture_global_handles[]; return (void *)(background_texture_global_handles[i].x); }

void *background_texture_get_local_handle(int i, int *p) { if (p) return (void *)(p[i*4+17]); return 0; }

 void *background_texture_transparent_handle(int i) { return (void *)(background_texture_transparent_handles[i].x); }

void background_texture_load_global(Resource *resource)
{
    extern Table background_texture_global_table;
    background_texture_free_all(&background_texture_global_table);
    if (resource != 0) {
        background_texture_parse_table(resource, &background_texture_global_table);
        background_texture_create_all((State *)&background_texture_global_table);
    }
}

void background_texture_load_local(char *arg0, char *arg1)
{
    background_texture_free_all((Table *)arg1);
    if (arg0 != 0) {
        background_texture_parse_table((Resource *)arg0,(Table *)arg1);
        background_texture_create_all((State *)arg1);
    }
}

void background_texture_load_transparent(Resource *resource)
{
    extern Table background_texture_transparent_table;
    background_texture_free_all(&background_texture_transparent_table);
    if (resource != 0) {
        background_texture_parse_table(resource, &background_texture_transparent_table);
        background_texture_create_all((State *)&background_texture_transparent_table);
        background_transparent_record_init_pool();
        work_buffer_clear_transparent_lists();
    }
    background_transparent_record_init_pool();
    work_buffer_clear_transparent_lists();
}

int background_texture_get_local_table(int arg0)
{
    int iVar1;

    if (arg0 < 0) {
        iVar1 = (int)background_texture_room_local_table;
    }
    else {
        iVar1 = (int)arg0 * 0x150 + (int)background_texture_streamed_local_tables;
    }
    return iVar1;
}

void background_texture_reset(void)
{
    extern unsigned char background_texture_global_table[];
    extern unsigned char background_texture_transparent_table[];
    int iVar1;
    int iVar2;

    memset((int)background_texture_global_table,0,0x150);
    memset((int)background_texture_room_local_table,0,0x150);
    memset((int)background_texture_transparent_table,0,0x150);
    iVar1 = 0;
    iVar2 = 0;
    do {
        memset((int)background_texture_streamed_local_tables + iVar2,0,0x150);
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + 0x150;
    } while (iVar1 < 4);
}
