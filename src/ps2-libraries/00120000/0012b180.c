/* SH3_RODATA 0x003bd530 */
/* The single-statement blocks stand for the usual fdlibm word access macros. */
typedef union { double value; struct { unsigned low, high; } words; } DoubleWords;

/* Double-precision floor. The large addition is meant to raise inexact. */
double floor(double x)
{
    int i0, i1, j0;
    unsigned i, j;

    do {
        DoubleWords u;
        u.value = x;
        i0 = u.words.high;
        i1 = u.words.low;
    } while (0);
    j0 = ((i0 >> 20) & 0x7ff) - 0x3ff;
    if (j0 < 20) {
        if (j0 < 0) {
            if (0x1.7e43c8800759bp996 + x > 0.0) {
                if (i0 >= 0) {
                    i0 = i1 = 0;
                } else if (((i0 & 0x7fffffff) | i1) != 0) {
                    i0 = 0xbff00000;
                    i1 = 0;
                }
            }
        } else {
            i = 0x000fffff >> j0;
            if (((i0 & i) | i1) == 0)
                return x;
            if (0x1.7e43c8800759bp996 + x > 0.0) {
                if (i0 < 0)
                    i0 += 0x00100000 >> j0;
                i0 &= ~i;
                i1 = 0;
            }
        }
    } else if (j0 > 51) {
        if (j0 == 0x400)
            return x + x;
        return x;
    } else {
        i = 0xffffffffu >> (j0 - 20);
        if ((i1 & i) == 0)
            return x;
        if (0x1.7e43c8800759bp996 + x > 0.0) {
            if (i0 < 0) {
                if (j0 == 20) {
                    i0 += 1;
                } else {
                    j = i1 + (1 << (52 - j0));
                    if (j < (unsigned)i1)
                        i0 += 1;
                    i1 = j;
                }
            }
            i1 &= ~i;
        }
    }
    do {
        DoubleWords u;
        u.words.high = i0;
        u.words.low = i1;
        x = u.value;
    } while (0);
    return x;
}
