/* movie/movie_video_decoder: 0x002b89d0 to 0x002b9270. The grouping is well supported. */

#include "game/movie/movie_video_decoder.h"
#include "game/movie/movie_control.h"
#include "game/movie/movie_lock.h"
#include "game/movie/movie_picture_packets.h"
#include "game/movie/movie_video_input_buffer.h"

/* MPEG state and callback types are inferred from the registration calls. */
typedef struct { int input_ring[24]; int state; int reserved[3]; unsigned char picture_chain_table[24]; } Video;
typedef int (*Callback)(void *, void *, void *);
typedef struct { char pad[0x60]; int field; } S;
typedef struct { long long start,end; int offset,tag; } Request;
/* Write the MPEG sequence end code into the two available buffer spans.
   The address mask selects the uncached EE alias. */
typedef struct { unsigned char bytes[4]; } StartCode;
/* --O0 from spills and unscheduled calls. Packet and buffer types provisional. */
typedef struct { int shape[3]; int extra[5]; unsigned long long picture_flags; } Packet;
typedef struct { int sends_pending; void *picture_packet; int words[14]; } Item;
typedef struct { char (*pixel_buffers)[0x60000]; Item *record_table; } Buffers;
typedef struct { long long start,end; int pos,len; } Timing;
typedef struct { long long before; Timing timing; } Output;

extern void *memcpy(void *, const void *, unsigned);
extern int sceMpegAddStrCallback(void *, int, int, Callback, void *);
extern int sceMpegCreate(void *, void *, int);
extern int mpeg_delete(int);
extern int sceMpegGetPictureRAW8(Packet *, void *, int);
extern int sceMpegIsEnd(Packet *);
extern void sceMpegReset(Packet *);
extern int sceMpegAddCallback(void *, int, Callback, void *);
extern int movie_input_create(Video *, void *, void *, int, void *, int);
extern int movie_input_reset(void *);
extern void movie_input_get_space(void *, int *, int *, int *, int *);
extern void movie_input_commit(void *, int);
extern int movie_input_add_dma(void *);
extern int movie_input_stop_dma(void *);
extern int movie_input_restart_dma(void *);
extern void movie_input_pad_to_block(Video *);
extern int movie_input_put_time_stamp(void *, Request *);
extern int movie_input_get_time_stamp(void *,Timing *);
extern int movie_video_set_state(S *p,int value);
extern int movie_video_on_time_stamp(void *mpeg,Output *result,void *context);
extern void movie_queue_reset(void *);
extern void movie_queue_commit_frame(Buffers *);
extern void *movie_queue_get_write_slot(Buffers *);
extern const StartCode movie_video_sequence_end_code;
extern char movie_video_decode_error_text[];
extern int movie_picture_program_row;
extern int movie_queue_frame_count;

#pragma optimization_level 0
int movie_video_create(Video *video, void *work, int size, void *type, void *data,
                 int channels, void *first, int second)
{
    extern unsigned char movie_mpeg_decoder[];
    extern int movie_video_on_time_stamp(void *, void *, void *);
    sceMpegCreate(movie_mpeg_decoder, work, size);
    sceMpegAddCallback(movie_mpeg_decoder, 0, movie_video_accept_callback, 0);
    sceMpegAddCallback(movie_mpeg_decoder, 1, movie_video_on_no_data, 0);
    sceMpegAddCallback(movie_mpeg_decoder, 2, movie_video_on_stop_dma, 0);
    sceMpegAddCallback(movie_mpeg_decoder, 3, movie_video_on_restart_dma, 0);
    sceMpegAddCallback(movie_mpeg_decoder, 5, movie_video_on_time_stamp, 0);
    video->state = 0;
    movie_input_create(video, type, data, channels, first, second);
    movie_picture_init_chain_table(video->picture_chain_table);
    return 1;
}
#pragma optimization_level reset

#pragma optimization_level 0
int movie_video_add_stream_callback(Video *video, volatile int channel, int type, Callback handler, void *context)
{
    extern unsigned char movie_mpeg_decoder[];
    sceMpegAddStrCallback(movie_mpeg_decoder, channel, type, handler, context);
    return 1;
}
#pragma optimization_level reset

#pragma optimization_level 0
void movie_video_get_input_space(void *a, int *b, int *c, int *d, int *e)
{
    movie_input_get_space(a,b,c,d,e);
}
#pragma optimization_level reset

#pragma optimization_level 0
 void movie_video_commit_input(char *a, int b) { movie_input_commit((void *)a, b); }
#pragma optimization_level reset

#pragma optimization_level 0
 int movie_video_delete(char *x) {
    extern unsigned char movie_mpeg_decoder[]; movie_input_delete((int)x); mpeg_delete((int)movie_mpeg_decoder); return 1; }
#pragma optimization_level reset

#pragma optimization_level 0
void movie_video_abort(int *p) { p[24]=1; }
#pragma optimization_level reset

#pragma optimization_level 0
int movie_video_get_state(int *p) { return p[24]; }
#pragma optimization_level reset

#pragma optimization_level 0
int movie_video_set_state(S *p,int value) { int old=p->field; p->field=value; return old; }
#pragma optimization_level reset

#pragma optimization_level 0
int movie_video_put_time_stamp(int *from, long long start, long long end, char *base, int tag)
{
    extern char movie_video_decoder[];
    Request request;
    request.start=start;
    request.end=end;
    request.offset=(int)base-*from;
    request.tag=tag;
    return movie_input_put_time_stamp(movie_video_decoder, &request);
}
#pragma optimization_level reset

