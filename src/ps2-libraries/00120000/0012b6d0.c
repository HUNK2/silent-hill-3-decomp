/* Single-precision ceiling for finite inputs, in the usual fdlibm layout.
   The word access macros keep their conventional single-statement wrapper. */
typedef union { float value; int word; } FloatWord;

float ceilf(float x)
{
    int word, exponent;
    unsigned i, magnitude;

    do {
        FloatWord input;
        input.value = x;
        word = input.word;
    } while (0);
    magnitude = word & 0x7fffffff;
    exponent = (magnitude >> 23) - 127;
    if (exponent < 23) {
        if (exponent < 0) {
            if (0x1.93e592p99f + x > 0.0f) {
                if (word < 0)
                    word = 0x80000000;
                else if (!(magnitude < 0x00800000))
                    word = 0x3f800000;
            }
        } else {
            i = 0x007fffff >> exponent;
            if ((word & i) == 0)
                return x;
            if (0x1.93e592p99f + x > 0.0f) {
                if (word > 0)
                    word += 0x00800000 >> exponent;
                word &= ~i;
            }
        }
    } else {
        return x;
    }
    do {
        FloatWord output;
        output.word = word;
        x = output.value;
    } while (0);
    return x;
}
