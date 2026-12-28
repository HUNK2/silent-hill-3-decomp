/* graphics/dma_list: 0x001cdac0 to 0x001cdbf0. The grouping is likely. */

#include "game/graphics/dma_list.h"

/* Build a DMA descriptor from the source packet's length word. */
typedef struct {
    unsigned int start, address;
    volatile unsigned int reserved, end;
} Tag;
typedef struct {
    unsigned tag, parameter;
    unsigned long long payload;
} Packet;
typedef unsigned long long Word;
typedef struct {
    unsigned int first, second, third, fourth;
    unsigned int fifth, sixth, seventh, eighth;
    Word ninth, tenth;
} Tag_1cdbf0;

extern short D_01eda188;
extern short D_01eda18a;
extern unsigned char dma_list_tag_buffer[];
extern char screen_effect_packet_buffer;
extern Packet *volatile dma_list_start_pointer;
extern Tag *dma_list_next_tag;

void dma_list_reset(void)
{
    D_01eda188 = 0;
    D_01eda18a = 0;
    dma_list_start_pointer = (Packet *)(dma_list_tag_buffer);
    dma_list_next_tag = (Tag *)(dma_list_tag_buffer);
}

 void * dma_list_get_buffer_end(void) { return &screen_effect_packet_buffer; }

void dma_list_add_packet(const short *packet)
{
    short length = *packet;
    Tag *tag = dma_list_next_tag;
    unsigned short words = (length & 0x7fff) + 1;
    tag->start = 0x30000000u | words;
    tag->address = (unsigned)packet & 0x7fffffffu;
    tag->reserved = 0;
    tag->end = 0;
    tag->end = 0x50000000u | words;
    dma_list_next_tag = tag + 1;
}

void dma_list_add_ref(Tag **cursor, const short *packet)
{
    Tag *tag = *cursor;
    unsigned short length = (*packet & 0x7fff) + 1;
    tag->start = 0x30000000u | length;
    tag->address = (unsigned)packet & 0x7fffffffu;
    tag->reserved = 0;
    tag->end = 0;
    tag->end = 0x50000000u | length;
    *cursor = tag + 1;
}

Packet *dma_list_finish(void)
{
    Packet *entry = ((Packet *)dma_list_next_tag);
    Packet *start;
    entry->tag = 0x70000000;
    entry->parameter = 0;
    entry->payload = 0;
    start = dma_list_start_pointer;
    dma_list_next_tag = (Tag *)(++entry);
    dma_list_start_pointer = ((Packet *)dma_list_next_tag);
    return start;
}

void dma_list_add_texflush(void)
{
    Tag_1cdbf0 *tag = ((Tag_1cdbf0 *)dma_list_next_tag);
    tag->first = 0x10000002;
    tag->second = 0;
    tag->third = 0x11000000;
    tag->fourth = 0x50000002;
    tag->eighth = 0;
    tag->seventh = 14;
    tag->sixth = 0x10000000;
    tag->fifth = 0x8001;
    tag->tenth = 0x3f;
    tag->ninth = 0;
    dma_list_next_tag = (Tag *)(tag + 1);
}
