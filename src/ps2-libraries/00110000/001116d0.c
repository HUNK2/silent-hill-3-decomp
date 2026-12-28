typedef struct { int fields[4], used; } Bigint;
typedef union {
    double value;
    struct { unsigned low; int high; } words;
} DoubleWord;

extern double libc_b2d(const Bigint *, int *);

double libc_ratio(const Bigint *numerator, const Bigint *denominator)
{
    DoubleWord left, right;
    int left_bits, right_bits, shift;
    left.value = libc_b2d(numerator, &left_bits);
    right.value = libc_b2d(denominator, &right_bits);
    shift = left_bits - right_bits + 32 * (numerator->used - denominator->used);
    if (shift > 0)
        left.words.high += shift << 20;
    else
        right.words.high -= shift << 20;
    return left.value / right.value;
}
