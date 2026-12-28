/* effect/effect_packet_queue: 0x0013a2c0 to 0x0013aa00. The grouping is likely. */

#include "game/effect/effect_packet_queue.h"
#include "game/graphics/dma_server.h"
#include "game/memory/memory_segments.h"
#include "game/texture/texture_resource.h"

typedef struct Entry Entry;
typedef struct State State;

struct Entry {
    __int128 value;
    char reserved10[32];
};
struct State {
    int handle;
    unsigned int flags;
    char reserved[40];
    Entry entries[16];
};
/* Packet field names and callback types are inferred. */
typedef struct Packet Packet;
typedef struct {
    unsigned limit;
    int head;
    int indices[50];
    unsigned tail;
} Queue;
typedef struct {
    char reserved[0xaf0];
    Queue queue;
    char trailing[12];
} Bank;
typedef struct {
    char reserved[0xbc8];
    unsigned address;
    volatile unsigned sizeUnits;
} Block;
typedef struct { int position; unsigned char fields[52]; } Record;
typedef struct {
    Record records[53];
    unsigned char reserved[44];
    int current, consumed, capacity;
} State_13a7b0;
typedef struct {
    unsigned int *f0;
    char pad4[0x1C];
    int f20;
    int f24[5];
} Sub;
typedef struct {
    Sub items[53];
    char padB98[0x2C];
    int count;
    int padBC8[2];
} Group;
typedef struct {
    unsigned *commands;
    int handle;
    char reserved08[24];
    unsigned texture_count;
    unsigned texture_ids[5];
} Scene;
typedef struct {
    Scene scenes[53];
    char reservedb98[44];
    unsigned last;
    char reservedbc8[8];
} SceneGroup;

extern int memset(int, int, int);
extern int sceVif1PkInit(int, int);
extern void sceVif1PkTerminate(int);
extern int sceVif1PkCnt(int, int);
extern void sceVif1PkRef(Sub *, void *, int, int, int, int);
extern void sceVif1PkEnd(void *, int);
extern int sceVif1PkOpenDirectCode(int, int);
extern int sceVif1PkCloseDirectCode(int);
extern void sceVif1PkOpenGifTag(Packet *, __int128);
extern void sceVif1PkCloseGifTag(Packet *);
extern void sceVif1PkAddGsAD(Packet *, int, unsigned long long);
static void effect_texture_clear_use(State *state);
extern void effect_packet_add_default_test(Packet *packet);
extern void texture_resource_queue_waits(int *, int);
extern void texture_resource_release_channels(int *, unsigned);
extern Group effect_packet_groups_alt[];
extern __int128 effect_packet_default_test_gif_tag;
extern unsigned effect_packet_buffer_sizes[4];
extern State **effect_packet_texture_list;
extern unsigned effect_packet_texture_count;

void effect_packet_group_reset(int arg0)
{
    int iVar1;

    iVar1 = (int)arg0;
    *(int *)(iVar1 + 0xbc4) = 0;
    memset(arg0,0,0xaf0);
    effect_texture_queue_reset((unsigned char *)(iVar1 + 0xaf0));
    sceVif1PkInit(arg0,*(int *)(iVar1 + 0xbc8));
    sceVif1PkCnt(arg0,0);
    sceVif1PkOpenDirectCode(arg0,0);
}

static void effect_texture_clear_use(State *state)
{
    unsigned i;
    state->flags &= ~1u;
    state->flags &= ~2u;
    state->flags &= ~4u;
    state->flags &= ~8u;
    for (i = 0; i < 16; ++i)
        state->entries[i].value = 0;
}

void effect_texture_clear_use_all(void)
{
    unsigned i;
    for (i = 0; i < effect_packet_texture_count; ++i) {
        State *state = effect_packet_texture_list[i];
        if (state)
            effect_texture_clear_use(state);
    }
}

