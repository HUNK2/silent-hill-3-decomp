/* newlib sf_tan.c: single-precision tangent. */
typedef union { float value; unsigned int word; } FloatShape;

extern int __ieee754_rem_pio2f(float, float *);
extern float __kernel_tanf(float, float, int);

float tanf(float x)
{
    float y[2], z = 0.0f;
    int n, ix;

    do {
        FloatShape shape;
        shape.value = x;
        ix = shape.word;
    } while (0);

    ix &= 0x7fffffff;
    if (ix <= 0x3f490fda) {
        return __kernel_tanf(x, z, 1);
    } else {
        n = __ieee754_rem_pio2f(x, y);
        return __kernel_tanf(y[0], y[1], 1 - ((n & 1) << 1));
    }
}
