typedef union {
    double value;
    struct {
        unsigned low;
        int high;
    } words;
} DoubleWord;

/* Build the spacing corresponding to the input's binary exponent. */
double libc_ulp(double value)
{
    DoubleWord input, spacing;
    int exponent;
    input.value = value;
    exponent = (input.words.high & 0x7ff00000) - (52 << 20);
    if (exponent > 0) {
        spacing.words.high = exponent;
        spacing.words.low = 0;
    } else {
        exponent = -exponent >> 20;
        if (exponent < 20) {
            spacing.words.high = 0x80000 >> exponent;
            spacing.words.low = 0;
        } else {
            unsigned low;
            exponent -= 20;
            spacing.words.high = 0;
            if (exponent < 31)
                low = 1u << (31 - exponent);
            else
                low = 1;
            spacing.words.low = low;
        }
    }
    return spacing.value;
}


