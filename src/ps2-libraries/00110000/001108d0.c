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
extern void *_calloc_r(Context *, unsigned, unsigned);

/* SH3_CONTEXT 0x001107f8 */
Bigint *_Balloc(Context *context, int size_class)
{
    Bigint **lists = context->free_lists;
    Bigint *item;
    if (!lists) {
        lists = _calloc_r(context, 4, 16);
        context->free_lists = lists;
        if (!lists)
            return 0;
    }
    item = lists[size_class];
    if (item)
        lists[size_class] = item->next;
    else {
        int capacity = 1 << size_class;
        item = _calloc_r(context, 1, 20 + capacity * sizeof(unsigned));
        if (!item)
            return 0;
        item->size_class = size_class;
        item->capacity = capacity;
    }
    item->used = 0;
    item->negative = 0;
    return item;
}

extern void _Bfree(Context *, Bigint *);
extern void *memcpy(void *, const void *, unsigned);

Bigint *libc_multadd(Context *context, Bigint *number, int multiplier, unsigned carry)
{
    int used = number->used;
    unsigned *digit = number->digits;
    int i = 0;

    do {
        unsigned low = (*digit & 0xffffu) * multiplier + carry;
        unsigned high = (*digit >> 16) * multiplier + (low >> 16);
        carry = high >> 16;
        *digit++ = (high << 16) + (low & 0xffffu);
    } while (++i < used);

    if (carry) {
        if (used >= number->capacity) {
            Bigint *larger = _Balloc(context, number->size_class + 1);
            memcpy(&larger->negative, &number->negative,
                         2 * sizeof(int) + number->used * sizeof(unsigned));
            _Bfree(context, number);
            number = larger;
        }
        number->digits[used++] = carry;
        number->used = used;
    }
    return number;
}
