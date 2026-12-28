/* CRI ADX loop information. The header is big-endian; field meanings and
   output names are provisional. */
extern int adx_read_version(const unsigned char *, int, unsigned char *, unsigned char *);

/* The 16-bit swaps repeat the halfword read, as an unprotected macro would. */
static inline int swap32(int value)
{
    return ((value >> 24) & 0xff) | ((value >> 8) & 0xff00) | ((value << 8) & 0xff0000) | (value << 24);
}

int adx_read_loop_info(const unsigned char *data, int length, int *offset, short *enabled,
    short *reserved, int *start, int *startByte, int *end, int *endByte)
{
    unsigned char version, revision;
    int result, needed, pos;

    *enabled = 0;
    result = adx_read_version(data, length, &version, &revision);
    if (result != 0)
        return result;
    needed = 48;
    if (version == 4)
        needed = 60;
    if (length < needed)
        return -1;
    if ((unsigned short)(((*(const unsigned short *)data >> 8) & 0xff) | ((*(const unsigned short *)data << 8) & 0xff00)) != 0x8000)
        return -2;
    if ((short)(((*(const short *)(data + 2) >> 8) & 0xff) | ((*(const short *)(data + 2) << 8) & 0xff00)) < needed - 4)
        return -1;
    pos = 20;
    if (version == 4)
        pos = 32;
    *offset = (short)(((*(const short *)(data + pos) >> 8) & 0xff) | ((*(const short *)(data + pos) << 8) & 0xff00));
    pos += 2;
    *enabled = (short)(((*(const short *)(data + pos) >> 8) & 0xff) | ((*(const short *)(data + pos) << 8) & 0xff00));
    pos += 2;
    if (*enabled != 1)
        return -2;
    pos += 2;
    *reserved = (short)(((*(const short *)(data + pos) >> 8) & 0xff) | ((*(const short *)(data + pos) << 8) & 0xff00));
    pos += 2;
    *start = swap32(*(const int *)(data + pos));
    pos += 4;
    *startByte = swap32(*(const int *)(data + pos));
    pos += 4;
    *end = swap32(*(const int *)(data + pos));
    pos += 4;
    *endByte = swap32(*(const int *)(data + pos));
    return 0;
}
