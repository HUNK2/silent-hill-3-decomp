typedef struct {
    char reserved0;
    char status, type;
    void *reserved1, *stream;
    int reserved2, flags;
    char reserved3[0x4c];
    short error;
    char reserved4[0x36];
    char pending;
} Context;

extern char D_01f1dde0[];
extern const char D_003c1578[], D_003c15a8[];
extern void cri_error_report(const char *, ...);
extern void cri_error_report_pair(const char *, ...);
extern void ADXT_Stop(Context *);
extern void adxt_start_stm_input(Context *);
extern int adxf_get_afs_file_range_ex(void *, void *, char *, int *, void **, int *);
extern void *ADXSTM_OpenFnameRangeExRt(const char *, int, void *, int, int);
extern void cri_numbers_to_text(void *, void *, char *, int);

void ADXT_StartAfs(Context *context, void *prefix, void *suffix)
{
    int mode, sectors;
    void *buffer;
    char name[16];
    if (!context) {
        cri_error_report(D_003c1578);
    } else {
        ADXT_Stop(context);
        if (adxf_get_afs_file_range_ex(prefix, suffix, D_01f1dde0, &mode, &buffer, &sectors) != 0)
            return;
        context->stream = ADXSTM_OpenFnameRangeExRt(D_01f1dde0, mode, buffer, sectors, context->flags);
        if (!context->stream) {
            cri_numbers_to_text(prefix, suffix, name, sizeof(name));
            cri_error_report_pair(D_003c15a8, name);
            context->error = -1;
            context->status = 6;
        } else {
            adxt_start_stm_input(context);
            context->type = 1;
            context->pending = 0;
        }
    }
}
