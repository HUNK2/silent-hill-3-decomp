/* lighting/shadow_composite: 0x001cae20 to 0x001cc4c0. The grouping is likely. */

#include "basic.h"
#include "game/lighting/shadow_composite.h"
#include "game/graphics/gs_display.h"
#include "game/lighting/flashlight.h"
#include "game/lighting/map_shadow.h"
#include "game/lighting/shadow_settings.h"
#include "game/lighting/shadow_stage_rules.h"
#include "game/texture/texture_upload.h"

/* Inferred UV pairs, colors and screen bounds. Page indexes one of
 * two pairs in each quadword. */

typedef union { __int128 q; u64 d[2]; unsigned w[4]; float uv[2][2]; } Tag;
#define UV(t) do { p[n].uv[0][0]=(t).uv[page][0]; p[n].uv[0][1]=(t).uv[page][1]; p[n].w[2]=0x3f800000; p[n].w[3]=0; n++; } while(0)
#define XY(x,y) do { p[n].w[0]=(x); p[n].w[1]=(y); p[n].w[2]=16; p[n].w[3]=0; n++; } while(0)
#define HEAD() do { p[n].d[0]=0x702b400000008001ULL; p[n].d[1]=0xe512512; n++; } while(0)
#define FLUSH() do { p[n].d[1]=0x3f; p[n].d[0]=0; n++; } while(0)
/* GS packet covering a centred square with 64-pixel sprites. */
typedef union {
    unsigned word[4];
    unsigned long long longword[2];
} Packet;
/* Build a 256 by 256 grid of 64 by 32 sprites, centered on GS coordinate 0x800.
   Names are inferred from the packed GIF tag and the XYZ fields. */
typedef union {
    unsigned int color[4];
    unsigned long long quad[2];
} GsEntry;
typedef union {
    unsigned word[4];
    unsigned long long halves[2];
    __int128 quad;
} Qword;
typedef struct {
    unsigned int w0;
    unsigned int w1;
    unsigned int w2;
    unsigned int w3;
} Qw;
typedef struct {
    unsigned long long lo;
    unsigned long long hi;
} Qw64;
typedef union { __int128 q; u64 d[2]; unsigned w[4]; } Tag_1cb8a0;
#define DMA(t,n) do { (t).w[0]=0x10000000|(n); (t).w[1]=0; (t).w[2]=0; (t).w[3]=0x50000000|(n); } while(0)
#define HEADER(t,n) do { (t).w[3]=0; (t).w[2]=14; (t).w[1]=0x10000000; (t).w[0]=0x8000|(n); } while(0)
#define STATE(t,r,v) do { (t).d[1]=(r); (t).d[0]=(v); } while(0)
#define IMAGE(t,n) do { (t).w[3]=0; (t).w[2]=0; (t).w[1]=0x8000000; (t).w[0]=0x8000|(n); } while(0)
#define REF(t,n,a) do { (t).w[0]=0x30000000|(n); (t).w[1]=(a)&0x7fffffff; (t).w[2]=0; (t).w[3]=0; (t).w[3]=0x50000000|(n); } while(0)
#define LINK(t,f) do { Tag_1cb8a0 *r=(f); REF(t,(r->w[0]&0x7fff)+1,(unsigned)r); } while(0)
typedef struct {
    unsigned int w[12];
    unsigned int w30[2];
    unsigned long long d38;
} Pkt1c;
typedef union { unsigned words[4]; u64 halves[2]; __int128 all; } Quad;

