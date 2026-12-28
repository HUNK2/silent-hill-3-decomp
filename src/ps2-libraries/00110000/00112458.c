/* SH3_RODATA 0x003bb808 */
/* The do/while blocks are the expanded fdlibm word-access macros. */
/* scalbn from the fdlibm-derived C library: x * 2**n by exponent manipulation. */
typedef union {
    double value;
    struct {
        unsigned int low;
        unsigned int high;
    } words;
} DoubleWords;


extern double copysign(double, double);

double scalbn(double x, int n)
{
    int k;
    int hx;
    int lx;

    do {
        DoubleWords ew_u;
        ew_u.value = x;
        hx = ew_u.words.high;
        lx = ew_u.words.low;
    } while (0);
    k = (hx & 0x7ff00000) >> 20;
    if (k == 0) {
        if ((lx | (hx & 0x7fffffff)) == 0) {
            return x;
        }
        x *= 18014398509481984.0;
        do {
            DoubleWords gh_u;
            gh_u.value = x;
            hx = gh_u.words.high;
        } while (0);
        k = ((hx & 0x7ff00000) >> 20) - 54;
        if (n < -50000) {
            return 1.0e-300 * x;
        }
    }
    if (k == 0x7ff) {
        return x + x;
    }
    k = k + n;
    if (k > 0x7fe) {
        return 1.0e+300 * copysign(1.0e+300, x);
    }
    if (k > 0) {
        do {
        DoubleWords sh_u;
        sh_u.value = x;
        sh_u.words.high = (hx & 0x800fffff) | (k << 20);
        x = sh_u.value;
    } while (0);
        return x;
    }
    if (k <= -54) {
        if (n > 50000) {
            return 1.0e+300 * copysign(1.0e+300, x);
        } else {
            return 1.0e-300 * copysign(1.0e-300, x);
        }
    }
    k += 54;
    do {
        DoubleWords sh_u;
        sh_u.value = x;
        sh_u.words.high = (hx & 0x800fffff) | (k << 20);
        x = sh_u.value;
    } while (0);
    return x * 5.55111512312578270212e-17;
}
