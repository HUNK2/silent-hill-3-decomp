/* Provisional layout for the allocation context and reusable digit buffer. */
typedef struct Bigint {
    struct Bigint *next;
    int size_class;
    int capacity;
    int negative;
    int used;
    unsigned digits[1];
} Bigint;
typedef struct {
    char reserved[0x4c];
    Bigint **free_lists;
} Context;
extern void *FUN_0010d380(Context *, unsigned, unsigned);

Bigint *FUN_001107f8(Context *context, int size_class)
{
    Bigint **lists = context->free_lists;
    Bigint *item;
    if (!lists) {
        lists = FUN_0010d380(context, 4, 16);
        context->free_lists = lists;
        if (!lists)
            return 0;
    }
    item = lists[size_class];
    if (item)
        lists[size_class] = item->next;
    else {
        int capacity = 1 << size_class;
        item = FUN_0010d380(context, 1, 20 + capacity * sizeof(unsigned));
        if (!item)
            return 0;
        item->size_class = size_class;
        item->capacity = capacity;
    }
    item->used = 0;
    item->negative = 0;
    return item;
}