extern int shadow_rules_is_merged_mode(void);
extern int shadow_build_background_packets(void);
extern int shadow_build_character_packets(void);
extern void shadow_get_stage_and_room(void *, void *);
extern int shadow_prepare_draw_packets(int, int);
extern void *shadow_build_if_special_area(void);
extern int dma_server_queue_packet(int, void *);
extern int light_count_shadow_sources(void);
extern Tag_1cb8a0 *shadow_get_scaled_color(void);
extern Tag_1cb8a0 *shadow_get_scaled_map_color(void);
extern int shadow_is_half_resolution(void);
extern int shadow_get_blend_mode(void);
extern int shadow_get_map_blur_count(void);
extern int shadow_get_blur_count(void);
extern Tag *shadow_composite_build_screen_quads(Tag *p,Tag *a,Tag *b,Tag *color,int page);
extern Qword *shadow_composite_build_subtract_pass(Qword *out);
extern Tag_1cb8a0 *gs_display_get_draw_env(void);
extern unsigned int *gs_display_get_shadow_draw_env(void);
extern Tag_1cb8a0 *gs_display_get_shadow_work_env(int);
extern unsigned int *gs_display_get_shadow_rgb_state(void);
extern Tag_1cb8a0 *gs_display_get_test_packet(int);
extern int shadow_composite_end_offset_x;
extern int shadow_composite_end_offset_y;
extern int shadow_composite_filter_is_linear;
extern Tag shadow_composite_left_start_uvs;
extern Tag shadow_composite_left_end_uvs;
extern Tag shadow_composite_right_start_uvs;
extern Tag shadow_composite_right_end_uvs;
extern int shadow_normal_draw_uses_half_resolution;
extern int shadow_composite_start_offset_x;
extern int shadow_composite_start_offset_y;
extern char shadow_composite_packet_buffer;
extern Tag_1cb8a0 *shadow_composite_packet_position;

Tag *shadow_composite_build_screen_quads(Tag *p,Tag *a,Tag *b,Tag *color,int page)
{
    Tag uv0=shadow_composite_left_start_uvs,uv1=shadow_composite_left_end_uvs,uv2=shadow_composite_right_start_uvs,uv3=shadow_composite_right_end_uvs;
    int n=0;
    int base=gs_display_get_shadow_work_page(page)<<5;
    p[n].q=0;
    p[n].w[0]=0x1000000a;
    n++;
    p[n].d[0]=0x1000000000000005ULL;
    p[n].d[1]=14;
    n++;
    p[n].d[0]=0;
    p[n].d[1]=0x3f;
    n++;
    p[n++]=*b;
    p[n++]=*a;
    p[n].d[1]=6;
    p[n].d[0]=(u64)base|0x620010000ULL;
    n++;
    p[n].d[1]=0x14;
    if(shadow_composite_filter_is_linear) p[n++].d[0]=0x60;
    else p[n++].d[0]=0;
    HEAD();
    UV(uv0);
    p[n++]=*color;
    XY(shadow_composite_start_offset_x+0x7000,shadow_composite_start_offset_y+0x7000);
    UV(uv1);
    p[n++]=*color;
    XY(0x8000,0x9000);
    FLUSH();
    HEAD();
    UV(uv2);
    p[n++]=*color;
    XY(0x8000,0x7000);
    UV(uv3);
    p[n++]=*color;
    XY(shadow_composite_end_offset_x+0x9000,shadow_composite_end_offset_y+0x9000);
    FLUSH();
    p[0].w[0]=0x10000000|(n-1);
    p[0].w[1]=0;
    p[0].w[2]=0x11000000;
    p[0].w[3]=0x50000000|(n-1);
    p[n].q=0;
    p[n].w[0]=0x60000000;
    n++;
    return p+n;
}

void shadow_composite_init_subtract_grid(void)
{
    extern Packet shadow_composite_subtract_grid_packet[];
    int cursor = 0;
    Packet *packet = shadow_composite_subtract_grid_packet;
    int width, height;
    int blocks, x, y, origin;

    if (shadow_is_half_resolution()) {
        width = 256;
        height = 256;
    } else {
        width = 256;
        height = 256;
    }
    origin = 2048 - (width >> 1);
    blocks = height / 64;
    packet[cursor].longword[0] = 0x3023400000008000ULL | (blocks * blocks);
    packet[cursor].longword[1] = 0x551;
    cursor++;
    for (y = 0; y < blocks; y++) {
        for (x = 0; x < blocks; x++) {
            packet[cursor].word[0] = 0x80;
            packet[cursor].word[1] = 0x80;
            packet[cursor].word[2] = 0x80;
            packet[cursor].word[3] = 0x80;
            cursor++;
            packet[cursor].longword[0] = (unsigned long long)((origin + x * 64) * 16)
                | ((unsigned long long)((origin + y * 64) * 16) << 32);
            packet[cursor].longword[1] = 0x10;
            cursor++;
            packet[cursor].longword[0] = (unsigned long long)((origin + (x + 1) * 64) * 16)
                | ((unsigned long long)((origin + (y + 1) * 64) * 16) << 32);
            packet[cursor].longword[1] = 0x10;
            cursor++;
        }
    }
}

