/* Pool slots are 48 bytes. Fields not read here remain opaque. */
typedef struct Slot {
    void *shared;
    signed char used;
    unsigned char mode;
    unsigned char reserved0[2];
    const void *defaults;
    void *buffer;
    int blocks;
    unsigned char reserved1[20];
    void (*idle)(void);
    void *context;
} Slot;

extern Slot D_003860d8[];
extern unsigned char D_003860a0[];
extern unsigned char D_003c3ca0[];
extern void sj_uni_default_error(void);
extern void sj_uni_reset(Slot *);

Slot *sj_uni_create(int mode, void *buffer, int size)
{
    int index = 0;
    Slot *slot;
    while (index < 64 && D_003860d8[index].used)
        ++index;
    if (index == 64)
        return 0;
    slot = &D_003860d8[index];
    slot->used = 1;
    slot->shared = D_003860a0;
    slot->mode = mode;
    slot->defaults = D_003c3ca0;
    slot->buffer = buffer;
    slot->blocks = size / 16;
    slot->idle = sj_uni_default_error;
    slot->context = slot;
    sj_uni_reset(slot);
    return slot;
}
