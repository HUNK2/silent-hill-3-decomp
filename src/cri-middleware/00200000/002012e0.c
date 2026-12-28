typedef struct {
    int active, index, count, offset;
    char reserved0[0x18];
    char state[8];
    short first, second;
    char reserved1[8];
} Entry;

extern Entry D_00378228[16];
extern void *memset(void *, int, unsigned);
extern void adx_calc_coefficients(int, int, short *, short *);

Entry *adxdec_create(void)
{
    int index;
    Entry *entry;
    for (index = 0; index < 16; ++index) {
        if (D_00378228[index].active == 0)
            break;
    }
    if (index == 16)
        return 0;
    entry = &D_00378228[index];
    memset(entry, 0, sizeof(*entry));
    entry->active = 1;
    entry->index = index;
    entry->count = 0;
    entry->offset = 0;
    adx_calc_coefficients(500, 44100, &entry->first, &entry->second);
    memset(entry->state, 0, sizeof(entry->state));
    return entry;
}
