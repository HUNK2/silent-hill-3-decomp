typedef struct {
    char reserved0;
    signed char status;
    char reserved1[2];
    void *stream;
    char reserved2[0xc];
    int result;
    char reserved3[8];
    int length;
} Context;

extern void adxf_log_command(int, int, Context *, int, int);
extern void cri_error_report(const char *, ...);
extern void adxstm_stop(void *);
extern int adxstm_get_sectors_read(void *, int *);
extern void adxf_release_read_stream(Context *);
extern void cri_lock_enter(void);
extern void cri_lock_leave(void);
extern const char D_003c0268[], D_003c0290[];

int ADXF_Stop(Context *context)
{
    int length;
    adxf_log_command(5, 0, context, -1, -1);
    if (!context) {
        cri_error_report(D_003c0268);
        return -3;
    }
    if (context->status != 1) {
        if (context->status == 3) {
            context->status = 1;
        } else {
            if (!context->stream) {
                cri_error_report(D_003c0290);
                return -1;
            }
            adxstm_stop(context->stream);
            cri_lock_enter();
            adxstm_get_sectors_read(context->stream, &length);
            context->length = length;
            adxf_release_read_stream(context);
            context->status = 1;
            cri_lock_leave();
            adxf_log_command(5, 1, context, -1, -1);
        }
    }
    return context->result;
}
