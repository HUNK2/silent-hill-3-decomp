typedef struct Source Source;
typedef struct {
    char reserved[0x14];
    void (*close)(Source *);
} SourceOps;
struct Source {
    SourceOps *ops;
};

typedef struct {
    char reserved0[2];
    signed char type;
    void *decoder, *stream;
    char reserved1[8];
    Source *source;
    char reserved2[0x7c];
    void *handle;
} Context;

extern void (*D_0037820c)(Context *);
extern const char D_003c0f80[];
extern void cri_error_report(const char *, ...);
extern void adxsjd_stop(void *);
extern void adxstm_stop(void *);
extern void adxstm_close(void *);
extern void lsc_stop(void *);
extern void adxt_stop_core(Context *);

void ADXT_Stop(Context *context)
{
    if (!context) {
        cri_error_report(D_003c0f80);
        return;
    }
    if (D_0037820c) {
        adxsjd_stop(context->decoder);
        D_0037820c(context);
    }
    if (context->stream) {
        adxstm_stop(context->stream);
        adxstm_close(context->stream);
        if (context->source)
            context->source->ops->close(context->source);
        context->stream = 0;
    }
    if (context->type == 4) {
        lsc_stop(context->handle);
        if (context->source)
            context->source->ops->close(context->source);
    }
    adxt_stop_core(context);
}
