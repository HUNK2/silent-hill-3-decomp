/* graphics/draw_packet_list: 0x00138c80 to 0x0013a0a0. The grouping is well supported. */

#include "basic.h"
#include "game/graphics/draw_packet_list.h"
#include "game/memory/scratchpad_dma.h"

/* The shared packet area starts with a 96-byte control structure. */
typedef union { __int128 full; unsigned short half[8]; } Quad;
typedef struct {
    void *bucket_heads, *bucket_tails;
    unsigned bucket_count, depth_shift;
    int limits[4];
    void *headers, *current_header;
    Quad *state_tags;
    void *free_position, *write_cursor, *bucket_packet_counts, *packet_memory;
    int rest[9];
} State;
/* Packet cursor and two 64-bit halves based on the ordered EE writes. */
typedef unsigned long long Word;
typedef struct { unsigned tag, address, field; unsigned short flags; unsigned char type, command; } Header;
typedef unsigned long long Tag;
typedef struct {
    unsigned short count, type;
    unsigned int address, reserved;
    unsigned short countCopy;
    unsigned char mode, command;
} Packet;
/* Stores the packet's quadword count in its tag and returns the packet end.
   Field names are inferred. */
typedef struct {
    unsigned short id;
    unsigned short count;
} Header_139380;
typedef struct {
    unsigned short count, type;
    unsigned int address, reserved;
    unsigned short countCopy;
    unsigned char mode, command;
} Tag_1393b0;
typedef union {
    __int128 full;
    struct { unsigned short count, type; unsigned int address; } fields;
} Tag_139410;
/* --O1 inferred from register reuse without scheduled delay slots.
   GS texture upload. Field names inferred from BITBLTBUF, TRXPOS, TRXREG. */

typedef union { u64 halves[2]; unsigned int words[4]; } Quad_139460;

extern void *memcpy(void *, const void *, unsigned);
extern void draw_packet_insert(void);
extern Word *draw_packet_build_chain(void);
extern void draw_packet_count_buckets(void);
extern void memory_clear(void *, int);
extern char draw_packet_header_pool[];
extern char draw_packet_bucket_heads[];
extern char draw_packet_bucket_tails[];
extern char draw_packet_bucket_counts[];
extern Quad draw_packet_state_tags[];
extern unsigned draw_packet_depth_shift;
extern unsigned draw_packet_depth_base;
extern int draw_packet_header_list;
extern int draw_packet_memory;
extern unsigned draw_packet_chain_address;
extern int draw_packet_previous_free_position;
extern int draw_packet_bucket_count;
extern int draw_packet_depth_minimum;
extern int draw_packet_depth_maximum;
extern Header *draw_packet_current_header;
extern Word *draw_packet_open_gif_tag;

#pragma optimization_level 0
void *draw_packet_get_shared_buffer(void) {
    extern char draw_packet_shared_buffer; return &draw_packet_shared_buffer; }
#pragma optimization_level reset

#pragma optimization_level 2
State *draw_packet_init(void)
{
    extern State draw_packet_list;
    extern char draw_packet_shared_buffer[];
    Quad value;
    unsigned power, shift;
    Quad *p;
    int i;
    value.full = 0;
    memory_clear(&draw_packet_list, sizeof(State));
    draw_packet_list.packet_memory = draw_packet_shared_buffer;
    draw_packet_list.headers = draw_packet_header_pool;
    draw_packet_list.state_tags = draw_packet_state_tags;
    draw_packet_list.bucket_heads = draw_packet_bucket_heads;
    draw_packet_list.bucket_tails = draw_packet_bucket_tails;
    draw_packet_list.bucket_packet_counts = draw_packet_bucket_counts;
    draw_packet_list.bucket_count = 32;
    for (shift = 0, power = 1; power < 0x7ffff && shift < 32; power <<= 1, ++shift) { }
    draw_packet_list.depth_shift = shift;
    value.half[1] = 0x1000;
    p = draw_packet_list.state_tags;
    i = 0;
    do {
        p++->full = value.full;
        p++->full = value.full;
        p++->full = value.full;
        p++->full = value.full;
        p++->full = value.full;
        p++->full = value.full;
        p++->full = value.full;
        p++->full = value.full;
        i += 8;
    } while (i < 32);
    draw_packet_reset();
    return &draw_packet_list;
}
#pragma optimization_level reset

