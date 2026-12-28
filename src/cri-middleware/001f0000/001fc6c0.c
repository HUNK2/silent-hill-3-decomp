typedef struct {
    void *data;
    int size;
} Range;

typedef struct Stream Stream;
typedef struct {
    char reserved[0x1c];
    void (*remainder)(Stream *, int, const Range *);
    void (*used)(Stream *, int, const Range *);
} StreamOps;
struct Stream {
    const StreamOps *ops;
};

typedef struct {
    int reserved0;
    void *decoder;
    Stream *headerStream;
    Stream *channelStreams[2];
    Range header, channels[2];
    int frames, bytes, position;
    int reserved1[2];
    int framesTotal, bytesTotal;
    int reserved2[2];
    void (*volatile notify)(void *, int, void *, int);
    void *notifyContext;
} Context;

extern int adxb_get_total_samples(void *), adxb_get_decoded_bytes(void *), adxb_get_decoded_samples(void *);
extern int adxb_get_channels(void *);
extern void adxb_end_decode(void *);
extern void sj_split_chunk(const Range *, int, Range *, Range *);

void adxsjd_commit_output(Context *context)
{
    void *decoder = context->decoder;
    Stream *headerStream = context->headerStream;
    Stream **stream = context->channelStreams;
    Range *channel = context->channels;
    int i = 0;
    Range used, tail;
    int available = adxb_get_total_samples(decoder);
    int bytes = adxb_get_decoded_bytes(decoder);
    int frames = adxb_get_decoded_samples(decoder);
    available -= context->position;
    if (frames >= available)
        frames = available;
    sj_split_chunk(&context->header, bytes, &used, &tail);
    headerStream->ops->used(headerStream, 0, &used);
    headerStream->ops->remainder(headerStream, 1, &tail);
    while (i < adxb_get_channels(context->decoder)) {
        int index;
        void (*notify)(void *, int, void *, int);
        sj_split_chunk(channel, frames * 2, &used, &tail);
        notify = context->notify;
        index = i++;
        if (notify)
            notify(context->notifyContext, index, used.data, used.size);
        ++channel;
        (*stream)->ops->used(*stream, 1, &used);
        (*stream)->ops->remainder(*stream, 0, &tail);
        ++stream;
    }
    context->frames += frames;
    context->bytes += bytes;
    context->position += frames;
    context->framesTotal += frames;
    context->bytesTotal += bytes;
    adxb_end_decode(decoder);
}

