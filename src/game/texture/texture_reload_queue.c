/* texture/texture_reload_queue: 0x001e6830 to 0x001e6af0. The grouping is a guess. */

#include "basic.h"
#include "game/texture/texture_reload_queue.h"
#include "game/texture/texture_resource.h"

typedef struct Record Record;
typedef struct Node Node;
typedef struct Queue Queue;

/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: texture_reload_queue_reset @ 0x001e6830 (68 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): 44f5902e26e2326054b5a960c0e9506710b3bc010559925df6d6bd904c885b8a
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
typedef struct Node24 {
    struct Node24 *next;
    s32 val;
} Node24;
typedef struct {
    s32 capacity;
    s32 count;
    Node24 nodes[4];
    s32 first;
    s32 last;
    Node24 *free;
} Queue24;
typedef struct {
    __int128 value;
    char trailing[0x20];
} Entry;
/* Mark a record and add it to the pending queue if a node is free. */
struct Record {
    int id;
    unsigned int flags;
    char reserved08[0x28];
    Entry entries[16];
};
/* Id, link offsets and aligned per-entry storage are inferred. */
struct Node {
    Node *next;
    int idx;
};
struct Queue {
    int capacity;
    int count;
    Node nodes[4];
    Node *first;
    Node *last;
    Node *free;
};
/* Table and entry semantics are provisional; each indexed item has 48-byte stride. */
typedef unsigned int Q __attribute__((mode(TI)));
typedef struct { Q words[3]; } Item;

extern void texture_resource_queue_waits(int *, int);
extern void texture_resource_release_channels(void *, int);
static void texture_reload_queue_reset(Queue24 *q);
static int texture_reload_queue_add(int index);
extern int texture_reload_table_count;
extern int texture_reload_queue_count;
extern Record **texture_reload_table;

#define true 1
#define false 0
static void texture_reload_queue_reset(Queue24 *q) {
    int i;
    q->capacity = 4;
    q->count = 0;
    for (i = 0; i < 4; i++) {
        q->nodes[i].next = &q->nodes[i + 1];
    }
    q->nodes[3].next = NULL;
    q->first = 0;
    q->last = 0;
    q->free = &q->nodes[0];
}
#undef true
#undef false

static int texture_reload_queue_add(int index)
{
    extern Queue texture_reload_queue;
    Queue *queue;
    Record *record = texture_reload_table[index];
    int marked = 0;
    queue = &texture_reload_queue;
    if ((record->flags & 0x10) == 0) {
        marked = 1;
        record->flags |= 0x10;
    }
    if (marked != 0) {
        Node *node = queue->free;
        if (node != 0) {
            queue->free = node->next;
            if (queue->first == 0)
                queue->first = node;
            if (queue->last != 0)
                queue->last->next = node;
            queue->last = node;
            node->next = 0;
            node->idx = index;
            ++queue->count;
        }
    }
    return marked;
}

void texture_reload_set_table(int x, int y) {
     texture_reload_table=(Record **)(x); texture_reload_table_count=y; }

void texture_reload_queue_init(void)
{
    extern unsigned char texture_reload_queue[];
    texture_reload_queue_reset((Queue24 *)texture_reload_queue);
}

/* Reset the queue and add the requested record indices. */
void texture_reload_queue_set(const int *indices, unsigned count)
{
    extern Queue texture_reload_queue;
    unsigned index;
    texture_reload_queue_reset((Queue24 *)&texture_reload_queue);
    for (index = 0; index < count; ++index)
        texture_reload_queue_add(indices[index]);
}

void texture_reload_upload(void)
{
    extern Queue texture_reload_queue;
    Queue *manager = &texture_reload_queue;
    volatile int last = 0;
    if (texture_reload_queue_count != 0) {
        Node *node = manager->first;
        if (node) {
            do {
                unsigned int index;
                Record *object = texture_reload_table[node->idx];
                texture_resource_upload((void *)object->id);
                for (index = 0; index < 16; ++index) {
                    object->entries[index].value = texture_resource_get_entry((void *)object->id, index);
                }
                last = object->id;
                node = node->next;
            } while (node != 0);
        }
        texture_resource_queue_waits((int *)&last, 1);
    }
}

void texture_reload_release(void) {
    extern Queue texture_reload_queue;
    Queue *s = &texture_reload_queue;
    Node *p;
    if (s->count != 0) {
        for (p = s->first; p != 0; p = p->next) {
            texture_resource_release_channels((void *)(((int *)texture_reload_table)[p->idx]), 1);
        }
    }
}

Q texture_reload_get_entry(unsigned int i, unsigned int j)
{
    Item *p = ((Item **)texture_reload_table)[i];
    return p[j + 1].words[0];
}
