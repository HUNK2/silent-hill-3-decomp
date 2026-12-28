/* graphics/gs_display_setup: 0x003374d0 to 0x00337ab0. The grouping is well supported. */

#include "game/graphics/gs_display_setup.h"

/* Likely a GS display environment based on PMODE, SMODE2, DISPFB,
   DISPLAY, BGCOLOR. Field roles and defaults inferred. Bitfield packing
   and the unaligned byte fragments assume the PS2 MWCC ABI. */
typedef unsigned Bits;
typedef struct {
    struct {
        Bits en1:1,en2:1,crtmd:3,mmod:1,amod:1,slbg:1,alpha:8,unused:16,high:32;
    } pmode;
    struct { Bits interlace:1,field:1,dpms:2,reserved:28,unused:32; } smode2;
    struct { Bits page:9,width:6,format:5,reserved:12,x:11,y:11,unused:10; } dispfb;
    struct { Bits x:12,y:11,magh:4,magv:2,reserved:3,width:12,height:11,unused:9; } display;
    struct { Bits r:8,g:8,b:8,unused:8,high:32; } bg;
} Environment;
/* Quadword buffer capacity derived from the 0x300-byte local packet area. */
typedef union { __int128 wide; unsigned word[4]; unsigned long long half[2]; } Quad;
typedef union { unsigned int w[4]; __int128 alignment; } PacketWord;

extern void sceGsPutDispEnv(Environment *);
extern void dma_server_wait(unsigned, int, int);
extern int dma_server_queue_packet(unsigned, void *);
extern unsigned char boot_logo_pixels[];
extern Environment boot_logo_display_env_template;

void boot_logo_set_display(void)
{
    Environment e=boot_logo_display_env_template;
    e.pmode.en1=0;
    e.pmode.en2=1;
    e.pmode.crtmd=1;
    e.pmode.mmod=1;
    e.pmode.amod=1;
    e.pmode.slbg=0;
    e.pmode.alpha=0;
    e.pmode.unused=0;
    e.pmode.high=0;
    e.smode2.interlace=1;
    e.smode2.field=0;
    e.smode2.dpms=0;
    e.smode2.unused=0;
    e.dispfb.page=0;
    e.dispfb.width=8;
    e.dispfb.format=1;
    e.dispfb.x=0;
    e.dispfb.y=32;
    e.dispfb.reserved=0;
    e.dispfb.unused=0;
    e.display.x=652;
    e.display.y=50;
    e.display.magh=4;
    e.display.magv=0;
    e.display.width=2559;
    e.display.height=895;
    e.display.reserved=0;
    e.display.unused=0;
    e.bg.r=0;
    e.bg.g=0;
    e.bg.b=0;
    e.bg.unused=0;
    e.bg.high=0;
    sceGsPutDispEnv(&e);
}

void boot_logo_upload(void)
{
    unsigned char data[0x300];
    Quad *p = (Quad *)data;
    int result;
    ((unsigned *)data)[0] = 0x10000006;
    ((unsigned *)data)[3] = 0x50000006;
    ((unsigned *)data)[1] = 0;
    ((unsigned *)data)[2] = 0;
    p[1].word[0] = 0x8004;
    p[1].word[1] = 0x10000000;
    p[1].word[2] = 14;
    p[1].word[3] = 0;
    p[2].half[0] = 0x3240000030000ULL;
    p[2].half[1] = 0x50;
    p[3].half[0] = 0;
    p[3].half[1] = 0x51;
    p[4].word[0] = 192;
    p[4].word[1] = 32;
    p[4].half[1] = 0x52;
    p[5].half[0] = 0;
    p[5].half[1] = 0x53;
    p[6].word[0] = 0x8600;
    p[6].word[1] = 0x08000000;
    p[6].word[2] = 0;
    p[6].word[3] = 0;
    p[7].word[0] = 0x30000600;
    p[7].word[1] = (unsigned)boot_logo_pixels;
    p[7].word[2] = 0;
    p[7].word[3] = 0x50000600;
    p[8].word[0] = 0x70000000;
    p[8].word[1] = 0;
    p[8].word[2] = 0;
    p[8].word[3] = 0;
    result = dma_server_queue_packet(1, data);
    dma_server_wait(1, result, 0);
}

void boot_logo_draw(void) {
    PacketWord packet[64];
    unsigned int *w = (unsigned int *)packet;
    unsigned long long *q = (unsigned long long *)packet;
    packet[0].w[0] = 0x10000011;
    packet[0].w[3] = 0x50000011;
    packet[0].w[1] = 0;
    packet[0].w[2] = 0;
    w[4] = 0x8008;
    w[5] = 0x10000000;
    w[6] = 0xE;
    w[7] = 0;
    q[4] = 0x80000;
    q[5] = 0x4C;
    q[6] = 0x13A0001C0ULL;
    q[7] = 0x4E;
    q[8] = 0;
    q[9] = 0x3F;
    q[10] = 0;
    q[11] = 0x45;
    w[24] = 1;
    w[25] = 0;
    q[13] = 0x1A;
    q[14] = 0x3000A;
    q[15] = 0x47;
    q[16] = 0;
    q[17] = 8;
    q[18] = 0;
    q[19] = 0x14;
    q[20] = 0x7000000000008001ULL;
    q[21] = 0x05353160;
    q[22] = 0x116;
    q[23] = 0;
    q[24] = 0x56000E400ULL;
    q[25] = 0;
    w[52] = 0x80;
    w[53] = 0x80;
    w[54] = 0x80;
    w[55] = 0x80;
    w[56] = 0;
    w[57] = 0;
    q[29] = 0;
    w[60] = 0x8200;
    w[61] = 0x8A00;
    w[62] = 0;
    w[63] = 0;
    w[64] = 0xC00;
    w[65] = 0x200;
    q[33] = 0;
    w[68] = 0x8E00;
    w[69] = 0x8C00;
    w[70] = 0;
    w[71] = 0;
    w[72] = 0x70000000;
    w[73] = 0;
    w[74] = 0;
    w[75] = 0;
    dma_server_wait(1, dma_server_queue_packet((unsigned)1, (void *)((unsigned int)q)), 0);
}

void boot_logo_show(void)
{
    boot_logo_set_display();
    boot_logo_upload();
    boot_logo_draw();
}
