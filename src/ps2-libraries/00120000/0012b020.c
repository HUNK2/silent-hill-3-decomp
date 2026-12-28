/* The single-statement blocks stand for the usual fdlibm word access macros. */
typedef union { double value; struct { unsigned low, high; } words; } DoubleWords;

extern int __ieee754_rem_pio2(double, double *);
extern double __kernel_cos(double, double);
extern double __kernel_sin(double, double, int);

/* Double-precision cosine. */
double cos(double x)
{
    double y[2], z = 0.0;
    int n, ix;

    do {
        DoubleWords u;
        u.value = x;
        ix = u.words.high;
    } while (0);
    ix &= 0x7fffffff;
    if (ix <= 0x3fe921fb)
        return __kernel_cos(x, z);
    else if (ix >= 0x7ff00000)
        return x - x;
    n = __ieee754_rem_pio2(x, y);
    switch (n & 3) {
    case 0:
        return __kernel_cos(y[0], y[1]);
    case 1:
        return -__kernel_sin(y[0], y[1], 1);
    case 2:
        return -__kernel_cos(y[0], y[1]);
    default:
        return __kernel_sin(y[0], y[1], 1);
    }
}
