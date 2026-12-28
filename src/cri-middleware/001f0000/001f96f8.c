typedef struct {
    char reserved0;
    signed char status;
    char reserved1;
    signed char pending;
    void *stream;
    char reserved2[0xc];
    int consumed;
    char reserved3[8];
    int length;
} Context;

extern signed char adxstm_get_status(void *);
extern int adxstm_get_sectors_read(void *, int *);
extern int adxstm_get_read_busy(void *);
extern void adxf_release_read_stream(Context *);

void adxf_update_handle(Context *context)
{
    int length;
    int pending;
    if (context->status == 2) {
        context->status = adxstm_get_status(context->stream);
        adxstm_get_sectors_read(context->stream, &length);
        context->length = length;
        if ((unsigned)((unsigned char)context->status - 3) < 2) {
            context->consumed += length;
            adxf_release_read_stream(context);
        }
    }
    pending = context->pending;
    if (pending == 1 && adxstm_get_read_busy(context->stream) == 0) {
        adxstm_get_sectors_read(context->stream, &length);
        context->length = length;
        adxf_release_read_stream(context);
        context->status = pending;
        context->pending = 0;
    }
}
