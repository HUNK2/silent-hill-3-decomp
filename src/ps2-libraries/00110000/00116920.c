typedef unsigned long long Word;
typedef struct { Word value, register_id; } RegisterWrite;

/* Build a six-register clear packet: test, primitive, colour, two corners. */
int sceGsSetDefClear(RegisterWrite *packet, short scan, short x, short y,
                 short width, short height, unsigned char red,
                 unsigned char green, unsigned char blue, unsigned char alpha,
                 unsigned depth)
{
    packet[0].register_id = 0x47;
    packet[0].value = 0x30000;
    packet[1].register_id = 0;
    packet[1].value = 6;
    packet[2].register_id = 1;
    packet[2].value = (Word)red | (Word)green << 8 | (Word)blue << 16
                    | (Word)alpha << 24 | (Word)0x3f800000 << 32;
    packet[3].register_id = 5;
    packet[3].value = (Word)(x << 4) | (Word)(y << 4) << 16 | (Word)depth << 32;
    packet[4].register_id = 5;
    packet[4].value = (Word)((x + width) << 4) | (Word)((y + height) << 4) << 16 | (Word)depth << 32;
    packet[5].register_id = 0x47;
    if (scan)
        packet[5].value = (Word)(scan & 3) << 17 | 0x10000;
    else
        packet[5].value = 0x30000;

    sh3_ee_sync_loads();
    return 6;
}
