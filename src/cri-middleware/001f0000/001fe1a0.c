typedef struct Stream Stream;
typedef struct {
    char reserved[12];
    void (*close)(Stream *);
} StreamOps;
struct Stream {
    const StreamOps *ops;
};
typedef struct {
    signed char active, state, mode, count;
    void *decoder, *input, *device;
    Stream *primary;
    int reserved0;
    Stream *channels[2];
    char reserved1[0x54];
    void *scratch;
    Stream *routes[2], *outputs[2];
    char reserved2[0xc];
    void *event;
    char reserved3[0x14];
} Context;

extern void cri_error_report(const char *, ...);
extern const char D_003c0f30[];
extern void adxt_call_destroy_hook(void), adxt_call_handle_destroy_hook(Context *), ADXT_Stop(Context *);
extern void adxrna_destroy(void *), adxsjd_destroy(void *), adxstm_close(void *);
extern void lsc_destroy(void *), cri_peak_meter_destroy(void *);
extern void cri_lock_enter(void), cri_lock_leave(void);
extern void *memset(void *, int, unsigned);

void ADXT_Destroy(Context *context)
{
    int i;
    Stream *stream;
    if (!context) {
        cri_error_report(D_003c0f30);
        return;
    }
    adxt_call_destroy_hook();
    adxt_call_handle_destroy_hook(context);
    if (context->active == 1)
        ADXT_Stop(context);
    if (context->device)
        adxrna_destroy(context->device);
    if (context->decoder)
        adxsjd_destroy(context->decoder);
    if (context->input)
        adxstm_close(context->input);
    if (context->event)
        lsc_destroy(context->event);

    cri_lock_enter();
    if (context->primary)
        context->primary->ops->close(context->primary);
    for (i = 0; i < context->count; ++i) {
        stream = context->channels[i];
        if (stream)
            stream->ops->close(stream);
        if (context->routes[i])
            context->routes[i]->ops->close(context->routes[i]);
        if (context->outputs[i])
            context->outputs[i]->ops->close(context->outputs[i]);
    }
    if (context->scratch)
        cri_peak_meter_destroy(context->scratch);
    memset(context, 0, sizeof(*context));
    context->active = 0;
    cri_lock_leave();
}

