typedef struct {
    char reserved0;
    signed char status;
    char reserved1, active;
    void *stream;
    char reserved2[12];
    int result;
} Context;

extern void adxf_log_command(int, int, Context *, int, int);
extern void cri_error_report(const char *, ...);
extern void adxstm_set_read_pause(void *, int);
extern const char D_003c02c0[], D_003c02e8[];

int ADXF_StopNw(Context *context)
{
    adxf_log_command(7, 0, context, -1, -1);
    if (!context) {
        cri_error_report(D_003c02c0);
        return -3;
    }
    if (context->status != 1) {
        if (context->status == 3) {
            context->status = 1;
        } else {
            if (!context->stream) {
                cri_error_report(D_003c02e8);
                return -1;
            }
            adxstm_set_read_pause(context->stream, 1);
            context->active = 1;
            adxf_log_command(7, 1, context, -1, -1);
        }
    }
    return context->result;
}
