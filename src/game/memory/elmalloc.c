/* memory/elmalloc: 0x0027ff50 to 0x00280310. The grouping is well supported. */

#include "game/memory/elmalloc.h"

typedef struct Entry Entry;
typedef struct Node Node;

/* The 32-entry pool has a terminal record at index 32.
   The original alignment helper uses an EE variable shift, which masks
   the count to five bits, including the observed count of 32. */
/* Locate a free entry in the fixed slot table. */
struct Entry {
    int index;
    int inUse;
    int size;
};
struct Node {
    int start;
    int size;
    Node *next;
};
typedef struct { unsigned offset, size; void *next; } Entry_280210;
typedef struct Span {
    int start;
    int size;
    struct Span *next;
} Span;

extern int debug_printf(const char *, ...);
extern unsigned long long multiply_int64(unsigned long long, unsigned long long);
extern unsigned long long __udivdi3(unsigned long long, unsigned long long);
extern long long __umoddi3(unsigned long long, long long);
extern Entry *elmalloc_find_free_segment(void);
extern int elmalloc_insert_segment(Node *node, int size, int alignShift);
extern const char elmalloc_segment_limit_text[];
extern char elmalloc_missing_free_text;
extern int elmalloc_region_size_alt;
extern unsigned int elmalloc_region_start;
extern Node *elmalloc_segment_list;
extern unsigned elmalloc_region_start;
extern unsigned elmalloc_region_size;
extern Entry *elmalloc_segment_list_alt;

#pragma divbyzerocheck on
unsigned elmalloc_align_up(unsigned a,unsigned shift) { shift=1u<<shift; return ((a+shift-1)/shift)*shift; }
#pragma divbyzerocheck reset

void elmalloc_init(char *address, unsigned size, unsigned shift)
{
    extern Entry elmalloc_segments[33];
    unsigned aligned;
    int i;
    aligned = elmalloc_align_up((int)address, shift);
    size -= aligned - (int)address;
    for (i = 0; i < 32; i++) elmalloc_segments[i].inUse = 0;
    elmalloc_segments[i].inUse = 1;
    elmalloc_segments[i].index = -1;
    elmalloc_segments[i].size = 0;
    elmalloc_region_size = size;
    elmalloc_segment_list_alt = &elmalloc_segments[32];
    elmalloc_region_start = aligned;
}

Entry *elmalloc_find_free_segment(void)
{
    extern Entry elmalloc_segments[32];
    int i;
    for (i = 0; i < 32; ++i)
        if (!elmalloc_segments[i].inUse)
            return &elmalloc_segments[i];
    debug_printf(elmalloc_segment_limit_text);
    return 0;
}

int elmalloc_insert_segment(Node *node, int size, int alignShift) {
    Node *cur;
    int end;
    int align = 1 << alignShift;
    if (size == 0) {
        return 0;
    }
    for (cur = elmalloc_segment_list; cur != 0; cur = cur->next) {
        unsigned long long base = elmalloc_region_start;
        unsigned long long alignment = (long long)align;
        unsigned long long position = base + (long long)(cur->start + cur->size);
        unsigned long long adjustment = ~0ULL;
        unsigned long long units = __udivdi3((alignment + position) + adjustment, alignment);
        unsigned long long aligned = multiply_int64(alignment, units);
        unsigned long long displacement = aligned - base;
        long long start = (int)displacement;
        end = (int)start + size;
        if (end <= elmalloc_region_size_alt) {
            if (cur->next == 0 || end < cur->next->start) {
                Node *next;

                node->start = start;
                node->size = size;
                next = cur->next;
                cur->next = node;
                node->next = next;
                return 1;
            }
        }
    }
    return 0;
}

void *elmalloc_alloc_block(int arg0,int arg1)
{
    void *iVar1;
    Entry_280210 *uVar2;
    int lVar3;

    uVar2 = (Entry_280210 *)elmalloc_find_free_segment();
    lVar3 = elmalloc_insert_segment((Node *)uVar2,arg0,arg1);
    if (lVar3 != 0) {
        iVar1 = ((char *)elmalloc_region_start) + uVar2->offset;
    }
    else {
        iVar1 = 0;
    }
    return iVar1;
}

void *elmalloc_alloc_aligned(int arg0, int arg1)
{
    return elmalloc_alloc_block(arg1, arg0);
}

void *elmalloc_alloc(int arg0)
{
    return elmalloc_alloc_aligned(2, arg0);
}

int elmalloc_free(char *addr) {
    extern void debug_printf(void *);
    int key;
    Node *prev;
    Node *cur;

    key = (int)addr - ((int)elmalloc_region_start);
    prev = elmalloc_segment_list;
    cur = prev;
    while (cur != 0) {
        if (cur->start == key) {
            prev->next = cur->next;
            cur->size = 0;
            return 1;
        }
        prev = cur;
        cur = cur->next;
    }
    debug_printf(&elmalloc_missing_free_text);
    return 0;
}

#pragma divbyzerocheck on
int elmalloc_get_largest_free(int alignmentShift)
{
    int largest = 0;
    Span *span = ((Span *)elmalloc_segment_list_alt);
    int alignment = 1 << alignmentShift;
    int offset = __umoddi3(elmalloc_region_start, alignment);

    for (; span; span = span->next) {
        int available;
        if (span->next)
            available = (span->next->start + (offset - alignment)) / alignment
                - (offset + span->start + span->size + alignment - 1) / alignment;
        else
            available = (((int)elmalloc_region_size) + (offset - alignment)) / alignment
                - (offset + span->start + span->size + alignment - 1) / alignment;
        if (largest < available)
            largest = available;
    }
    largest *= alignment;
    return largest;
}
#pragma divbyzerocheck reset
