/* character/character_packet_buffers: 0x001c4fa0 to 0x001c5f00. The grouping is likely. */

#include "game/character/character_packet_buffers.h"
#include "game/graphics/dma_server.h"
#include "game/graphics/draw_packet_list.h"
#include "game/graphics/packet_buffer_ring.h"
#include "game/main/global_flags.h"
#include "game/map/background_model.h"
#include "game/memory/work_buffers.h"

/* The input count fits the eight base slots. Pool field names are provisional. */
typedef struct { int index, count, stride; char *current; int offsets[8]; char *bases[8]; } Pool;
/* Inferred buffer pool layout. Callback signatures and slot use are provisional. */
typedef struct { int state, count, reserved[2], used[8]; char *data[8]; } Pool_1c5070;
#define A character_packet_main_packet_ring[0]
#define B character_packet_main_packet_ring[3]
typedef struct { char pad[0x28]; int data; } S;

extern int work_buffer_get_character_packet(void);
extern int work_buffer_get_character_packet(void);
extern char *character_packet_ring_init(Pool *pool, char *base, int count, int stride);
extern void packet_ring_init(Pool *, char **, int, int);
extern int packet_ring_advance(void *);
extern void packet_ring_set_transfer(unsigned char *, int);
extern void packet_queue_clear(void *);
extern int packet_ring_get_count(void *);
extern char character_packet_static_buffer[];
extern unsigned char character_packet_static_buffer_alt[];
extern int character_packet_extra_pool_alt;
extern unsigned character_packet_extra_transfer_number;
extern int character_packet_extra_transfer_number_alt;
extern unsigned char character_packet_extra_packets_used;
extern int character_packet_extra_packet_size;
extern int character_packet_extra_work_size;
extern unsigned char character_packet_extra_packet_ring[];
extern int character_packet_extra_packet_ring_alt;
extern int character_packet_extra_buffer_count;
extern unsigned char character_packet_extra_work_ring[];
extern int character_packet_extra_work_ring_alt;
extern int character_packet_main_pool_alt;
extern unsigned character_packet_main_transfer_number;
extern int character_packet_main_transfer_number_alt;
extern unsigned char character_packet_mode_alt;
extern unsigned char character_packet_requested_mode;
extern int character_packet_main_packet_size_alt;
extern int character_packet_main_vif0_size;
extern int character_packet_main_vif0_size;
extern int character_packet_main_ot_size;
extern int character_packet_main_ot_size;
extern int character_packet_main_work_size;
extern int character_packet_main_work_size;
extern int character_packet_main_vertices_size;
extern int character_packet_main_vertices_size;
extern int character_packet_main_normals_size;
extern int character_packet_main_normals_size;
extern int character_packet_main_packet_count;
extern int character_packet_main_packet_count;
extern int character_packet_main_packet_transfer_0;
extern int character_packet_main_packet_transfer_0;
extern int character_packet_main_packet_transfer_1;
extern int character_packet_main_packet_transfer_1;
extern volatile int character_packet_main_packet_transfer_2;
extern char *character_packet_main_packet_buffer_0;
extern unsigned char *character_packet_main_packet_buffer_0_alt;
extern char *character_packet_main_packet_buffer_1;
extern unsigned char *character_packet_main_packet_buffer_1_alt;
extern unsigned char * volatile character_packet_main_packet_buffer_2;
extern int character_packet_main_vif0_packet_ring_alt;
extern int character_packet_main_ot_ring_alt;
extern int character_packet_main_work_ring_alt;
extern int character_packet_main_work_count;
extern volatile int character_packet_main_work_transfer_2;
extern unsigned char * volatile character_packet_main_work_buffer_2;
extern int character_packet_main_vertices_ring_alt;
extern int character_packet_main_vertices_count;
extern volatile int character_packet_main_vertices_transfer_2;
extern unsigned char * volatile character_packet_main_vertices_buffer_2;
extern int character_packet_main_normals_ring_alt;
extern int character_packet_main_normals_count;
extern volatile int character_packet_main_normals_transfer_2;
extern unsigned char * volatile character_packet_main_normals_buffer_2;

char *character_packet_ring_init(Pool *pool, char *base, int count, int stride)
{
    char *bases[8];
    int i;
    for (i = 0; i < count; ++i) {
        bases[i] = base;
        base += stride;
    }
    packet_ring_init(pool, bases, count, stride);
    return base;
}