void shadow_composite_init_white_grid(void)
{
    extern GsEntry shadow_composite_white_grid_packet[];
    int width, height;
    int column, row;
    int left, top;
    int index;
    GsEntry *entries;

    width = height = 0x100;
    left = 0x800 - (width >> 1);
    top = 0x800 - (height >> 1);
    index = 0;
    entries = shadow_composite_white_grid_packet;

    entries[index].quad[0] = 0x3023400000008020ULL;
    entries[index].quad[1] = 0x551;
    index++;
    for (row = 0; row < height / 32; ++row) {
        for (column = 0; column < width / 64; ++column) {
            entries[index].color[0] = 255;
            entries[index].color[1] = 255;
            entries[index].color[2] = 255;
            entries[index].color[3] = 128;
            index++;
            entries[index].quad[0] = (unsigned long long)((left + column * 64) << 4) |
                ((unsigned long long)((top + row * 32) << 4) << 32);
            entries[index].quad[1] = 16;
            index++;
            entries[index].quad[0] = (unsigned long long)((left + (column + 1) * 64) << 4) |
                ((unsigned long long)((top + (row + 1) * 32) << 4) << 32);
            entries[index].quad[1] = 16;
            index++;
        }
    }
}

Qword *shadow_composite_build_subtract_pass(Qword *out)
{
    extern char shadow_composite_subtract_grid_packet[];
    out[0].word[0] = 0x10000004;
    out[0].word[1] = 0;
    out[0].word[2] = 0x11000000;
    out[0].word[3] = 0x50000004;
    out[1].halves[0] = 0x1000000000000003ULL;
    out[1].halves[1] = 0xe;
    out[2].halves[1] = 0x3f;
    out[2].halves[0] = 0;
    out[3].halves[1] = 0x47;
    out[3].halves[0] = 0x38002;
    out[4].halves[1] = 0x42;
    out[4].halves[0] = 0x42;
    out[5].word[0] = 0x30000031;
    out[5].word[1] = (unsigned)shadow_composite_subtract_grid_packet & 0x7fffffff;
    out[5].word[2] = 0;
    out[5].word[3] = 0;
    out[5].word[3] = 0x50000031;
    out[0].word[0] = 0x10000004;
    out[0].word[1] = 0;
    out[0].word[2] = 0x11000000;
    out[0].word[3] = 0x50000004;
    out[6].quad = 0;
    out[6].word[0] = 0x60000000;
    return out + 7;
}