void effect_texture_queue_reset(unsigned char * object0)
{
    extern void memset(unsigned char *, int, int);
    *(int *)(object0) = 5;
    *(int *)(object0 + 4) = 0;
    *(int *)(object0 + 0xd0) = 0;
    memset((object0 + 8), 0, 0xc8);
}

void effect_packet_open_direct(int arg0)
{
    extern void sceVif1PkOpenDirectCode(int, int);
    sceVif1PkOpenDirectCode(arg0, 0);
}

void effect_packet_close_direct(int arg0)
{
    unsigned *puVar1;
    int *puVar2;

    puVar2 = (int *)arg0;
    puVar1 = (unsigned *)puVar2[3];
    if ((*puVar1 & 0x7f000000) == 0x50000000) {
        if (puVar1 + 1 == (unsigned *)*puVar2) {
            *puVar1 = 0;
            puVar2[3] = 0;
        }
        else {
            sceVif1PkCloseDirectCode(arg0);
        }
    }
}

void effect_packet_reset_groups(void)
{
    extern unsigned char effect_packet_groups[];
    unsigned uVar1;
    int iVar2;

    iVar2 = 0;
    uVar1 = 0;
    do {
        effect_packet_group_reset((int)effect_packet_groups + iVar2);
        uVar1 = uVar1 + 1;
        iVar2 = iVar2 + 0xbd0;
    } while (uVar1 < 4);
}

void effect_packet_finish(int arg0)
{
    effect_packet_close_direct(arg0);
    sceVif1PkTerminate(arg0);
}

void effect_packet_add_default_test(Packet *packet)
{
    extern void sceVif1PkCnt(Packet *, int);
    extern void sceVif1PkOpenDirectCode(Packet *, int);
    extern void sceVif1PkCloseDirectCode(Packet *);
    sceVif1PkCnt(packet, 0);
    sceVif1PkOpenDirectCode(packet, 0);
    sceVif1PkOpenGifTag(packet, effect_packet_default_test_gif_tag);
    sceVif1PkAddGsAD(packet, 0x47, 0x50003);
    sceVif1PkCloseGifTag(packet);
    sceVif1PkCloseDirectCode(packet);
}

int effect_packet_queue_texture(int bank, int index)
{
    extern Bank effect_packet_groups[];
    int added = 0;
    Queue *queue = &effect_packet_groups[bank].queue;
    State *slot = effect_packet_texture_list[index];
    unsigned mask = 1 << bank;

    if ((slot->flags & mask) == 0) {
        slot->flags |= mask;
        added = 1;
    }
    if (added) {
        queue->indices[queue->tail++] = index;
        if (queue->tail > queue->limit) {
            effect_packet_texture_list[queue->indices[queue->head]]->flags &= ~mask;
            queue->head++;
        }
    }
    return added;
}

int effect_packet_is_texture_queue_full(int arg0)
{
    extern unsigned char effect_packet_groups[];
    int value0;
    int value1;

    value0 = *(int *)((effect_packet_groups + ((unsigned)arg0 * 0xbd0)) + 0xbc0);
    value1 = *(int *)((effect_packet_groups + ((unsigned)arg0 * 0xbd0)) + 0xaf0);
    return ((unsigned)value0 > (unsigned)value1);
}

void effect_packet_allocate_buffers(void)
{
    extern Block effect_packet_groups[4];

    unsigned i;
    Block *block;
    unsigned blockOffset, sizeIndex, cursor, remainder, address;
    cursor = (unsigned)memory_segment_get_address(6);
    for (i = 0, blockOffset = 0, sizeIndex = 0; i < 4;
         ++i, blockOffset += sizeof(Block), sizeIndex += sizeof(unsigned)) {
        block = (Block *)((char *)effect_packet_groups + blockOffset);
        remainder = cursor & 15u;
        if (remainder)
            address = cursor - remainder + 16u;
        else
            address = cursor;
        block->address = address;
        block->sizeUnits = *(unsigned *)((char *)effect_packet_buffer_sizes + sizeIndex) >> 4;
        cursor += block->sizeUnits << 4;
    }
}

 void effect_packet_init(int a,int b){
    effect_packet_allocate_buffers(); effect_packet_texture_list=(State **)(a);effect_packet_texture_count=(unsigned int)(b);effect_packet_reset();}

