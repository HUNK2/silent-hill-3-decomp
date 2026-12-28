/* graphics/vram_setup: 0x001cc710 to 0x001cc9e0. The grouping is likely. */

#include "basic.h"
#include "game/graphics/vram_setup.h"

/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: highlight_texture_get_tex0 @ 0x001cc710 (28 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): c5a268aa400a9a1052a44177acbf7a019005e1f06b4a989d2f23b09a65318650
 */

typedef unsigned long ulong;

typedef int bool;
#ifndef NULL
#define NULL ((void *)0)
#endif
typedef union {
    unsigned words[64];
    unsigned long long wide[32];
    __int128 quad[16];
} Packet;
/* Clears a render target through the GIF channel. The packet is built on the
 * stack as 64 quadwords. Field names follow the GS command stream. */

typedef union { __int128 q; u64 d[2]; unsigned w[4]; } Packet_1cc9e0;
#define GIF(i,n) do { p[i].w[3]=0; p[i].w[2]=14; p[i].w[1]=0x10000000; p[i].w[0]=0x8000|(n); } while(0)
#define AD(i,v,r) do { p[i].d[1]=(r); p[i].d[0]=(v); } while(0)
#define PAIR(i,v,r) do { p[i].d[0]=(v); p[i].d[1]=(r); } while(0)
#define XY(i,x,y) PAIR(i,((u64)(x) | ((u64)(y)<<32)),16)
#define COLOR(i,c) do { p[i].w[0]=(c); p[i].w[1]=0; p[i].w[2]=0; p[i].w[3]=0; } while(0)
#define FRAME(i,c) do { p[i].w[0]=(c); p[i].w[1]=0; p[i].d[1]=0x4c; } while(0)
#define DMA(i,n) do { p[i].w[0]=0x10000000|(n); p[i].w[1]=0; p[i].w[2]=0; p[i].w[3]=0; } while(0)
#define END(i) do { p[i].w[0]=0x70000000; p[i].w[1]=0; p[i].d[1]=0; } while(0)

extern void FlushCache(int);
extern void sceGsSyncPath(int, int);
extern float powf(float, float);
extern Packet_1cc9e0 *gs_display_get_frame_reg(void);
extern Packet_1cc9e0 *gs_display_get_scissor_reg(void);
extern Packet_1cc9e0 *gs_display_get_xyoffset_reg(void);
extern float sqrtf(float);

#define true 1
#define false 0
u64 highlight_texture_get_tex0(void) {
    return 0x00000005980075c0ULL;
}
#undef true
#undef false

static inline float clamp01(float value)
{
    return value < 0.0f ? 0.0f : value > 1.0f ? 1.0f : value;
}
void vram_build_highlight_texture(char *buffer)
{
    int x;
    int y;
    register unsigned *destination = (unsigned *)buffer;
    int row = 0;
    for (y = 0; y < 64; ++y, row += 64) {

        float fy = -1.0f + (float)y / 64.0f * 2.0f;
        float fy2 = fy * fy;

        for (x = 0; x < 64; ++x) {
            float fx = -1.0f + (float)x / 64.0f * 2.0f;
            float square = fx * fx;
            float radius = clamp01(1.0f - (square + fy2));
            float shade = powf(sqrtf(radius), 8.0f);
            float alpha = 128.0f;
            int color = (int)(shade * 255.0f);
            int a = (int)alpha;
            destination[x + row] = ((unsigned)a << 24) | (color << 16) | (color << 8) | color;
        }
    }
}

void vram_upload_highlight_texture(void)
{
    Packet packet;
    __int128 texture[1024];

    vram_build_highlight_texture((void *)texture);
    packet.words[0] = 0x10000006;
    packet.words[1] = 0;
    packet.words[2] = 0;
    packet.words[3] = 0;
    packet.words[7] = 0;
    packet.words[6] = 0xe;
    packet.words[5] = 0x10000000;
    packet.words[4] = 0x8004;
    packet.wide[5] = 0x50;
    packet.wide[4] = 0x000135c000010000ULL;
    packet.wide[7] = 0x51;
    packet.wide[6] = 0;
    packet.words[16] = 0x40;
    packet.words[17] = 0x40;
    packet.wide[9] = 0x52;
    packet.wide[11] = 0x53;
    packet.wide[10] = 0;
    packet.words[27] = 0;
    packet.words[26] = 0;
    packet.words[25] = 0x08000000;
    packet.words[24] = 0x8400;
    packet.words[28] = 0x30000400;
    packet.words[29] = (unsigned)texture & 0x7fffffff;
    packet.words[30] = 0;
    packet.words[31] = 0;
    packet.quad[8] = 0;
    packet.words[32] = 0x70000000;
    FlushCache(0);
    sceGsSyncPath(0, 0);
    *(volatile unsigned *)0x1000a020 = 0;
    *(volatile unsigned *)0x1000a030 = (unsigned)&packet;
    *(volatile unsigned *)0x1000a000 = 0x105;
    sceGsSyncPath(0, 0);
}

void vram_clear_frame_buffers(void)
{
    Packet_1cc9e0 p[64];
    int n = 1;
    int end;

    GIF(n, 4); ++n;
    AD(n, 0x38002, 0x47); ++n;
    AD(n, 0x13a0001c0ULL, 0x4e); ++n;
    p[n].q = gs_display_get_xyoffset_reg()->q; ++n;
    p[n].q = gs_display_get_scissor_reg()->q; ++n;
    PAIR(n, 0x4003400000008003ULL, 0x551e); ++n;
    FRAME(n, 0x80000); ++n;
    COLOR(n, 0); ++n;
    XY(n, 0x7000, 0x7000); ++n;
    XY(n, 0x9000, 0x9000); ++n;
    FRAME(n, 0x80080); ++n;
    COLOR(n, 0); ++n;
    XY(n, 0x7000, 0x7000); ++n;
    XY(n, 0x9000, 0x9000); ++n;
    FRAME(n, 0x80100); ++n;
    COLOR(n, 0); ++n;
    XY(n, 0x7000, 0x7000); ++n;
    XY(n, 0x9000, 0x9000); ++n;
    GIF(n, 1); ++n;
    p[n++] = *gs_display_get_frame_reg();
    end = n;
    DMA(0, end - 1);
    END(end);

    FlushCache(0);
    sceGsSyncPath(0, 0);
    *(volatile unsigned int *)0x1000a020 = 0;
    *(Packet_1cc9e0 *volatile *)0x1000a030 = p;
    *(volatile unsigned int *)0x1000a000 = 0x105;
    sceGsSyncPath(0, 0);
}
