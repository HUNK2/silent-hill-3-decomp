/* Update the three running positions using the available and requested increments. */
typedef struct {
    unsigned char opaque0[4];
    void *source;
    unsigned char opaque1[0x24];
    int written, converted, consumed;
} Stream;

extern int adxb_get_total_samples(void *);
extern int adxb_get_decoded_bytes(void *);
extern int adxb_get_decoded_samples(void *);

void adxsjd_update_progress(Stream *stream)
{
    void *source = stream->source;
    int position = adxb_get_total_samples(source);
    int converted = adxb_get_decoded_bytes(source);
    int available = adxb_get_decoded_samples(source);
    int consumed = stream->consumed;
    int written = stream->written;
    int convertedBase = stream->converted;
    int delta = position - consumed;
    if (available < delta)
        delta = available;
    convertedBase += converted;
    written += delta;
    consumed += delta;
    stream->written = written;
    stream->converted = convertedBase;
    stream->consumed = consumed;
}






