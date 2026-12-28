typedef struct {
    int reserved0, bytes, width, reserved1;
    int block, reserved2, end, reserved3;
    int start, limit, buffered;
} Layout;

typedef struct {
    char reserved[0x48];
    Layout layout;
} Context;

extern void adxb_start_adx_stereo(Context *, int);
extern void adxb_start_adx_mono(Context *, int);

void adxb_start_adx_blocks(Context *context)
{
    Layout *layout = &context->layout;
    int width = layout->width;
    int count = layout->bytes / width;
    int end = layout->end;
    int start = layout->start;
    int block = layout->block;
    int buffered = layout->buffered;
    int span = (end - start + block - 1) / block;
    int boundary = (buffered + block - 1) / block;
    int tail = block - (buffered + block - 1) % block - 1;
    int limit = layout->limit;
    int filled;
    int covered;

    covered = span * block;
    if (boundary < span && start + covered - tail < end)
        span++;
    if (buffered < limit)
        limit += tail;
    filled = limit / block;
    if (filled < count)
        count = filled;
    if (boundary < count)
        count = boundary;
    if (span < count)
        count = span;
    if (layout->width == 2) {
        adxb_start_adx_stereo(context, count);
        return;
    }
    adxb_start_adx_mono(context, count);
}