void effect_packet_reset(void)
{
    effect_packet_reset_groups();
    effect_texture_clear_use_all();
}

int effect_packet_get_free_bytes(int index)
{
    extern State_13a7b0 effect_packet_groups[];
    const State_13a7b0 *state = &effect_packet_groups[index];
    int distance = state->records[state->current].position - state->consumed;
    return (state->capacity - distance / 16) * 16;
}

unsigned char * effect_packet_get_current(int arg0)
{
    extern unsigned char effect_packet_groups[];
    int value0;

    value0 = *(int *)((effect_packet_groups + ((unsigned)arg0 * 0xbd0)) + 0xbc4);
    return ((effect_packet_groups + ((unsigned)arg0 * 0xbd0)) + ((unsigned)value0 * 0x38));
}

Sub *effect_packet_open(int a0, int a1, int a2) {
    extern void sceVif1PkInit(Sub *, unsigned int);
    extern void sceVif1PkCnt(Sub *, int);
    extern void sceVif1PkOpenDirectCode(Sub *, int);
    Sub *s;
    Group *g;
    char *base;
    unsigned int addr;

    g = &effect_packet_groups_alt[a0];
    s = &g->items[g->count];
    base = ((char **)effect_packet_texture_list)[a1];
    effect_packet_finish((int)s);
    if (effect_packet_queue_texture(a0, a1) != 0) {
        if (effect_packet_is_texture_queue_full(a0) != 0) {
            sceVif1PkEnd(s, 0);
            *s->f0++ = 0;
            *s->f0++ = 0;
            addr = (unsigned int)s->f0;
            if (addr & 0xF) {
                addr = addr - (addr & 0xF) + 0x10;
            }
            s = &g->items[++g->count];
            sceVif1PkInit(s, addr);
        }
        s->f24[s->f20++] = a1;
    }
    sceVif1PkRef(s, base + a2 * 0x30 + 0x10, 3, 0, 0, 0);
    sceVif1PkCnt(s, 0);
    sceVif1PkOpenDirectCode(s, 0);
    return s;
}

void effect_packet_reopen_direct(char *x) { effect_packet_open_direct((int)x); }

void effect_packet_suspend_direct(char *x) { effect_packet_close_direct((int)x); }

void effect_packet_send_group(int index)
{
    extern SceneGroup effect_packet_groups[];
    SceneGroup *group = &effect_packet_groups[index];
    Scene *scene, *current;
    unsigned j, slot;
    State *texture;
    unsigned i;
    int handles[7], last_handle;

    scene = &group->scenes[group->last];

    effect_packet_finish((int)scene);
    effect_packet_add_default_test((Packet *)scene);
    sceVif1PkEnd(scene, 0);
    *scene->commands++ = 0;
    *scene->commands++ = 0;
    for (i = 0; i <= group->last; ++i) {
        current = &group->scenes[i];
        if (current->texture_count != 0) {
            last_handle = 0;
            for (j = 0; j < current->texture_count; ++j) {
                texture = effect_packet_texture_list[current->texture_ids[j]];
                texture_resource_upload((void *)texture->handle);
                for (slot = 0; slot < 16; ++slot)
                    texture->entries[slot].value = texture_resource_get_entry((void *)texture->handle, slot);
                handles[j] = texture->handle;
                last_handle = texture->handle;
            }
            texture_resource_queue_waits(&last_handle, 1);
        }
        dma_server_queue_packet(1, (void *)current->handle);
        if (current->texture_count != 0)
            texture_resource_release_channels(handles, j);
    }
}
