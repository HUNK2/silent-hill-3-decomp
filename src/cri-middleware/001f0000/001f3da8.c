extern const unsigned char *adxb_find_au_data(const unsigned char *, int, int *,
    signed char *, signed char *, int *, unsigned short *);

int adxb_read_au_info(const unsigned char *data, int length, short *header,
    signed char *type, signed char *bits, signed char *stride,
    signed char *channels, int *rate, int *samples, int *format,
    unsigned short *encoding)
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

    if (length < 8) {
        *header = 0;
        return -1;
    }
    payload = adxb_find_au_data(data, length, &result.rate, &result.channels,
        &result.bits, &result.samples, encoding);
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
