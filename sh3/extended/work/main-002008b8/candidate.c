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
extern int FUN_001fbc98(int), FUN_001fbcb0(int);
extern int FUN_001fcb50(void *), FUN_001fc0d0(void *);
extern void FUN_001fbc68(int, int);
extern int FUN_001fed68(Context *);
extern void *FUN_00110668(void *, int, unsigned);

void FUN_002008b8(Context *context)
{
    int device = context->device;
    void *source = context->source;
    int position = FUN_001fbc98(device);
    int buffered = FUN_001fbcb0(device);

    if ((position >= context->limit * 2 ||
         FUN_001fcb50(source) >= buffered ||
         FUN_001fc0d0(context->source) == 3)) {
        if (!context->ready) {
            if (!context->paused) {
                FUN_001fbc68(device, 1);
                context->cursor = 0;
                context->frame = D_0036f0e0[0];
            }
            context->state = 3;
        }
        context->requested = 1;
    }

    if (FUN_001fc0d0(context->source) == 3) {
        int count = FUN_001fed68(context);
        int size = context->limit * count * 2;
        if (count > 0) {
            Channel **channel = context->channels;
            unsigned remaining = count;
            do {
                Range range;
                Channel *ch = *channel++;
                ch->ops->acquire(ch, 0, size, &range);
                FUN_00110668(range.data, 0, range.size);
                ch->ops->submit(ch, 1, &range);
            } while (--remaining != 0);
        }
    }
}


