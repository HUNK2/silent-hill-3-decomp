typedef struct {
    void *data;
    int size;
} Range;

typedef struct Stream Stream;
typedef struct {
    char reserved[0x18];
    void (*peek)(Stream *, int, int, Range *);
    void (*remainder)(Stream *, int, const Range *);
    void (*used)(Stream *, int, const Range *);
} StreamOps;
struct Stream {
    const StreamOps *ops;
};

typedef struct {
    char reserved0, state, reserved1, special;
    void *decoder;
    Stream *stream;
    char reserved2[0x4c];
    char header[64];
    int headerBytes;
} Context;

extern int adxb_decode_header(void *, const void *, int);
extern int adxb_get_format(void *);
extern void memcpy(void *, const void *, int);
extern void sj_split_chunk(const Range *, int, Range *, Range *);

void adxsjd_decode_header(Context *context)
{
    Stream *stream = context->stream;
    void *decoder = context->decoder;
    Range data, tail;
    int bytes, format;
    stream->ops->peek(stream, 1, 4096, &data);
    if (data.size < 16 ||
        (bytes = adxb_decode_header(decoder, data.data, data.size)) == 0 ||
        bytes > data.size) {
        stream->ops->remainder(stream, 1, &data);
        return;
    }
    context->headerBytes = bytes;
    if (adxb_get_format(decoder) == 4)
        context->special = 1;
    if (adxb_get_format(decoder) == 2)
        memcpy(context->header, data.data, data.size <= 64 ? data.size : 64);
    format = adxb_get_format(decoder);
    if ((unsigned)format - 10 < 2 || format == 20) {
        stream->ops->remainder(stream, 1, &data);
    } else {
        sj_split_chunk(&data, bytes, &data, &tail);
        stream->ops->used(stream, 0, &data);
        stream->ops->remainder(stream, 1, &tail);
    }
    context->state = 2;
}
