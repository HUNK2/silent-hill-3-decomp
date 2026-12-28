typedef struct {
    short reserved0, initialized;
    char reserved1[8];
    signed char type, bits, channels, stride;
    int format, rate, samples;
    short pending, reserved2;
    int offset;
    short start, end;
    int state0, state1, state2, state3;
    char reserved3[4];
    int config0, config1, config2;
    char reserved4[8];
    int savedChannels, savedStride, savedFormat;
    int savedConfig0, savedConfig1, savedConfig2;
    char reserved5[0x20];
    int bytes, blocks;
    char reserved6[8];
    short decoder, eightBit;
} Context;

extern int adxb_read_aiff_info(const unsigned char *, int, short *, signed char *,
    signed char *, signed char *, signed char *, int *, int *, int *);

int adxb_decode_header_aiff(Context *context, const unsigned char *data, int length)
{
    short header;
    int format;
    context->initialized = 1;
    if (adxb_read_aiff_info(data, length, &header, &context->type, &context->bits,
            &context->stride, &context->channels, &context->rate,
            &context->samples, &context->format) < 0)
        return 0;

    context->offset = context->state0 = context->state1 =
        context->state2 = context->state3 = 0;
    context->start = context->end = context->pending = 0;
    context->savedChannels = context->channels;
    context->savedStride = context->stride;
    context->savedConfig0 = context->config0;
    context->decoder = 3;
    format = context->format;
    context->savedConfig1 = context->config1;
    context->savedFormat = format;
    context->savedConfig2 = context->config2;
    context->bytes = context->blocks = 0;
    if (context->bits == 8)
        context->eightBit = 1;
    else
        context->eightBit = 0;
    return header;
}

