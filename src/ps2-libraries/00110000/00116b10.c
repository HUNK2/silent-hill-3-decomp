typedef unsigned long long Word;

typedef union {
    Word word;
    struct {
        Word count : 15;
        Word end : 1;
        Word control : 44;
        Word register_count : 4;
    } bits;
} Tag;

typedef union {
    Word word;
    struct {
        Word count : 4;
        Word reserved : 60;
    } bits;
} Descriptor;

typedef struct {
    Tag tag;
    Descriptor descriptor;
} PacketHeader;

typedef union {
    Word word;
    struct {
        Word offset : 9;
        Word reserved : 55;
    } bits;
} Surface;

typedef struct {
    char pad00[0x38];
    Surface near_surface;
    char pad40[0x10];
    PacketHeader first;
    Surface far_surface;
    char pad68[0xd8];
    PacketHeader second;
} DrawBuffers;

typedef union {
    Word layout;
    short first_mode;
} DisplayConfig;

extern const DisplayConfig *sceGsGetGParam(void);
extern void sceGsSetDefDispEnv(void *, short, short, short, short, short);
extern int sceGsSetDefDrawEnv(void *, short, short, short, short, short);
extern int sceGsSetDefClear(void *, short, short, short, short, short, unsigned, unsigned,
                        unsigned char, unsigned char, unsigned);
extern short gs_get_frame_page_count(short, short, short);

void sceGsSetDefDBuff(void *buffer, short format, short width, short height,
                  short scan, short mode, short overlay)
{
    unsigned char *packet = buffer;
    const DisplayConfig *display = sceGsGetGParam();
    DrawBuffers *draw;
    short tiles;

    sceGsSetDefDispEnv(packet, format, width, height, 0, 0);
    sceGsSetDefDispEnv(packet + 0x28, format, width, height, 0, 0);
    sceGsSetDefDrawEnv(packet + 0x60, format, width, height, scan, mode);
    sceGsSetDefDrawEnv(packet + 0x150, format, width, height, scan, mode);
    if (overlay) {
        int x = 2048 - (width >> 1);
        int y = 2048 - (height >> 1);
        sceGsSetDefClear(packet + 0xe0, scan, x, y, width, height, 0, 0, 0, 0, 0);
        sceGsSetDefClear(packet + 0x1d0, scan, x, y, width, height, 0, 0, 0, 0, 0);
    }
    draw = buffer;
    sh3_zero_block_at(&draw->second);
    sh3_zero_block_at(&draw->first);
    draw->first.tag.bits.count = overlay ? 14 : 8;
    draw->first.tag.bits.end = 1;
    draw->first.tag.bits.register_count = 1;
    draw->first.descriptor.bits.count = 14;
    draw->second.tag.bits.count = overlay ? 14 : 8;
    draw->second.tag.bits.end = 1;
    draw->second.tag.bits.register_count = 1;
    draw->second.descriptor.bits.count = 14;
    tiles = gs_get_frame_page_count(format, width, height);
    if ((display->layout & 0x0000ffff0000ffffull) == 0x0000000100000001ull ||
        display->first_mode == 0) {
        short half = tiles >> 1;
        draw->near_surface.bits.offset = half;
        draw->far_surface.bits.offset = tiles >> 1;
    }
}
