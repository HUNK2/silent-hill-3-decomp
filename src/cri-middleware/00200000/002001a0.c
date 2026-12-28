typedef struct {
    char reserved0[4];
    void *stream;
    void *reserved1, *decoder;
    char reserved2[0x32];
    short left, right;
} Context;

extern int adxsjd_get_num_channels(void *);
extern void adxrna_set_pan(void *, int, int);

void adxt_apply_output_pan(Context *context)
{
    if (adxsjd_get_num_channels(context->stream) == 1) {
        int left = context->left;
        if (left == -128) {
            adxrna_set_pan(context->decoder, 0, 0);
            return;
        }
        adxrna_set_pan(context->decoder, 0, left);
        return;
    }

    if (context->left == -128)
        adxrna_set_pan(context->decoder, 0, -15);
    else
        adxrna_set_pan(context->decoder, 0, context->left);

    if (context->right == -128) {
        adxrna_set_pan(context->decoder, 1, 15);
        return;
    }
    adxrna_set_pan(context->decoder, 1, context->right);
}