void character_packet_setup_mode_0(int id)
{
    extern Pool_1c5070 character_packet_main_packet_ring[6];
    extern int character_packet_main_pool;
    extern int character_packet_main_packet_size[4];
    char *p;
    character_packet_main_pool = id;
    p = draw_packet_get_shared_buffer();
    p = character_packet_ring_init((Pool *)&A, p, 4, 0x14000);
    p = character_packet_ring_init((Pool *)(&character_packet_main_packet_ring[1]), p, 2, 0x800);
    p = character_packet_ring_init((Pool *)(&character_packet_main_packet_ring[2]), p, 2, 0xfc00);
    character_packet_ring_init((Pool *)&B, p, 2, 0x6400);
    p = character_packet_static_buffer;
    A.used[4] = 0;
    A.data[4] = p;
    A.count = 5;
    B.count = 5;
    p += 0x14000;
    B.data[2] = p;
    p += 0x6400;
    B.data[3] = p;
    p += 0x6400;
    B.data[4] = p;
    B.used[2] = 0;
    B.used[3] = 0;
    B.used[4] = 0;
    if (!background_has_streamed_slot()) {
        p = work_buffer_get(1);
        A.data[5] = p;
        A.used[5] = 0;
        A.count = 7;
        A.data[6] = p + 0x14000;
        B.count = 7;
        B.data[5] = p + 0x28000;
        B.data[6] = p + 0x2e400;
        A.used[6] = 0;
        B.used[5] = 0;
        B.used[6] = 0;
        character_packet_setup_extra_pool(id, (int)(p + 0x34800), 1, 0);
    } else character_packet_setup_extra_pool(id, (int)(work_buffer_get_character_packet()), 3, 0);
    character_packet_main_packet_size[0] = 0x14000;
    character_packet_main_packet_size[1] = 0x800;
    character_packet_main_packet_size[2] = 0xfc00;
    character_packet_main_packet_size[3] = 0x6400;
    character_packet_ring_init((Pool *)(&character_packet_main_packet_ring[4]), 0, 0, 0);
    character_packet_ring_init((Pool *)(&character_packet_main_packet_ring[5]), 0, 0, 0);
}

void character_packet_setup_mode_1(int id)
{
    extern Pool_1c5070 character_packet_main_packet_ring[6];
    extern int character_packet_main_pool;
    extern int character_packet_main_packet_size[4];
    char *p;
    character_packet_main_pool = id;
    p = draw_packet_get_shared_buffer();
    p = character_packet_ring_init((Pool *)&A, p, 4, 0x13000);
    p = character_packet_ring_init((Pool *)(&character_packet_main_packet_ring[1]), p, 2, 0xc00);
    p = character_packet_ring_init((Pool *)(&character_packet_main_packet_ring[2]), p, 1, 0x23000);
    character_packet_ring_init((Pool *)&B, p, 2, 0x6400);
    p = character_packet_static_buffer;
    A.used[4] = 0;
    A.data[4] = p;
    A.count = 5;
    B.count = 5;
    p += 0x13000;
    B.data[2] = p;
    p += 0x6400;
    B.data[3] = p;
    p += 0x6400;
    B.data[4] = p;
    character_packet_main_packet_size[0] = 0x13000;
    character_packet_main_packet_size[1] = 0xc00;
    character_packet_main_packet_size[2] = 0x23000;
    character_packet_main_packet_size[3] = 0x6400;
    B.used[2] = 0;
    B.used[3] = 0;
    B.used[4] = 0;
    if (!background_has_streamed_slot()) {
        p = work_buffer_get(1);
        A.data[5] = p;
        A.used[5] = 0;
        A.count = 7;
        A.data[6] = p + 0x13000;
        B.count = 7;
        B.data[5] = p + 0x26000;
        B.data[6] = p + 0x2c400;
        A.used[6] = 0;
        B.used[5] = 0;
        B.used[6] = 0;
        character_packet_setup_extra_pool(id, (int)(p + 0x32800), 1, 0);
    } else character_packet_setup_extra_pool(id, (int)(work_buffer_get_character_packet()), 3, 0);
    character_packet_ring_init((Pool *)(&character_packet_main_packet_ring[4]), 0, 0, 0);
    character_packet_ring_init((Pool *)(&character_packet_main_packet_ring[5]), 0, 0, 0);
}