unsigned char *shadow_composite_build_copy_to_work(unsigned int arg0, int arg1, unsigned char *arg2) {
    Qw *q = (Qw *)arg2;
    *(__int128 *)(arg2 + 0x00) = 0;
    *(unsigned int *)(arg2 + 0x00) = 0x1000000A;
    *(unsigned long long *)(arg2 + 0x10) = 0x1000000000000003ULL;
    *(unsigned long long *)(arg2 + 0x18) = 0x0EULL;
    *(unsigned long long *)(arg2 + 0x20) = 0;
    *(unsigned long long *)(arg2 + 0x28) = 0x3FULL;
    *(unsigned long long *)(arg2 + 0x38) = 0x06ULL;
    if (shadow_is_half_resolution() == 0) {
        *(unsigned long long *)(arg2 + 0x30) = (0x0EULL << 32) | 0x64A20000ULL | (unsigned long long)arg0;
    } else {
        *(unsigned long long *)(arg2 + 0x30) = (0x0EULL << 32) | 0x20A10000ULL | (unsigned long long)arg0;
    }
    *(unsigned long long *)(arg2 + 0x48) = 0x14ULL;
    *(unsigned long long *)(arg2 + 0x40) = 0;
    *(unsigned long long *)(arg2 + 0x50) = 0x7000400000008001ULL | ((unsigned long long)(unsigned)(arg1 | 0x16) << 47);
    *(unsigned long long *)(arg2 + 0x58) = 0x0E512512ULL;
    *(unsigned int *)(arg2 + 0x60) = 0;
    *(unsigned int *)(arg2 + 0x64) = 0;
    *(unsigned int *)(arg2 + 0x68) = 0x3F800000;
    *(unsigned int *)(arg2 + 0x6C) = 0;
    *(unsigned int *)(arg2 + 0x7C) = 0x80;
    *(unsigned int *)(arg2 + 0x78) = 0x80;
    *(unsigned int *)(arg2 + 0x74) = 0x80;
    *(unsigned int *)(arg2 + 0x70) = 0x80;
    *(unsigned int *)(arg2 + 0x80) = 0x7800;
    *(unsigned int *)(arg2 + 0x84) = 0x7800;
    *(unsigned int *)(arg2 + 0x88) = 0x10;
    *(unsigned int *)(arg2 + 0x8C) = 0;
    *(unsigned int *)(arg2 + 0x90) = 0x3F800000;
    *(unsigned int *)(arg2 + 0x94) = 0x3F800000;
    *(unsigned int *)(arg2 + 0x98) = 0x3F800000;
    *(unsigned int *)(arg2 + 0x9C) = 0;
    *(unsigned int *)(arg2 + 0xAC) = 0x80;
    *(unsigned int *)(arg2 + 0xA8) = 0x80;
    *(unsigned int *)(arg2 + 0xA4) = 0x80;
    *(unsigned int *)(arg2 + 0xA0) = 0x80;
    *(unsigned int *)(arg2 + 0xB0) = 0x8800;
    *(unsigned int *)(arg2 + 0xB4) = 0x8800;
    *(unsigned int *)(arg2 + 0xB8) = 0x10;
    *(unsigned int *)(arg2 + 0xBC) = 0;
    *(unsigned long long *)(arg2 + 0xC0) = 0;
    *(unsigned long long *)(arg2 + 0xC8) = 0x3FULL;
    q->w0 = 0x1000000C;
    q->w1 = 0;
    q->w2 = 0x11000000;
    q->w3 = 0x5000000C;
    *(__int128 *)(arg2 + 0xd0) = 0;
    *(unsigned int *)(arg2 + 0xD0) = 0x60000000;
    return arg2 + 0xE0;
}

unsigned char *shadow_composite_build_blur_pass(unsigned int arg0, unsigned char *p) {
    *(__int128 *)(p + 0x00) = 0;
    *(unsigned int *)(p + 0x00) = 0x1000000a;
    *(unsigned long long *)(p + 0x10) = 0x1000000000000003ULL;
    *(unsigned long long *)(p + 0x18) = 0x0eULL;
    *(unsigned long long *)(p + 0x20) = 0ULL;
    *(unsigned long long *)(p + 0x28) = 0x3fULL;
    *(unsigned long long *)(p + 0x38) = 6ULL;
    *(unsigned long long *)(p + 0x30) = (0x0eULL << 32) | 0x20010000u | arg0;
    *(unsigned long long *)(p + 0x48) = 0x14ULL;
    *(unsigned long long *)(p + 0x40) = 0x60ULL;
    *(unsigned long long *)(p + 0x50) = 0x700b400000008001ULL;
    *(unsigned long long *)(p + 0x58) = 0x0e512512ULL;
    *(float *)(p + 0x60) = 1.0f;
    *(float *)(p + 0x64) = 1.0f;
    *(float *)(p + 0x68) = 1.0f;
    *(float *)(p + 0x6c) = 0.0f;
    *(int *)(p + 0x7c) = 0x80;
    *(int *)(p + 0x78) = 0x80;
    *(int *)(p + 0x74) = 0x80;
    *(int *)(p + 0x70) = 0x80;
    *(int *)(p + 0x80) = 0x7800;
    *(int *)(p + 0x84) = 0x7800;
    *(int *)(p + 0x88) = 0x10;
    *(int *)(p + 0x8c) = 0;
    *(float *)(p + 0x90) = 0.0f;
    *(float *)(p + 0x94) = 0.0f;
    *(float *)(p + 0x98) = 1.0f;
    *(float *)(p + 0x9c) = 0.0f;
    *(int *)(p + 0xac) = 0x80;
    *(int *)(p + 0xa8) = 0x80;
    *(int *)(p + 0xa4) = 0x80;
    *(int *)(p + 0xa0) = 0x80;
    *(int *)(p + 0xb0) = 0x8800;
    *(int *)(p + 0xb4) = 0x8800;
    *(int *)(p + 0xb8) = 0x10;
    *(int *)(p + 0xbc) = 0;
    *(unsigned long long *)(p + 0xc0) = 0ULL;
    *(unsigned long long *)(p + 0xc8) = 0x3fULL;
    *(unsigned int *)(p + 0x00) = 0x1000000c;
    *(unsigned int *)(p + 0x04) = 0;
    *(unsigned int *)(p + 0x08) = 0x11000000;
    *(unsigned int *)(p + 0x0c) = 0x5000000c;
    *(__int128 *)(p + 0xd0) = 0;
    *(unsigned int *)(p + 0xd0) = 0x60000000;
    return p + 0xe0;
}

