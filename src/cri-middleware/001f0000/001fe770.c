typedef struct {
    char reserved0;
    unsigned char type;
    char reserved1[2];
    void *stream, *reserved2, *decoder;
    char reserved3[0x78];
    int extra;
} Context;

extern void adxrna_get_time(void *, int *, int *);
extern int adxsjd_get_total_samples(void *);
extern int adxsjd_get_sampling_rate(void *);
extern int adxsjd_get_output_bits_per_sample(void *);

void adxt_get_output_time(Context *context, int *first, int *second)
{
    unsigned char type = context->type;
    if ((unsigned)(type - 3) < 2) {
        adxrna_get_time(context->decoder, first, second);
    } else if ((signed char)type == 5) {
        int scale;
        *first = adxsjd_get_total_samples(context->stream);
        *second = adxsjd_get_sampling_rate(context->stream);
        scale = 16 / adxsjd_get_output_bits_per_sample(context->stream);
        *first *= scale;
    } else {
        *first = 0;
        *second = 1;
    }
    *first += context->extra;
}
