/* movie/movie_video_input_buffer: 0x002b7a30 to 0x002b8800. The grouping is well supported. */

#include "game/movie/movie_video_input_buffer.h"
#include "game/main/semaphore_thread_wrappers.h"
#include "game/movie/movie_control.h"

typedef struct Entry Entry;
typedef struct ViBuf ViBuf;

/* Same role as viBufModifyPts in the Sony MPEG streaming sample. */
struct Entry {
    long long start;
    long long dts;
    int size;
    int count;
};
typedef struct {
    char *source;
    char *tags;
    int count;
    int field0c, field10, field14;
    unsigned char reserved18[0x2c];
    int field44;
    unsigned char reserved48[8];
    Entry *entries;
    int entryCount;
    int field58, field5c;
} State;
#define DMA_ADDRESS (*(volatile unsigned int *)0x1000b410)
#define DMA_COUNT (*(volatile unsigned int *)0x1000b420)
#define DMA_TAG (*(volatile unsigned int *)0x1000b430)
typedef struct {
    int base;
    int pad04;
    int blocks;
    int f0c;
    int f10;
    int f14;
    int size;
    char pad1c[0x24];
    int lock;
} Ring;
typedef struct { char first[0x14]; int pos; char work[0x28]; int sem,pad; long long total; } State_2b7e50;
/* --div-check from the guarded ring modulus operations. DMA fields and status semantics inferred. */
typedef struct { unsigned long long value, reserved; } Tag;
typedef struct {
    unsigned char (*blocks)[2048];
    Tag *tags;
    int capacity, read, used, bytes, fields[10], lock, ready;
} Stream;
/* IPU input ring restart. Physical bus addresses, channel states,
   timeout-free busy waits and saved registers inferred. Positive block
   count, valid saved pointers and bounded 2048-byte block arithmetic
   assumed. Remainder checks require --div-check. */
typedef struct {
    unsigned base, tags;
    int capacity, read, used, bytes, unknown;
    unsigned madr, tadr, qwc, chcr, outMadr, outQwc, outChcr, bp, ctrl;
    int lock,ready;
} Stream_2b81c0;
typedef struct { char first[0x14]; int pos; char work[0x28]; int sem; } State_2b8530;
struct ViBuf {
    char reserved00[0x4];
    void *tag;
    int n;
    char reserved0c[0x34];
    int lock;
    char pad44[12];
    Entry *entries;
    int n_ts;
    int count_ts;
    int wt_ts;
};
typedef struct {
    void *data;
    void *tag;
    int n;
    char pad0c[0x2c];
    unsigned int ipubp;
    int pad3c;
    int sema;
    char pad44[0xc];
    Entry *ts;
    int n_ts;
    int count_ts;
    int wt_ts;
} ViBuf_2b8800;

extern int DeleteSema(int);
extern int DIntr(void);
extern int EIntr(void);
extern int movie_input_reset(State *state);
extern int movie_input_trim_time_stamps(ViBuf *f, Entry *new_ts);
extern char movie_input_dma_add_inactive_text[];

int movie_input_address_to_block(unsigned *p,unsigned x) { unsigned end=(p[1]+(p[2]+1)*16)&0x0fffffff; if(x==end) return 0; return (x-p[0])>>11; }

/* Volatile device register widths are inferred from the observed accesses. */

void movie_input_set_from_ipu_chcr(int arg0)
{
    unsigned uVar1;

    DIntr();
    uVar1 = (*(volatile unsigned int *)0x1000f520);
    (*(volatile unsigned int *)0x1000f590) = uVar1 | 0x10000;
    (*(volatile unsigned int *)0x1000b000) = arg0;
    uVar1 = (*(volatile unsigned int *)0x1000f520);
    (*(volatile unsigned int *)0x1000f590) = uVar1 & 0xfffeffff;
    EIntr();
}

/* Volatile device register widths are inferred from the observed accesses. */

void movie_input_set_to_ipu_chcr(int arg0)
{
    unsigned uVar1;

    DIntr();
    uVar1 = (*(volatile unsigned int *)0x1000f520);
    (*(volatile unsigned int *)0x1000f590) = uVar1 | 0x10000;
    (*(volatile unsigned int *)0x1000b400) = arg0;
    uVar1 = (*(volatile unsigned int *)0x1000f520);
    (*(volatile unsigned int *)0x1000f590) = uVar1 & 0xfffeffff;
    EIntr();
}

