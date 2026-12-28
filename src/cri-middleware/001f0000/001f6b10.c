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

int adx_read_version(const Header *h, int size, unsigned char *a, unsigned char *b)
{
    unsigned short magic;
    short length;
    unsigned upper;
    if (size < 20)
        return -1;
    upper = ~0xffu;
    magic = join_be(h->magic, h->magic >> 8, upper);
    if (magic != 0x8000)
        return -2;
    length = (short)join_be(h->length.word, h->length.bytes[1], upper);
    if (length < 16)
        return -1;
    *a = h->a;
    *b = h->b;
    return 0;
}
