typedef struct {
    char reserved0[7];
    unsigned char headerUnits, encoding, flags;
    char reserved1[2];
    int dataSize;
    char reserved2[0x1a];
    unsigned short rate;
} Header;

int adxb_read_spsd_info(const Header *data, int length, short *header, signed char *type,
    signed char *bits, signed char *stride, signed char *channels, int *rate,
    int *samples, int *mode, short *encoding)
{
    *header = data->headerUnits * 16;
    *channels = (data->flags & 3) + 1;
    *rate = data->rate;
    switch (data->encoding) {
    case 0:
        *bits = 16;
        *stride = *channels * 2;
        *mode = 1;
        *encoding = 0;
        *samples = data->dataSize / 2;
        break;
    case 1: {
        int count;

        *bits = 8;
        count = *channels;
        *stride = count;
        *mode = 1;
        *encoding = 1;
        *samples = data->dataSize;
        break;
    }
    case 2:
    case 3: {
        int count;

        *bits = 4;
        count = *channels;
        *stride = count;
        *mode = 2;
        *encoding = 2;
        *samples = data->dataSize * 2;
        break;
    }
    }
    *stride = 2;
    *mode = 1;
    *samples = data->dataSize / 2;
    *bits = 16;
    *type = -1;
    return 0;
}
