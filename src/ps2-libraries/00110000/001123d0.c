/* Infinity test for a double, laid out like the usual fdlibm source.
   The single-statement block stands for its word access macro. */
typedef union {
    double value;
    struct {
        unsigned low;
        unsigned high;
    } words;
} DoubleWords;

int isinf(double value)
{
    int high, low;

    do {
        DoubleWords bits;
        bits.value = value;
        high = bits.words.high;
        low = bits.words.low;
    } while (0);
    high &= 0x7fffffff;
    high |= (unsigned)(low | -low) >> 31;
    high = 0x7ff00000 - high;
    return 1 - (int)((unsigned)(high | -high) >> 31);
}