#pragma optimization_level 0
void draw_packet_reset(void)
{
    extern int draw_packet_list;
    extern int draw_packet_free_position;
    extern int draw_packet_write_cursor;
    memory_clear((void *)draw_packet_list, (draw_packet_bucket_count+3)*4);
    draw_packet_previous_free_position=draw_packet_free_position;
    draw_packet_current_header=(Header *)(draw_packet_header_list);
    draw_packet_free_position=draw_packet_write_cursor=draw_packet_memory|0x20000000;
    draw_packet_depth_minimum=-1;
    draw_packet_depth_maximum=0;
}
#pragma optimization_level reset

#pragma optimization_level 1
void draw_packet_open_with_tag(const void *src, unsigned field, unsigned char type)
{
    extern Word *draw_packet_write_cursor;
    extern Word draw_packet_open_gif_tag_copy;
    extern Word *draw_packet_free_position;
    Word *cursor = draw_packet_free_position;
    Header *header = draw_packet_current_header;
    Word data[2];
    header->address = (unsigned)cursor & 0x0fffffff;
    header->field = field;
    header->type = type;
    header->command = 0x50;
    memcpy(data, src, 16);
    draw_packet_open_gif_tag = cursor;
    cursor[0] = data[0];
    cursor[1] = data[1];
    draw_packet_write_cursor = cursor + 2;
    draw_packet_open_gif_tag_copy = data[0];
}
#pragma optimization_level reset

#pragma optimization_level 2
void gs_packet_open(Word first, Word second, unsigned int field, unsigned char type)
{
    extern Word *draw_packet_free_position;
    extern Word *draw_packet_write_cursor;
    extern Word draw_packet_open_gif_tag_copy;
    Word *cursor = draw_packet_free_position;
    Header *header = draw_packet_current_header;
    header->address = (unsigned)cursor & 0x0fffffffu;
    header->field = field;
    header->type = type;
    header->command = 0x50;
    draw_packet_open_gif_tag = cursor;
    cursor[0] = first;
    cursor[1] = second;
    draw_packet_write_cursor = cursor + 2;
    draw_packet_open_gif_tag_copy = first;
}
#pragma optimization_level reset

#pragma optimization_level 1
#pragma divbyzerocheck on
#pragma peephole off
void gs_packet_close(void)
{
    extern Tag *draw_packet_free_position;
    extern Tag *draw_packet_write_cursor;
    extern Tag draw_packet_open_gif_tag_copy;
    /* The declaration order of these locals was chosen to fit the registers. */
    int registers;
    unsigned int words;
    Packet *packet;
    Tag header;
    Tag *tag;
    unsigned int size;
    Tag *cursor;

    packet = ((Packet *)draw_packet_current_header);
    tag = draw_packet_open_gif_tag;
    header = draw_packet_open_gif_tag_copy & ~0x7fffULL;
    cursor = draw_packet_write_cursor;
    words = ((unsigned int)cursor - (unsigned int)tag - 16) >> 3;
    if ((unsigned int)cursor & 15) {
        *cursor++ = 0;
        draw_packet_write_cursor = cursor;
    }
    size = (((unsigned int)cursor & 0x0fffffff) - packet->address) >> 4;
    if (words == 0) {
        if (size > 1) {
            packet->countCopy = packet->count = size - 1;
            draw_packet_free_position = cursor - 2;
            draw_packet_insert();
        }
        /* Returning here, not falling out of the else, fits the branch. */
        return;
    } else {
        packet->count = size;
        packet->countCopy = size;
        if ((header & 0x0c00000000000000ULL) == 0)
            words /= 2;
        registers = (header >> 60) & 15;
        if (registers == 0)
            registers = 16;
        *tag = header | (words / registers);
        draw_packet_free_position = cursor;
        draw_packet_insert();
    }
}
#pragma optimization_level reset
#pragma divbyzerocheck reset
#pragma peephole reset

#pragma optimization_level 1
#pragma divbyzerocheck on
#pragma peephole off
void gs_packet_next_tag(Tag first, Tag second)
{
    extern Tag *draw_packet_write_cursor;
    extern Tag draw_packet_open_gif_tag_copy;
    /* The declaration order of these locals was chosen to fit the registers. */
    int registers;
    unsigned int words;
    Tag header;
    Tag *tag;
    Tag *cursor;

    tag = draw_packet_open_gif_tag;
    header = draw_packet_open_gif_tag_copy & ~0x7fffULL;
    cursor = draw_packet_write_cursor;
    words = ((unsigned int)cursor - (unsigned int)tag - 16) >> 3;
    if ((unsigned int)cursor & 15)
        *cursor++ = 0;
    if (words == 0) {
        cursor -= 2;
    } else {
        if ((header & 0x0c00000000000000ULL) == 0)
            words /= 2;
        registers = (header >> 60) & 15;
        if (registers == 0)
            registers = 16;
        *tag = header | (words / registers);
    }
    draw_packet_open_gif_tag = cursor;
    cursor[0] = first;
    cursor[1] = second;
    draw_packet_write_cursor = cursor + 2;
    draw_packet_open_gif_tag_copy = first;
}
#pragma optimization_level reset
#pragma divbyzerocheck reset
#pragma peephole reset