void shadow_composite_reset_packets(void) {
     shadow_composite_packet_position = (Tag_1cb8a0 *)(&shadow_composite_packet_buffer); }

int shadow_composite_queue_passes(int mode,int count)
{
    extern Tag_1cb8a0 shadow_composite_white_grid_packet[];
    int i;
    unsigned page=0;
    Tag_1cb8a0 *begin=shadow_composite_packet_position;
    Tag_1cb8a0 *p;
    int bases[2],result;
    bases[0]=gs_display_get_shadow_work_page(0)<<5;
    bases[1]=gs_display_get_shadow_work_page(1)<<5;
    p=(Tag_1cb8a0 *)shadow_composite_build_subtract_pass((Qword *)begin);
    LINK(p[-1],gs_display_get_shadow_work_env(0));
    DMA(p[0],4);
    HEADER(p[1],3);
    STATE(p[2],0x3b,0x8080);
    STATE(p[3],0x47,0x38000);
    STATE(p[4],0x42,0x88);
    p=(Tag_1cb8a0 *)shadow_composite_build_copy_to_work(gs_display_get_shadow_page()<<5,64,(unsigned char *)(p+5));
    LINK(p[-1],gs_display_get_shadow_work_mask(1,0));
    DMA(p[0],3);
    HEADER(p[1],2);
    STATE(p[2],0x47,0x3c000);
    STATE(p[3],0x42,0x98);
    REF(p[4],97,(unsigned)shadow_composite_white_grid_packet);
    LINK(p[5],gs_display_get_test_packet(2));
    p+=6;
    for(i=0;i<count;i++,page^=1) {
        LINK(p[0],gs_display_get_shadow_work_env(page^1));
        p=(Tag_1cb8a0 *)shadow_composite_build_blur_pass(bases[page],(unsigned char *)(p+1));
        p--;
    }
    LINK(p[0],gs_display_get_draw_env());
    DMA(p[1],3);
    HEADER(p[2],2);
    STATE(p[3],0x47,0x38000);
    STATE(p[4],0x4e,0x13a0001c0ULL);
    p+=5;
    switch(mode) {
    case 0:
        LINK(p[0],gs_display_get_frame_packet_rgb());
        p=(Tag_1cb8a0 *)shadow_composite_build_screen_quads((Tag *)(p+1),(Tag *)(shadow_get_alpha_state()),(Tag *)(shadow_get_test_state()),(Tag *)(shadow_get_scaled_color()),page);
        break;
    case 1:
        if(shadow_get_blend_mode()!=1) {
            LINK(p[0],gs_display_get_frame_packet_rgb());
            p++;
        } else {
            LINK(p[0],gs_display_get_frame_packet());
            DMA(p[1],2);
            HEADER(p[2],1);
            STATE(p[3],0x4a,1);
            p+=4;
        }
        p=(Tag_1cb8a0 *)shadow_composite_build_screen_quads((Tag *)p,(Tag *)(shadow_get_map_alpha_state()),(Tag *)(shadow_get_map_test_state()),(Tag *)(shadow_get_scaled_map_color()),page);
        break;
    }
    LINK(p[-1],gs_display_get_state_packet());
    LINK(p[0],gs_display_get_frame_packet());
    p[1].q=0;
    p[1].w[0]=0x70000000;
    result=dma_server_queue_packet(1,begin);
    shadow_composite_packet_position=p+2;
    return result;
}

