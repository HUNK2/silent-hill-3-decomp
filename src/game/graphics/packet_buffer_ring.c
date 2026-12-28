/* graphics/packet_buffer_ring: 0x001d1dc0 to 0x001d1fb0. The grouping is likely. */

#include "basic.h"
#include "game/graphics/packet_buffer_ring.h"
#include "game/graphics/dma_server.h"

/* The input count fits the eight base slots. Pool field names are provisional. */
typedef struct { int index, count, stride; char *current; int offsets[8]; char *bases[8]; } Pool;
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: packet_ring_advance @ 0x001d1ea0 (52 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): 8a0e3fffa152dd586c645e5289d5e35cab949745b2b3ec1993d08783d5c8cdbb
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
typedef struct {
    s32 idx;
    s32 max;
    s32 pad8;
    s32 cur;
    s32 pad10[8];
    s32 arr[1];
} S20;
typedef struct { s32 x; } S_1d1f40;
typedef struct {
    u32 in;
    s32 maxsize;
    u32 pad08;
    u32 out;
    u32 queue[8];
    u32 size;
} S;


void packet_ring_init(Pool *pool, char **bases, int count, int stride)
{
    int i;
    pool->stride = stride;
    pool->count = count;
    for (i = 0; i < count; ++i) {
        pool->bases[i] = bases[i];
        pool->offsets[i] = 0;
    }
    pool->index = 0;
    pool->current = pool->bases[0];
}

#define true 1
#define false 0
s32 packet_ring_advance(S20 *a0) {
    a0->idx = (a0->idx + 1 < a0->max) ? (a0->idx + 1) : 0;
    a0->cur = a0->arr[a0->idx];
    return a0->cur;
}
#undef true
#undef false

int packet_ring_wait_transfer(int *arg0)
{
    int iVar1;

    iVar1 = arg0[*arg0 + 4];
    if (iVar1 != 0) {
        dma_server_wait(1, iVar1, 0);
    }
    return iVar1;
}

#define true 1
#define false 0
void packet_ring_set_transfer(s32 *a0, S_1d1f40 a1) {
    a0[a0[0] + 4] = a1.x;
}
#undef true
#undef false

#define true 1
#define false 0
void packet_queue_clear(S *q) {
    s32 i;
    for (i = 0; i < q->maxsize; i++) {
        q->queue[i] = 0;
    }
    q->in = 0;
    q->out = q->size;
}
#undef true
#undef false

/* Signature provisional. */ int packet_ring_get_count(int *p) { return p[1]; }
