/* newlib sf_floor.c with the math-private word macros written out. The
   zero test treats denormals as zero, as on the EE. */
typedef union {
    float value;
    unsigned int word;
} FloatShape;

float floorf(float x)
{
    const float huge = 1.0e30;
    int i0, j0;
    unsigned int i, ix;

    do {
        FloatShape gf_u;
        gf_u.value = x;
        i0 = gf_u.word;
    } while (0);
    ix = i0 & 0x7fffffff;
    j0 = (ix >> 23) - 0x7f;
    if (j0 < 23) {
        if (j0 < 0) {
            if (huge + x > (float)0.0) {
                if (i0 >= 0)
                    i0 = 0;
                else if (!(ix < 0x00800000))
                    i0 = 0xbf800000;
            }
        } else {
            i = 0x007fffff >> j0;
            if ((i0 & i) == 0)
                return x;
            if (huge + x > (float)0.0) {
                if (i0 < 0)
                    i0 += 0x00800000 >> j0;
                i0 &= ~i;
            }
        }
    } else {
        return x;
    }
    do {
        FloatShape sf_u;
        sf_u.word = i0;
        x = sf_u.value;
    } while (0);
    return x;
}
