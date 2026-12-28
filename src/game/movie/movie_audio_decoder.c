/* movie/movie_audio_decoder: 0x002b3c50 to 0x002b44a0. The grouping is likely. */

#include "basic.h"
#include "game/movie/movie_audio_decoder.h"
#include "game/sound/sd_sound_control.h"

typedef struct Ring Ring;

/* Buffer roles and size argument are provisional. */
typedef struct { int prefix[17]; void *iop_buffer; int middle[4]; void *iop_silence_buffer; } State;
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: movie_audio_create @ 0x002b3cb0 (52 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): 187df707942f998d75e73949b1e43b738c0e8591c57048af32f661275a86995c
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
/* Transfer state and field meanings are provisional. */
typedef struct {
    int state;
    char pad04[0x40];
    int iop_buffer;
    char pad48[8];
    int length;
    int sent_size;
    int iop_silence_buffer;
} Transfer;
/* Transfer state and field meanings are provisional. */
typedef struct {
    int state;
    char pad04[0x40];
    int iop_buffer;
    int iop_buffer_size;
    int iop_write_position;
    int length;
} Transfer_2b3e00;
typedef struct {
    int state;
    char stream_header[40];
    int header_size;
    char *buffer;
    int write_position, buffered_size, buffer_size;
} Buffer;
typedef struct {
    int state;
    char stream_header[0x28];
    unsigned int header_size;
    int buffer;
    int write_position;
    int buffered_size;
    int buffer_size;
    int received_size;
} Obj;
struct Ring {
    int state;
    char pad04[44];
    int buffer;
    int write_position;
    int buffered_size;
    int buffer_size;
    int received_size;
    int iop_buffer;
    int iop_buffer_size;
    int iop_write_position;
    int pad50;
    int sent_size;
};
typedef struct {
    int a;
    int b;
    int c;
    int d;
} Msg;

extern void FlushCache(int);
extern int sceSifDmaStat(int);
extern int sceSifSetDma(Msg *, int);
extern int sceSdRemote(int, ...);
extern void *memset(void *, int, unsigned);
extern void movie_audio_pause(Transfer *transfer);
extern void movie_audio_resume(Transfer_2b3e00 *transfer);
extern void movie_audio_get_iop_space(int *out0, int *out1, int *out2, int *out3, Ring *r, int cur);
extern unsigned char movie_audio_silence_buffer[];

int movie_audio_alloc_iop(State *state, unsigned size)
{
    state->iop_buffer = sound_malloc_iop(size);
    state->iop_silence_buffer = sound_malloc_iop(0x4000);
    memset(movie_audio_silence_buffer, 0, 0x4000);
    return movie_audio_send_to_iop((int)state->iop_silence_buffer, (int)movie_audio_silence_buffer, 0x4000);
}

#define true 1
#define false 0
int movie_audio_create(int *a0, char *a1, int a2, int a3) {
    a0[0] = 0;
    a0[0x2c / 4] = 0;
    a0[0x30 / 4] = (int)a1;
    a0[0x34 / 4] = 0;
    a0[0x38 / 4] = 0;
    a0[0x3c / 4] = a2;
    a0[0x40 / 4] = 0;
    a0[0x54 / 4] = 0;
    a0[0x48 / 4] = a3;
    a0[0x4c / 4] = 0;
    a0[0x50 / 4] = 0;
    return 1;
}
#undef true
#undef false

/* Signature provisional. */ int movie_audio_delete(void *unused1) { return 0x1; }

