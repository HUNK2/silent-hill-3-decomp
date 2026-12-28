/* Rounds a binary64 value to an integer, capped at 9999. */
int kernel_double_to_int(double number)
{
    union {
        double value;
        unsigned long long bits;
    } binary;
    unsigned long long mantissa;
    long long exponent;

    binary.value = number;
    mantissa = binary.bits;
    exponent = (mantissa << 1) >> 53;
    exponent -= 1075;
    if (exponent < -53)
        return 0;
    if (exponent >= 13)
        return 9999;

    mantissa = (mantissa << 12) >> 12;
    mantissa |= 1ULL << 52;
    if (exponent < 0) {
        exponent = -exponent;
        /* The original has no guard for -1 (values from 2^52 up to 2^53). */
        mantissa >>= (int)(exponent - 2);
        if ((mantissa & 3) == 3)
            mantissa = (mantissa >> 2) + 1;
        else
            mantissa >>= 2;
    } else {
        mantissa <<= (int)exponent;
    }
    return (int)mantissa;
}
