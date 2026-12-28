typedef struct Source Source;
typedef struct {
    char reserved[0x14];
    void (*close)(Source *);
} SourceOps;
struct Source {
    SourceOps *ops;
};

typedef struct {
    char reserved0, state, reserved1;
    signed char sourceCount;
    void *decoder;
    char reserved2[0xc];
    Source *current;
    Source *sources[8];
    char reserved3[0x14];
    int position;
    char reserved4[0x21];
    char pending;
    char reserved5[2];
    void *sink;
    char reserved6[0x14];
    int limit, previous;
    char reserved7[8];
    int timestamp, frame, extra;
} Context;

extern int D_0036f0e0;
extern void adxsjd_set_input_sj(void *, Source *);
extern void adxsjd_start(void *);
extern void cri_peak_meter_start(void *);

void adxt_start_sj_core(Context *context, Source *source)
{
    int i;
    void *sink;
    int one, missing;
    for (i = 0; i < context->sourceCount; ++i)
        context->sources[i]->ops->close(context->sources[i]);
    adxsjd_set_input_sj(context->decoder, source);
    context->current = source;
    adxsjd_start(context->decoder);
    context->state = 1;
    context->limit = 0x7fffffff;
    context->previous = -1;
    context->position = 0;
    context->pending = 0;
    context->timestamp = 0;
    context->extra = 0;
    sink = context->sink;
    context->frame = D_0036f0e0;
    if (!sink)
        return;
    return cri_peak_meter_start(sink);
}
