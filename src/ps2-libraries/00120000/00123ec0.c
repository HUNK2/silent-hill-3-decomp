/* Recover the unsigned high word, then correct for the floating remainder. */
unsigned long long __fixunsdfdi(double value)
{
    double scaled;
    unsigned long long result;
    unsigned high_word;

    if (value < 0.0)
        return 0;
    scaled = value * 0x1p-32;
    high_word = (unsigned)scaled;
    result = (unsigned long long)high_word << 32;
    value -= (double)result;
    if (value < 0.0)
        result -= (unsigned)(-value);
    else
        result += (unsigned)value;
    return result;
}
