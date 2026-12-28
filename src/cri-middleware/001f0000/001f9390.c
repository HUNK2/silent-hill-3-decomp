typedef struct Stream Stream;
typedef struct {
    char reserved[12];
    void (*close)(Stream *);
} StreamOps;
struct Stream {
    StreamOps *ops;
};

typedef struct {
    char reserved0;
    signed char status;
    char active;
    void *reserved1;
    Stream *stream;
    char reserved2[0x18];
    const void *buffer;
    unsigned bytes;
} Context;

extern int D_0036ce20;
extern const char D_003c0188[], D_003c01b0[], D_003c01e0[], D_003c0208[];
extern void cri_error_report(const char *);
extern void adxf_log_command(int, int, Context *, int, const void *);
extern Stream *sj_ring_create(const void *, int, int);
extern void cri_lock_enter(void);
extern void cri_lock_leave(void);
extern void cri_invalidate_dcache(const void *, unsigned long long);
extern int adxf_start_read(Context *, int, Stream *);

int ADXF_ReadNw32(Context *context, int sectors, const void *buffer)
{
    int size, result;
    Stream *stream;
    adxf_log_command(4, 0, context, sectors, buffer);
    if (!context) {
        cri_error_report(D_003c0188);
        return -3;
    }
    if (sectors < 0) {
        cri_error_report(D_003c01b0);
        return -3;
    }
    if (!buffer) {
        cri_error_report(D_003c01e0);
        return -3;
    }
    if (context->status == 2)
        return 0;
    if (context->stream) {
        cri_error_report(D_003c0208);
        return -1;
    }

    size = sectors * 2048;
    stream = sj_ring_create(buffer, size, 0);
    if (!stream)
        return -2;
    context->bytes = size;
    context->buffer = buffer;
    cri_lock_enter();
    if (D_0036ce20 == 1)
        cri_invalidate_dcache(context->buffer, context->bytes);
    cri_lock_leave();
    result = adxf_start_read(context, sectors, stream);
    if (result <= 0) {
        stream->ops->close(stream);
        context->active = 0;
    } else {
        context->stream = stream;
        context->active = 0;
    }
    adxf_log_command(4, 1, context, sectors, buffer);
    return result;
}
