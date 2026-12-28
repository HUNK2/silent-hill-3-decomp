typedef struct {
    unsigned short *input;
    int maximum;
    char reserved0[0xc];
    unsigned short *output;
    int end, secondChannel, start, capacity;
} Layout;

typedef struct {
    int reserved0, state;
    void *handle;
    char reserved1[2];
    signed char channels;
    char reserved2[0x39];
    Layout layout;
    int reserved3[2];
    void (*volatile refresh)(void *, int *, int *, int *);
    void *volatile refreshContext;
    void (*submit)(void *, int, int);
    void *submitContext;
    char reserved4[8];
    int samples, bytes;
} Context;

extern int adxdec_get_status(void *);

void adxb_exec_au_pcm16(Context *context)
{
    Layout *layout = &context->layout;
    unsigned short *input = layout->input;
    if (context->state == 1 && adxdec_get_status(context->handle) == 0) {
        int count, channels;
        register int start, end, capacity, maximum;
        int i;
        unsigned short *base, *left;
        void *refreshContext = context->refreshContext;
        context->refresh(refreshContext, &layout->start,
            &layout->capacity, context->reserved3);
        end = layout->end;
        start = layout->start;
        capacity = layout->capacity;
        count = end - start;
        channels = context->channels;
        maximum = layout->maximum;
        if (capacity < count)
            count = capacity;
        base = layout->output;
        if (maximum < count)
            count = maximum;
        left = base + start;
        if (channels == 2) {
            unsigned short *right = base + (layout->secondChannel + start);
            i = 0;
            if (count > 0) {
                const unsigned short *read = input;
                do {
                    left[i] = (read[0] >> 8) | (read[0] << 8);
                    right[i] = (read[1] >> 8) | (read[1] << 8);
                    read += 2;
                    ++i;
                } while (i < count);
            }
        } else {
            i = 0;
            if (count > 0) {
                do {
                    unsigned sample = (unsigned)i * sizeof(*input) + (unsigned)input;
                    unsigned high;
                    sample = *(const unsigned short *)sample;
                    high = sample << 8;
                    sample >>= 8;
                    left[i] = sample | high;
                    ++i;
                } while (i < count);
            }
        }
        context->state = 2;
        context->samples = count;
        context->bytes = count * context->channels * 2;
    }
    if (context->state == 2) {
        context->submit(context->submitContext, context->bytes, context->samples);
        context->state = 3;
    }
}

















