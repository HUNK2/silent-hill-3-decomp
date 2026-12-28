/* SH3_RODATA 0x003bb610 */
/* newlib dtoa.c, _dtoa_r (David M. Gay), with the mprec.h macros written out.
   Word 0 of a double is its high half, which is words[1] here. The context
   fields are _result and _result_k of the reent structure. */
typedef struct Bigint {
    struct Bigint *next;
    int k, maxwds, sign, wds;
    unsigned int x[1];
} Bigint;

typedef struct {
    char reserved[0x40];
    Bigint *result;
    int result_k;
} Context;

typedef union {
    double d;
    unsigned int i[2];
} double_union;

extern const double D_003bb6c8[]; /* tens */
extern const double D_003bb790[]; /* bigtens */
extern Bigint *_Balloc(Context *, int);                     /* Balloc */
extern void _Bfree(Context *, Bigint *);                   /* Bfree */
extern Bigint *libc_multadd(Context *, Bigint *, int, int);      /* multadd */
extern int libc_hi0bits(unsigned int);                           /* hi0bits */
extern Bigint *libc_i2b(Context *, int);                     /* i2b */
extern Bigint *libc_multiply(Context *, Bigint *, Bigint *);      /* mult */
extern Bigint *libc_pow5mult(Context *, Bigint *, int);           /* pow5mult */
extern Bigint *libc_lshift(Context *, Bigint *, int);           /* lshift */
extern int __mcmp(Bigint *, Bigint *);                     /* cmp */
extern Bigint *__mdiff(Context *, Bigint *, Bigint *);      /* diff */
extern Bigint *libc_d2b(Context *, double, int *, int *);    /* d2b */
extern int quorem(Bigint *, Bigint *);                     /* quorem */
extern void *memcpy(void *, const void *, unsigned int);   /* memcpy */

