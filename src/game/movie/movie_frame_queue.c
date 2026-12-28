/* movie/movie_frame_queue: 0x002b9420 to 0x002b9680. The grouping is likely. */

#include "basic.h"
#include "game/movie/movie_frame_queue.h"

typedef struct { int used; char reserved[60]; } Entry;
typedef struct {
    int pixel_buffers;
    Entry *record_table, *current_records;
    int write_index, queue_frame_count, capacity;
} Table;
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: movie_queue_is_full @ 0x002b9520 (20 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): 851bfdf9c108c5402079c746c13b4db018984f0936e3918a5b95a888aca00c24
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
typedef struct { char storage[0x60000]; } Block;
typedef struct { Block *pixel_buffers; int work[2], write_index; } Queue;
typedef struct { int work[2]; char *current_records; int write_index,queue_frame_count,capacity; } Queue_2b9610;

extern void DIntr(void);
extern void EIntr(void);
extern s32 movie_queue_is_full(s32 *a0);

void movie_queue_init(Table *table, char *field, int arg2, Entry *entries, int arg4, int arg5, int count)
{
    int i;
    table->pixel_buffers = (int)field;
    table->record_table = entries;
    table->current_records = entries;
    table->capacity = count;
    table->queue_frame_count = 0;
    table->write_index = 0;
    for (i = 0; i < count; ++i) table->record_table[i].used = 0;
}

/* Signature provisional. */ void movie_queue_delete(void *unused1) {  }

/* Field types and callback signatures are inferred from register use. */

void movie_queue_reset(unsigned char * object0)
{
    *(int *)(object0 + 16) = 0;
    *(int *)(object0 + 12) = 0;
}

#define true 1
#define false 0
s32 movie_queue_is_full(s32 *a0) {
    return a0[4] == a0[5];
}
#undef true
#undef false

#pragma divbyzerocheck on
void movie_queue_commit_frame(char *p){DIntr();*(int *)(*(char **)(p+8)+*(int *)(p+12)*64)=2;++*(int *)(p+16);*(int *)(p+12)=(*(int *)(p+12)+1)%*(int *)(p+20);EIntr();}
#pragma divbyzerocheck reset

Block *movie_queue_get_write_slot(Queue *p)
{
    if(movie_queue_is_full((int *)p)) return 0;
    return p->pixel_buffers+p->write_index;
}

#define true 1
#define false 0
int movie_queue_is_empty(s32 *a0) {
    return a0[4] == 0;
}
#undef true
#undef false

#pragma divbyzerocheck on
char *movie_queue_get_read_slot(Queue_2b9610 *p)
{
    int item;
    if(movie_queue_is_empty((s32 *)p)) return 0;
    item=(p->capacity+(p->write_index-p->queue_frame_count))%p->capacity;
    return p->current_records+item*0x40;
}
#pragma divbyzerocheck reset

#define true 1
#define false 0
void movie_queue_release_frame(volatile s32 *a0) {
    if (a0[4] > 0) {
        a0[4]--;
    }
}
#undef true
#undef false
