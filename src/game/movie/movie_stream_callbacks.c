/* movie/movie_stream_callbacks: 0x002b7410 to 0x002b7630. The grouping is well supported. */

#include "game/movie/movie_stream_callbacks.h"
#include "game/movie/movie_control.h"

/* Shaped like the SDK movie sample's video stream callback. Names are inferred. */
typedef struct {
    int type;
    int reserved;
    unsigned char *data;
    unsigned int length;
    long long pts;
    long long dts;
} StreamPacket;
typedef struct {
    unsigned char data[0x50000];
    int put;
    int count;
    int size;
} ReadBuffer;
typedef struct {
    unsigned char pad0[8];
    char *position;
    int length;
} Record;
typedef struct {
    unsigned char pad0[0x50008];
    int capacity;
} Ring;

extern void memcpy(void *, const void *, int);
extern void movie_audio_get_free_space(int *, int *, int *, int *, int *);
extern void movie_audio_commit_data(int *, int);
extern int movie_audio_update_transfer(void *);
extern void movie_video_get_input_space(int *, unsigned char **, int *, unsigned char **, int *);
extern void movie_video_commit_input(int *, int);
extern int movie_video_put_time_stamp(int *, long long, long long, unsigned char *, int);
extern char movie_stream_pts_overflow_text[];
extern int movie_video_decoder;

void movie_stream_update_audio(void)
{
    extern unsigned char movie_audio_decoder[];
    movie_audio_update_transfer(movie_audio_decoder);
}

/* Address of the same memory in the uncached segment. */
static inline unsigned char *uncached(unsigned char *address)
{
    return (unsigned char *)(((unsigned int)address & 0xfffffff) | 0x20000000);
}
int movie_stream_on_video(void *unused, StreamPacket *packet, void *data)
{
    ReadBuffer *buffer = data;
    int written;
    unsigned char *output0;
    unsigned char *output1;
    unsigned char *copy0;
    unsigned char *copy1;
    int space0;
    int space1;
    unsigned char *input0 = packet->data;
    unsigned char *input1 = buffer->data;
    int length0 = packet->length < buffer->data + buffer->size - packet->data
                      ? packet->length : buffer->data + buffer->size - packet->data;
    int length1 = packet->length - length0;

    movie_video_get_input_space(&movie_video_decoder, &output0, &space0, &output1, &space1);
    copy0 = uncached(output0);
    copy1 = uncached(output1);
    written = movie_stream_copy_split((char *)copy0, space0,
                           (char *)copy1, space1,
                           (const char *)input0, length0, (const char *)input1, length1);
    if (written > 0) {
        if (!movie_video_put_time_stamp(&movie_video_decoder, packet->pts, packet->dts, output0, written))
            movie_report_error(movie_stream_pts_overflow_text);
    }
    movie_video_commit_input(&movie_video_decoder, written);
    return written > 0 ? 1 : 0;
}

int movie_stream_on_audio(void *unused, Record *record, Ring *ring)
{
    extern int movie_audio_decoder;
    int a, c, b, d;
    int result;
    char *position = record->position + 4;
    int capacity = ring->capacity;
    char *end = (char *)ring + capacity;
    int length;
    int first;

    if (position >= end)
        position -= capacity;
    length = record->length - 4;
    first = end - position;
    if (length < first)
        first = length;

    movie_audio_get_free_space(&movie_audio_decoder, &a, &b, &c, &d);
    result = movie_stream_copy_split((char *)a, b, (char *)c, d, position, first, (const char *)ring, length - first);
    movie_audio_commit_data(&movie_audio_decoder, result);
    if (result > 0)
        return 1;
    return 0;
}

int movie_stream_copy_split(char *dst, int dstLength, char *dstTail, int dstTailLength,
                 const char *src, int srcLength, const char *srcTail, int srcTailLength)
{
    register int total = srcLength + srcTailLength;
    register int remaining;

    if (dstLength + dstTailLength < total)
        return 0;

    remaining = dstLength - srcLength;
    if (srcLength >= dstLength) {
        memcpy(dst, src, dstLength);
        memcpy(dstTail, src + dstLength, srcLength - dstLength);
        memcpy(dstTail + srcLength - dstLength, srcTail, srcTailLength);
    } else if (srcTailLength >= remaining) {
        memcpy(dst, src, srcLength);
        memcpy(dst + srcLength, srcTail, remaining);
        memcpy(dstTail, srcTail + dstLength - srcLength, srcTailLength - remaining);
    } else {
        memcpy(dst, src, srcLength);
        memcpy(dst + srcLength, srcTail, srcTailLength);
    }
    return total;
}
