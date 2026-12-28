typedef struct {
    short type;
    unsigned char channel, flags, blockSize, reserved;
    int rate, blockCount, sampleCount;
} Header;

extern int adx_read_basic_info(const unsigned short *, int, short *,
                        unsigned char *, unsigned char *, unsigned char *,
                        unsigned char *, int *, int *, int *);

int adx_get_header_length(const unsigned short *data, int bytes, int *type)
{
    Header header;
    unsigned short marker;
    if (bytes < 2)
        return 0;
    marker = (unsigned short)((data[0] << 8) | (data[0] >> 8));
    if (marker != 0x8000)
        return 0;
    if (adx_read_basic_info(data, bytes, &header.type, &header.channel, &header.flags,
                     &header.blockSize, &header.reserved, &header.sampleCount,
                     &header.rate, &header.blockCount) < 0)
        return 0;
    *type = header.type;
    return 1;
}
