/* Descriptor field and callback types are provisional. */
typedef struct Entry Entry;
struct Entry {
    void *owner;
    int active;
    const unsigned char *table;
    int reserved[4];
    int first, second, third;
    int other[4];
    void (*callback)(Entry *);
    Entry *self;
};

extern unsigned char D_00382068[];
extern Entry D_003820a0[256];
extern const unsigned char D_003c3c90[];
extern void sj_lock(void), sj_unlock(void);
extern void sj_ring_default_error(Entry *), sj_ring_reset(Entry *);

Entry *sj_ring_create(int first, int second, int third)
{
    int index;
    Entry *entry;
    sj_lock();
    for (index = 0; index < 256; ++index) {
        if (D_003820a0[index].active == 0)
            break;
    }
    if (index == 256) {
        entry = 0;
    } else {
        int active = 1;
        entry = &D_003820a0[index];
        entry->active = active;
        entry->owner = D_00382068;
        entry->first = first;
        entry->second = second;
        entry->third = third;
        entry->table = D_003c3c90;
        entry->callback = sj_ring_default_error;
        entry->self = entry;
        sj_ring_reset(entry);
    }
    sj_unlock();
    return entry;
}
