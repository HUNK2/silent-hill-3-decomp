typedef struct { void *data; unsigned size; } Range;
typedef struct Channel Channel;
typedef struct {
    char reserved[0x18];
    void (*acquire)(Channel *, int, int, Range *);
    void (*release)(Channel *, int, Range *);
    void (*submit)(Channel *, int, Range *);
} ChannelOps;
struct Channel {
    const ChannelOps *ops;
};

typedef struct {
    char reserved0, state;
    void *source;
    int reserved1, device;
    char reserved2[8];
    Channel *channels[2];
    char reserved3[0x28];
    int limit;
    char reserved4[0x24];
    signed char ready, requested, paused;
    char reserved5[0x29];
    int cursor, frame;
} Context;

extern volatile int D_0036f0e0[];
extern int adxrna_get_num_data(int), adxrna_get_num_room(int);
extern int adxsjd_get_block_samples(void *), adxsjd_get_status(void *);
extern void adxrna_set_play_switch(int, int);
extern int ADXT_GetNumChan(Context *);
extern void *memset(void *, int, unsigned);

void adxt_stat_prep(Context *context)
{
    int device = context->device;
    void *source = context->source;
    int position = adxrna_get_num_data(device);
    int buffered = adxrna_get_num_room(device);

    if ((position >= context->limit * 2 ||
         adxsjd_get_block_samples(source) >= buffered ||
         adxsjd_get_status(context->source) == 3)) {
        if (!context->ready) {
            if (!context->paused) {
                adxrna_set_play_switch(device, 1);
                context->cursor = 0;
                context->frame = D_0036f0e0[0];
            }
            context->state = 3;
        }
        context->requested = 1;
    }

    if (adxsjd_get_status(context->source) == 3) {
        int count = ADXT_GetNumChan(context);
        int size = context->limit * count * 2;
        if (count > 0) {
            Channel **channel = context->channels;
            unsigned remaining = count;
            do {
                Range range;
                Channel *ch = *channel++;
                ch->ops->acquire(ch, 0, size, &range);
                memset(range.data, 0, range.size);
                ch->ops->submit(ch, 1, &range);
            } while (--remaining != 0);
        }
    }
}


