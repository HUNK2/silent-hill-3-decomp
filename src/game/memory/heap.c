/* memory/heap: 0x001c1bb0 to 0x001c1d00. The grouping is well supported. */

#include "game/memory/heap.h"

typedef struct Block Block;
typedef struct Heap Heap;

struct Block {
    unsigned int size;
    Heap *heap;
    Block *next;
    Block *previous;
};
struct Heap {
    unsigned int max;
    unsigned int available;
    Block *first;
    Block *last;
};

Heap *heap_create(void *storage, unsigned capacity)
{
    Heap *heap;
    unsigned end, length, available;
    Block *first;
    if ((unsigned)storage < 0x100000u)
        return 0;
    end = (unsigned)storage + capacity;
    heap = (Heap *)(((unsigned)storage + 15u) & ~15u);
    length = (end & ~15u) - (unsigned)heap;
    if (length < 256)
        return 0;
    heap->max = length;
    available = length - sizeof(Heap) - sizeof(Block);
    heap->available = available;
    ((Block *)(heap + 1))->size = available;
    ((Block *)(heap + 1))->heap = 0;
    first = (Block *)(heap + 1);
    heap->first = (Block *)(heap + 1);
    heap->last = (Block *)(heap + 1);
    ((Block *)(heap + 1))->previous = 0;
    ((Block *)(heap + 1))->next = 0;
    return heap;
}

void *heap_alloc(Heap *heap, unsigned amount)
{
    Block *block;
    amount = (amount + 15u) & ~15u;
    if (!amount)
        return 0;
    if (heap->max < amount)
        return 0;
    for (block = heap->first; block; block = block->next) {
        if (!block->heap && block->size >= amount) {
            unsigned size = block->size;
            heap->available -= amount;
            if (size != amount) {
                Block *rest = (Block *)((char *)(block + 1) + amount);
                Block *next;
                rest->size = size - amount - sizeof(Block);
                rest->heap = 0;
                block->size = amount;
                heap->available -= sizeof(Block);
                next = block->next;
                rest->next = next;
                rest->previous = block;
                block->next = rest;
                if (next)
                    next->previous = rest;
                else
                    heap->last = rest;
            }
            block->heap = heap;
            return block + 1;
        }
    }
    return 0;
}

/* data is drawn from an allocation made by this allocator. */
void heap_free(Block *data)
{
    Block *block;
    Heap *heap;
    Block *after;
    unsigned int size;

    if (data && !((unsigned int)data & 15)) {
        block = data - 1;
        heap = block->heap;
        if ((unsigned int)heap >= 0x100000) {
            block->heap = 0;
            size = block->size;
            heap->available += size;
            data = block->next;
            if (data && !data->heap) {
                size = block->size;
                size += data->size + sizeof(Block);
                block->size = size;
                heap->available += sizeof(Block);
                after = data->next;
                block->next = after;
                if (after)
                    after->previous = block;
                else
                    heap->last = block;
            }
            data = block->previous;
            if (data && !data->heap) {
                size = data->size;
                size += block->size + sizeof(Block);
                data->size = size;
                heap->available += sizeof(Block);
                after = block->next;
                data->next = after;
                if (after)
                    after->previous = data;
                else
                    heap->last = block;
            }
        }
    }
}
