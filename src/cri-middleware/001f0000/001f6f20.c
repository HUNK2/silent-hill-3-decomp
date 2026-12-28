/* Header fields are big-endian bytes on a little-endian EE target. */
static inline unsigned join_be(unsigned word, unsigned low, unsigned mask)
{
    return low | ((word << 8) & mask);
}

int adx_read_end_code(const unsigned short *header, int bytes, unsigned short *length)
{
    unsigned short marker;
    unsigned upper;
    if (bytes < 16)
        return -1;
    upper = ~0xffu;
    marker = header[0];
    if ((unsigned short)join_be(marker, marker >> 8, upper) != 0x8001)
        return -2;
    *length = join_be(header[1], ((const unsigned char *)header)[3], upper) + 4;
    return 0;
}