void movie_input_set_dma_tag(unsigned long long *p,unsigned a,unsigned b,unsigned c) { *p=((unsigned long long)a<<32)|((unsigned long long)b<<28)|c; }

int movie_input_create(int *p, void *type, char *state, int channels, void *first, int second)
{
    p[0] = (int)type;
    p[1] = ((int)state & 0x0fffffff) | 0x20000000;
    p[2] = channels;
    p[6] = channels << 11;
    p[20] = (int)first;
    p[21] = second;
    p[16] = semaphore_create();
    movie_input_reset((State *)p);
    *(long long *)(p + 18) = 0;
    return 1;
}

int movie_input_reset(State *state)
{
    int i;
    unsigned int address;

    state->field0c = 0;
    state->field10 = 0;
    state->field14 = 0;
    state->field44 = 1;
    state->field58 = 0;
    state->field5c = 0;
    for (i = 0; i < state->entryCount; i++) {
        state->entries[i].start = -1;
        state->entries[i].dts = -1;
        state->entries[i].size = 0;
        state->entries[i].count = 0;
    }

    /* One reference tag per 2048 byte block, then a tag back to the start. */
    for (i = 0; i < state->count; i++) {
        address = (unsigned int)(state->source + i * 2048) & 0x0fffffff;

        movie_input_set_dma_tag((unsigned long long *)(state->tags + i * 16), address, 3, 128);
    }
    address = (unsigned int)state->tags & 0x0fffffff;
    movie_input_set_dma_tag((unsigned long long *)(state->tags + i * 16), address, 2, 0);

    DMA_COUNT = 0;
    DMA_ADDRESS = (unsigned int)state->source & 0x0fffffff;
    DMA_TAG = (unsigned int)state->tags & 0x0fffffff;
    movie_input_set_to_ipu_chcr(5);
    return 1;
}

#pragma divbyzerocheck on
void movie_input_get_space(Ring *s, int *o0, int *o1, int *o2, int *o3) {
    int rem;
    int avail;
    int f14;
    int f10;
    semaphore_lock(s->lock);
    f14 = s->f14;
    f10 = s->f10;
    {
        int off = (s->f0c + f10) * 2048;
        rem = (off + f14) % s->size;
    }
    avail = (s->blocks - 2 - f10) * 2048 - f14;
    if (!(s->size - rem < avail)) {
        *o0 = s->base + rem;
        *o1 = avail;
        *o2 = 0;
        *o3 = 0;
    } else {
        *o0 = s->base + rem;
        *o1 = s->size - rem;
        *o2 = s->base;
        *o3 = avail - (s->size - rem);
    }
    semaphore_unlock(s->lock);
}
#pragma divbyzerocheck reset

void movie_input_commit(State_2b7e50 *p,int bytes)
{
    semaphore_lock(p->sem);
    p->pos+=bytes;
    p->total+=bytes;
    semaphore_unlock(p->sem);
}

#pragma divbyzerocheck on
int movie_input_add_dma(Stream *s)
{
    int i;
    unsigned status;
    int changed = 0, count, next, consumed, prev, index;
    semaphore_lock(s->lock);
    if (!s->ready) {
        movie_report_error(movie_input_dma_add_inactive_text);
        return 0;
    }
    movie_input_set_to_ipu_chcr(5);
    status = *(volatile unsigned *)0x1000b400;
    index = movie_input_address_to_block((unsigned int *)s, *(volatile unsigned *)0x1000b410);
    consumed = (index + s->capacity - s->read) % s->capacity;
    s->read = (s->read + consumed) % s->capacity;
    s->used -= consumed;
    next = (s->read + s->used) % s->capacity;
    count = s->bytes / 2048;
    s->bytes %= 2048;
    if (count > 0) {
        prev = (s->capacity + (s->read + s->used - 1)) % s->capacity;
        movie_input_set_dma_tag((unsigned long long *)&s->tags[prev], (unsigned int)s->blocks[prev], 3, 128);
        changed = 1;
    }
    for (i = 0; i < count; ++i) {
        movie_input_set_dma_tag((unsigned long long *)&s->tags[next], (unsigned int)s->blocks[next], i == count - 1 ? 0 : 3, 128);
        next = (next + 1) % s->capacity;
    }
    s->used += count;
    if (s->used) {
        if (changed) status = (status & 0x0fffffff) | 0x30000000;
        movie_input_set_to_ipu_chcr(status | 256);
    }
    semaphore_unlock(s->lock);
    return 1;
}
#pragma divbyzerocheck reset

