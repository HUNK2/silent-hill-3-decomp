/* movie/movie_read_buffer: 0x002b7770 to 0x002b78d0. The grouping is likely. */

#include "basic.h"
#include "game/movie/movie_read_buffer.h"

/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: movie_read_buffer_init @ 0x002b7770 (44 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Serpentine-27B v2.1 (Solo Best-of-6)
 * SHA256(.text): 85ecc000ef277de5ec906ab639974b36423e3126f5aaf57b5e6c5488f5c7d382
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
typedef struct {
    u8 buf[0x50000];
    u32 off;
    u32 a;
    u32 b;
} S;
typedef struct { char data[0x50000]; int write, queued, capacity; } Buffer;
typedef struct {
    u8 pad[0x50004];
    s32 val;
} S23;

#define true 1
#define false 0
void movie_read_buffer_init(u8 * ram)
{
 (*(u32 *)( (ram)+0x50004 )) = 0;
 (*(u32 *)( (ram)+0x50000 )) = 0;
 (*(u32 *)( (ram)+0x50008 )) = 0x50000;
}
#undef true
#undef false

/* Signature provisional. */ void movie_read_buffer_delete(u8 *unused1) {  }

#define true 1
#define false 0
u32 movie_read_buffer_get_space(S *a0, u8 **a1) {
    u32 diff = a0->b - a0->a;
    if (diff != 0) {
        *a1 = a0->buf + a0->off;
    }
    return diff;
}
#undef true
#undef false

#pragma divbyzerocheck on
int movie_read_buffer_commit(Buffer *p,int count)
{
    int capacity=p->capacity;
    int max=capacity-p->queued;
    count=count<max?count:max;
    p->write=(p->write+count)%capacity;
    p->queued+=count;
    return count;
}
#pragma divbyzerocheck reset

#pragma divbyzerocheck on
int movie_read_buffer_get_data(Buffer *p,char **out)
{
    int write=p->write;
    int queue=p->queued;
    if(queue){
        int delta=write-queue;
        int capacity=p->capacity;
        *out=p->data+(capacity+delta)%capacity;
    }
    return p->queued;
}
#pragma divbyzerocheck reset

#define true 1
#define false 0
s32 movie_read_buffer_consume(S23 *a0, s32 a1) {
    s32 v = a0->val;
    a1 = (a1 < v) ? a1 : v;
    a0->val -= a1;
    return a1;
}
#undef true
#undef false