void character_packet_setup_mode_2(int arg0) {
    unsigned char *base;
    unsigned char *memory;
    int *table;
    unsigned char *arena;
    unsigned char *start;
    int m0, m1, m2, m3;
    character_packet_main_pool_alt = arg0;
    base = (unsigned char *)draw_packet_get_shared_buffer();
    base = (unsigned char *)character_packet_ring_init((Pool *)&character_packet_main_normals_ring_alt, (char *)base, 2, 0xB400);
    base = (unsigned char *)character_packet_ring_init((Pool *)&character_packet_main_vertices_ring_alt, (char *)base, 2, 0xB400);
    base = (unsigned char *)character_packet_ring_init((Pool *)&character_packet_main_ot_ring_alt, (char *)base, 2, 0x16800);
    start = (unsigned char *)character_packet_ring_init((Pool *)&character_packet_main_vif0_packet_ring_alt, (char *)base, 2, 0x1000);
    arena = character_packet_static_buffer_alt;
    table = &character_packet_main_work_ring_alt;
    base = (unsigned char *)character_packet_ring_init((Pool *)table, (char *)arena, 2, 0x6400);
    character_packet_main_packet_buffer_0_alt = start;
    character_packet_main_packet_count = 2;
    character_packet_main_packet_buffer_1_alt = base;
    character_packet_main_packet_size_alt = 0x1B800;
    character_packet_main_ot_size = 0x16800;
    character_packet_main_vif0_size = 0x1000;
    character_packet_main_work_size = 0x6400;
    character_packet_main_packet_transfer_0 = 0;
    character_packet_main_packet_transfer_1 = 0;
    character_packet_main_vertices_size = 0xB400;
    character_packet_main_normals_size = 0xB400;
    character_packet_setup_extra_pool(arg0, work_buffer_get_character_packet(), 3, 0);
    memory = (unsigned char *)work_buffer_get(1);
    character_packet_main_packet_buffer_2 = memory;
    character_packet_main_work_buffer_2 = memory + 0x1B800;
    character_packet_main_vertices_buffer_2 = memory + 0x21C00;
    character_packet_main_normals_buffer_2 = memory + 0x2D000;
    character_packet_main_packet_transfer_2 = 0;
    character_packet_main_work_transfer_2 = 0;
    character_packet_main_vertices_transfer_2 = 0;
    character_packet_main_normals_transfer_2 = 0;
    m0 = character_packet_main_packet_count + 1;
    m1 = character_packet_main_work_count + 1;
    m2 = character_packet_main_vertices_count + 1;
    m3 = character_packet_main_normals_count + 1;
    character_packet_main_packet_count = m0;
    character_packet_main_work_count = m1;
    character_packet_main_vertices_count = m2;
    character_packet_main_normals_count = m3;
}

void character_packet_setup_mode_3(int mode)
{
    extern int character_packet_main_pool;
    extern int character_packet_main_packet_size;
    extern Pool character_packet_main_normals_ring;
    extern Pool character_packet_main_vertices_ring;
    extern Pool character_packet_main_ot_ring;
    extern Pool character_packet_main_vif0_packet_ring;
    extern Pool character_packet_main_work_ring;
    char *scratch, *base, *smallEnd;
    character_packet_main_pool = mode;
    scratch = work_buffer_get(2);
    base = draw_packet_get_shared_buffer();
    base = character_packet_ring_init(&character_packet_main_normals_ring, base, 2, 0xb400);
    base = character_packet_ring_init(&character_packet_main_vertices_ring, base, 2, 0xb400);
    character_packet_ring_init(&character_packet_main_ot_ring, base, 2, 0x2a800);
    smallEnd = character_packet_ring_init(&character_packet_main_vif0_packet_ring, scratch, 2, 0x1000);
    character_packet_main_packet_buffer_1 = character_packet_ring_init(&character_packet_main_work_ring, character_packet_static_buffer, 2, 0x6400);
    character_packet_main_packet_count = 2;
    character_packet_main_packet_size = 0x1b800;
    character_packet_main_vif0_size = 0x1000;
    character_packet_main_packet_transfer_0 = 0;
    character_packet_main_ot_size = 0x2a800;
    character_packet_main_work_size = 0x6400;
    character_packet_main_packet_transfer_1 = 0;
    character_packet_main_vertices_size = 0xb400;
    character_packet_main_normals_size = 0xb400;
    character_packet_main_packet_buffer_0 = smallEnd;
    character_packet_setup_extra_pool(mode, (int)(work_buffer_get_character_packet()), 3, 0);
}

