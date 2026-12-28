typedef struct {
    void *data;
    int size;
} Range;
typedef struct Stream Stream;
typedef struct {
    char reserved0[0x14];
    void (*reset)(Stream *);
    void (*acquire)(Stream *, int, int, Range *);
    char reserved1[4];
    void (*submit)(Stream *, int, Range *);
} StreamOps;
struct Stream {
    const StreamOps *ops;
};

typedef struct {
    char reserved0[2];
    signed char mode;
    void *decoder;
    int haveInput;
    char reserved1[8];
    Stream *stream;
    char reserved2[0x34];
    int blocks, requestSize;
    char reserved3[0x18];
    signed char pending;
    char reserved4[0x23];
    int available;
} Context;

extern int adxsjd_get_loop_start_sample(void *), adxsjd_get_loop_start_byte(void *), adxsjd_get_loop_end_sample(void *);
extern void adxsjd_set_trap_num_samples(void *, int), adxsjd_set_trap_count(void *, int);
extern void adxsjd_set_trap_bytes(void *, int), adxsjd_set_sample_position(void *, int);
extern void adxsjd_restore_loop_state(void *);
extern void cri_error_report(const char *, ...);
extern const char D_003c16f0[];

void adxt_trap_entry(Context *context)
{
    void *decoder = context->decoder;
    Stream *stream = context->stream;
    int start = adxsjd_get_loop_start_sample(decoder);
    int skip = adxsjd_get_loop_start_byte(decoder);
    int end = adxsjd_get_loop_end_sample(decoder);
    Range range;
    if (!context->haveInput && !context->pending) {
        adxsjd_set_trap_num_samples(context->decoder, -1);
        return;
    }
    stream->ops->acquire(stream, 1, context->requestSize, &range);
    if (range.size < context->requestSize)
        cri_error_report(D_003c16f0);
    stream->ops->submit(stream, 0, &range);
    adxsjd_set_trap_count(decoder, 0);
    context->available = end - start;
    adxsjd_set_trap_num_samples(decoder, context->available);
    adxsjd_set_trap_bytes(decoder, skip);
    adxsjd_set_sample_position(decoder, start);
    if (context->mode == 2) {
        stream->ops->reset(stream);
        stream->ops->acquire(stream, 1, skip, &range);
        stream->ops->submit(stream, 0, &range);
    }
    adxsjd_restore_loop_state(decoder);
    ++context->blocks;
}
