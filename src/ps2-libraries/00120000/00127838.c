/* newlib e_atan2f.c with the math-private word macros written out.
 * The EE build has no NaN or infinity cases. FUN_0012b440 is atanf and
 * FUN_0012b880 is fabsf. */
typedef union {
    float value;
    unsigned int word;
} FloatShape;

extern float fabsf(float);
extern float atanf(float);

float __ieee754_atan2f(float y, float x)
{
    const float
        tiny = 1.0e-30f,
        pi_o_2 = 0x1.921fb4p+0f,
        pi = 0x1.921fb4p+1f,
        pi_lo = 0x1.4442d0p-23f;
    float z;
    int k, m, hx, hy, ix, iy;

    do {
        FloatShape gf_u;
        gf_u.value = x;
        hx = gf_u.word;
    } while (0);
    ix = hx & 0x7fffffff;
    do {
        FloatShape gf_u;
        gf_u.value = y;
        hy = gf_u.word;
    } while (0);
    iy = hy & 0x7fffffff;
    if (hx == 0x3f800000)
        return atanf(y);
    m = ((hy >> 31) & 1) | ((hx >> 30) & 2);

    if (iy < 0x00800000) {
        switch (m) {
        case 0:
        case 1:
            return y;
        case 2:
            return pi + tiny;
        case 3:
            return -pi - tiny;
        }
    }
    if (ix < 0x00800000)
        return (hy < 0) ? -pi_o_2 - tiny : pi_o_2 + tiny;

    k = (iy - ix) >> 23;
    if (k > 60)
        z = pi_o_2 + 0.5f * pi_lo;
    else if (hx < 0 && k < -60)
        z = 0.0f;
    else
        z = atanf(fabsf(y / x));
    switch (m) {
    case 0:
        return z;
    case 1:
        {
            unsigned int zh;
            do {
                FloatShape gf_u;
                gf_u.value = z;
                zh = gf_u.word;
            } while (0);
            do {
                FloatShape sf_u;
                sf_u.word = zh ^ 0x80000000;
                z = sf_u.value;
            } while (0);
        }
        return z;
    case 2:
        return pi - (z - pi_lo);
    default:
        return (z - pi_lo) - pi;
    }
}
