typedef struct Bigint {
    struct Bigint *next;
    int size_class, capacity, negative, used;
    unsigned digits[1];
} Bigint;

typedef struct Context Context;
extern Bigint *_Balloc(Context *, int);
extern Bigint *libc_multadd(Context *, Bigint *, int, unsigned);

/* Convert decimal digits, skipping the radix point after the leading digits. */
Bigint *libc_s2b(Context *context, const char *digits,
                     int leading, int total, unsigned seed)
{
    int needed = (total + 8) / 9;
    int capacity = 1;
    int size_class = 0;
    int i;
    Bigint *number;
    for (; capacity < needed; capacity <<= 1)
        ++size_class;
    number = _Balloc(context, size_class);
    number->digits[0] = seed;
    number->used = 1;
    i = 9;
    if (leading > 9) {
        digits += 9;
        do {
            number = libc_multadd(context, number, 10, *digits++ - '0');
        } while (++i < leading);
        ++digits;
    } else {
        digits += 10;
    }
    for (; i < total; ++i)
        number = libc_multadd(context, number, 10, *digits++ - '0');
    return number;
}
