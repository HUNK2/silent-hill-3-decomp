/* Convert the signed high word and unsigned low word separately. */
double __floatdidf(long long value)
{
    double high = (double)(int)(value >> 32);
    int low_word;
    double low;

    high *= 65536.0;
    high *= 65536.0;
    low_word = (int)(value & 0xffffffffULL);
    low = (double)low_word;
    if (low_word < 0)
        low += 4294967296.0;
    return high + low;
}
