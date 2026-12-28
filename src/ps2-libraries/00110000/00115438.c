/* newlib vfprintf.c, exponent(), with its to_digit and to_char macros and
   the 308-digit exponent buffer written out. */
int libc_exponent(char *p0, int exp, int fmtch)
{
    register char *p, *t;
    char expbuf[308];

    p = p0;
    *p++ = fmtch;
    if (exp < 0) {
        exp = -exp;
        *p++ = '-';
    } else {
        *p++ = '+';
    }
    t = expbuf + 308;
    if (exp > 9) {
        do {
            *--t = (exp % 10) + '0';
        } while ((exp /= 10) > 9);
        *--t = exp + '0';
        for (; t < expbuf + 308; *p++ = *t++)
            ;
    } else {
        *p++ = '0';
        *p++ = exp + '0';
    }
    return p - p0;
}