void shadow_composite_queue_buffer_clear(void) {
    Pkt1c *s0 = ((Pkt1c *)shadow_composite_packet_position);
    unsigned int *p;
    p = gs_display_get_shadow_draw_env();
    s0->w[0] = ((*p & 0x7fff) + 1) | 0x30000000;
    s0->w[1] = (unsigned int)p & 0x7fffffff;
    s0->w[2] = 0;
    s0->w[3] = 0;
    s0->w[3] = ((*p & 0x7fff) + 1) | 0x50000000;
    s0->w[4] = 0x50000000;
    s0->w[5] = (unsigned int)gs_display_get_shadow_clear_packet();
    s0->w[6] = 0;
    s0->w[7] = 0;
    p = gs_display_get_shadow_rgb_state();
    s0->w[8] = ((*p & 0x7fff) + 1) | 0x30000000;
    s0->w[9] = (unsigned int)p & 0x7fffffff;
    s0->w[10] = 0;
    s0->w[11] = 0;
    s0->w[11] = ((*p & 0x7fff) + 1) | 0x50000000;
    s0->w30[0] = 0x70000000;
    s0->w30[1] = 0;
    s0->d38 = 0;
    dma_server_queue_packet(1, s0);
    shadow_composite_packet_position = (Tag_1cb8a0 *)(s0 + 1);
}

void shadow_composite_queue_depth_copy(void)
{
    Quad *out = ((Quad *)shadow_composite_packet_position);
    out[0].words[0] = 0x1000000a;
    out[0].words[1] = 0;
    out[0].words[2] = 0;
    out[0].words[3] = 0x5000000a;
    out[1].words[3] = 0;
    out[1].words[2] = 14;
    out[1].words[1] = 0x10000000;
    out[1].words[0] = 0x8009;
    out[2].halves[1] = 0x3b;
    out[2].halves[0] = 0x8000000000ULL;
    out[3].halves[1] = 0x47;
    out[3].halves[0] = 0x38002;
    out[4].halves[1] = 0x4e;
    out[4].halves[0] = 0x13a0001c0ULL;
    out[5].words[0] = gs_display_get_shadow_depth_page() | 0x3a040000;
    out[5].words[1] = 0;
    out[5].halves[1] = 0x4c;
    out[6].halves[1] = 6;
    out[6].halves[0] = (gs_display_get_zbuf_page() << 5) | 0xe67a20000ULL;
    out[7].halves[0] = 0;
    out[7].halves[1] = 0x14;
    out[8].halves[1] = 0x18;
    out[8].halves[0] = 0x780000007800ULL;
    out[9].halves[0] = 0x00ff000000ff0000ULL;
    out[9].halves[1] = 0x40;
    out[10].halves[1] = 8;
    out[10].halves[0] = 0;
    out[11].words[0] = 0x1000000a;
    out[11].words[1] = 0;
    out[11].words[2] = 0;
    out[11].words[3] = 0x5000000a;
    out[12].halves[0] = 0x908b400000008001ULL;
    out[12].halves[1] = 0xeee513513ULL;
    out[13].halves[0] = 0;
    out[13].halves[1] = 0;
    out[14].words[0] = 128;
    out[14].words[1] = 128;
    out[14].words[2] = 128;
    out[14].words[3] = 128;
    out[15].halves[0] = 0x780000007800ULL;
    out[15].halves[1] = 16;
    out[16].halves[0] = 0x200000002000ULL;
    out[16].halves[1] = 0;
    out[17].words[0] = 128;
    out[17].words[1] = 128;
    out[17].words[2] = 128;
    out[17].words[3] = 128;
    out[18].halves[0] = 0x880000008800ULL;
    out[18].halves[1] = 16;
    out[19].halves[1] = 15;
    out[20].halves[1] = 0x47;
    out[20].halves[0] = 0x58002;
    out[21].halves[1] = 0x4e;
    out[21].halves[0] = (u64)gs_display_get_shadow_depth_page() | 0x13a000000ULL;
    out[22].all = 0;
    out[22].words[0] = 0x70000000;
    dma_server_queue_packet(1, out);
    shadow_composite_packet_position = (Tag_1cb8a0 *)(out + 23);
}

