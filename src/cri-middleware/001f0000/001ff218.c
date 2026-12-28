/* Opaque stream and callback layouts inferred from accesses. */
typedef struct Stream Stream;
typedef struct {
    char opaque[0x24];
    int (*position)(Stream *, int);
} StreamOps;
struct Stream {
    const StreamOps *ops;
};
typedef struct {
    char opaque[0x14];
    Stream *stream;
    char reserved[0x26];
    short limit;
} Context;

extern const char D_003c1300[];
extern int cri_error_report(const char *);

int ADXT_IsIbufSafety(Context *context)
{
    Stream *stream;
    if (!context) {
        cri_error_report(D_003c1300);
        return -1;
    }
    stream = context->stream;
    if (stream) {
        register unsigned short below = stream->ops->position(stream, 1) < context->limit * 2048;
        { if (below < 1) return 1; return 0; }
    }
    return 0;
}



