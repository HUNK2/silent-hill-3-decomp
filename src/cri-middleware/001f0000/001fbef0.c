typedef struct Source Source;
typedef struct Decoder Decoder;
typedef struct Context Context;
struct Context {
    signed char active, state, count, reserved0;
    Decoder *decoder;
    void *owner;
    Source *sources[4];
    char reserved1[0x2c];
    int flags[4];
    char reserved2[0x44];
};

extern Context D_00376cb0[16];
extern int sj_ring_get_buffer(Source *), sj_ring_get_size(Source *), sj_ring_get_extra_size(Source *);
extern Decoder *adxb_create(int, int, int, int);
extern void adxb_set_output_request_cb(Decoder *, void (*)(Context *), Context *);
extern void adxsjd_get_output_room(Context *);
extern void adxsjd_clear_counters(Context *);

Context *adxsjd_create(void *owner, int count, Source **sources)
{
    Context *context;
    Source *primary = sources[0];
    int i, first, second, third;
    for (i = 0; i < 16; ++i) {
        if (!D_00376cb0[i].active)
            break;
    }
    if (i == 16)
        return 0;
    context = &D_00376cb0[i];
    first = sj_ring_get_buffer(primary);
    second = sj_ring_get_size(primary) / 2;
    third = sj_ring_get_extra_size(primary) / 2;
    context->decoder = adxb_create(count, first, second, second + third);
    if (!context->decoder)
        return 0;
    adxb_set_output_request_cb(context->decoder, adxsjd_get_output_room, context);
    context->owner = owner;
    context->count = count;
    {
        int channel;
        for (channel = 0; channel < count; ++channel)
            context->sources[channel] = sources[channel];
    }
    context->state = 0;
    adxsjd_clear_counters(context);
    context->flags[0] = 0;
    context->flags[1] = 0;
    context->flags[2] = 0;
    context->flags[3] = 0;
    context->active = 1;
    return context;
}