void character_packet_setup_extra_pool(int arg0, int arg1, int arg2, int arg3) {
    int a;
    int b;
    character_packet_extra_pool_alt = arg0;
    if (arg3 != 0) {
        a = 0x2800;
        b = 0x7800;
    } else {
        a = 0x1800;
        b = 0x4000;
    }
    character_packet_ring_init((Pool *)&character_packet_extra_packet_ring_alt, character_packet_ring_init((Pool *)&character_packet_extra_work_ring_alt, (char *)arg1, arg2, a), arg2, b);
    character_packet_extra_packet_size = b;
    character_packet_extra_work_size = a;
}

void character_packet_init(int a0) {
    extern unsigned char character_packet_mode;
    character_packet_requested_mode = a0;
    character_packet_mode = a0;
    switch (a0) {
        case 0:
            character_packet_setup_mode_0(a0);
            break;
        case 1:
            character_packet_setup_mode_1(a0);
            break;
        case 3:
            character_packet_setup_mode_3(a0);
            break;
        case 2:
        default:
            character_packet_setup_mode_2(a0);
            break;
    }
    character_packet_main_transfer_number_alt = 0;
    character_packet_extra_transfer_number_alt = 0;
}

void character_packet_begin_frame(void) {
    extern volatile unsigned char character_packet_mode;
    unsigned char mode;
    if (character_packet_mode != character_packet_requested_mode) {
        character_packet_mode = character_packet_requested_mode;
        mode = character_packet_mode;
        switch (mode) {
            case 0:
                character_packet_setup_mode_0(mode);
                break;
            case 1:
                character_packet_setup_mode_1(mode);
                break;
            case 3:
                character_packet_setup_mode_3(mode);
                break;
            case 2:
            default:
                character_packet_setup_mode_2(mode);
                break;
        }
    }
    character_packet_main_transfer_number_alt = 0;
    character_packet_extra_transfer_number_alt = 0;
}

void character_packet_select_pool(unsigned id)
{
    extern char character_packet_main_pool[];
    extern char character_packet_extra_pool[];
    extern char *character_packet_current_pool;
    if (id < 0x216) {
        character_packet_current_pool = character_packet_main_pool;
    } else if (id >= 0x800 && id < 0x893) {
        if (background_has_streamed_slot() && character_packet_extra_packets_used < character_packet_extra_buffer_count)
            character_packet_current_pool = character_packet_main_pool;
        else
            character_packet_current_pool = character_packet_extra_pool;
    } else {
        switch (id) {
        case 0x209:
        case 0x1012:
        case 0x1007:
        case 0x101a:
        case 0x1033:
        case 0x1037:
        case 0x1039:
        case 0x1011:
        case 0x1018:
        case 0x1005:
        case 0x1036:
        case 0x100b:
        case 0x1032:
            if (character_packet_extra_packets_used < character_packet_extra_buffer_count)
                character_packet_current_pool = character_packet_extra_pool;
            else
                character_packet_current_pool = character_packet_main_pool;
            return;
        default:
            character_packet_current_pool = character_packet_main_pool;
            break;
        }
    }
}

void character_packet_use_main_pool(void) {
    extern char character_packet_main_pool;
    extern char *character_packet_current_pool; character_packet_current_pool = &character_packet_main_pool; }

void character_packet_use_extra_pool(void) {
    extern char character_packet_extra_pool;
    extern char *character_packet_current_pool; character_packet_current_pool = &character_packet_extra_pool; }

/* Signature and global addresses provisional. */  void character_packet_request_mode(char x) { *(char *)0x1ed0edd = x; }

int character_packet_is_mode_2(void) { return character_packet_mode_alt==2 ? 1 : 0; }

void character_packet_next_packet(void)
{
    extern unsigned char * character_packet_current_pool;
    unsigned char * value0;
    unsigned int value1;
    unsigned char *value2;

    value0 = character_packet_current_pool;
    value1 = *(value0 + 15);
    *(value0 + 15) = (value1 + 1);
    value2 = character_packet_current_pool;
    packet_ring_advance((value2 + 0x28));
}

void *character_packet_next_vif0_packet(void)
{
    extern char *character_packet_current_pool;
    char *value0;

    value0 = character_packet_current_pool;
    return (void *)(packet_ring_advance((value0 + 0x78)));
}

void *character_packet_next_ot(void)
{
    extern char *character_packet_current_pool;
    char *value0;

    value0 = character_packet_current_pool;
    return (void *)(packet_ring_advance((value0 + 0xc8)));
}

