/* The first pass writes decimal remainders. The final pass copies shared text in reverse. */
extern const unsigned char D_01f207c0[];
extern unsigned int strlen(const unsigned char *);

void svm_int_to_decimal(long long value, unsigned char *buffer, long long capacity)
{
    long long index = 0;
    long long i, length, remaining;

    for (index = 0; index < 32; index++) {
        buffer[(int)index] = value % 10;
        value /= 10;
        if (value == 0) {
            buffer[(int)index] = 0;
            break;
        }
    }

    index = 0;
    length = strlen(D_01f207c0);
    remaining = capacity - 1;
    if (length >= remaining)
        length = remaining;
    for (; index < length; index++) {
        i = length - index - 1;
        buffer[(int)index] = D_01f207c0[(int)i];
    }
    buffer[(int)index] = 0;
}
