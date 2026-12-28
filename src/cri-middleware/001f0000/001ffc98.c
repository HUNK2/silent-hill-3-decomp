typedef struct {
    char reserved0[2];
    char type;
    char reserved1[0x95];
    char pending;
} Context;

extern void ADXT_Stop(Context *);
extern void cri_lock_enter(void);
extern void cri_lock_leave(void);
extern void *sj_mem_create(const void *, int);
extern void adxt_start_sj_core(Context *, void *);
extern void cri_error_report(const char *);
extern const char D_003c1628[], D_003c1658[];

void ADXT_StartMem2(Context *context, const void *data, int length)
{
    void *stream;
    if (!context || !data || length < 0) {
        cri_error_report(D_003c1628);
        return;
    }

    ADXT_Stop(context);
    cri_lock_enter();
    stream = sj_mem_create(data, length);
    if (!stream) {
        cri_lock_leave();
        cri_error_report(D_003c1658);
        return;
    }
    adxt_start_sj_core(context, stream);
    context->type = 2;
    context->pending = 0;
    cri_lock_leave();
}
