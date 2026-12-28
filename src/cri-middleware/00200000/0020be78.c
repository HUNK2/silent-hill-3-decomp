/* Reserve a memory-stream descriptor from the pool, fill it in and reset it.
   The pool fields and installed function signature are provisional. */
typedef struct Entry Entry;
struct Entry {
    void *owner;
    int active;
    const unsigned char *table;
    int position;
    int pending;
    int first;
    int second;
    void (*callback)(void);
    Entry *self;
};

extern unsigned char D_00381ba8[];
extern Entry D_00381be0[32];
extern const unsigned char D_003c3c50[];
extern void sj_mem_default_error(void);
extern void sj_mem_reset(Entry *);

Entry *sj_mem_create(int first, int second)
{
    int index;
    Entry *entry;

    for (index = 0; index < 32; ++index) {
        if (D_00381be0[index].active == 0)
            break;
    }
    if (index == 32)
        return 0;

    entry = &D_00381be0[index];
    entry->active = 1;
    entry->owner = D_00381ba8;
    entry->first = first;
    entry->second = second;
    entry->table = D_003c3c50;
    entry->callback = sj_mem_default_error;
    entry->self = entry;
    sj_mem_reset(entry);
    return entry;
}
