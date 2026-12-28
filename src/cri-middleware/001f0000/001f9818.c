typedef struct {
    char reserved0;
    signed char status;
    char reserved1[0xa];
    int length;
    int reserved2;
    int position;
} Context;

extern void adxf_log_command(int, int, Context *, int, int);
extern void cri_error_report(const char *, ...);
extern int ADXF_Stop(Context *);
extern const char D_003c0318[], D_003c0340[];

int ADXF_Seek(Context *context, int offset, int origin)
{
    adxf_log_command(6, 0, context, offset, origin);
    if (!context) {
        cri_error_report(D_003c0318);
        return -3;
    }
    if (context->status == 2)
        ADXF_Stop(context);
    if (origin == 0) {
        context->position = offset;
    } else {
        int base;
        if (origin == 1) {
            base = context->position;
            goto add;
        } else if (origin == 2) {
            base = context->length;
add:
            context->position = base + offset;
        } else {
            cri_error_report(D_003c0340);
            return -3;
        }
    }
    if (context->position < 0)
        context->position = 0;
    else if (context->position > context->length)
        context->position = context->length;
    adxf_log_command(6, 1, context, offset, origin);
    return context->position;
}
