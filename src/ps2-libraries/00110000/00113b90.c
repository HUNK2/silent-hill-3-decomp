/* SH3_RODATA 0x003bb840 */
/* newlib vfprintf.c: vfprintf and _vfprintf_r, with the library's macros
   written out. long is 64 bits here. */
typedef unsigned long long u_quad_t;
typedef long long quad_t;
typedef __builtin_va_list va_list; /* as in stdarg.h */
typedef struct {
    char reserved[0x38];
    int sdidinit;
} Reent;
typedef struct {
    unsigned char *p;
    int r, w;
    short flags, file;
    unsigned char *base;
    int size, lbfsize;
    char reserved[0x38];
    Reent *data;
} File;
struct siov {
    const char *iov_base;
    int iov_len;
};
struct suio {
    struct siov *uio_iov;
    int uio_iovcnt;
    int uio_resid;
};
typedef struct {
    char *decimal_point;
} Lconv;
extern Reent *D_0034c978;
extern int D_0034c980;
/* The function's static blanks and zeroes pads, sixteen characters each. */
extern const char D_003bb820[16], D_003bb830[16];
extern Lconv *localeconv(void);
extern void __sinit(Reent *);
extern int _mbtowc_r(Reent *, int *, const char *, int, int *);
extern void *memchr(const void *, int, unsigned);
extern int strlen(const char *);
extern int isinf(double), isnan(double);
extern int __sprint(File *, struct suio *);
extern int __sbprintf(File *, const char *, va_list);
extern int libc_exponent(char *, int, int);
extern int __swsetup(File *);
extern char *cvt(Reent *, double, int, int, char *, int *, int, int *);
int FUN_00113c08(Reent *, File *, const char *, va_list);

int vfprintf(File *fp, const char *fmt0, va_list ap)
{
    do {
        if (fp->data == 0)
            fp->data = D_0034c978;
        if (!fp->data->sdidinit)
            __sinit(fp->data);
    } while (0);
    return FUN_00113c08(fp->data, fp, fmt0, ap);
}