char *_dtoa_r(Context *ptr, double _d, int mode, int ndigits,
                   int *decpt, int *sign, char **rve)
{
    int bbits, b2, b5, be, dig, i, ieps, ilim, ilim0, ilim1, j, j1, k, k0,
        k_check, leftright, m2, m5, s2, s5, spec_case, try_quick;
    double_union d, d2, eps;
    int L;
    int denorm;
    unsigned int x;
    Bigint *b, *b1, *delta, *mlo, *mhi, *S;
    double ds;
    char *s, *s0;

    d.d = _d;

    if (ptr->result) {
        ptr->result->k = ptr->result_k;
        ptr->result->maxwds = 1 << ptr->result_k;
        _Bfree(ptr, ptr->result);
        ptr->result = 0;
    }

    if ((d.i[1]) & 0x80000000) {
        /* set sign for everything, including 0's and NaNs */
        *sign = 1;
        (d.i[1]) &= ~0x80000000; /* clear sign bit */
    } else
        *sign = 0;

    if (((d.i[1]) & 0x7ff00000) == 0x7ff00000) {
        /* Infinity or NaN */
        *decpt = 9999;
        s = !(d.i[0]) && !((d.i[1]) & 0xfffff) ? "Infinity" : "NaN";
        if (rve)
            *rve = s[3] ? s + 8 : s + 3;
        return s;
    }
    if (!d.d) {
        *decpt = 1;
        s = "0";
        if (rve)
            *rve = s + 1;
        return s;
    }

    b = libc_d2b(ptr, d.d, &be, &bbits);
    if ((i = (int)((d.i[1]) >> 20 & (0x7ff00000 >> 20))) != 0) {
        d2.d = d.d;
        (d2.i[1]) &= 0xfffff;
        (d2.i[1]) |= 0x3ff00000;
        i -= 1023;
        denorm = 0;
    } else {
        /* d is denormalized */
        i = bbits + be + (1023 + (53 - 1) - 1);
        x = i > 32 ? (d.i[1]) << (64 - i) | (d.i[0]) >> (i - 32)
            : (d.i[0]) << (32 - i);
        d2.d = x;
        (d2.i[1]) -= 31 * 0x100000; /* adjust exponent */
        i -= (1023 + (53 - 1) - 1) + 1;
        denorm = 1;
    }
    ds = (d2.d - 1.5) * 0.289529654602168 + 0.1760912590558 + i * 0.301029995663981;
    k = (int)ds;
    if (ds < 0. && ds != k)
        k--; /* want k = floor(ds) */
    k_check = 1;
    if (k >= 0 && k <= 22) {
        if (d.d < D_003bb6c8[k])
            k--;
        k_check = 0;
    }
    j = bbits - i - 1;
    if (j >= 0) {
        b2 = 0;
        s2 = j;
    } else {
        b2 = -j;
        s2 = 0;
    }
    if (k >= 0) {
        b5 = 0;
        s5 = k;
        s2 += k;
    } else {
        b2 -= k;
        b5 = -k;
        s5 = 0;
    }
    if (mode < 0 || mode > 9)
        mode = 0;
    try_quick = 1;
    if (mode > 5) {
        mode -= 4;
        try_quick = 0;
    }
    leftright = 1;
    ilim = ilim1 = -1;
    switch (mode) {
    case 0:
    case 1:
        i = 18;
        ndigits = 0;
        break;
    case 2:
        leftright = 0;
        /* no break */
    case 4:
        if (ndigits <= 0)
            ndigits = 1;
        ilim = ilim1 = i = ndigits;
        break;
    case 3:
        leftright = 0;
        /* no break */
    case 5:
        i = ndigits + k + 1;
        ilim = i;
        ilim1 = i - 1;
        if (i <= 0)
            i = 1;
    }
    j = sizeof(unsigned int);
    for (ptr->result_k = 0; sizeof(Bigint) - sizeof(unsigned int) + j <= i; j <<= 1)
        ptr->result_k++;
    ptr->result = _Balloc(ptr, ptr->result_k);
    s = s0 = (char *)ptr->result;

    if (ilim >= 0 && ilim <= 14 && try_quick) {
        /* Try to get by with floating-point arithmetic. */
        i = 0;
        d2.d = d.d;
        k0 = k;
        ilim0 = ilim;
        ieps = 2; /* conservative */
        if (k > 0) {
            ds = D_003bb6c8[k & 0xf];
            j = k >> 4;
            if (j & 0x10) {
                /* prevent overflows */
                j &= 0x10 - 1;
                d.d /= D_003bb790[5 - 1];
                ieps++;
            }
            for (; j; j >>= 1, i++)
                if (j & 1) {
                    ieps++;
                    ds *= D_003bb790[i];
                }
            d.d /= ds;
        } else if ((j1 = -k) != 0) {
            d.d *= D_003bb6c8[j1 & 0xf];
            for (j = j1 >> 4; j; j >>= 1, i++)
                if (j & 1) {
                    ieps++;
                    d.d *= D_003bb790[i];
                }
        }
        if (k_check && d.d < 1. && ilim > 0) {
            if (ilim1 <= 0)
                goto fast_failed;
            ilim = ilim1;
            k--;
            d.d *= 10.;
            ieps++;
        }
        eps.d = ieps * d.d + 7.;
        (eps.i[1]) -= (53 - 1) * 0x100000;
        if (ilim == 0) {
            S = mhi = 0;
            d.d -= 5.;
            if (d.d > eps.d)
                goto one_digit;
            if (d.d < -eps.d)
                goto no_digits;
            goto fast_failed;
        }
        if (leftright) {
            /* Use Steele & White method of only
             * generating digits needed.
             */
            eps.d = 0.5 / D_003bb6c8[ilim - 1] - eps.d;
            for (i = 0;;) {
                L = d.d;
                d.d -= L;
                *s++ = '0' + (int)L;
                if (d.d < eps.d)
                    goto ret1;
                if (1. - d.d < eps.d)
                    goto bump_up;
                if (++i >= ilim)
                    break;
                eps.d *= 10.;
                d.d *= 10.;
            }
        } else {
            /* Generate ilim digits, then fix them up. */
            eps.d *= D_003bb6c8[ilim - 1];
            for (i = 1;; i++, d.d *= 10.) {
                L = d.d;
                d.d -= L;
                *s++ = '0' + (int)L;
                if (i == ilim) {
                    if (d.d > 0.5 + eps.d)
                        goto bump_up;
                    else if (d.d < 0.5 - eps.d) {
                        while (*--s == '0')
                            ;
                        s++;
                        goto ret1;
                    }
                    break;
                }
            }
        }
    fast_failed:
        s = s0;
        d.d = d2.d;
        k = k0;
        ilim = ilim0;
    }

    /* Do we have a "small" integer? */
    if (be >= 0 && k <= 14) {
        /* Yes. */
        ds = D_003bb6c8[k];
        if (ndigits < 0 && ilim <= 0) {
            S = mhi = 0;
            if (ilim < 0 || d.d <= 5 * ds)
                goto no_digits;
            goto one_digit;
        }
        for (i = 1;; i++) {
            L = d.d / ds;
            d.d -= L * ds;
            *s++ = '0' + (int)L;
            if (i == ilim) {
                d.d += d.d;
                if (d.d > ds || (d.d == ds && L & 1)) {
                bump_up:
                    while (*--s == '9')
                        if (s == s0) {
                            k++;
                            *s = '0';
                            break;
                        }
                    ++*s++;
                }
                break;
            }
            if (!(d.d *= 10.))
                break;
        }
        goto ret1;
    }

    m2 = b2;
    m5 = b5;
    mhi = mlo = 0;
    if (leftright) {
        if (mode < 2) {
            i = denorm ? be + (1023 + (53 - 1) - 1 + 1) : 1 + 53 - bbits;
        } else {
            j = ilim - 1;
            if (m5 >= j)
                m5 -= j;
            else {
                s5 += j -= m5;
                b5 += j;
                m5 = 0;
            }
            if ((i = ilim) < 0) {
                m2 -= i;
                i = 0;
            }
        }
        b2 += i;
        s2 += i;
        mhi = libc_i2b(ptr, 1);
    }
    if (m2 > 0 && s2 > 0) {
        i = m2 < s2 ? m2 : s2;
        b2 -= i;
        m2 -= i;
        s2 -= i;
    }
    if (b5 > 0) {
        if (leftright) {
            if (m5 > 0) {
                mhi = libc_pow5mult(ptr, mhi, m5);
                b1 = libc_multiply(ptr, mhi, b);
                _Bfree(ptr, b);
                b = b1;
            }
            if ((j = b5 - m5) != 0)
                b = libc_pow5mult(ptr, b, j);
        } else
            b = libc_pow5mult(ptr, b, b5);
    }
    S = libc_i2b(ptr, 1);
    if (s5 > 0)
        S = libc_pow5mult(ptr, S, s5);

    /* Check for special case that d is a normalized power of 2. */
    spec_case = 0;
    if (mode < 2) {
        if (!(d.i[0]) && !((d.i[1]) & 0xfffff) && (d.i[1]) & 0x7ff00000) {
            /* The special case */
            b2 += 1;
            s2 += 1;
            spec_case = 1;
        }
    }

    /* Arrange for convenient computation of quotients:
     * shift left if necessary so divisor has 4 leading 0 bits.
     *
     * Perhaps we should just compute leading 28 bits of S once
     * and for all and pass them and a shift to quorem, so it
     * can do shifts and ors to compute the numerator for q.
     */
    if ((i = ((s5 ? 32 - libc_hi0bits(S->x[S->wds - 1]) : 1) + s2) & 0x1f) != 0)
        i = 32 - i;
    if (i > 4) {
        i -= 4;
        b2 += i;
        m2 += i;
        s2 += i;
    } else if (i < 4) {
        i += 28;
        b2 += i;
        m2 += i;
        s2 += i;
    }
    if (b2 > 0)
        b = libc_lshift(ptr, b, b2);
    if (s2 > 0)
        S = libc_lshift(ptr, S, s2);
    if (k_check) {
        if (__mcmp(b, S) < 0) {
            k--;
            b = libc_multadd(ptr, b, 10, 0); /* we botched the k estimate */
            if (leftright)
                mhi = libc_multadd(ptr, mhi, 10, 0);
            ilim = ilim1;
        }
    }
    if (ilim <= 0 && mode > 2) {
        if (ilim < 0 || __mcmp(b, S = libc_multadd(ptr, S, 5, 0)) <= 0) {
            /* no digits, fcvt style */
        no_digits:
            k = -1 - ndigits;
            goto ret;
        }
    one_digit:
        *s++ = '1';
        k++;
        goto ret;
    }
    if (leftright) {
        if (m2 > 0)
            mhi = libc_lshift(ptr, mhi, m2);

        /* Compute mlo -- check for special case
         * that d is a normalized power of 2.
         */
        mlo = mhi;
        if (spec_case) {
            mhi = _Balloc(ptr, mhi->k);
            memcpy((char *)&mhi->sign, (char *)&mlo->sign,
                   mlo->wds * sizeof(int) + 2 * sizeof(int));
            mhi = libc_lshift(ptr, mhi, 1);
        }

        for (i = 1;; i++) {
            dig = quorem(b, S) + '0';
            /* Do we yet have the shortest decimal string
             * that will round to d?
             */
            j = __mcmp(b, mlo);
            delta = __mdiff(ptr, S, mhi);
            j1 = delta->sign ? 1 : __mcmp(b, delta);
            _Bfree(ptr, delta);
            if (j1 == 0 && !mode && !((d.i[0]) & 1)) {
                if (dig == '9')
                    goto round_9_up;
                if (j > 0)
                    dig++;
                *s++ = dig;
                goto ret;
            }
            if (j < 0 || (j == 0 && !mode && !((d.i[0]) & 1))) {
                if (j1 > 0) {
                    b = libc_lshift(ptr, b, 1);
                    j1 = __mcmp(b, S);
                    if ((j1 > 0 || (j1 == 0 && dig & 1)) && dig++ == '9')
                        goto round_9_up;
                }
                *s++ = dig;
                goto ret;
            }
            if (j1 > 0) {
                if (dig == '9') { /* possible if i == 1 */
                round_9_up:
                    *s++ = '9';
                    goto roundoff;
                }
                *s++ = dig + 1;
                goto ret;
            }
            *s++ = dig;
            if (i == ilim)
                break;
            b = libc_multadd(ptr, b, 10, 0);
            if (mlo == mhi)
                mlo = mhi = libc_multadd(ptr, mhi, 10, 0);
            else {
                mlo = libc_multadd(ptr, mlo, 10, 0);
                mhi = libc_multadd(ptr, mhi, 10, 0);
            }
        }
    } else
        for (i = 1;; i++) {
            *s++ = dig = quorem(b, S) + '0';
            if (i >= ilim)
                break;
            b = libc_multadd(ptr, b, 10, 0);
        }

    /* Round off last digit */
    b = libc_lshift(ptr, b, 1);
    j = __mcmp(b, S);
    if (j > 0 || (j == 0 && dig & 1)) {
    roundoff:
        while (*--s == '9')
            if (s == s0) {
                k++;
                *s++ = '1';
                goto ret;
            }
        ++*s++;
    } else {
        while (*--s == '0')
            ;
        s++;
    }
ret:
    _Bfree(ptr, S);
    if (mhi) {
        if (mlo && mlo != mhi)
            _Bfree(ptr, mlo);
        _Bfree(ptr, mhi);
    }
ret1:
    _Bfree(ptr, b);
    *s = 0;
    *decpt = k + 1;
    if (rve)
        *rve = s;
    return s0;
}

