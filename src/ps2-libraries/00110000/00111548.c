/* Unpack a double into a big integer, following the usual mprec layout. */
typedef struct {
    int fields[4], used;
    unsigned digits[1];
} Bigint;

typedef union {
    double value;
    struct {
        unsigned low, high;
    } words;
} DoubleWords;

typedef struct Context Context;
extern Bigint *_Balloc(Context *, int);
extern int libc_lo0bits(unsigned *);
extern int libc_hi0bits(unsigned);

Bigint *libc_d2b(Context *context, double value, int *exponent, int *bits)
{
    DoubleWords d;
    Bigint *b;
    int de, i, k;
    unsigned *x, y, z;

    d.value = value;
    b = _Balloc(context, 1);
    x = b->digits;

    z = d.words.high & 0xfffff;
    d.words.high &= 0x7fffffff;
    de = (int)(d.words.high >> 20);
    if (de)
        z |= 0x100000;
    if (d.words.low) {
        y = d.words.low;
        k = libc_lo0bits(&y);
        if (k) {
            x[0] = y | z << (32 - k);
            z >>= k;
        } else {
            x[0] = y;
        }
        i = b->used = (x[1] = z) ? 2 : 1;
    } else {
        k = libc_lo0bits(&z);
        x[0] = z;
        i = b->used = 1;
        k += 32;
    }
    if (de) {
        *exponent = de - 1023 - 52 + k;
        *bits = 53 - k;
    } else {
        *exponent = de - 1023 - 52 + 1 + k;
        *bits = 32 * i - libc_hi0bits(x[i - 1]);
    }
    return b;
}
