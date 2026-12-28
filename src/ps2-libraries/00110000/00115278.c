typedef union {
    double value;
    struct { unsigned low; int high; } words;
} DoubleWord;
extern char *_dtoa_r(void *, double, int, int, int *, int *, char **);

char *cvt(void *arena, double value, int precision, int flags,
                   char *sign, int *point, int format, int *length)
{
    int mode;
    int ignored_sign;
    char *digits, *end, *limit;
    DoubleWord bits;

    if (format == 'f') {
        mode = 3;
    } else {
        if (format == 'e' || format == 'E')
            ++precision;
        mode = 2;
    }
    bits.value = value;
    if (bits.words.high < 0) {
        value = -value;
        *sign = '-';
    } else {
        *sign = 0;
    }
    digits = _dtoa_r(arena, value, mode, precision, point, &ignored_sign, &end);
    if ((format != 'g' && format != 'G') || flags & 1) {
        limit = digits + precision;
        if (format == 'f') {
            if (*digits == '0' && value != 0.0)
                *point = 1 - precision;
            limit += *point;
        }
        if (value == 0.0)
            end = limit;
        while (end < limit)
            *end++ = '0';
    }
    *length = end - digits;
    return digits;
}
