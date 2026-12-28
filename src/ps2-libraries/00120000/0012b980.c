/* The single-statement blocks stand for the usual fdlibm word access macros. */
typedef union { float value; int word; } FloatWord;

extern int __ieee754_rem_pio2f(float, float *);
extern float __kernel_cosf(float, float);
extern float __kernel_sinf(float, float, int);

/* Single-precision sine. */
float sinf(float x)
{
    float y[2], z = 0.0f;
    int n, ix;

    do {
        FloatWord u;
        u.value = x;
        ix = u.word;
    } while (0);
    ix &= 0x7fffffff;
    if (ix <= 0x3f490fd8)
        return __kernel_sinf(x, z, 0);
    n = __ieee754_rem_pio2f(x, y);
    switch (n & 3) {
    case 0:
        return __kernel_sinf(y[0], y[1], 1);
    case 1:
        return __kernel_cosf(y[0], y[1]);
    case 2:
        return -__kernel_sinf(y[0], y[1], 1);
    default:
        return -__kernel_cosf(y[0], y[1]);
    }
}