void movie_audio_pause(Transfer *transfer)
{
    int retries;
    int result;

    transfer->state = 3;
    movie_audio_set_volume(0, 0);
    retries = 0x40;
    if ((result = sceSdRemote(1, 0x80e0, 0, 2, 0, 0)) < 0) {
        do {
            if (--retries < 0)
                break;
        } while ((result = sceSdRemote(1, 0x80e0, 0, 2, 0, 0)) < 0);
    }
    transfer->length = (result & 0xffffff) - transfer->iop_buffer;
    retries = 0x40;
    goto transfer_request;
retry_transfer:
    if (--retries < 0)
        goto done;
transfer_request:
    if (sceSdRemote(1, 0x80d0, 0, 0, transfer->iop_silence_buffer, 0x4000, 0x4000) < 0)
        goto retry_transfer;
done:
    sceSdRemote(1, 0x80f0, 0, 1);
}

void movie_audio_resume(Transfer_2b3e00 *transfer)
{
    int result;
    movie_audio_set_volume(0x7fff, 0x7fff);
    do {
        int offset = transfer->iop_buffer_size;
        int origin = transfer->iop_buffer;
        int aligned = (offset / 1024) * 1024;
        result = sceSdRemote(1, 0x80e0, 0, 0x13, origin, aligned, origin + transfer->length);
    } while (result < 0);
    transfer->state = 2;
}

void movie_audio_start(Transfer_2b3e00 *transfer) { movie_audio_resume(transfer); }

void movie_audio_reset(unsigned char * object0)
{
    movie_audio_pause((Transfer *)object0);
    *(int *)(object0) = 0;
    *(int *)(object0 + 0x2c) = 0;
    *(int *)(object0 + 0x34) = 0;
    *(int *)(object0 + 0x38) = 0;
    *(int *)(object0 + 0x40) = 0;
    *(int *)(object0 + 0x54) = 0;
    *(int *)(object0 + 0x4c) = 0;
    *(int *)(object0 + 0x50) = 0;
}

/* Reports one or two spans according to how the original buffer wraps. */
void movie_audio_get_free_space(Buffer *state, char **first, int *firstLength, char **second, int *secondLength)
{
    if (!state->state) {
        unsigned address = state->header_size;
        address += (unsigned)state;
        *first = (char *)(address + sizeof(int));
        *firstLength = 40 - state->header_size;
        *second = state->buffer;
        *secondLength = state->buffer_size;
    } else {
        const volatile Buffer *snapshot = state;
        int writeOffset, available, end, readOffset;
        end = snapshot->buffer_size;
        writeOffset = snapshot->buffered_size;
        readOffset = snapshot->write_position;
        available = end - writeOffset;
        if (end - readOffset >= available) {
            *first = state->buffer + readOffset;
            *firstLength = available;
            *second = 0;
            *secondLength = 0;
        } else {
            *first = state->buffer + readOffset;
            *firstLength = state->buffer_size - state->write_position;
            *second = state->buffer;
            *secondLength = available - (state->buffer_size - state->write_position);
        }
    }
}

#pragma divbyzerocheck on
void movie_audio_commit_data(Obj *s, unsigned int len) {
    if (s->state == 0) {
        unsigned int n = 0x28 - s->header_size;
        n = (n < len) ? n : len;
        s->header_size += n;
        if (s->header_size >= 0x28) {
            s->state = 1;
        }
        len -= n;
    }
    s->write_position = (s->write_position + (int)len) % s->buffer_size;
    s->buffered_size += (int)len;
    s->received_size += (int)len;
}
#pragma divbyzerocheck reset

#define true 1
#define false 0
int movie_audio_is_preloaded(s32 *a0) {
    return a0[0x54 / 4] >= a0[0x48 / 4];
}
#undef true
#undef false

