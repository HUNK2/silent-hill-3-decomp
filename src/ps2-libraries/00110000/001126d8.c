/* The single-statement blocks stand for the usual fdlibm word access macros. */
typedef union { float value; int word; } FloatWord;

extern float copysignf(float, float);

/* Scale a float by a power of two. */
float scalbnf(float x, int n)
{
    int k, ix;
    unsigned hx;

    do {
        FloatWord u;
        u.value = x;
        ix = u.word;
    } while (0);
    hx = ix & 0x7fffffff;
    k = hx >> 23;
    if (hx < 0x00800000)
        return x;
    k = k + n;
    if (k > 255)
        return 0x1.93e592p99f * copysignf(0x1.93e592p99f, x);
    if (k > 0) {
        do {
            FloatWord u;
            u.word = (ix & 0x807fffff) | (k << 23);
            x = u.value;
        } while (0);
        return x;
    }
    if (n > 50000)
        return 0x1.93e592p99f * copysignf(0x1.93e592p99f, x);
    return 0x1.4484bep-100f * copysignf(0x1.4484bep-100f, x);
}
