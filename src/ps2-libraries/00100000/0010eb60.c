typedef struct { int fields[22]; } Entry;
typedef struct {
    int used, count;
    Entry *entries;
} Table;

extern Table *_malloc_r(int, unsigned);
extern void *memset(void *, int, unsigned);

Table *__sfmoreglue(int arena, int count)
{
    unsigned bytes = (unsigned)count * sizeof(Entry);
    Table *table = _malloc_r(arena, bytes + sizeof(Table));
    Entry *entries;
    if (!table) return 0;
    entries = (Entry *)(table + 1);
    table->count = count;
    table->used = 0;
    table->entries = entries;
    memset(entries, 0, bytes);
    return table;
}


