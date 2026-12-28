typedef union {
    unsigned short word;
    unsigned char bytes[2];
} Half;
typedef struct {
    unsigned short magic;
    Half length;
    char fields[12];
    unsigned short value;
    unsigned char a, b;
} Header;

static inline unsigned join_be(unsigned word, unsigned low, unsigned mask)
{
    return low | ((word << 8) & mask);
}

int adx_read_cutoff(const Header *h, int size, unsigned short *out)
{
    unsigned short magic, value;
    short length;
    unsigned upper;
    if (size < 18)
        return -1;
    upper = ~0xffu;
    magic = (h->magic >> 8) | (h->magic << 8);
    if (magic != 0x8000)
        return -2;
    length = (short)join_be(h->length.word, h->length.bytes[1], upper);
    if (length < 14)
        return -1;
    value = join_be(h->value, h->value >> 8, upper);
    *out = value;
    return 0;
}
