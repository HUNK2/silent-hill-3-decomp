/* Double-precision absolute value, laid out like the usual fdlibm source.
   Each single-statement block stands for its high-word access macro. */
typedef union {
    double value;
    struct {
        unsigned low;
        unsigned high;
    } words;
} DoubleWords;

double fabs(double value)
{
    unsigned high;

    do {
        DoubleWords bits;
        bits.value = value;
        high = bits.words.high;
    } while (0);
    do {
        DoubleWords bits;
        bits.value = value;
        bits.words.high = high & 0x7fffffff;
        value = bits.value;
    } while (0);
    return value;
}