void shadow_composite_draw_frame(void)
{
    int iVar1;
    int iVar2;
    int lVar3;
    int uStack_8;
    int uStack_4;

    shadow_composite_reset_packets();
    shadow_get_stage_and_room(&uStack_8, &uStack_4);
    lVar3 = shadow_rules_is_special_area(uStack_8,uStack_4);
    if (lVar3 != 0) {
        shadow_composite_draw_special_area();
    }
    else {
        iVar1 = light_count_shadow_sources();
        iVar2 = flashlight_is_on();
        if ((iVar1 + iVar2 != 0) || (lVar3 = shadow_rules_has_fixed_light(), lVar3 != 0)) {
            shadow_composite_draw_normal();
        }
    }
}

void shadow_composite_draw_normal(void)
{
    int value0;
    int result7;

    value0 = shadow_normal_draw_uses_half_resolution;
    shadow_set_half_resolution(value0);
    shadow_build_background_packets();
    shadow_build_character_packets();
    result7 = shadow_rules_is_merged_mode();
    switch (result7) {
    case 0:
        shadow_composite_draw_separate();
        break;
    case 1:
        shadow_composite_draw_merged();
        break;
    }
}

void shadow_composite_draw_separate(void)
{
    int iVar2;
    int iVar1;
    int iVar3;

    iVar1 = map_shadow_build();
    iVar2 = shadow_prepare_draw_packets(1,1);
    if ((iVar2 != 0) || (iVar1 != 0)) {
        texture_reserve_slots();
        iVar3 = shadow_is_half_resolution();
        if (iVar3 != 0) {
            shadow_composite_queue_depth_copy();
        }
        if (iVar1 != 0) {
            shadow_composite_queue_buffer_clear();
            dma_server_queue_packet(1,(void *)iVar1);
            iVar1 = shadow_get_map_blur_count();
            shadow_composite_queue_passes(1,iVar1);
        }
        if (iVar2 != 0) {
            shadow_composite_queue_buffer_clear();
            dma_server_queue_packet(1,(void *)iVar2);
            iVar1 = shadow_get_blur_count();
            shadow_composite_queue_passes(0,iVar1);
        }
        texture_release_slots();
    }
}

void shadow_composite_draw_merged(void)
{
    int iVar2;
    int iVar1;
    int iVar3;

    iVar1 = map_shadow_build();
    iVar2 = shadow_prepare_draw_packets(0,0);
    if ((iVar2 != 0) || (iVar1 != 0)) {
        texture_reserve_slots();
        iVar3 = shadow_is_half_resolution();
        if (iVar3 != 0) {
            shadow_composite_queue_depth_copy();
        }
        if (iVar1 != 0) {
            shadow_composite_queue_buffer_clear();
            dma_server_queue_packet(1,(void *)iVar1);
            if (iVar2 != 0) {
                dma_server_queue_packet(1,(void *)iVar2);
            }
            iVar1 = shadow_get_map_blur_count();
            shadow_composite_queue_passes(1,iVar1);
        }
        texture_release_slots();
    }
}

void shadow_composite_draw_special_area(void)
{
    void *result0;

    result0 = shadow_build_if_special_area();
    if (result0 != 0) {
        dma_server_queue_packet(1, result0);
    }
}
