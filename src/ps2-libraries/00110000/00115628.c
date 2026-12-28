typedef struct {
    char space[0x38];
    int initialized;
} Reent;

typedef struct {
    char *current;
    int read_count, write_count;
    short flags, handle;
    char *buffer;
    int capacity;
    int line_size;
    char operations[20];
    char *pushback;
    char other[12];
    char small[3];
    char tail[17];
    Reent *arena;
} Stream;
extern Reent *D_0034c978;
extern void __sinit(Reent *);
extern void _free_r(Reent *, void *);
extern void __smakebuf(Stream *);

int __swsetup(Stream *stream)
{
    /* Probably newlib's CHECK_INIT macro. */
    do {
        if (!stream->arena)
            stream->arena = D_0034c978;
        if (!stream->arena->initialized)
            __sinit(stream->arena);
    } while (0);
    if (!(stream->flags & 8)) {
        if (!(stream->flags & 0x10))
            return -1;
        if (stream->flags & 4) {
            if (stream->pushback) {
                if (stream->pushback != stream->small)
                    _free_r(stream->arena, stream->pushback);
                stream->pushback = 0;
            }
            stream->read_count = 0;
            stream->flags &= ~(4 | 0x20);
            stream->current = stream->buffer;
        }
        stream->flags |= 8;
    }
    if (!stream->buffer)
        __smakebuf(stream);
    if (stream->flags & 1) {
        stream->write_count = 0;
        stream->line_size = -stream->capacity;
    } else {
        stream->write_count = stream->flags & 2 ? 0 : stream->capacity;
    }
    return 0;
}


