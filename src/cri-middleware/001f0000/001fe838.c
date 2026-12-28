typedef struct {
    char reserved0;
    unsigned char type;
    char reserved1[2];
    void *stream, *reserved2, *decoder;
    char reserved3[0x78];
    int base;
    char reserved4[0x18];
    int extra;
} Context;

extern int adxsjd_get_sampling_rate(void *);
extern int adxsjd_get_decoded_samples(void *);
extern int adxrna_get_num_data(void *);
extern int ADXT_GetNumSmplObuf(Context *, int);
extern int adxsjd_get_total_samples(void *);
extern int adxsjd_get_output_bits_per_sample(void *);

void adxt_get_played_samples(Context *context, int *first, int *second)
{
    unsigned char type = context->type;
    if ((unsigned)(type - 3) < 2) {
        int position, adjustment;
        *second = adxsjd_get_sampling_rate(context->stream);
        position = adxsjd_get_decoded_samples(context->stream);
        adjustment = adxrna_get_num_data(context->decoder);
        adjustment += ADXT_GetNumSmplObuf(context, 0);
        *first = (position - adjustment) + context->extra;
    } else if ((signed char)type == 5) {
        int scale;
        *first = adxsjd_get_total_samples(context->stream);
        *second = adxsjd_get_sampling_rate(context->stream);
        scale = 16 / adxsjd_get_output_bits_per_sample(context->stream);
        *first *= scale;
        *first += context->extra;
    } else {
        *first = 0;
        *second = 1;
    }
    *first += context->base;
}