/* Volatile device register widths are inferred from the observed accesses. */

int movie_input_stop_dma(Stream_2b81c0 *stream)
{
    unsigned uVar1;
    int uVar2;

    semaphore_lock(stream->lock);
    stream->ready = 0;
    movie_input_set_to_ipu_chcr(5);
    uVar2 = (*(volatile unsigned int *)0x1000b410);
    stream->madr = uVar2;
    uVar2 = (*(volatile unsigned int *)0x1000b430);
    stream->tadr = uVar2;
    uVar2 = (*(volatile unsigned int *)0x1000b420);
    stream->qwc = uVar2;
    uVar2 = (*(volatile unsigned int *)0x1000b400);
    stream->chcr = uVar2;
    do {
        uVar1 = (*(volatile unsigned int *)0x10002010);
    } while ((uVar1 & 0xf0) != 0);
    movie_input_set_from_ipu_chcr(0);
    uVar2 = (*(volatile unsigned int *)0x1000b010);
    stream->outMadr = uVar2;
    uVar2 = (*(volatile unsigned int *)0x1000b020);
    stream->outQwc = uVar2;
    uVar2 = (*(volatile unsigned int *)0x1000b000);
    stream->outChcr = uVar2;
    uVar2 = (*(volatile unsigned int *)0x10002020);
    stream->bp = uVar2;
    uVar2 = (*(volatile unsigned int *)0x10002010);
    stream->ctrl = uVar2;
    semaphore_unlock(stream->lock);
    return 1;
}

#pragma divbyzerocheck on
int movie_input_restart_dma(Stream_2b81c0 *s)
{
    unsigned bit=s->bp&127;
    int buffered=((s->bp>>16)&3)+((s->bp>>8)&15);
    unsigned current=s->madr-buffered*16;
    unsigned qwc=s->qwc+buffered;
    unsigned control;
    int first;
    unsigned table;
    unsigned tags=s->tadr;
    control=s->chcr|256;
    semaphore_lock(s->lock);
    if(current<s->base){
        int tag,delta;
        qwc=(s->base-current)>>4;
        current+=s->capacity*2048;
        table=s->tags;
        tags=table&0xfffffff;
        tag=(s->madr==s->base||s->madr==s->base+s->capacity*2048)?0:3;
        table=s->chcr;
        control=(table&0xfffffff)|((unsigned)tag<<28)|256;
        delta=(s->capacity-s->read)%s->capacity;
        if(!(0<=delta && delta<s->used)){
            s->read=s->capacity-1;
            s->used++;
        }
    }else{
        int last;
        first=movie_input_address_to_block((unsigned int *)s,s->madr);
        last=movie_input_address_to_block((unsigned int *)s,current);
        if(first!=last){
            int tag,delta;
            table=s->tags+first*16;
            tags=table&0xfffffff;
            qwc=((s->base+first*2048)-current)>>4;
            tag=(s->base+(s->madr-s->base)%(s->capacity*2048)==
                s->base+((s->read+s->used)%s->capacity)*2048)?0:3;
            control=(s->chcr&0xfffffff)|((unsigned)tag<<28)|256;
            delta=(last+s->capacity-s->read)%s->capacity;
            if(!(0<=delta && delta<s->used)){
                s->read=last;
                s->used++;
            }
        }
    }
    if(s->outMadr && s->outQwc){
        *(volatile unsigned *)0x1000b010=s->outMadr;
        *(volatile unsigned *)0x1000b020=s->outQwc;
        movie_input_set_from_ipu_chcr(s->outChcr|256);
    }
    if(s->used){
        while(*(volatile int *)0x10002010<0) {}
        *(volatile unsigned *)0x10002000=bit;
        while(*(volatile int *)0x10002010<0) {}
    }
    *(volatile unsigned *)0x1000b410=current;
    *(volatile unsigned *)0x1000b430=tags;
    *(volatile unsigned *)0x1000b420=qwc;
    if(s->used) movie_input_set_to_ipu_chcr(control);
    *(volatile unsigned *)0x10002010=s->ctrl;
    s->ready=1;
    semaphore_unlock(s->lock);
    return 1;
}
#pragma divbyzerocheck reset

/* Volatile device register widths are inferred from the observed accesses. */

