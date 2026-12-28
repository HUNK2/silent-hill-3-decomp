/* fdlibm __ieee754_fmodf, built for a float format without denormals,
   infinities or NaNs, so only the tiny-divisor test remains. */
typedef union {
    float value;
    unsigned word;
} ieee_float_shape_type;

extern const float D_003bcdb8[2]; /* Zero[] = { 0.0f, -0.0f } */

float __ieee754_fmodf(float x, float y)
{
    int n, hx, hy, hz, ix, iy, sx, i;

    do { ieee_float_shape_type gf_u; gf_u.value = (x); (hx) = gf_u.word; } while (0);
    do { ieee_float_shape_type gf_u; gf_u.value = (y); (hy) = gf_u.word; } while (0);
    sx = hx & 0x80000000;   /* sign of x */
    hx ^= sx;               /* |x| */
    hy &= 0x7fffffff;       /* |y| */

    /* y = 0 */
    if (hy < 0x00800000)
        return (x * y) / (x * y);
    if (hx < hy)
        return x;           /* |x| < |y| return x */
    if (hx == hy)
        return D_003bcdb8[(unsigned)sx >> 31];

    /* newlib tests FLT_UWORD_IS_SUBNORMAL(hx) and (hy) here. That macro is
       defined as 0 for formats without denormals (_FLT_NO_DENORMALS). */
    if (0) {
        for (ix = -126, i = (hx << 8); i > 0; i <<= 1)
            ix -= 1;
    } else
        ix = (hx >> 23) - 127;  /* ilogb(x) */
    if (0) {
        for (iy = -126, i = (hy << 8); i >= 0; i <<= 1)
            iy -= 1;
    } else
        iy = (hy >> 23) - 127;  /* ilogb(y) */

    /* set up {hx,lx}, {hy,ly} and align y to x */
    if (ix >= -126) {
        hx = 0x00800000 | (0x007fffff & hx);
    } else {
        n = -126 - ix;
        hx = hx << n;
    }
    if (iy >= -126) {
        hy = 0x00800000 | (0x007fffff & hy);
    } else {
        n = -126 - iy;
        hy = hy << n;
    }

    /* fix point fmod */
    n = ix - iy;
    while (n--) {
        hz = hx - hy;
        if (hz < 0) {
            hx = hx + hx;
        } else {
            if (hz == 0)
                return D_003bcdb8[(unsigned)sx >> 31];
            hx = hz + hz;
        }
    }
    hz = hx - hy;
    if (hz >= 0) {
        hx = hz;
    }

    /* convert back to floating value and restore the sign */
    if (hx == 0)
        return D_003bcdb8[(unsigned)sx >> 31];
    while (hx < 0x00800000) { /* normalize x */
        hx = hx + hx;
        iy -= 1;
    }
    if (iy >= -126) {       /* normalize output */
        hx = ((hx - 0x00800000) | ((iy + 127) << 23));
        do { ieee_float_shape_type sf_u; sf_u.word = (hx | sx); (x) = sf_u.value; } while (0);
    } else {
        n = -126 - iy;
        hx >>= n;
        do { ieee_float_shape_type sf_u; sf_u.word = (hx | sx); (x) = sf_u.value; } while (0);
    }
    return x;
}