#pragma optimization_level 0
int movie_video_flush(Video *video)
{
    extern Video movie_video_decoder;
    unsigned char *a, *b;
    int bytes;
    unsigned char *first, *second;
    unsigned addressA, aliasA, addressB, aliasB;
    unsigned char *spanA, *spanB;
    StartCode end = movie_video_sequence_end_code;
    int sizeA, sizeB;
    movie_video_get_input_space(video, (int *)&spanA, &sizeA, (int *)&spanB, &sizeB);
    if (sizeA + sizeB < 4) return 0;
    first = spanA;
    addressA = ((unsigned)first & 0x0fffffff) | 0x20000000;
    aliasA = addressA;
    a = (unsigned char *)aliasA;
    second = spanB;
    addressB = ((unsigned)second & 0x0fffffff) | 0x20000000;
    aliasB = addressB;
    b = (unsigned char *)aliasB;
    bytes = movie_video_copy_split(a, sizeA, b, sizeB, end.bytes, 4, 0, 0);
    movie_video_commit_input((void *)((int)&movie_video_decoder), bytes);
    movie_input_pad_to_block(video);
    if (!video->state) video->state = 2;
    return 1;
}
#pragma optimization_level reset

#pragma optimization_level 0
void movie_video_decode_thread(volatile int state)
{
    extern int movie_frame_queue;
    movie_input_reset((void *)state);
    movie_queue_reset(&movie_frame_queue);
    (void)(movie_video_decode_pictures(state)<0);
    while(movie_queue_frame_count) {
        if(movie_video_get_state((int *)state)==1) break;
    }
    movie_video_set_state((S *)state,3);
}
#pragma optimization_level reset

#pragma optimization_level 0
int movie_video_decode_pictures(int handle)
{
    extern Packet movie_mpeg_decoder;
    extern Buffers movie_frame_queue;
    Packet *packet;
    void *source;
    int mode;
    int status, result;
    void *data;
    int i;
    result = 1;
    packet = &movie_mpeg_decoder;
    while (!sceMpegIsEnd(&movie_mpeg_decoder)) {
        if (movie_video_get_state((int *)handle) == 1) {
            result = -1;
            break;
        }
        while ((data = movie_queue_get_write_slot(&movie_frame_queue)) == 0)
            movie_yield_thread();
        source = data;
        if (movie_input_add_dma((void *)handle) != 1) {
            result = -1;
            break;
        }
        movie_lock();
        status = sceMpegGetPictureRAW8(&movie_mpeg_decoder, source, 1024);
        movie_unlock();
        if (status < 0) {
            result = -1;
            break;
        }
        mode = (movie_mpeg_decoder.picture_flags >> 3) & 3;
        mode == 3 ? (void)(movie_picture_program_row = (movie_mpeg_decoder.picture_flags & 0x180) ? 2 : 0) : (void)0;
        if (status < 0) movie_report_error(movie_video_decode_error_text);
        if (!movie_mpeg_decoder.shape[2]) {
            for (i = 0; i < 5; ++i) {
                movie_picture_build_packet(movie_frame_queue.record_table[i].picture_packet, 0, movie_frame_queue.pixel_buffers[i], movie_mpeg_decoder.shape[0], movie_mpeg_decoder.shape[1]);
            }
        }
        movie_queue_commit_frame(&movie_frame_queue);
        movie_yield_thread();
    }
    sceMpegReset(packet);
    return result;
}
#pragma optimization_level reset

#pragma optimization_level 0
int movie_video_accept_callback(void *mpeg, void *event, void *arg) { return 1; }
#pragma optimization_level reset

#pragma optimization_level 0
int movie_video_on_no_data(void *mpeg, void *event, void *argument)
{
    extern unsigned char movie_video_decoder[];
    movie_unlock();
    movie_yield_thread();
    movie_lock();
    movie_input_add_dma(movie_video_decoder);
    return 1;
}
#pragma optimization_level reset

#pragma optimization_level 0
int movie_video_on_stop_dma(void *mpeg, void *event, void *arg) {
    extern unsigned char movie_video_decoder[]; movie_input_stop_dma(movie_video_decoder); return 1; }
#pragma optimization_level reset

#pragma optimization_level 0
int movie_video_on_restart_dma(void *mpeg, void *event, void *arg) {
    extern unsigned char movie_video_decoder[]; movie_input_restart_dma(movie_video_decoder); return 1; }
#pragma optimization_level reset

#pragma optimization_level 0
/* The surrounding MPEG callback interface suggests two unused pointer arguments. */
int movie_video_on_time_stamp(void *mpeg,Output *result,void *context)
{
    extern char movie_video_decoder[];
    Timing timing;
    movie_input_get_time_stamp(movie_video_decoder,&timing);
    result->timing.start=timing.start;
    result->timing.end=timing.end;
    return 1;
}
#pragma optimization_level reset

#pragma optimization_level 0
int movie_video_copy_split(unsigned char *a, int sizeA, unsigned char *b, int sizeB,
                 const unsigned char *src, int len, const unsigned char *tail, int extra)
{
    if (sizeA + sizeB < len + extra) return 0;
    if (len >= sizeA) {
        memcpy(a, src, sizeA);
        memcpy(b, (const void *)((unsigned)src + sizeA), len - sizeA);
        memcpy((void *)((unsigned)b + len - sizeA), tail, extra);
    } else if (extra >= sizeA - len) {
        memcpy(a, src, len);
        memcpy((void *)((unsigned)a + len), tail, sizeA - len);
        memcpy(b, (const void *)((unsigned)tail + sizeA - len), extra - (sizeA - len));
    } else {
        memcpy(a, src, len);
        memcpy((void *)((unsigned)a + len), tail, extra);
    }
    return len + extra;
}
#pragma optimization_level reset
