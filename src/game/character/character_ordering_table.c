/* character/character_ordering_table: 0x001d0f10 to 0x001d12b0. The grouping is well supported. */

#include "game/character/character_ordering_table.h"
#include "game/character/character_model_access.h"
#include "game/character/character_packet_buffers.h"
#include "game/graphics/dma_server.h"
#include "game/graphics/ordering_table.h"
#include "game/texture/texture_upload.h"

/* Two tables, a header and a 16-byte-aligned allocation area within the same pool. */
typedef struct {
    unsigned char tables[2][0x400];
    unsigned char ordering_table[0x20];
    unsigned char *packet_start, *packet_cursor, *packet_end;
    int counters[3];
    unsigned char reserved[8];
} Pool;

extern int debug_printf(int, ...);
extern void ordering_table_init(void *, int, void *, int, void *);
extern void ordering_table_insert(void *, int, void *);
extern unsigned char character_ot_overflow_text[];
extern unsigned int character_ot_empty_packet[];

void character_ot_begin(void)
{
    extern Pool *volatile character_ot_current_pool;
    unsigned char *header;
    Pool *active;
    Pool *pool = character_packet_next_ot();
    character_ot_current_pool = pool;
    header = character_ot_current_pool->ordering_table;
    character_packet_wait_ot();
    active = character_ot_current_pool;
    ordering_table_init(header, 6, active->tables[0], 6, active->tables[1]);
    character_ot_current_pool->packet_start = character_ot_current_pool->packet_cursor = (unsigned char *)pool + sizeof(Pool);
    active = character_ot_current_pool;
    active->packet_end = active->packet_start +
        ((character_packet_get_ot_size() - (int)sizeof(Pool)) >> 4) * 16;
    character_ot_current_pool->counters[0] = 0;
    character_ot_current_pool->counters[1] = 0;
    character_ot_current_pool->counters[2] = 0;
}

char *character_ot_get_table(void) {
    extern char *character_ot_current_pool; return character_ot_current_pool + 0x800; }

void *character_ot_alloc_packet(int arg0)
{
    extern int character_ot_current_pool;
    int lVar1;
    unsigned uVar2;

    lVar1 = (int)*(int *)(character_ot_current_pool + 0x824);
    uVar2 = *(int *)(character_ot_current_pool + 0x824) + (int)arg0 * 0x10;
    if (*(unsigned *)(character_ot_current_pool + 0x828) < uVar2) {
        debug_printf((int)character_ot_overflow_text);
        lVar1 = 0;
    }
    else {
        *(unsigned *)(character_ot_current_pool + 0x824) = uVar2;
        *(int *)(character_ot_current_pool + 0x830) = *(int *)(character_ot_current_pool + 0x830) + (int)arg0;
    }
    return (void *)lVar1;
}

void character_ot_add(int arg0, char *arg1)
{
    extern int character_ot_current_pool;
    int value0;

    value0 = character_ot_current_pool;
    ordering_table_insert((void *)((value0 + 0x800)), arg0, (void *)arg1);
}

int character_ot_is_empty(void) {
    extern unsigned int *character_ot_current_pool; return character_ot_current_pool[524] == character_ot_current_pool[525]; }

void character_ot_finish(void)
{
    extern int character_ot_current_pool;
    int value0;

    value0 = character_ot_current_pool;
    ordering_table_finish((value0 + 0x800));
}

int character_ot_send(unsigned int address)
{
    int count = character_model_count_transparent_groups();
    int base = character_model_count_opaque_groups();
    int result;

    if (count != 0) {
        int i;
        for (i = -1; i < count - 1; ++i) {
            int index = base + (count + i);
            int first = character_model_get_transfer_id(index);
            int second = character_model_get_upload_channel(index);
            result = transfer_channel_queue_packet((void *)(address & 0xfffffff), first, second);
        }
    } else {
        volatile int status = dma_server_queue_packet(1, (void *)(address & 0xfffffff));
        result = status;
    }
    return result;
}

int character_ot_send_empty(void)
{
    volatile unsigned int *packet;

    int count;
    int base;
    int result;
    int index;

    packet = (volatile unsigned int *)(((unsigned int)character_ot_empty_packet & 0x0fffffffu) | 0x20000000u);
    count = character_model_count_transparent_groups();
    base = character_model_count_opaque_groups();

    packet[0] = 0x10000002u;
    packet[1] = 0;
    packet[2] = 0x11000000u;
    packet[3] = 0x50000002u;
    packet[7] = 0;
    packet[6] = 14;
    packet[5] = 0x10000000u;
    packet[4] = 0x8001u;
    *(volatile unsigned long long *)(packet + 10) = 63;
    *(volatile unsigned long long *)(packet + 8) = 0;
    packet[12] = 0x70000000u;
    packet[13] = 0;
    *(volatile unsigned long long *)(packet + 14) = 0;

    if (count != 0) {
        for (index = -1; index < count - 1; ++index) {
            int item = base + (count + index);
            int first = character_model_get_transfer_id(item);
            int second = character_model_get_upload_channel(item);
            result = transfer_channel_queue_packet(character_ot_empty_packet, first, second);
        }
    }
    return result;
}

int character_ot_kick(void)
{
    extern int character_ot_current_pool;
    int uVar1;

    uVar1 = character_ot_send(*(int *)(character_ot_current_pool + 0x804));
    character_packet_set_ot_transfer(uVar1);
    return uVar1;
}
