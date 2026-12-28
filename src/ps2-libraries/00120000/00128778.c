/* The single-statement blocks stand for the usual fdlibm word access macros. */
typedef union { float value; int word; } FloatWord;

/* Single-precision square root, generated bit by bit. */
float __ieee754_sqrtf(float x)
{
    float z;
    unsigned r, hx;
    int ix, s, q, m, t, i;

    do {
        FloatWord u;
        u.value = x;
        ix = u.word;
    } while (0);
    hx = ix & 0x7fffffff;
    if (hx < 0x00800000)
        return x;
    if (ix < 0)
        return (x - x) / (x - x);

    m = ix >> 23;
    if (0) {
        for (i = 0; (ix & 0x00800000) == 0; i++)
            ix <<= 1;
        m -= i - 1;
    }
    m -= 127;
    ix = (ix & 0x007fffff) | 0x00800000;
    if (m & 1)
        ix += ix;
    m >>= 1;

    ix += ix;
    q = s = 0;
    r = 0x01000000;
    while (r != 0) {
        t = s + r;
        if (t <= ix) {
            s = t + r;
            ix -= t;
            q += r;
        }
        ix += ix;
        r >>= 1;
    }

    if (ix != 0)
        q += q & 1;
    ix = (q >> 1) + 0x3f000000;
    ix += m << 23;
    do {
        FloatWord u;
        u.word = ix;
        z = u.value;
    } while (0);
    return z;
}
