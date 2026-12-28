/* GNU libgcc2.c 64-bit division from 32-bit words, with the longlong.h macros
   written out. __moddi3. D_003bc510 is __clz_tab. */
typedef union {
    long long ll;
    struct { int low, high; } s;
} DWunion;

extern const unsigned char D_003bc510[];

static inline long long negdi2(long long u)
{
    DWunion w;
    DWunion uu;

    uu.ll = u;
    w.s.low = -uu.s.low;
    w.s.high = -uu.s.high - ((unsigned int)w.s.low > 0);
    return w.ll;
}

static inline unsigned long long udivmoddi4(unsigned long long n, unsigned long long d, unsigned long long *rp)
{
    DWunion ww;
    DWunion nn, dd;
    DWunion rr;
    unsigned int d0, d1, n0, n1, n2;
    unsigned int q0, q1;
    unsigned int b, bm;

    nn.ll = n;
    dd.ll = d;

    d0 = dd.s.low;
    d1 = dd.s.high;
    n0 = nn.s.low;
    n1 = nn.s.high;

    if (d1 == 0) {
        if (d0 > n1) {
            /* 0q = nn / 0D */
            do {
        unsigned int __xr = (d0);
        unsigned int __a;

        __a = __xr < ((unsigned int)1 << 2 * 8)
            ? (__xr < ((unsigned int)1 << 8) ? 0 : 8)
            : (__xr < ((unsigned int)1 << 3 * 8) ? 2 * 8 : 3 * 8);
        (bm) = 32 - (D_003bc510[__xr >> __a] + __a);
    } while (0);

            if (bm != 0) {
                /* Normalize so the top bit of the denominator is set. */
                d0 = d0 << bm;
                n1 = (n1 << bm) | (n0 >> (32 - bm));
                n0 = n0 << bm;
            }

            do {
        unsigned int __d1, __d0, __q1, __q0;
        unsigned int __r1, __r0, __m;
        __d1 = ((unsigned int)(d0) >> (32 / 2));
        __d0 = ((unsigned int)(d0) & (((unsigned int)1 << (32 / 2)) - 1));

        __r1 = (n1) % __d1;
        __q1 = (n1) / __d1;
        __m = (unsigned int)__q1 * __d0;
        __r1 = __r1 * ((unsigned int)1 << (32 / 2)) | ((unsigned int)(n0) >> (32 / 2));
        if (__r1 < __m) {
            __q1--, __r1 += (d0);
            if (__r1 >= (d0))
                if (__r1 < __m)
                    __q1--, __r1 += (d0);
        }
        __r1 -= __m;

        __r0 = __r1 % __d1;
        __q0 = __r1 / __d1;
        __m = (unsigned int)__q0 * __d0;
        __r0 = __r0 * ((unsigned int)1 << (32 / 2)) | ((unsigned int)(n0) & (((unsigned int)1 << (32 / 2)) - 1));
        if (__r0 < __m) {
            __q0--, __r0 += (d0);
            if (__r0 >= (d0))
                if (__r0 < __m)
                    __q0--, __r0 += (d0);
        }
        __r0 -= __m;

        (q0) = (unsigned int)__q1 * ((unsigned int)1 << (32 / 2)) | __q0;
        (n0) = __r0;
    } while (0);
            q1 = 0;
            /* Remainder in n0 >> bm. */
        } else {
            /* qq = NN / 0d */
            if (d0 == 0)
                d0 = 1 / d0; /* Divide intentionally by zero. */

            do {
        unsigned int __xr = (d0);
        unsigned int __a;

        __a = __xr < ((unsigned int)1 << 2 * 8)
            ? (__xr < ((unsigned int)1 << 8) ? 0 : 8)
            : (__xr < ((unsigned int)1 << 3 * 8) ? 2 * 8 : 3 * 8);
        (bm) = 32 - (D_003bc510[__xr >> __a] + __a);
    } while (0);

            if (bm == 0) {
                /* The leading quotient digit must be 1. */
                n1 -= d0;
                q1 = 1;
            } else {
                b = 32 - bm;

                d0 = d0 << bm;
                n2 = n1 >> b;
                n1 = (n1 << bm) | (n0 >> b);
                n0 = n0 << bm;

                do {
        unsigned int __d1, __d0, __q1, __q0;
        unsigned int __r1, __r0, __m;
        __d1 = ((unsigned int)(d0) >> (32 / 2));
        __d0 = ((unsigned int)(d0) & (((unsigned int)1 << (32 / 2)) - 1));

        __r1 = (n2) % __d1;
        __q1 = (n2) / __d1;
        __m = (unsigned int)__q1 * __d0;
        __r1 = __r1 * ((unsigned int)1 << (32 / 2)) | ((unsigned int)(n1) >> (32 / 2));
        if (__r1 < __m) {
            __q1--, __r1 += (d0);
            if (__r1 >= (d0))
                if (__r1 < __m)
                    __q1--, __r1 += (d0);
        }
        __r1 -= __m;

        __r0 = __r1 % __d1;
        __q0 = __r1 / __d1;
        __m = (unsigned int)__q0 * __d0;
        __r0 = __r0 * ((unsigned int)1 << (32 / 2)) | ((unsigned int)(n1) & (((unsigned int)1 << (32 / 2)) - 1));
        if (__r0 < __m) {
            __q0--, __r0 += (d0);
            if (__r0 >= (d0))
                if (__r0 < __m)
                    __q0--, __r0 += (d0);
        }
        __r0 -= __m;

        (q1) = (unsigned int)__q1 * ((unsigned int)1 << (32 / 2)) | __q0;
        (n1) = __r0;
    } while (0);
            }

            /* n1 != d0... */
            do {
        unsigned int __d1, __d0, __q1, __q0;
        unsigned int __r1, __r0, __m;
        __d1 = ((unsigned int)(d0) >> (32 / 2));
        __d0 = ((unsigned int)(d0) & (((unsigned int)1 << (32 / 2)) - 1));

        __r1 = (n1) % __d1;
        __q1 = (n1) / __d1;
        __m = (unsigned int)__q1 * __d0;
        __r1 = __r1 * ((unsigned int)1 << (32 / 2)) | ((unsigned int)(n0) >> (32 / 2));
        if (__r1 < __m) {
            __q1--, __r1 += (d0);
            if (__r1 >= (d0))
                if (__r1 < __m)
                    __q1--, __r1 += (d0);
        }
        __r1 -= __m;

        __r0 = __r1 % __d1;
        __q0 = __r1 / __d1;
        __m = (unsigned int)__q0 * __d0;
        __r0 = __r0 * ((unsigned int)1 << (32 / 2)) | ((unsigned int)(n0) & (((unsigned int)1 << (32 / 2)) - 1));
        if (__r0 < __m) {
            __q0--, __r0 += (d0);
            if (__r0 >= (d0))
                if (__r0 < __m)
                    __q0--, __r0 += (d0);
        }
        __r0 -= __m;

        (q0) = (unsigned int)__q1 * ((unsigned int)1 << (32 / 2)) | __q0;
        (n0) = __r0;
    } while (0);
            /* Remainder in n0 >> bm. */
        }

        if (rp != 0) {
            rr.s.low = n0 >> bm;
            rr.s.high = 0;
            *rp = rr.ll;
        }
    } else {
        if (d1 > n1) {
            /* 00 = nn / DD */
            q0 = 0;
            q1 = 0;

            /* Remainder in n1n0. */
            if (rp != 0) {
                rr.s.low = n0;
                rr.s.high = n1;
                *rp = rr.ll;
            }
        } else {
            /* 0q = NN / dd */
            do {
        unsigned int __xr = (d1);
        unsigned int __a;

        __a = __xr < ((unsigned int)1 << 2 * 8)
            ? (__xr < ((unsigned int)1 << 8) ? 0 : 8)
            : (__xr < ((unsigned int)1 << 3 * 8) ? 2 * 8 : 3 * 8);
        (bm) = 32 - (D_003bc510[__xr >> __a] + __a);
    } while (0);
            if (bm == 0) {
                if (n1 > d1 || n0 >= d0) {
                    q0 = 1;
                    do {
        unsigned int __x;
        __x = (n0) - (d0);
        (n1) = (n1) - (d1) - (__x > (n0));
        (n0) = __x;
    } while (0);
                } else
                    q0 = 0;

                q1 = 0;

                if (rp != 0) {
                    rr.s.low = n0;
                    rr.s.high = n1;
                    *rp = rr.ll;
                }
            } else {
                unsigned int m1, m0;

                /* Normalize. */
                b = 32 - bm;

                d1 = (d1 << bm) | (d0 >> b);
                d0 = d0 << bm;
                n2 = n1 >> b;
                n1 = (n1 << bm) | (n0 >> b);
                n0 = n0 << bm;

                do {
        unsigned int __d1, __d0, __q1, __q0;
        unsigned int __r1, __r0, __m;
        __d1 = ((unsigned int)(d1) >> (32 / 2));
        __d0 = ((unsigned int)(d1) & (((unsigned int)1 << (32 / 2)) - 1));

        __r1 = (n2) % __d1;
        __q1 = (n2) / __d1;
        __m = (unsigned int)__q1 * __d0;
        __r1 = __r1 * ((unsigned int)1 << (32 / 2)) | ((unsigned int)(n1) >> (32 / 2));
        if (__r1 < __m) {
            __q1--, __r1 += (d1);
            if (__r1 >= (d1))
                if (__r1 < __m)
                    __q1--, __r1 += (d1);
        }
        __r1 -= __m;

        __r0 = __r1 % __d1;
        __q0 = __r1 / __d1;
        __m = (unsigned int)__q0 * __d0;
        __r0 = __r0 * ((unsigned int)1 << (32 / 2)) | ((unsigned int)(n1) & (((unsigned int)1 << (32 / 2)) - 1));
        if (__r0 < __m) {
            __q0--, __r0 += (d1);
            if (__r0 >= (d1))
                if (__r0 < __m)
                    __q0--, __r0 += (d1);
        }
        __r0 -= __m;

        (q0) = (unsigned int)__q1 * ((unsigned int)1 << (32 / 2)) | __q0;
        (n1) = __r0;
    } while (0);
                sh3_unsigned_product(q0, d0, &m1, &m0);

                if (m1 > n1 || (m1 == n1 && m0 > n0)) {
                    q0--;
                    do {
        unsigned int __x;
        __x = (m0) - (d0);
        (m1) = (m1) - (d1) - (__x > (m0));
        (m0) = __x;
    } while (0);
                }

                q1 = 0;

                /* Remainder in (n1n0 - m1m0) >> bm. */
                if (rp != 0) {
                    do {
        unsigned int __x;
        __x = (n0) - (m0);
        (n1) = (n1) - (m1) - (__x > (n0));
        (n0) = __x;
    } while (0);
                    rr.s.low = (n1 << b) | (n0 >> bm);
                    rr.s.high = n1 >> bm;
                    *rp = rr.ll;
                }
            }
        }
    }

    ww.s.low = q0;
    ww.s.high = q1;
    return ww.ll;
}

long long __moddi3(long long u, long long v)
{
    long long c = 0;
    DWunion uu, vv;
    long long w;

    uu.ll = u;
    vv.ll = v;

    if (uu.s.high < 0)
        c = ~c, uu.ll = negdi2(uu.ll);
    if (vv.s.high < 0)
        vv.ll = negdi2(vv.ll);

    (void)udivmoddi4(uu.ll, vv.ll, (unsigned long long *)&w);
    if (c)
        w = negdi2(w);
    return w;
}

