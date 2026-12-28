typedef struct Bigint {
    struct Bigint *next;
    int size_class, capacity, negative, used;
    unsigned digits[1];
} Bigint;
typedef struct Context Context;

extern Bigint *_Balloc(Context *, int);
extern int __mcmp(const Bigint *, const Bigint *);

Bigint *__mdiff(Context *context, const Bigint *a, const Bigint *b)
{
    int sign = __mcmp(a, b);
    Bigint *result;
    const unsigned *pa, *pb, *end_a, *end_b;
    unsigned *out;
    int borrow, used, low, high;

    if (!sign) {
        result = _Balloc(context, 0);
        result->used = 1;
        result->digits[0] = 0;
        return result;
    }
    if (sign < 0) {
        result = (Bigint *)a;
        a = b;
        b = result;
        sign = 1;
    } else
        sign = 0;
    result = _Balloc(context, a->size_class);
    result->negative = sign;
    pa = a->digits;
    pb = b->digits;
    out = result->digits;
    borrow = 0;
    used = a->used;
    end_a = pa + used;
    end_b = pb + b->used;

    do {
        low = (int)(*pa & 0xffffu) - (int)(*pb & 0xffffu) + borrow;
        borrow = low >> 16;
        high = (int)(*pa++ >> 16) - (int)(*pb++ >> 16) + borrow;
        borrow = high >> 16;
        ((unsigned short *)out)[0] = (unsigned short)low;
        ((unsigned short *)out)[1] = (unsigned short)high;
        ++out;
    } while (pb < end_b);
    while (pa < end_a) {
        low = (int)(*pa & 0xffffu) + borrow;
        borrow = low >> 16;
        high = (int)(*pa++ >> 16) + borrow;
        borrow = high >> 16;
        ((unsigned short *)out)[0] = (unsigned short)low;
        ((unsigned short *)out)[1] = (unsigned short)high;
        ++out;
    }
    while (!*--out)
        --used;
    result->used = used;
    return result;
}


