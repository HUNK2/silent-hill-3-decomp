typedef struct {
    unsigned char reserved0[0x20];
    unsigned long long packed;
    unsigned char reserved1[8];
    unsigned long long display;
} Display;

void sceGsSetHalfOffset(Display *output, short x, short y, short offset_y)
{
    unsigned long long display = output->display;
    long long x_center, y_center;
    long long x_word, y_word;
    unsigned long long packed_x, packed_y;

    y_word = (long long)y;
    y_center = (long long)((int)((display >> 48) & 0x7ff) + 1) >> 1;
    x_word = (long long)x;
    x_center = (long long)((int)((display >> 16) & 0x7ff) + 1) >> 1;
    y_word -= y_center;
    x_word -= x_center;
    packed_y = (unsigned long long)y_word << 4;
    packed_x = (unsigned long long)x_word << 4;
    if (offset_y)
        output->packed = packed_x | ((packed_y + 8) << 32);
    else
        output->packed = packed_x | (packed_y << 32);
}