int FUN_00113c08(Reent *data, File *fp, const char *fmt0, va_list ap)
{
    register char *fmt;
    register int ch;
    register int n, m;
    register char *cp;
    register struct siov *iovp;
    register int flags;
    int ret;
    int width;
    int prec;
    char sign;
    int wc;
    char *decimal_point = localeconv()->decimal_point;
    char softsign;
    double fpvalue;
    int expt;
    int expsize;
    int ndig;
    char expstr[7];
    u_quad_t uquad;
    enum { OCT, DEC, HEX } base;
    int dprec;
    int realsz;
    int size;
    char *xdigs;
    struct suio uio;
    struct siov iov[8];
    char buf[348];
    char ox[2];
    int state = 0;

    if (((fp->flags & 8) == 0 || fp->base == 0) && __swsetup(fp))
        return -1;
    if ((fp->flags & 0x1a) == 0xa && fp->file >= 0)
        return __sbprintf(fp, fmt0, ap);

    fmt = (char *)fmt0;
    uio.uio_iov = iovp = iov;
    uio.uio_resid = 0;
    uio.uio_iovcnt = 0;
    ret = 0;

    for (;;) {
        cp = fmt;
        while ((n = _mbtowc_r(D_0034c978, &wc, fmt, D_0034c980, &state)) > 0) {
            fmt += n;
            if (wc == '%') {
                fmt--;
                break;
            }
        }
        if ((m = fmt - cp) != 0) {
            { iovp->iov_base = (cp); iovp->iov_len = (m); uio.uio_resid += (m); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
            ret += m;
        }
        if (n <= 0)
            goto done;
        fmt++;

        flags = 0;
        dprec = 0;
        width = 0;
        prec = -1;
        sign = '\0';

rflag:
        ch = *fmt++;
reswitch:
        switch (ch) {
        case ' ':
            if (!sign)
                sign = ' ';
            goto rflag;
        case '#':
            flags |= 0x001;
            goto rflag;
        case '*':
            if ((width = __builtin_va_arg(ap, int)) >= 0)
                goto rflag;
            width = -width;
        case '-':
            flags |= 0x004;
            goto rflag;
        case '+':
            sign = '+';
            goto rflag;
        case '.':
            if ((ch = *fmt++) == '*') {
                n = __builtin_va_arg(ap, int);
                prec = n < 0 ? -1 : n;
                goto rflag;
            }
            n = 0;
            while (((unsigned)((ch) - '0') <= 9)) {
                n = 10 * n + ((ch) - '0');
                ch = *fmt++;
            }
            prec = n < 0 ? -1 : n;
            goto reswitch;
        case '0':
            flags |= 0x080;
            goto rflag;
        case '1': case '2': case '3': case '4': case '5':
        case '6': case '7': case '8': case '9':
            n = 0;
            do {
                n = 10 * n + ((ch) - '0');
                ch = *fmt++;
            } while (((unsigned)((ch) - '0') <= 9));
            width = n;
            goto reswitch;
        case 'L':
            flags |= 0x008;
            goto rflag;
        case 'h':
            flags |= 0x040;
            goto rflag;
        case 'l':
            if (*fmt == 'l') {
                fmt++;
                flags |= 0x020;
            } else {
                flags |= 0x010;
            }
            goto rflag;
        case 'q':
            flags |= 0x020;
            goto rflag;
        case 'c':
            *(cp = buf) = __builtin_va_arg(ap, int);
            size = 1;
            sign = '\0';
            break;
        case 'D':
            flags |= 0x010;
        case 'd':
        case 'i':
            uquad = (flags & 0x010 ? __builtin_va_arg(ap, quad_t) : flags & 0x040 ? (quad_t)(short)__builtin_va_arg(ap, int) : (quad_t)__builtin_va_arg(ap, int));
            if ((quad_t)uquad < 0) {
                uquad = -uquad;
                sign = '-';
            }
            base = DEC;
            goto number;
        case 'e': case 'E': case 'f': case 'g': case 'G':
            if (prec == -1) {
                prec = 6;
            } else if ((ch == 'g' || ch == 'G') && prec == 0) {
                prec = 1;
            }
            /* long double has the same layout as double here */
            if (flags & 0x008) {
                fpvalue = (double)__builtin_va_arg(ap, long double);
            } else {
                fpvalue = __builtin_va_arg(ap, double);
            }
            if (isinf(fpvalue)) {
                if (fpvalue < 0)
                    sign = '-';
                cp = "Inf";
                size = 3;
                break;
            }
            if (isnan(fpvalue)) {
                cp = "NaN";
                size = 3;
                break;
            }
            flags |= 0x100;
            cp = cvt(data, fpvalue, prec, flags, &softsign, &expt, ch, &ndig);
            if (ch == 'g' || ch == 'G') {
                if (expt <= -4 || expt > prec)
                    ch = (ch == 'g') ? 'e' : 'E';
                else
                    ch = 'g';
            }
            if (ch <= 'e') {
                --expt;
                expsize = libc_exponent(expstr, expt, ch);
                size = expsize + ndig;
                if (ndig > 1 || flags & 0x001)
                    ++size;
            } else if (ch == 'f') {
                if (expt > 0) {
                    size = expt;
                    if (prec || flags & 0x001)
                        size += prec + 1;
                } else
                    size = prec + 2;
            } else if (expt >= ndig) {
                size = expt;
                if (flags & 0x001)
                    ++size;
            } else
                size = ndig + (expt > 0 ? 1 : 2 - expt);
            if (softsign)
                sign = '-';
            break;
        case 'n':
            if (flags & 0x010)
                *__builtin_va_arg(ap, quad_t *) = ret;
            else if (flags & 0x040)
                *__builtin_va_arg(ap, short *) = ret;
            else
                *__builtin_va_arg(ap, int *) = ret;
            continue;
        case 'O':
            flags |= 0x010;
        case 'o':
            uquad = (flags & 0x010 ? __builtin_va_arg(ap, u_quad_t) : flags & 0x040 ? (u_quad_t)(unsigned short)__builtin_va_arg(ap, int) : (u_quad_t)__builtin_va_arg(ap, unsigned));
            base = OCT;
            goto nosign;
        case 'p':
            uquad = __builtin_va_arg(ap, int);
            base = HEX;
            xdigs = "0123456789abcdef";
            flags |= 0x002;
            ch = 'x';
            goto nosign;
        case 's':
            if ((cp = __builtin_va_arg(ap, char *)) == 0)
                cp = "(null)";
            if (prec >= 0) {
                char *p = memchr(cp, 0, prec);
                if (p != 0) {
                    size = p - cp;
                    if (size > prec)
                        size = prec;
                } else
                    size = prec;
            } else
                size = strlen(cp);
            sign = '\0';
            break;
        case 'U':
            flags |= 0x010;
        case 'u':
            uquad = (flags & 0x010 ? __builtin_va_arg(ap, u_quad_t) : flags & 0x040 ? (u_quad_t)(unsigned short)__builtin_va_arg(ap, int) : (u_quad_t)__builtin_va_arg(ap, unsigned));
            base = DEC;
            goto nosign;
        case 'X':
            xdigs = "0123456789ABCDEF";
            goto hex;
        case 'x':
            xdigs = "0123456789abcdef";
hex:
            uquad = (flags & 0x010 ? __builtin_va_arg(ap, u_quad_t) : flags & 0x040 ? (u_quad_t)(unsigned short)__builtin_va_arg(ap, int) : (u_quad_t)__builtin_va_arg(ap, unsigned));
            base = HEX;
            if (flags & 0x001 && uquad != 0)
                flags |= 0x002;
nosign:
            sign = '\0';
number:
            if ((dprec = prec) >= 0)
                flags &= ~0x080;
            cp = buf + 348;
            if (uquad != 0 || prec != 0) {
                switch (base) {
                case OCT:
                    do {
                        *--cp = ((uquad & 7) + '0');
                        uquad >>= 3;
                    } while (uquad);
                    if (flags & 0x001 && *cp != '0')
                        *--cp = '0';
                    break;
                case DEC:
                    while (uquad >= 10) {
                        *--cp = ((uquad % 10) + '0');
                        uquad /= 10;
                    }
                    *--cp = ((uquad) + '0');
                    break;
                case HEX:
                    do {
                        *--cp = xdigs[uquad & 15];
                        uquad >>= 4;
                    } while (uquad);
                    break;
                default:
                    cp = "bug in vfprintf: bad base";
                    size = strlen(cp);
                    goto skipsize;
                }
            }
            size = buf + 348 - cp;
skipsize:
            break;
        default:
            if (ch == '\0')
                goto done;
            cp = buf;
            *cp = ch;
            size = 1;
            sign = '\0';
            break;
        }

        realsz = dprec > size ? dprec : size;
        if (sign)
            realsz++;
        else if (flags & 0x002)
            realsz += 2;

        if ((flags & (0x004 | 0x080)) == 0)
            { if ((n = (width - realsz)) > 0) { while (n > 16) { { iovp->iov_base = (D_003bb820); iovp->iov_len = (16); uio.uio_resid += (16); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; n -= 16; } { iovp->iov_base = (D_003bb820); iovp->iov_len = (n); uio.uio_resid += (n); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; } };

        if (sign) {
            { iovp->iov_base = (&sign); iovp->iov_len = (1); uio.uio_resid += (1); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
        } else if (flags & 0x002) {
            ox[0] = '0';
            ox[1] = ch;
            { iovp->iov_base = (ox); iovp->iov_len = (2); uio.uio_resid += (2); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
        }

        if ((flags & (0x004 | 0x080)) == 0x080)
            { if ((n = (width - realsz)) > 0) { while (n > 16) { { iovp->iov_base = (D_003bb830); iovp->iov_len = (16); uio.uio_resid += (16); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; n -= 16; } { iovp->iov_base = (D_003bb830); iovp->iov_len = (n); uio.uio_resid += (n); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; } };

        { if ((n = (dprec - size)) > 0) { while (n > 16) { { iovp->iov_base = (D_003bb830); iovp->iov_len = (16); uio.uio_resid += (16); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; n -= 16; } { iovp->iov_base = (D_003bb830); iovp->iov_len = (n); uio.uio_resid += (n); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; } };

        if ((flags & 0x100) == 0) {
            { iovp->iov_base = (cp); iovp->iov_len = (size); uio.uio_resid += (size); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
        } else {
            if (ch >= 'f') {
                if (fpvalue == 0) {
                    { iovp->iov_base = ("0"); iovp->iov_len = (1); uio.uio_resid += (1); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                    if (expt < ndig || (flags & 0x001) != 0) {
                        { iovp->iov_base = (decimal_point); iovp->iov_len = (1); uio.uio_resid += (1); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                        { if ((n = (ndig - 1)) > 0) { while (n > 16) { { iovp->iov_base = (D_003bb830); iovp->iov_len = (16); uio.uio_resid += (16); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; n -= 16; } { iovp->iov_base = (D_003bb830); iovp->iov_len = (n); uio.uio_resid += (n); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; } };
                    }
                } else if (expt <= 0) {
                    { iovp->iov_base = ("0"); iovp->iov_len = (1); uio.uio_resid += (1); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                    if (expt || ndig) {
                        { iovp->iov_base = (decimal_point); iovp->iov_len = (1); uio.uio_resid += (1); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                        { if ((n = (-expt)) > 0) { while (n > 16) { { iovp->iov_base = (D_003bb830); iovp->iov_len = (16); uio.uio_resid += (16); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; n -= 16; } { iovp->iov_base = (D_003bb830); iovp->iov_len = (n); uio.uio_resid += (n); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; } };
                        { iovp->iov_base = (cp); iovp->iov_len = (ndig); uio.uio_resid += (ndig); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                    }
                } else if (expt >= ndig) {
                    { iovp->iov_base = (cp); iovp->iov_len = (ndig); uio.uio_resid += (ndig); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                    { if ((n = (expt - ndig)) > 0) { while (n > 16) { { iovp->iov_base = (D_003bb830); iovp->iov_len = (16); uio.uio_resid += (16); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; n -= 16; } { iovp->iov_base = (D_003bb830); iovp->iov_len = (n); uio.uio_resid += (n); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; } };
                    if (flags & 0x001)
                        { iovp->iov_base = ("."); iovp->iov_len = (1); uio.uio_resid += (1); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                } else {
                    { iovp->iov_base = (cp); iovp->iov_len = (expt); uio.uio_resid += (expt); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                    cp += expt;
                    { iovp->iov_base = ("."); iovp->iov_len = (1); uio.uio_resid += (1); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                    { iovp->iov_base = (cp); iovp->iov_len = (ndig - expt); uio.uio_resid += (ndig - expt); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                }
            } else {
                if (ndig > 1 || flags & 0x001) {
                    ox[0] = *cp++;
                    ox[1] = '.';
                    { iovp->iov_base = (ox); iovp->iov_len = (2); uio.uio_resid += (2); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                    if (fpvalue) {
                        { iovp->iov_base = (cp); iovp->iov_len = (ndig - 1); uio.uio_resid += (ndig - 1); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                    } else
                        { if ((n = (ndig - 1)) > 0) { while (n > 16) { { iovp->iov_base = (D_003bb830); iovp->iov_len = (16); uio.uio_resid += (16); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; n -= 16; } { iovp->iov_base = (D_003bb830); iovp->iov_len = (n); uio.uio_resid += (n); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; } };
                } else
                    { iovp->iov_base = (cp); iovp->iov_len = (1); uio.uio_resid += (1); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                { iovp->iov_base = (expstr); iovp->iov_len = (expsize); uio.uio_resid += (expsize); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
            }
        }
        if (flags & 0x004)
            { if ((n = (width - realsz)) > 0) { while (n > 16) { { iovp->iov_base = (D_003bb820); iovp->iov_len = (16); uio.uio_resid += (16); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; n -= 16; } { iovp->iov_base = (D_003bb820); iovp->iov_len = (n); uio.uio_resid += (n); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; } };

        ret += width > realsz ? width : realsz;
        { if (uio.uio_resid && __sprint(fp, &uio)) goto error; uio.uio_iovcnt = 0; iovp = iov; };
    }
done:
    { if (uio.uio_resid && __sprint(fp, &uio)) goto error; uio.uio_iovcnt = 0; iovp = iov; };
error:
    return fp->flags & 0x40 ? -1 : ret;
}

