typedef struct Stream Stream;
typedef struct Reent {
    char fields[0x3c];
    void (*cleanup)(struct Reent *);
} Reent;
typedef struct {
    int dev;
    unsigned mode;
    char other[104];
} Stat;
struct Stream {
    char *current;
    int read_count, write_count;
    unsigned short flags;
    short descriptor;
    char *buffer;
    int capacity, line_size;
    char other[12];
    int (*seek)(void *, int, int);
    char rest[23];
    char small[1];
    char extra[8];
    int block_size;
    int position;
    Reent *arena;
};
extern int _fstat_r(Reent *, int, Stat *);
extern char *_malloc_r(Reent *, unsigned);
extern int __sseek(void *, int, int);
extern void _cleanup_r(Reent *);
extern int isatty(int);

void __smakebuf(Stream *stream)
{
    Stat info;
    int possible_terminal, size;
    char *buffer;
    if (stream->flags & 2) {
        stream->buffer = stream->current = stream->small;
        stream->capacity = 1;
        return;
    }
    if (stream->descriptor < 0 || _fstat_r(stream->arena, stream->descriptor, &info) < 0) {
        stream->flags |= 0x800;
        possible_terminal = 0;
        size = 1024;
    } else {
        possible_terminal = (info.mode & 0xf000) == 0x2000;
        size = 1024;
        if ((info.mode & 0xf000) == 0x8000 && stream->seek == __sseek) {
            stream->block_size = size;
            stream->flags |= 0x400;
        } else {
            stream->flags |= 0x800;
        }
    }
    buffer = _malloc_r(stream->arena, size);
    if (!buffer) {
        stream->current = stream->small;
        stream->capacity = 1;
        stream->flags |= 2;
        stream->buffer = stream->small;
        return;
    }
    stream->current = buffer;
    stream->buffer = buffer;
    stream->arena->cleanup = _cleanup_r;
    stream->flags |= 0x80;
    stream->capacity = size;
    if (possible_terminal && isatty(stream->descriptor))
        stream->flags |= 1;
}



