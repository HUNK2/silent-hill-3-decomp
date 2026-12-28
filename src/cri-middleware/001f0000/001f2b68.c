typedef struct {
    void *data;
    unsigned size;
} Range;
typedef struct Stream Stream;
typedef struct {
    char reserved0[0x14];
    void (*reset)(Stream *);
    void (*acquire)(Stream *, int, int, Range *);
    void (*release)(Stream *, int, Range *);
    char reserved1[4];
    int (*available)(Stream *, int);
} StreamOps;
struct Stream {
    const StreamOps *ops;
};
typedef struct {
    signed char active, state, channels, reserved;
    Stream *stream[2], *buffer[2];
    int offset[2];
    int count, rate;
    float current, target;
    int pending;
} Entry;
extern void *memset(void *, int, unsigned);

void cri_peak_meter_start(Entry *entry)
{
    int i;
    int available;
    Stream *stream;
    Range range;

    for (i = 0; i < entry->channels; i++)
        entry->offset[i] = 0;
    entry->pending = 0;
    for (i = 0; i < entry->channels; i++) {
        stream = entry->stream[i];
        stream->ops->reset(stream);
        available = stream->ops->available(stream, 0);
        stream->ops->acquire(stream, 0, available, &range);
        memset(range.data, 0, range.size);
        stream->ops->release(stream, 0, &range);
    }
    for (i = 0; i < entry->channels; i++) {
        stream = entry->buffer[i];
        stream->ops->reset(stream);
        available = stream->ops->available(stream, 0);
        stream->ops->acquire(stream, 0, available, &range);
        memset(range.data, 0, range.size);
        stream->ops->release(stream, 0, &range);
    }
    entry->state = 2;
}
