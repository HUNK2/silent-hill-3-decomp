typedef struct {
    char reserved[0x28];
    void *stream;
} Alternate;

typedef struct {
    char reserved0[8];
    void *stream;
    char reserved1[0x88];
    Alternate *alternate;
} Context;

extern int adxstm_get_read_busy(void *);

int adxt_is_read_busy(Context *context)
{
    void *stream;
    if (!context)
        return 0;
    stream = context->stream;
    if (!stream) {
        Alternate *alternate = context->alternate;
        if (!alternate)
            return 0;
        if (alternate->stream)
            return adxstm_get_read_busy(alternate->stream);
        return 0;
    }
    return adxstm_get_read_busy(stream);
}