int character_packet_next_work(void)
{
    extern char *character_packet_current_pool;
    char *value0;

    value0 = character_packet_current_pool;
    return packet_ring_advance((value0 + 0x118));
}

void *character_packet_next_vertices(void)
{
    extern char *character_packet_current_pool;
    char *value0;

    value0 = character_packet_current_pool;
    return (void *)(packet_ring_advance((value0 + 0x168)));
}

void *character_packet_next_normals(void)
{
    extern char *character_packet_current_pool;
    char *value0;

    value0 = character_packet_current_pool;
    return (void *)(packet_ring_advance((value0 + 0x1b8)));
}

void character_packet_wait_packet(void)
{
    extern int character_packet_current_pool;
    int value0;

    value0 = character_packet_current_pool;
    packet_ring_wait_transfer((void *)((value0 + 0x28)));
}

void character_packet_wait_ot(void)
{
    extern int character_packet_current_pool;
    int value0;

    value0 = character_packet_current_pool;
    packet_ring_wait_transfer((void *)((value0 + 0xc8)));
}

int character_packet_get_packet(void) {
    extern S *character_packet_current_pool; return FUN_001d1ee0(&character_packet_current_pool->data); }

int FUN_001d1ee0(int *p) { return p[3]; }
int character_packet_get_vif0_packet(void) {
    extern char *character_packet_current_pool; return FUN_001d1ee0((int *)(character_packet_current_pool+0x78)); }

void *character_packet_get_work_at(int i) {
    extern int *character_packet_current_pool; return (void *)(character_packet_current_pool[i+82]); }

void character_packet_set_packet_transfer(int arg0)
{
    extern unsigned char * character_packet_current_pool;
    unsigned char * value0;
    unsigned char * value3;

    value0 = character_packet_current_pool;
    packet_ring_set_transfer((value0 + 0x28), arg0);
    value3 = character_packet_current_pool;
    *(int *)(value3 + 8) = arg0;
}

void character_packet_set_ot_transfer(int arg0)
{
    extern unsigned char * character_packet_current_pool;
    unsigned char * value0;
    unsigned char * value3;

    value0 = character_packet_current_pool;
    packet_ring_set_transfer((value0 + 0xc8), arg0);
    if (arg0 != 0) {
        value3 = character_packet_current_pool;
        *(int *)(value3 + 8) = arg0;
    }
}

unsigned character_packet_wait_all(void)
{
    unsigned state = character_packet_main_transfer_number;
    if (state != 0 || character_packet_extra_transfer_number != 0) {
        unsigned request = character_packet_extra_transfer_number;
        volatile unsigned selected = request < state ? state : request;
        dma_server_wait(1, selected, 0);
    }
    character_packet_extra_packets_used = 0;
    return character_packet_main_transfer_number;
}

void character_packet_reset_transfers(void)
{
    extern unsigned char character_packet_main_packet_ring[];
    extern unsigned char character_packet_main_vif0_packet_ring[];
    extern unsigned char character_packet_main_ot_ring[];
    extern unsigned char character_packet_main_work_ring[];
    extern unsigned char character_packet_main_vertices_ring[];
    extern unsigned char character_packet_main_normals_ring[];
    packet_queue_clear((void *)character_packet_main_packet_ring);
    packet_queue_clear((void *)character_packet_main_vif0_packet_ring);
    packet_queue_clear((void *)character_packet_main_ot_ring);
    packet_queue_clear((void *)character_packet_main_work_ring);
    packet_queue_clear((void *)character_packet_main_vertices_ring);
    packet_queue_clear((void *)character_packet_main_normals_ring);
    packet_queue_clear((void *)character_packet_extra_packet_ring);
    packet_queue_clear((void *)character_packet_extra_work_ring);
}

int character_packet_count_work(void)
{
    extern unsigned char character_packet_main_work_ring[];
    return packet_ring_get_count(character_packet_main_work_ring);
}

int character_packet_count_extra_work(void)
{
    int lVar1;
    int uVar2;

    lVar1 = global_flag_is_set(5);
    if (lVar1 != 0) {
        uVar2 = packet_ring_get_count((void *)((int)character_packet_extra_work_ring));
    }
    else {
        uVar2 = 0;
    }
    return uVar2;
}

int FUN_001d1fc0(int *p) { return p[2]; }
int character_packet_get_ot_size(void) {
    extern int character_packet_main_ot_ring[]; return FUN_001d1fc0(character_packet_main_ot_ring); }
