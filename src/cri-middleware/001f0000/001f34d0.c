extern const unsigned char *adxb_find_aiff_data(const unsigned char *, int *,
    signed char *, signed char *, int *);

int adxb_read_aiff_info(const unsigned char *data, int length, short *header,
    signed char *type, signed char *bits, signed char *stride,
    signed char *channels, int *rate, int *samples, int *format)
{
    struct {
        int rate;
        signed char channels;
        char reserved0[3];
        signed char bits;
        char reserved1[3];
        int samples;
    } result;
    const unsigned char *payload;

    if (length < 4096) {
        *header = 0;
        return -1;
    }
    payload = adxb_find_aiff_data(data, &result.rate, &result.channels,
        &result.bits, &result.samples);
    if (!payload)
        return -1;
    *header = payload - data;
    if (*header <= 0)
        return -1;

    *rate = result.rate;
    *channels = result.channels;
    *bits = result.bits;
    *samples = result.samples;
    *type = -1;
    *stride = (*channels * *bits) / 8;
    *format = 1;
    return 0;
}
