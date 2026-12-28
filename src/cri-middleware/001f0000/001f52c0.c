typedef struct {
    char reserved0[0xd];
    signed char width, height, stride;
    char reserved1[0x38];
    int start, count;
    char reserved2[0x24];
    volatile int current;
    char reserved3[0x18];
    volatile int pending, written;
    short packed;
} Context;

void adxb_set_input(Context *context, int start, int size)
{
    if (!context->packed) {
        context->start = start;
        context->count = size / context->stride;
        context->current = 0;
        context->written = 0;
        context->pending = 0;
    } else {
        context->start = start;
        context->count = size / ((context->width / 8) * context->height);
        context->written = 0;
        context->current = 0;
        context->pending = 0;
    }
}
