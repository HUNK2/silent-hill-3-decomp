/* graphics/gauge_rectangles: 0x001de250 to 0x001de390. The grouping is likely. */

#include "game/graphics/gauge_rectangles.h"

typedef union { __int128 quad; unsigned int word[4]; } Header;

extern void sceVif1PkOpenGifTag(void *,__int128);
extern void sceVif1PkCloseGifTag(void *);
extern void sceVif1PkAddGsData(void *,unsigned long long);
extern void *effect_packet_get_current(int);
extern Header gauge_filled_rect_gif_tag;
extern Header gauge_line_gif_tag;

void gauge_draw_filled_rect(int *color,int *first,int *last,int mode,int batch)
{
    Header header=gauge_filled_rect_gif_tag;
    union { float f; unsigned int u; } fixed;
    void *packet;
    int alpha;
    unsigned long long rgb;
    fixed.f=1.0f;
    packet=effect_packet_get_current(batch);
    sceVif1PkOpenGifTag(packet,header.quad);
    sceVif1PkAddGsData(packet,((unsigned long long)(long long)mode << 6) | 14);
    rgb=(unsigned long long)(long long)color[0] |
                         ((unsigned long long)(long long)color[1]<<8) |
                         ((unsigned long long)(long long)color[2]<<16);
    alpha=mode ? color[3] : 0x80;
    sceVif1PkAddGsData(packet,rgb | ((unsigned long long)(long long)alpha<<24) |
                         ((unsigned long long)fixed.u<<32));
    sceVif1PkAddGsData(packet,(unsigned long long)(long long)first[0] |
                         ((unsigned long long)(long long)first[1]<<16) |
                         ((unsigned long long)(long long)first[2]<<32));
    sceVif1PkAddGsData(packet,(unsigned long long)(long long)last[0] |
                         ((unsigned long long)(long long)last[1]<<16) |
                         ((unsigned long long)(long long)last[2]<<32));
    sceVif1PkCloseGifTag(packet);
}

void gauge_draw_line(int *color,int *first,int *last,int mode,int batch)
{
    Header header=gauge_line_gif_tag;
    union { float f; unsigned int u; } fixed;
    void *packet;
    int alpha;
    unsigned long long rgb;
    fixed.f=1.0f;
    packet=effect_packet_get_current(batch);
    sceVif1PkOpenGifTag(packet,header.quad);
    sceVif1PkAddGsData(packet,((unsigned long long)(long long)mode << 6) | 9);
    rgb=(unsigned long long)(long long)color[0] |
                         ((unsigned long long)(long long)color[1]<<8) |
                         ((unsigned long long)(long long)color[2]<<16);
    alpha=mode ? color[3] : 0x80;
    sceVif1PkAddGsData(packet,rgb | ((unsigned long long)(long long)alpha<<24) |
                         ((unsigned long long)fixed.u<<32));
    sceVif1PkAddGsData(packet,(unsigned long long)(long long)first[0] |
                         ((unsigned long long)(long long)first[1]<<16) |
                         ((unsigned long long)(long long)first[2]<<32));
    sceVif1PkAddGsData(packet,(unsigned long long)(long long)last[0] |
                         ((unsigned long long)(long long)last[1]<<16) |
                         ((unsigned long long)(long long)last[2]<<32));
    sceVif1PkCloseGifTag(packet);
}
