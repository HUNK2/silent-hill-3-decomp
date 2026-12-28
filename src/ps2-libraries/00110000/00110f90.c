typedef struct Bigint {
    struct Bigint *next;
    int size_class, capacity, negative, used;
    unsigned digits[1];
} Bigint;

typedef struct Context Context;
extern Bigint *_Balloc(Context *, int);
extern void _Bfree(Context *, Bigint *);

Bigint *libc_lshift(Context *context, Bigint *number, int shift)
{
    int whole = shift >> 5;
    int size_class = number->size_class;
    int used = whole + number->used + 1;
    int capacity = number->capacity;
    Bigint *shifted;
    unsigned *out, *in, *end;

    for (; capacity < used; capacity <<= 1)
        ++size_class;
    shifted = _Balloc(context, size_class);
    out = shifted->digits;
    for (capacity = 0; capacity < whole; ++capacity)
        *out++ = 0;
    in = number->digits;
    end = in + number->used;
    if ((shift &= 31) != 0) {
        unsigned carry = 0;
        size_class = 32 - shift;
        do {
            *out++ = (*in << shift) | carry;
            carry = *in++ >> size_class;
        } while (in < end);
        if ((*out = carry) != 0)
            ++used;
    } else {
        do {
            *out++ = *in++;
        } while (in < end);
    }
    shifted->used = used - 1;
    _Bfree(context, number);
    return shifted;
}