int movie_input_delete(int arg0)
{
    movie_input_set_to_ipu_chcr(5);
    (*(volatile unsigned int *)0x1000b420) = 0;
    (*(volatile unsigned int *)0x1000b410) = 0;
    (*(volatile unsigned int *)0x1000b430) = 0;
    DeleteSema(*(int *)(arg0 + 0x40));
    return 1;
}

void movie_input_pad_to_block(State_2b8530 *p)
{
    semaphore_lock(p->sem);
    p->pos=((p->pos+0x7ff)/0x800)*0x800;
    semaphore_unlock(p->sem);
}

#define min(a, b) (((a) < (b)) ? (a) : (b))
#pragma divbyzerocheck on
int movie_input_trim_time_stamps(ViBuf *f, Entry *new_ts)
{
    Entry *ts;
    int rd = (f->n_ts + (f->wt_ts - f->count_ts)) % f->n_ts;
    int size = f->n * 2048;
    int loop = 1;
    int len;

    if (f->count_ts > 0) {
        while (loop) {
            ts = f->entries + rd;
            if (ts->count == 0 || new_ts->count == 0) {
                break;
            }
            if ((ts->size + size - new_ts->size) % size < new_ts->count) {
                len = min(ts->count, new_ts->size + new_ts->count - ts->size);
                ts->size = (ts->size + len) % size;
                ts->count -= len;
                if (ts->count == 0) {
                    int count;
                    if (ts->start >= 0) {
                        ts->start = -1;
                        ts->dts = -1;
                        ts->size = 0;
                        ts->count = 0;
                    }
                    count = f->count_ts - 1;
                    f->count_ts = count < 0 ? 0 : count;
                }
            } else {
                loop = 0;
            }
            rd = (rd + 1) % f->n_ts;
        }
    }
    return 0;
}
#pragma divbyzerocheck reset
#undef min

#pragma divbyzerocheck on
int movie_input_put_time_stamp(ViBuf *r, Entry *e) {
    int ret = 0;
    semaphore_lock(r->lock);
    if (r->count_ts < r->n_ts) {
        movie_input_trim_time_stamps(r, e);
        if (e->start >= 0 || e->dts >= 0) {
            r->entries[r->wt_ts].start = e->start;
            r->entries[r->wt_ts].dts = e->dts;
            r->entries[r->wt_ts].size = e->size;
            r->entries[r->wt_ts].count = e->count;
            r->count_ts++;
            r->wt_ts = (r->wt_ts + 1) % r->n_ts;
        }
        ret = 1;
    }
    semaphore_unlock(r->lock);
    return ret;
}
#pragma divbyzerocheck reset

#pragma divbyzerocheck on
static inline int min_int(int a, int b)
{
    return a < b ? a : b;
}
/* Finds the time stamp covering the current IPU read position, copies it to ts
   and retires it. */
int movie_input_get_time_stamp(ViBuf_2b8800 *f, Entry *ts)
{
    /* The declaration order only selects saved registers. */
    int count;
    unsigned int d4madr;
    int datasize;
    int i;
    int isEnd;
    unsigned int bp;
    unsigned int stop;
    int bit;
    int wt;
    int addr;

    d4madr = *(volatile unsigned int *)0x1000b410;
    isEnd = 0;
    bp = *(volatile unsigned int *)0x10002020;
    bit = f->ipubp & 0x7f;
    datasize = f->n * 2048;

    semaphore_lock(f->sema);
    ts->start = -1;
    ts->dts = -1;
    addr = d4madr - ((((bp >> 16) & 3) + ((bp >> 8) & 0xf)) << 4);
    stop = (datasize + (addr + (bit >> 3)) - (unsigned int)f->data) % (unsigned int)datasize;
    count = f->count_ts;
    wt = f->wt_ts;
    for (i = 0; i < count && !isEnd; i++) {
        int cur = (wt - count + f->n_ts + i) % f->n_ts;
        if ((int)(stop + datasize - f->ts[cur].size) % datasize < f->ts[cur].count) {
            ts->start = f->ts[cur].start;
            ts->dts = f->ts[cur].dts;
            f->ts[cur].start = -1;
            f->ts[cur].dts = -1;
            isEnd = 1;
            f->count_ts -= min_int(f->count_ts, 1);
        }
    }
    semaphore_unlock(f->sema);
    return 1;
}
#pragma divbyzerocheck reset
