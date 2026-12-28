/* newlib s_copysign.c with the math-private word macros written out. */
typedef union {
    double value;
    struct {
        unsigned int lsw;
        unsigned int msw;
    } parts;
} DoubleShape;

double copysign(double x, double y)
{
    unsigned int hx, hy;

    do {
        DoubleShape gh_u;
        gh_u.value = x;
        hx = gh_u.parts.msw;
    } while (0);
    do {
        DoubleShape gh_u;
        gh_u.value = y;
        hy = gh_u.parts.msw;
    } while (0);
    do {
        DoubleShape sh_u;
        sh_u.value = x;
        sh_u.parts.msw = (hx & 0x7fffffff) | (hy & 0x80000000);
        x = sh_u.value;
    } while (0);
    return x;
}
