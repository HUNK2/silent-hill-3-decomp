typedef struct Decoder {
    char reserved[0x3c];
    int status;
} Decoder;

typedef struct Source Source;
typedef struct {
    char reserved[0x18];
    void (*transfer)(Source *, int, int, int *);
} SourceOps;
struct Source {
    SourceOps *ops;
};

typedef struct {
    int reserved0;
    Decoder *decoder;
    int reserved1;
    Source *sources[4];
    int data[7];
    int limit, available, consumed;
} Context;

extern signed char adxb_get_channels(Decoder *);
extern int sj_ring_get_buffer(Source *);

int FUN_001f4fb0(Decoder *decoder)
{
    return decoder->status;
}

int adxsjd_get_output_room(Context *context, int *first, int *second, int *third)
{
    int i = 0;
    Source *primary = context->sources[0];
    int *data = context->data;
    Source **source = context->sources;
    for (; i < adxb_get_channels(context->decoder); ++i) {
        Source *current = *source++;
        current->ops->transfer(current, 0, 0x4000, data);
        data += 2;
    }
    *first = (context->data[0] - sj_ring_get_buffer(primary)) / 2;
    {
        int half = context->data[1] / 2;
        int limit = context->limit;
        if (half < limit)
            limit = half;
        *second = limit;
    }
    {
        int available = context->available;
        if (available >= 0)
            *third = available - context->consumed;
        else
            *third = 0x1fffffff;
    }
    return FUN_001f4fb0(context->decoder);
}
