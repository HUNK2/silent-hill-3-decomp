/* memory/asc_heap: 0x001c1990 to 0x001c1b90. The grouping is likely. */

#include "game/memory/asc_heap.h"

typedef struct { int f0, f4; } Heap1c1a;

extern void debug_printf(const char *, int);
extern void memset(unsigned int, int, unsigned int);
extern Heap1c1a *heap_create(void *, unsigned);
extern void *heap_alloc(Heap1c1a *, unsigned int);
extern void heap_free(void *);
extern const char asc_heap_rest_format_text[];
extern unsigned char asc_heap_memory[];
extern Heap1c1a *asc_heap_handle;

/* Unsupported selectors or a rejected value trap in place. */
/* Return type provisional. Successful verification leaves the echoed value in v0. */
int asc_heap_create(void *storage, unsigned capacity)
{
    int value = (int)storage;
    unsigned int echoed;
    switch (value & 0x3f) {
    case 0x10:
        value += 0x10;
        break;
    case 0x20:
        break;
    case 0x30:
        value += 0x30;
        break;
    case 0:
        value += 0x20;
        break;
    default:
        for (;;) {
        }
    }
    asc_heap_handle = heap_create((void *)value, capacity);
    echoed = ((int)asc_heap_handle);
    if ((unsigned int)value != echoed) {
        for (;;) {
        }
    }
    return (int)echoed;
}

unsigned int asc_heap_alloc(unsigned int s0) {
    unsigned int s1;
    s0 += 0xf;
    s0 &= ~0xf;
    switch (s0 & 0x3f) {
    case 0: s0 += 0x30; break;
    case 0x10: s0 += 0x20; break;
    case 0x20: s0 += 0x10; break;
    case 0x30: break;
    default:
        while (1) {}
    }
    s1 = (unsigned int)heap_alloc(asc_heap_handle, s0);
    if (s1 & 0x3f) {
        while (1) {}
    }
    debug_printf(asc_heap_rest_format_text, asc_heap_handle->f4 / 1024);
    memset(s1, 0, s0);
    return s1;
}

void asc_heap_free(void *data) { heap_free(data); }

void asc_heap_init(void)
{
    asc_heap_create(asc_heap_memory, 0x2e040);
}
