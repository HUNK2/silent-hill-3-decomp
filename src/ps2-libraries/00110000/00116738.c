typedef unsigned long long Word;
typedef struct { Word value, register_id; } RegisterWrite;

/* Returns the GS buffer size; only the low halfword is used here. */
extern int gs_get_frame_page_count(int, int, int);

/* Build the eight-register GS draw environment. Register names inferred. */
int sceGsSetDefDrawEnv(RegisterWrite *packet, short format, short width,
                 short height, short scan, short mode)
{
    packet[0].register_id = 0x4c;
    packet[0].value = (Word)(((width + 63) >> 6) & 63) << 16 | (Word)(format & 15) << 24;
    packet[1].register_id = 0x4e;
    if (scan == 0)
        packet[1].value = (Word)(short)gs_get_frame_page_count(format, width, height)
                        | (Word)(mode & 15) << 24 | (Word)1 << 32;
    else
        packet[1].value = (Word)(short)gs_get_frame_page_count(format, width, height)
                        | (Word)(mode & 15) << 24;
    packet[2].register_id = 0x18;
    packet[2].value = (Word)(2048LL - (short)(width >> 1)) << 4
                    | (Word)(2048LL - (short)(height >> 1)) << 36;
    packet[3].register_id = 0x40;
    packet[3].value = (Word)(width - 1) << 16 | (Word)(height - 1) << 48;
    packet[4].register_id = 0x1a;
    packet[4].value |= 1;
    packet[5].register_id = 0x46;
    packet[5].value |= 1;
    packet[6].register_id = 0x45;
    if (format & 2)
        packet[6].value |= 1;
    else
        packet[6].value &= ~(Word)1;
    packet[7].register_id = 0x47;
    if (scan)
        packet[7].value = (Word)(scan & 3) << 17 | 0x10000;
    else
        packet[7].value = 0x30000;
    sh3_ee_sync_loads();
    return 8;
}
