/* 64-bit window over a circular byte buffer. Field names are descriptive;
 * the fields at 0x08 and 0x14 are not used here. */
typedef struct {
    unsigned long long bits;
    int unknown08;
    unsigned char *ptr;
    int avail;
    int unknown14;
    unsigned long long count;
    unsigned char *start;
    unsigned char *end;
} BitReader;

/* Drops n bits, then refills the window a byte at a time while it holds
 * fewer than 57. The unsigned test also ends the loop if avail is negative. */
void mpeg_bits_skip(BitReader *r, int n)
{
    /* "used" copies n, and is declared after "byte", only because that
     * order gives the original's temporary registers. */
    unsigned long long byte;
    int used = n;

    r->bits <<= used;
    r->avail -= used;
    while ((unsigned int)r->avail < 57u) {
        byte = *r->ptr++;
        r->bits |= byte << (56 - r->avail);
        if (r->ptr >= r->end)
            r->ptr = r->start;
        r->avail += 8;
    }
    r->count += used;
}
