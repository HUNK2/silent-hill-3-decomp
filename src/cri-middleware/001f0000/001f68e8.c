extern int memcmp(const void *, const void *, unsigned);
extern const char D_003bfe28[];

int adx_check_signature(const unsigned char *data, int bytes, short *offset)
{
    int headerSize;
    int lowByte;
    const unsigned char *signature;
    int nextOffset;
    if (bytes < 16)
        return 0;
    lowByte = data[1] | (data[0] << 8);
    if (lowByte != 0x8000)
        return 0;

    lowByte = data[3];
    headerSize = (data[2] << 8) | lowByte;
    signature = (const unsigned char *)((unsigned int)data + (unsigned int)(headerSize - 2));
    nextOffset = headerSize + 4;
    if (bytes <= 0x7fff)
        return 0;
    if (memcmp(signature, D_003bfe28, 6))
        return 0;
    if (offset)
        *offset = nextOffset;
    return 1;
}






