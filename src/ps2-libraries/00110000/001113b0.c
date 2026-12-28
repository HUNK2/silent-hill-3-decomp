typedef struct {
    int fields[4], used;
    unsigned digits[1];
} Bigint;

typedef union {
    double value;
    struct {
        unsigned low, high;
    } words;
} DoubleWord;

extern int libc_hi0bits(unsigned);

/* Normalize the most significant words to a double and return its bit length separately. */
double libc_b2d(const Bigint *number, int *bits)
{
    const unsigned *base = number->digits;
    const unsigned *cursor = base + number->used;
    unsigned high = *--cursor;
    int zeros = libc_hi0bits(high);
    DoubleWord result;
    *bits = 32 - zeros;

    if (zeros < 11) {
        unsigned next;
        result.words.high = 0x3ff00000u | (high >> (11 - zeros));
        next = cursor > base ? *--cursor : 0;
        result.words.low = (high << (21 + zeros)) | (next >> (11 - zeros));
    } else {
        unsigned next = cursor > base ? *--cursor : 0;
        if ((zeros -= 11) != 0) {
            result.words.high = 0x3ff00000u | (high << zeros) | (next >> (32 - zeros));
            high = cursor > base ? *--cursor : 0;
            result.words.low = (next << zeros) | (high >> (32 - zeros));
        } else {
            result.words.high = 0x3ff00000u | high;
            result.words.low = next;
        }
    }
    return result.value;
}

