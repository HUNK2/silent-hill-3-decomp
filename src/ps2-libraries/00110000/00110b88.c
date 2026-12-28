/* Shift the word past its low zero bits and return the shift count. */
int libc_lo0bits(unsigned *word)
{
    unsigned value = *word;
    int count;
    if (value & 7) {
        if (value & 1)
            return 0;
        if (value & 2) {
            *word = value >> 1;
            return 1;
        }
        *word = value >> 2;
        return 2;
    }
    count = 0;
    if (!(value & 0xffff)) {
        count = 16;
        value >>= 16;
    }
    if (!(value & 0xff)) {
        count += 8;
        value >>= 8;
    }
    if (!(value & 0xf)) {
        count += 4;
        value >>= 4;
    }
    if (!(value & 3)) {
        count += 2;
        value >>= 2;
    }
    if (!(value & 1)) {
        value >>= 1;
        ++count;
        if (!value)
            return 32;
    }
    *word = value;
    return count;
}