#pragma divbyzerocheck on
int movie_audio_update_transfer(Ring *transfer)
{
    int src0, src1, len0, len1;
    int copied = 0;
    int dest0, dest1, aligned, first, second, cap, available, position;

    switch (transfer->state) {
    case 0:
        return 0;
    case 1:
        src0 = transfer->iop_buffer + (transfer->sent_size % transfer->iop_buffer_size);
        len0 = transfer->iop_buffer_size - transfer->sent_size;
        src1 = 0;
        len1 = 0;
        break;
    case 2: {
        unsigned int address = sceSdRemote(1, 0x8100, 0) & 0xffffffU;
        movie_audio_get_iop_space(&src0, &len0, &src1, &len1, transfer, address - (unsigned int)transfer->iop_buffer);
        break;
    }
    case 3:
        return 0;
    }

    /* The native routine expects a recognized mode when preparing the spans. */
    position = transfer->write_position;
    available = transfer->buffered_size;
    cap = transfer->buffer_size;
    position -= available;
    dest0 = (cap + position) % cap;
    dest1 = transfer->buffer;
    dest0 = dest1 + dest0;
    aligned = (available / 1024) * 1024;
    first = dest1 + cap - dest0;
    if (aligned < first)
        first = aligned;
    second = aligned - first;
    if (len0 + len1 >= 1024 && first + second >= 1024)
        copied = movie_audio_copy_to_iop((char *)src0, len0, (char *)src1, len1, (char *)dest0, first, (char *)dest1, second);
    transfer->buffered_size -= copied;
    transfer->sent_size += copied;
    transfer->iop_write_position = (transfer->iop_write_position + copied) % transfer->iop_buffer_size;
    return copied;
}
#pragma divbyzerocheck reset

#pragma divbyzerocheck on
void movie_audio_get_iop_space(int *out0, int *out1, int *out2, int *out3, Ring *r, int cur) {
    int rem = (cur + r->iop_buffer_size - r->iop_write_position - 0x400) % r->iop_buffer_size;
    int aligned = (rem / 0x400) * 0x400;
    if (!(r->iop_buffer_size - r->iop_write_position < aligned)) {
        *out0 = r->iop_buffer + r->iop_write_position;
        *out1 = aligned;
        *out2 = 0;
        *out3 = 0;
    } else {
        *out0 = r->iop_buffer + r->iop_write_position;
        *out1 = r->iop_buffer_size - r->iop_write_position;
        *out2 = r->iop_buffer;
        *out3 = aligned - (r->iop_buffer_size - r->iop_write_position);
    }
}
#pragma divbyzerocheck reset

int movie_audio_copy_to_iop(char *a0, int a1, char *a2, int a3, char *t0, int t1, char *t2, int t3) {
    int diff;
    int s7;
    if (a1 + a3 < t1 + t3) {
        diff = (t1 + t3) - (a1 + a3);
        if (diff >= t3) {
            t1 -= diff - t3;
            t3 = 0;
        } else {
            t3 -= diff;
        }
    }
    s7 = a1 - t1;
    if (t1 >= a1) {
        movie_audio_send_to_iop((int)a0, (int)t0, a1);
        movie_audio_send_to_iop((int)a2, (int)(t0 + a1), t1 - a1);
        movie_audio_send_to_iop((int)((a2 + t1) - a1), (int)t2, t3);
    } else if (t3 >= s7) {
        movie_audio_send_to_iop((int)a0, (int)t0, t1);
        movie_audio_send_to_iop((int)(a0 + t1), (int)t2, s7);
        movie_audio_send_to_iop((int)a2, (int)((t2 + a1) - t1), t3 - s7);
    } else {
        movie_audio_send_to_iop((int)a0, (int)t0, t1);
        movie_audio_send_to_iop((int)(a0 + t1), (int)t2, t3);
    }
    return t1 + t3;
}

int movie_audio_send_to_iop(int a0, int a1, int a2) {
    Msg m;
    int r;

    if (a2 <= 0) {
        return 0;
    }
    m.b = a0;
    m.a = a1;
    m.c = a2;
    m.d = 0;
    FlushCache(0);
    while ((r = sceSifSetDma(&m, 1)) == 0) {
    }
    while (sceSifDmaStat(r) >= 0) {
    }
    return a2;
}

void movie_audio_set_volume(int arg0,int arg1)
{
    sceSdRemote(1,0x8010,0xf80,arg0);
    sceSdRemote(1,0x8010,0x1080,arg1);
}
