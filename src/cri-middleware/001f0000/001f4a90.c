typedef struct Entry Entry;
struct Entry {
    short active;
    char reserved0[6];
    void *stream;
    char reserved1[0x2c];
    int first, second, third, fourth;
    char reserved2[0x30];
    void (*start)(Entry *);
    Entry *startContext;
    void (*stop)(Entry *);
    Entry *stopContext;
    char reserved3[0x40];
};

extern Entry D_0036b8f8[16];
extern void *memset(void *, int, unsigned);
extern void *adxdec_create(void);
extern void adxb_destroy(Entry *);
extern void adxb_get_default_output(Entry *);
extern void adxb_add_default_output(Entry *);

Entry *adxb_create(int first, int second, int third, int fourth)
{
    int index;
    Entry *entry;
    for (index = 0; index < 16; ++index) {
        if (!D_0036b8f8[index].active)
            break;
    }
    if (index == 16)
        return 0;
    entry = &D_0036b8f8[index];
    memset(entry, 0, sizeof(*entry));
    entry->active = 1;
    entry->stream = adxdec_create();
    if (!entry->stream) {
        adxb_destroy(entry);
        return 0;
    }
    entry->first = first;
    entry->second = second;
    entry->third = third;
    entry->fourth = fourth;
    entry->start = adxb_get_default_output;
    entry->startContext = entry;
    entry->stop = adxb_add_default_output;
    entry->stopContext = entry;
    return entry;
}
