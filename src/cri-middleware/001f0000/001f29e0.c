typedef struct {
    signed char active, state, channels, reserved;
    void *stream[2], *buffer[2];
    int offset[2];
    int count, rate;
    float current, target;
    int pending;
} Entry;

extern Entry D_0036b548[8];
extern void cri_lock_enter(void), cri_lock_leave(void);

Entry *cri_peak_meter_create(int count, void **streams, void **buffers)
{
    int slot;
    Entry *entry;
    for (slot = 0; slot < 8; ++slot) {
        if (!D_0036b548[slot].active)
            break;
    }
    if (slot == 8)
        return 0;
    cri_lock_enter();
    entry = &D_0036b548[slot];
    entry->channels = count;
    {
        int i;
        for (i = 0; i < count; ++i) {
            entry->offset[i] = 0;
            entry->stream[i] = streams[i];
            entry->buffer[i] = buffers[i];
        }
    }
    {
        volatile Entry *config = entry;
        config->rate = 44100;
        config->count = count;
        config->target = 0.0999999940395355224609375f;
        config->active = 1;
        config->state = 0;
        config->pending = 0;
        config->current = 0.0999999940395355224609375f;
    }
    cri_lock_leave();
    return entry;
}

