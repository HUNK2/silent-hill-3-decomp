typedef struct {
    char reserved0;
    char status, active;
    void *file;
    void *stream;
    int reserved1;
    int flags;
    char reserved2[0x4c];
    short error;
    char reserved3[0x36];
    char pending;
} Context;

extern void ADXT_Stop(Context *);
extern void adxt_start_stm_input(Context *);
extern void *adxstm_open_fname_rt(const char *, int);
extern void cri_error_report(const char *);
extern void cri_error_report_pair(const char *, ...);
extern const char D_003c15d0[], D_003c1600[];

void ADXT_StartFname(Context *context, const char *path)
{
    if (!context || !path) {
        cri_error_report(D_003c15d0);
        return;
    }

    ADXT_Stop(context);
    context->stream = adxstm_open_fname_rt(path, context->flags);
    if (!context->stream) {
        cri_error_report_pair(D_003c1600, path);
        context->error = -1;
        context->status = 6;
    } else {
        adxt_start_stm_input(context);
        context->active = 0;
        context->pending = 0;
    }
}
