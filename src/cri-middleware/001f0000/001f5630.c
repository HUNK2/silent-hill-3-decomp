typedef struct {
    char reserved0[8];
    int channels;
    int bytesPerBlock;
    int block;
    short *samples;
    char reserved1[8];
    int position;
    int reserved2;
    int pending;
} Layout;

typedef struct {
    char reserved0[8];
    void *handle;
    char reserved1[0x34];
    int end, stride;
    Layout layout;
    char reserved2[0x1c];
    int frames, bytes;
} Context;

extern int adxdec_get_decoded_blocks(void *);
extern void adxb_wrap_stereo_overflow(short *, int, int, int);
extern void adxb_wrap_mono_overflow(short *, int, int, int);

void adxb_end_adx_decode(Context *context)
{
    Layout *layout = &context->layout;
    int block = layout->block;
    int pending = layout->pending + block - 1;
    short *samples = layout->samples;
    int stride = context->stride;
    int end = context->end;
    int bytesPerBlock = layout->bytesPerBlock;
    int position = layout->position;
    int padding = block - pending % block - 1;
    int blocks = pending / block;
    int decoded = adxdec_get_decoded_blocks(context->handle);
    int channels = layout->channels;
    int frames = decoded * block / channels;
    int bytes = decoded * bytesPerBlock;

    if (decoded >= blocks * channels) {
        frames -= padding;
    }
    context->bytes = bytes;
    context->frames = frames;
    position += frames;
    if (position >= end) {
        position -= end;

        if (layout->channels == 2) {
            adxb_wrap_stereo_overflow(samples, end, stride, position);
        } else {
            adxb_wrap_mono_overflow(samples, end, stride, position);
        }
    }
}
