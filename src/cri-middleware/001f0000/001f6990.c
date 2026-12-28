int adx_read_basic_info(const unsigned char *data, int bytes, short *headerSize,
    unsigned char *encoding, signed char *channels, signed char *blockSize,
    unsigned char *flags, unsigned *rate, unsigned *samples, int *samplesPerBlock)
{
    if (bytes < 16)
        return -1;
    if ((data[1] | (data[0] << 8)) != 0x8000)
        return -2;
    *headerSize = (data[3] | (data[2] << 8)) + 4;
    *encoding = data[4];
    *blockSize = data[5];
    *channels = data[6];
    *flags = data[7];
    *rate = (data[8] << 24) | (data[9] << 16) | (data[10] << 8) | data[11];
    *samples = (data[12] << 24) | (data[13] << 16) | (data[14] << 8) | data[15];
    if (!*channels)
        *samplesPerBlock = 0;
    else
        *samplesPerBlock = (*blockSize * 8 - 16) / *channels;
    return 0;
}
