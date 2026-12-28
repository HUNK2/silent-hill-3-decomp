typedef union {
    unsigned char byte[32];
    unsigned short half[16];
} Header;

extern int adx_read_version(const Header *, int, unsigned char *, unsigned char *);

static inline unsigned join_be(unsigned word, unsigned low, unsigned upperMask)
{
    return low | ((word << 8) & upperMask);
}

int adx_read_history(const Header *header, int size, short *first, short *second)
{
    unsigned char mode, unused;
    if (adx_read_version(header, size, &mode, &unused) != 0)
        return -1;
    if (mode >= 4) {
        unsigned upperMask;
        if (size < 32)
            return -1;
        upperMask = ~0xffu;
        if ((unsigned short)join_be(header->half[0], header->half[0] >> 8, upperMask) != 0x8000)
            return -2;
        if ((short)join_be(header->half[1], header->byte[3], upperMask) < 28)
            return -1;
        first[0] = join_be(header->half[12], header->half[12] >> 8, upperMask);
        second[0] = join_be(header->half[13], header->half[13] >> 8, upperMask);
        first[1] = join_be(header->half[14], header->half[14] >> 8, upperMask);
        second[1] = join_be(header->half[15], header->half[15] >> 8, upperMask);
    } else {
        second[1] = 0;
        first[1] = 0;
        second[0] = 0;
        first[0] = 0;
    }
    return 0;
}
