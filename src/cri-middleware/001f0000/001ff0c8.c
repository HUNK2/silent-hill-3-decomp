typedef struct Stream Stream;
typedef struct {
    char reserved[0x24];
    int (*position)(Stream *, int);
} Ops;
struct Stream {
    Ops *ops;
};
typedef struct {
    char reserved[0x18];
    Stream *streams[8];
} Context;

extern const char D_003c1298[];
extern void cri_error_report(const char *);

int ADXT_GetNumSmplObuf(Context *context, int index)
{
    Stream *stream;
    if (!context || index < 0) {
        cri_error_report(D_003c1298);
        return -1;
    }
    stream = context->streams[index];
    if (stream)
        return stream->ops->position(stream, 1) / 2;
    return 0;
}
