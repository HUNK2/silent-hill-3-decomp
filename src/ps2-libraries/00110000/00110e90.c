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
    char reserved[0x48];
    Bigint *powers;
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
/* SH3_CONTEXT 0x00110c48 */
Bigint *libc_i2b(Context *context,int value)
{ Bigint *result=_Balloc(context,1); result->digits[0]=value; result->used=1; return result; }

extern int D_003bb6b4[];
extern Bigint *libc_multadd(Context *, Bigint *, int, unsigned);

extern Bigint *libc_multiply(Context *, Bigint *, Bigint *);
extern void _Bfree(Context *, Bigint *);

Bigint *libc_pow5mult(Context *context, Bigint *number, int exponent)
{
    Bigint *power, *next, *product;
    int small = exponent & 3;
    if (small)
        number = libc_multadd(context, number, D_003bb6b4[small], 0);
    exponent >>= 2;
    if (!exponent)
        return number;
    power = context->powers;
    if (!power) {
        power = context->powers = libc_i2b(context, 625);
        power->next = 0;
    }
    for (;;) {
        if (exponent & 1) {
            product = libc_multiply(context, number, power);
            _Bfree(context, number);
            number = product;
        }
        exponent >>= 1;
        if (!exponent)
            break;
        next = power->next;
        if (!next) {
            next = power->next = libc_multiply(context, power, power);
            next->next = 0;
        }
        power = next;
    }
    return number;
}