#pragma optimization_level 1
void draw_packet_begin_raw(void *address)
{
    extern volatile unsigned int draw_packet_raw_start;
    extern volatile unsigned int draw_packet_write_cursor;
    draw_packet_raw_start = ((unsigned int)address & 0x0fffffffULL) | 0x20000000U;
    draw_packet_write_cursor = draw_packet_raw_start;
}
#pragma optimization_level reset

#pragma optimization_level 1
void draw_packet_add_tag_copy(const void *src)
{
    extern Word *draw_packet_write_cursor;
    extern Word draw_packet_open_gif_tag_copy;
    Word *cursor = draw_packet_write_cursor;
    Word data[2];
    draw_packet_open_gif_tag = cursor;
    memcpy(data, src, 16);
    cursor[0] = data[0];
    cursor[1] = data[1];
    draw_packet_write_cursor = cursor + 2;
    draw_packet_open_gif_tag_copy = data[0];
}
#pragma optimization_level reset

#pragma optimization_level 1
void draw_packet_add_tag(long long a, long long b)
{
    extern unsigned char *volatile draw_packet_write_cursor;
    extern long long draw_packet_open_gif_tag_copy;
    unsigned char *p = draw_packet_write_cursor;
    draw_packet_open_gif_tag = (unsigned long long *)(p);
    *(long long *)p = a;
    *(long long *)(p + 8) = b;
    draw_packet_write_cursor = p + 16;
    draw_packet_open_gif_tag_copy = a;
}
#pragma optimization_level reset

#pragma optimization_level 1
#pragma divbyzerocheck on
#pragma peephole off
void draw_packet_close_tag(void)
{
    extern Tag *draw_packet_write_cursor;
    extern Tag draw_packet_open_gif_tag_copy;
    /* The declaration order of these locals was chosen to fit the registers. */
    int registers;
    unsigned int words;
    Tag header;
    Tag *tag;
    Tag *cursor;

    tag = draw_packet_open_gif_tag;
    header = draw_packet_open_gif_tag_copy & ~0x7fffULL;
    cursor = draw_packet_write_cursor;
    words = ((unsigned int)cursor - (unsigned int)tag - 16) >> 3;
    if ((unsigned int)cursor & 15) {
        *cursor++ = 0;
        draw_packet_write_cursor = cursor;
    }
    if (words == 0) {
        draw_packet_write_cursor = cursor - 2;
    } else {
        if ((header & 0x0c00000000000000ULL) == 0)
            words /= 2;
        registers = (header >> 60) & 15;
        if (registers == 0)
            registers = 16;
        *tag = header | (words / registers);
    }
}
#pragma optimization_level reset
#pragma divbyzerocheck reset
#pragma peephole reset

#pragma optimization_level 1
#pragma peephole off
unsigned char *draw_packet_end_raw(void)
{
    extern Header_139380 *draw_packet_raw_start;
    extern unsigned char *draw_packet_write_cursor;
    Header_139380 *header = draw_packet_raw_start;
    unsigned char *end = draw_packet_write_cursor;

    header->count = ((unsigned int)end - (unsigned int)header) >> 4;
    return end;
}
#pragma optimization_level reset
#pragma peephole reset

#pragma optimization_level 1
void draw_packet_set_state(const unsigned char *packet, unsigned int index)
{
    extern Tag_1393b0 *draw_packet_state_tag_table;
    Tag_1393b0 *tag = &draw_packet_state_tag_table[(unsigned short)index];
    const unsigned short *uncached = (const unsigned short *)(((unsigned)packet & 0x0fffffffu) | 0x20000000u);
    unsigned short count = uncached[1];
    tag->count = count;
    tag->countCopy = count;
    tag->type = 0x3000;
    tag->address = (unsigned)packet & 0x0fffffffu;
    tag->command = 0x50;
}
#pragma optimization_level reset

