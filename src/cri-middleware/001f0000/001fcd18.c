typedef struct Source Source;
typedef struct {
    char reserved[0x24];
    int (*position)(Source *, int);
} SourceOps;
struct Source {
    const SourceOps *ops;
};

typedef struct {
    char active, type, state, unused;
    Source *source;
    void *file;
    int position;
    void *buffer;
    int bytes, begin, saved;
    char reserved0[0xc];
    int blockSize, sectors;
    char reserved1[0xc];
    int base;
    char pending;
} Stream;

extern void cri_lock_enter(void);
extern void cri_lock_leave(void);

void adxstm_init_handle(Stream *stream, void *file, void *buffer, int bytes,
                  Source *source)
{
    int sectors = bytes / 2048;
    stream->file = file;
    stream->buffer = buffer;
    stream->blockSize = 512;
    stream->source = source;
    stream->sectors = sectors;
    stream->type = 1;
    stream->state = 0;
    stream->position = 0;
    stream->bytes = bytes;
    if (bytes % 2048 > 0)
        stream->sectors = sectors + 1;

    if (stream->source) {
        int first, second;
        cri_lock_enter();
        first = source->ops->position(source, 0);
        second = source->ops->position(source, 1);
        stream->base = first + second;
        cri_lock_leave();
        stream->begin = stream->base;
        stream->saved = stream->base;
    }
    stream->active = 1;
    stream->pending = 0;
}