#pragma optimization_level 2
void draw_packet_begin_state(unsigned int index)
{
    extern Tag_139410 *draw_packet_state_tag_table;
    extern Word *draw_packet_free_position;
    extern Word *draw_packet_write_cursor;
    Tag_139410 *tag = &draw_packet_state_tag_table[(unsigned short)index];
    tag->full = 0;
    tag->fields.type = 0x5000;
    tag->fields.address = (unsigned)draw_packet_free_position & 0x0fffffffu;
    draw_packet_write_cursor = draw_packet_free_position;
}
#pragma optimization_level reset

#pragma optimization_level 1
#pragma peephole off
void draw_packet_add_texture_upload(void *data, short base, short stride, short format,
               short x, short y, short width, short height)
{
    extern Quad_139460 *draw_packet_write_cursor;
    int size;
    Quad_139460 *tag;
    Quad_139460 *q = draw_packet_write_cursor;
    switch (format) {
    case 0: case 48:
        size = width * height >> 2;
        break;
    case 1: case 49:
        size = width * height * 3 >> 4;
        break;
    case 2: case 10: case 50: case 58:
        size = width * height >> 3;
        break;
    case 19: case 27:
        size = width * height >> 4;
        break;
    case 20: case 36: case 44:
        size = width * height >> 5;
        break;
    default: return;
    }
    if (size >= 0x8000) return;
    q->words[0] = 0x10000006;
    q->words[1] = 0;
    q->words[2] = 0;
    q->words[3] = 0x50000006;
    q++;
    q[0].halves[0] = 0x1000000000000004ULL;
    q[0].halves[1] = 14;
    q[1].halves[0] = ((u64)base << 32) | ((u64)stride << 48) | ((u64)format << 56);
    q[1].halves[1] = 0x50;
    q[2].halves[0] = ((u64)x << 32) | ((u64)y << 48);
    q[2].halves[1] = 0x51;
    q[3].halves[0] = (u64)width | ((u64)height << 32);
    q[3].halves[1] = 0x52;
    q[4].halves[0] = 0;
    q[4].halves[1] = 0x53;
    q[5].halves[0] = (u64)size | 0x0800000000008000ULL;
    q[5].halves[1] = 0;
    /* Using tag here instead of q was chosen to fit the registers. */
    tag = q + 6;
    tag->words[0] = size | 0x30000000;
    tag->words[1] = (unsigned)data;
    tag->words[2] = 0;
    tag->words[3] = size | 0x50000000;
    draw_packet_write_cursor = tag + 1;
}
#pragma optimization_level reset
#pragma peephole reset

#pragma optimization_level 1
void draw_packet_end_state(void)
{
    extern unsigned char *volatile draw_packet_write_cursor;
    extern unsigned char *draw_packet_free_position;
    unsigned char *p = draw_packet_write_cursor;
    *(long long *)p = 0x60000000;
    *(long long *)(p + 8) = 0;
    draw_packet_free_position = p + 16;
}
#pragma optimization_level reset

#pragma optimization_level 1
#pragma divbyzerocheck on
unsigned draw_packet_finish(void)
{
    extern Word *draw_packet_free_position;
    Word *head, *p, *last;
    unsigned power, shift, range;
    scratchpad_dma_wait_from(0);
    draw_packet_count_buckets();
    head = draw_packet_build_chain();
    if (head) {
        p = draw_packet_free_position;
        p[0] = 0x70000002;
        p[1] = 0x5000000200000000ULL;
        p[2] = 0x1000000000008001ULL;
        p[3] = 14;
        p[4] = 0;
        p[5] = 0x3f;
        draw_packet_free_position = p + 6;
    } else {
        last = draw_packet_free_position;
        last[0] = 0x70000000;
        last[1] = 0;
        draw_packet_free_position = last + 2;
        return draw_packet_chain_address = (unsigned)last & 0x0fffffff;
    }
    if (((unsigned int)draw_packet_depth_minimum) != 0xffffffff) {
        draw_packet_depth_base = ((unsigned int)draw_packet_depth_minimum);
        range = (((unsigned int)draw_packet_depth_maximum) - ((unsigned int)draw_packet_depth_minimum)) / ((unsigned int)draw_packet_bucket_count);
        for (shift = 0, power = 1; power < range && shift < 32; power <<= 1, ++shift) { }
        draw_packet_depth_shift = shift;
    }
    return draw_packet_chain_address = (unsigned)head & 0x0fffffff;
}
#pragma optimization_level reset
#pragma divbyzerocheck reset
