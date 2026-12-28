/* effect/screen_filter: 0x001ec480 to 0x001ee950. The grouping is well supported. */

#include "basic.h"
#include "vector.h"
#include "game/effect/screen_filter.h"
#include "game/cutscene/cutscene_screen_effects.h"
#include "game/effect/billboards_and_beam_blade.h"
#include "game/effect/noise_filter.h"
#include "game/effect/screen_fade.h"
#include "game/graphics/room_draw_programs.h"
#include "game/graphics/screen_tile_layer.h"
#include "game/main/global_flags.h"
#include "game/map/room_lookup.h"

typedef struct {
    unsigned char reserved;
    unsigned char low : 6;
    unsigned char leftFlag : 1;
    unsigned char rightFlag : 1;
} State;
/* Graphics packet fields and helper return types inferred from the command stream. */

typedef union { __int128 q; u64 d[2]; unsigned w[4]; float f[4]; unsigned char b[16]; } Packet;
#define DMA(i,n) do { p[i].w[0]=0x10000000|(n); p[i].w[1]=0; p[i].w[2]=0; p[i].w[3]=0x50000000|(n); } while(0)
#define GIF(i,n) do { p[i].w[3]=0; p[i].w[2]=14; p[i].w[1]=0x10000000; p[i].w[0]=0x8000|(n); } while(0)
#define AD(i,v,r) do { p[i].d[1]=(r); p[i].d[0]=(v); } while(0)
#define PAIR(i,v,r) do { p[i].d[0]=(v); p[i].d[1]=(r); } while(0)
#define XY(i,x,y) PAIR(i,((u64)(x) | ((u64)(y)<<32)),16)
#define END(i) do { p[i].w[0]=0x70000000; p[i].w[1]=0; p[i].d[1]=0; } while(0)
#define COLOR(i,c) do { p[i].w[0]=(c); p[i].w[1]=0; p[i].w[2]=0; p[i].w[3]=0; } while(0)
/* Two GS packets followed by a DMA end tag. */
typedef union { __int128 data; unsigned word[4]; unsigned long long half[2]; } Tag;

/* Inferred screen-effect packet, 16-byte entries, stage and color controls. */

extern int memset(int, int, int);
extern int dma_server_queue_packet(int, Quad *);
extern void screen_get_brightness_color(Packet *);
extern void screen_get_brightness_inverse(Packet *);
extern int screen_output_get_point_filter(void);
extern Packet *screen_grid_get_gray_list(int *);
extern Packet *gs_display_get_scissor_reg(void);
extern Packet *gs_display_get_xyoffset_reg(void);
extern int gs_display_get_shown_page(void);
extern int gs_display_get_buffer_address(int);
extern Packet *gs_display_get_rgb_frame_reg(void);
extern Packet *gs_display_get_frame_packet(void);
extern Packet *gs_display_get_full_frame_reg(void);
extern Packet *screen_filter_build_letterbox_packet(int color, void *data);
extern Tag *screen_filter_build_side_bars_packet(Tag *p);
extern void screen_filter_build_afterimage_packet(Packet **dest);
extern void screen_filter_build_copy_packet(Packet **dest, int width, int height, int base);
extern void screen_filter_build_blur_packet(Quad **,int,int,int,int,int);
static int screen_filter_get_size_log2(int size);
extern void screen_filter_build_shifted_copy_packet(Packet **dest, unsigned width, unsigned height, unsigned base, int alpha, int mode, float u, float v);
extern int screen_filter_letterbox_bar_height;
extern unsigned char screen_filter_shift_copy_brightness;
extern float screen_filter_shift_jitter_amount;
extern short screen_filter_letterbox_color;
extern short screen_filter_letterbox_color;
extern unsigned char screen_filter_side_bars_are_enabled;
extern unsigned char screen_filter_side_bars_are_enabled;
extern unsigned char screen_filter_default_afterimage_was_applied;
extern unsigned char screen_filter_afterimage_alpha;
extern unsigned char screen_filter_alpha_test_is_enabled;
extern unsigned char screen_filter_alpha_test_method;
extern unsigned char screen_filter_alpha_test_ref;
extern unsigned char screen_filter_dest_alpha_test_is_enabled;
extern long long screen_filter_shift_blend_register_number;
extern long long screen_filter_shift_test_register_number;
extern short screen_filter_shift_offset_x;
extern short screen_filter_shift_offset_y;
extern signed char screen_filter_blur_dest_alpha_test_is_enabled;
extern signed char screen_filter_blur_dest_alpha_test_mode;
extern int screen_filter_blur_depth;
extern int screen_filter_snapshot_frame_register;
extern const Vector screen_filter_snapshot_frame_register_alt;
extern int screen_filter_snapshot_frame_write_mask;
extern long long screen_filter_snapshot_frame_register_number;
extern long long screen_filter_snapshot_texture_register_number;

/* Signature and global addresses provisional. */  void screen_filter_disable_default_afterimage(void) { *(short *)0x1f1d3b0 = 0; }

void screen_filter_enable_default_afterimage(void) {
    extern unsigned short screen_filter_default_afterimage_is_enabled; screen_filter_default_afterimage_is_enabled = 1; }

void screen_filter_enable_side_bars(void) { screen_filter_side_bars_are_enabled = 1; }

void screen_filter_enable_side_bars_room(void) { screen_filter_side_bars_are_enabled = 1; }

void screen_filter_init(void)
{
    extern short screen_filter_default_afterimage_is_enabled;
    extern long long screen_filter_shift_blend_register;
    extern long long screen_filter_shift_test_register;
    extern long long screen_filter_snapshot_texture_register;
    extern unsigned char screen_filter_settings[];
    memset((int)screen_filter_settings,0,0x90);
    screen_filter_default_afterimage_is_enabled = 0;
    screen_filter_shift_blend_register_number = 0x42;
    screen_filter_shift_blend_register = 0x68;
    screen_filter_shift_test_register_number = 0x47;
    screen_filter_shift_test_register = 0x347fd;
    screen_filter_letterbox_color = 0xffff;
    cutscene_effect_init();
    screen_filter_snapshot_frame_write_mask = 0;
    screen_filter_snapshot_frame_register = 0xa0101a3;
    screen_filter_snapshot_frame_register_number = 0x4c;
    screen_filter_snapshot_texture_register_number = 6;
    screen_filter_snapshot_texture_register = 0x598a07460;
}

void screen_filter_request_letterbox(int arg0)
{
    global_flag_set(6);
    screen_filter_letterbox_color = arg0;
}

/* Signature and global addresses provisional. */  void screen_filter_set_mode(int x) { *(int *)0x1f1d3d0 = x; }

/* Signature and global addresses provisional. */  int screen_filter_get_mode(void) { return *(int *)0x1f1d3d0; }

/* Signature and global addresses provisional. */  void screen_filter_set_afterimage_alpha(char x) { *(char *)0x1f1d3dd = x; }

/* Signature and global addresses provisional. */  void screen_filter_set_point_sampling(char x) { *(char *)0x1f1d3dc = x; }

/* Signature and global addresses provisional. */  unsigned char screen_filter_get_point_output(void) { return *(unsigned char *)0x1f1d3dc; }

/* Signature and global addresses provisional. */  void screen_filter_set_alpha_test(char x) { *(char *)0x1f1d3e1 = x; }

/* Signature and global addresses provisional. */  void screen_filter_set_alpha_test_method(char x) { *(char *)0x1f1d3e2 = x; }

/* Signature and global addresses provisional. */  void screen_filter_set_dest_alpha_test(char x) { *(char *)0x1f1d3e4 = x; }

/* Signature and global addresses provisional. */  void screen_filter_set_alpha_test_ref(char x) { *(char *)0x1f1d3e3 = x; }

/* Signature and global addresses provisional. */  void screen_filter_set_shift_alpha(char x) { *(char *)0x1f1d3f4 = x; }

void screen_filter_set_shift_offset(short x, short y) { screen_filter_shift_offset_x=x; screen_filter_shift_offset_y=y; }

void screen_filter_set_shift_dest_alpha_test(int left, int right)
{
    extern State screen_filter_shift_test_register;
    State *state;
    (state = &screen_filter_shift_test_register)->leftFlag = left;
    state->rightFlag = right;
}

/* Signature and global addresses provisional. */  void screen_filter_set_blur_dest_test(char x) { *(char *)0x1f1d41b = x; }

/* Signature and global addresses provisional. */  void screen_filter_set_blur_dest_mode(char x) { *(char *)0x1f1d41c = x; }

/* Signature and global addresses provisional. */  void screen_filter_set_blur_count(char x) { *(char *)0x1f1d416 = x; }

/* Signature and global addresses provisional. */  void screen_filter_set_blur_spacing(char x) { *(char *)0x1f1d417 = x; }

/* Signature and global addresses provisional. */  void screen_filter_set_blur_strength(char x) { *(char *)0x1f1d418 = x; }

/* Signature and global addresses provisional. */  unsigned char screen_filter_get_blur_strength(void) { return *(unsigned char *)0x1f1d418; }

/* Signature and global addresses provisional. */  void screen_filter_set_blur_alpha_ref(char x) { *(char *)0x1f1d419 = x; }

/* Signature and global addresses provisional. */  void screen_filter_set_blur_test_mode(char x) { *(char *)0x1f1d41a = x; }

void screen_filter_set_blur(unsigned char arg0,unsigned char arg1,unsigned char arg2,unsigned char arg3,
                                  unsigned char arg4,unsigned char arg5,unsigned char arg6)
{
    extern signed char screen_filter_blur_count;
    extern signed char screen_filter_blur_spacing;
    extern int screen_filter_settings;
    extern signed char screen_filter_blur_strength;
    extern signed char screen_filter_blur_alpha_ref;
    extern signed char screen_filter_blur_test_mode;
    screen_filter_blur_count = arg0;
    screen_filter_blur_spacing = arg1;
    screen_filter_settings = 4;
    screen_filter_blur_strength = arg2;
    screen_filter_blur_alpha_ref = arg3;
    screen_filter_blur_dest_alpha_test_is_enabled = arg4;
    screen_filter_blur_dest_alpha_test_mode = arg5;
    screen_filter_blur_test_mode = arg6;
}

/* Signature and global addresses provisional. */  void screen_filter_set_blur_depth(int x) { *(int *)0x1f1d424 = x; }

Packet *screen_filter_build_letterbox_packet(int color, void *data)
{
    Packet *p = data;
    int n = 0;
    DMA(n,13); ++n;
    GIF(n,5); ++n;
    AD(n,0x38002,0x47); ++n;
    AD(n,0x13a0001c0ULL,0x4e); ++n;
    p[n].q = gs_display_get_frame_packet()->q; ++n;
    p[n].q = gs_display_get_xyoffset_reg()->q; ++n;
    p[n].q = gs_display_get_scissor_reg()->q; ++n;
    PAIR(n,0x3003400000008002ULL,0x551); ++n;
    if (!global_flag_is_set(16)) {
        COLOR(n,color); ++n;
        XY(n,0x7000,0x8b30); ++n;
        XY(n,0x9000,0x9000); ++n;
        COLOR(n,color); ++n;
        XY(n,0x7000,0x7000); ++n;
        XY(n,0x9000,0x74d0); ++n;
    } else {
        COLOR(n,color); ++n;
        XY(n,0x7000,0x8000+((256-screen_filter_letterbox_bar_height)<<4)); ++n;
        XY(n,0x9000,0x9000); ++n;
        COLOR(n,color); ++n;
        XY(n,0x7000,0x7000); ++n;
        XY(n,0x9000,0x8000-((256-screen_filter_letterbox_bar_height)<<4)); ++n;
    }
    DMA(n,7); ++n;
    PAIR(n,0x3003400000008002ULL,0x551); ++n;
    COLOR(n,0); ++n;
    XY(n,0x7000,0x9000); ++n;
    XY(n,0x7020,0x7000); ++n;
    COLOR(n,0); ++n;
    XY(n,0x9000,0x9000); ++n;
    XY(n,0x8fe0,0x7000); ++n;
    END(n); ++n;
    return p + n;
}

Tag *screen_filter_build_side_bars_packet(Tag *p)
{
    extern const Tag *gs_display_get_frame_packet(void);
    extern const Tag *gs_display_get_xyoffset_reg(void);
    extern const Tag *gs_display_get_scissor_reg(void);
    p[0].word[0] = 0x10000006;
    p[0].word[1] = 0;
    p[0].word[2] = 0;
    p[0].word[3] = 0x50000006;
    p[1].word[3] = 0;
    p[1].word[2] = 14;
    p[1].word[1] = 0x10000000;
    p[1].word[0] = 0x8005;
    p[2].half[1] = 0x47;
    p[2].half[0] = 0x38002;
    p[3].half[1] = 0x4e;
    p[3].half[0] = 0x13a0001c0ULL;
    p[4] = *gs_display_get_frame_packet();
    p[5] = *gs_display_get_xyoffset_reg();
    p[6] = *gs_display_get_scissor_reg();
    p[7].word[0] = 0x10000007;
    p[7].word[1] = 0;
    p[7].word[2] = 0;
    p[7].word[3] = 0x50000007;
    p[8].half[0] = 0x3003400000008002ULL;
    p[8].half[1] = 0x551;
    p[9].word[0] = 0;
    p[9].word[1] = 0;
    p[9].word[2] = 0;
    p[9].word[3] = 0;
    p[10].half[0] = 0x900000007000ULL;
    p[10].half[1] = 0x10;
    p[11].half[0] = 0x700000007020ULL;
    p[11].half[1] = 0x10;
    p[12].word[0] = 0;
    p[12].word[1] = 0;
    p[12].word[2] = 0;
    p[12].word[3] = 0;
    p[13].half[0] = 0x900000009000ULL;
    p[13].half[1] = 0x10;
    p[14].half[0] = 0x700000008fe0ULL;
    p[14].half[1] = 0x10;
    p[15].word[0] = 0x70000000;
    p[15].word[1] = 0;
    p[15].half[1] = 0;
    return p + 16;
}

void screen_filter_build_afterimage_packet(Packet **dest)
{
    int n = 0;
    Packet *p = *dest;
    Packet saved;
    int count;
    DMA(n,10); ++n;
    GIF(n,9); ++n;
    AD(n,0,0x3f); ++n;
    AD(n,0x38002,0x47); ++n;
    AD(n,0x13a0001c0ULL,0x4e); ++n;
    AD(n,(gs_display_get_shown_page()<<5)|0x664020000ULL,6); ++n;
    PAIR(n,0,0x14); ++n;
    AD(n,5,8); ++n;
    AD(n,((u64)screen_filter_afterimage_alpha<<32)|0x64,0x42); ++n;
    AD(n,(u64)screen_filter_alpha_test_is_enabled | ((u64)screen_filter_alpha_test_method<<1) | ((u64)screen_filter_alpha_test_ref<<4) |
         ((u64)screen_filter_dest_alpha_test_is_enabled<<14) | ((u64)screen_filter_alpha_test_method<<15) | 0x30000,0x47); ++n;
    if (screen_filter_alpha_test_is_enabled) {
        count = map_get_area();
        p[n].q = gs_display_get_full_frame_reg()->q; ++n;
        DMA(n,9); ++n;
        PAIR(n,0x80ab400000008001ULL,0xeee53531ULL); ++n;
        screen_get_brightness_inverse(&p[n]);
        p[n].w[3]=127;
        screen_get_brightness_color(&saved);
        if (saved.w[0]<120) p[n].w[3]=saved.w[0];
        ++n;
        PAIR(n,0,0); ++n;
        XY(n,0x7000,0x7000); ++n;
        PAIR(n,0x200000002000ULL,0); ++n;
        XY(n,0x9000,0x9000); ++n;
        PAIR(n,0x60,0x14); ++n;
        AD(n,0x58002,0x47); ++n;
        p[n].q = gs_display_get_rgb_frame_reg()->q; ++n;
    } else {
        Packet *list;
        p[n].q = gs_display_get_rgb_frame_reg()->q; ++n;
        list = screen_grid_get_gray_list(&count);
        DMA(n,2); ++n;
        GIF(n,1); ++n;
        AD(n,0x156,0); ++n;
        p[n].w[0]=0x30000000|count;
        p[n].w[1]=(unsigned)list & 0x7fffffff;
        p[n].w[2]=0;
        p[n].w[3]=0;
        p[n].w[3]=0x50000000|count;
        ++n;
        DMA(n,4); ++n;
        GIF(n,3); ++n;
        PAIR(n,0x60,0x14); ++n;
        AD(n,0x58002,0x47); ++n;
        p[n].q = gs_display_get_rgb_frame_reg()->q; ++n;
    }
    END(n); ++n;
    *dest=p+n;
}

void screen_filter_build_copy_packet(Packet **dest, int width, int height, int base)
{
    Packet *p = *dest;
    int n = 0;
    DMA(n,8); ++n;
    GIF(n,7); ++n;
    AD(n,0x38002,0x47); ++n;
    p[n].w[0]=((width/64)<<16)|base;
    p[n].w[1]=0;
    p[n].d[1]=0x4c;
    ++n;
    AD(n,0,0x3f); ++n;
    AD(n,(u64)gs_display_get_buffer_address(7)|0x664020000ULL,6); ++n;
    PAIR(n,0x60,0x14); ++n;
    {
        u64 x = (2048ULL - (width>>1)) << 4;
        u64 y = (2048ULL - (height>>1)) << 4;
        AD(n,x | (y<<32),0x18); ++n;
    }
    PAIR(n,((u64)(width-1)<<16)|((u64)(height-1)<<48),0x40); ++n;
    DMA(n,10); ++n;
    PAIR(n,0x908b400000008001ULL,0xeeee53531ULL); ++n;
    p[n].w[3]=128;
    p[n].w[2]=128;
    p[n].w[1]=128;
    p[n].w[0]=128;
    ++n;
    PAIR(n,0,0); ++n;
    XY(n,(2048-width/2)<<4,(2048-height/2)<<4); ++n;
    PAIR(n,0x200000002000ULL,0); ++n;
    XY(n,(2048+width/2)<<4,(2048+height/2)<<4); ++n;
    p[n].w[0]=(gs_display_get_buffer_address(7)/32)|0x80000;
    p[n].w[1]=0;
    p[n].d[1]=0x4c;
    ++n;
    p[n].q=gs_display_get_xyoffset_reg()->q; ++n;
    p[n].q=gs_display_get_scissor_reg()->q; ++n;
    AD(n,0,0x3f); ++n;
    END(n); ++n;
    *dest=p+n;
}

void screen_filter_build_snapshot_packet(unsigned char **arg0) {
    unsigned long long *p = (unsigned long long *)(*arg0);
    unsigned int *w = (unsigned int *)p;
    w[0] = 0x10000013;
    w[1] = 0;
    w[2] = 0;
    w[3] = 0x50000013;
    w[7] = 0;
    w[6] = 0xe;
    w[5] = 0x10000000;
    w[4] = 0x8009;
    p[5] = 0x3f;
    p[4] = 0;
    p[7] = 0x47;
    p[6] = 0x38002;
    p[9] = 0x4e;
    p[8] = 0x13a0001c0ULL;
    p[11] = 6;
    p[10] = 0x664020000ULL | (long long)(gs_display_get_shown_page() << 5);
    p[12] = 0x60;
    p[13] = 0x14;
    p[15] = 8;
    p[14] = 0;
    *(Vector *)(p + 16) = screen_filter_snapshot_frame_register_alt;
    p[19] = 0x18;
    p[18] = 0x00007e0000007e00ULL;
    p[20] = 0x003F0000003F0000ULL;
    p[21] = 0x40;
    p[22] = 0x808B400000008001ULL;
    p[23] = 0xEEE53531ULL;
    w[48] = 0x80;
    w[49] = 0x80;
    w[50] = 0x80;
    w[51] = 0x80;
    p[26] = 0;
    p[27] = 0;
    p[28] = 0x00007E0000007E00ULL;
    p[29] = 0x10;
    p[30] = 0x0000200000002000ULL;
    p[31] = 0;
    p[32] = 0x0000820000008200ULL;
    p[33] = 0x10;
    *(__int128 *)(p + 34) = *(__int128 *)gs_display_get_full_frame_reg();
    *(__int128 *)(p + 36) = *(__int128 *)gs_display_get_xyoffset_reg();
    *(__int128 *)(p + 38) = *(__int128 *)gs_display_get_scissor_reg();
    w[80] = 0x70000000;
    w[81] = 0;
    p[41] = 0;
    *arg0 = (unsigned char *)(p + 42);
}

/* This helper is called only with one of these supported dimensions. */
static int screen_filter_get_size_log2(int size)
{
    switch (size) {
    case 1024: return 10;
    case 512: return 9;
    case 256: return 8;
    case 128: return 7;
    case 64: return 6;
    }
}

void screen_filter_build_shifted_copy_packet(Packet **dest, unsigned width, unsigned height, unsigned base,
               int alpha, int mode, float u, float v)
{
    extern Packet screen_filter_shift_test_register;
    extern Packet screen_filter_shift_blend_register;
    int n=0;
    Packet *p=*dest;
    int tw, th;
    DMA(n,9); ++n;
    GIF(n,8); ++n;
    AD(n,0,0x3f); ++n;
    /* Entries 3 and 4 are copies of the shared templates. */
    p[3] = screen_filter_shift_test_register; ++n;
    p[4] = screen_filter_shift_blend_register;
    if (alpha >= 0) {
        Packet *entry = &p[n];
        entry->b[4]=alpha;
    }
    n++;
    AD(n,0x13a0001c0ULL,0x4e); ++n;
    PAIR(n,0,0x14); ++n;
    AD(n,5,8); ++n;
    tw=screen_filter_get_size_log2(width);
    th=screen_filter_get_size_log2(height);
    AD(n,(u64)base | ((u64)(width>>6)<<14) | ((u64)tw<<26) | ((u64)th<<30) | (4ULL<<32),6); ++n;
    if (mode) {
        p[n].q=gs_display_get_rgb_frame_reg()->q;
        ++n;
    } else {
        p[n].q=gs_display_get_full_frame_reg()->q;
        ++n;
    }
    DMA(n,6); ++n;
    PAIR(n,0x502b400000008001ULL,0x52521); ++n;
    p[n].w[0]=screen_filter_shift_copy_brightness;
    p[n].w[1]=screen_filter_shift_copy_brightness;
    p[n].w[2]=screen_filter_shift_copy_brightness;
    p[n].w[3]=128;
    ++n;
    p[n].f[0]=u;
    p[n].f[1]=v;
    p[n].f[2]=1.0f;
    ++n;
    XY(n,0x7000,0x7000); ++n;
    p[n].f[0]=1.0f-u;
    p[n].f[1]=1.0f-v;
    p[n].f[2]=1.0f;
    ++n;
    XY(n,0x9000,0x9000); ++n;
    END(n); ++n;
    *dest=p+n;
}

int screen_filter_draw_bars(unsigned int arg0) {
    int cur;
    int start;
    cur = arg0;
    if (screen_filter_letterbox_color >= 0) {
        start = cur;
        cur = (int)screen_filter_build_letterbox_packet(screen_filter_letterbox_color, (void *)cur);
        dma_server_queue_packet(1, (Quad *)start);
    }
    if (screen_filter_side_bars_are_enabled != 0) {
        start = cur;
        cur = (int)screen_filter_build_side_bars_packet((Tag *)cur);
        dma_server_queue_packet(1, (Quad *)start);
    }
    screen_filter_letterbox_color = -1;
    return cur;
}

/* SH3_RODATA 0x003bfd50 */
Quad *screen_filter_draw(Quad *packet __attribute__((aligned(16))))
{
    extern unsigned char screen_filter_blur_count;
    extern unsigned char screen_filter_blur_spacing;
    extern unsigned char screen_filter_blur_strength;
    extern unsigned char screen_filter_blur_alpha_ref;
    extern unsigned char screen_filter_blur_test_mode;
    extern short screen_filter_snapshot_was_requested;
    extern short screen_filter_default_afterimage_is_enabled;
    extern int screen_filter_settings;
    Quad *start;
    float scale[6];
    screen_filter_default_afterimage_was_applied=0;
    start=packet;
    if(screen_filter_snapshot_was_requested){
        screen_filter_build_snapshot_packet((unsigned char **)&packet);
        dma_server_queue_packet(1, start);
        start=packet;
        screen_filter_snapshot_was_requested=0;
    }
    if(!global_flag_is_set(2)){
        if(!screen_output_get_point_filter() && cutscene_effect_allows_default_noise() && !effect_is_beam_blade_drawn() && !map_room_is_town(0)
            && !screen_fade_get_state(1) && !screen_fade_get_state(3) && screen_filter_default_afterimage_is_enabled && !screen_filter_settings){
            screen_filter_settings=1;
            screen_filter_afterimage_alpha=screen_tile_adjust_filter_level(60);
            screen_filter_alpha_test_is_enabled=1;
            screen_filter_alpha_test_method=5;
            screen_filter_alpha_test_ref=150;
            screen_filter_default_afterimage_was_applied=1;
            screen_filter_dest_alpha_test_is_enabled=0;
        }
        switch(screen_filter_settings){
        case 0: break;
        case 1:
            if(screen_filter_afterimage_alpha){
                screen_filter_build_afterimage_packet((Packet **)&packet);
                dma_server_queue_packet(1, start);
            }
            break;
        case 2: {
            Quad *base=packet;
            int i;
            screen_filter_build_copy_packet((Packet **)&packet,512,512,gs_display_get_buffer_address(1)/32);
            packet--;
            for(i=0;i<6;i++)scale[i]=1.0f+screen_filter_shift_jitter_amount*noise_random_gaussian();
            screen_filter_build_shifted_copy_packet((Packet **)&packet,512,512,gs_display_get_buffer_address(1),-1,1,
                -(screen_filter_shift_offset_x/10000.0f)*scale[0],(screen_filter_shift_offset_y/10000.0f)*scale[1]);
            packet--;
            screen_filter_build_shifted_copy_packet((Packet **)&packet,512,512,gs_display_get_buffer_address(1),-1,1,
                (screen_filter_shift_offset_x/10000.0f)*scale[2],-(screen_filter_shift_offset_y/10000.0f)*scale[3]);
            packet--;
            screen_filter_build_shifted_copy_packet((Packet **)&packet,512,512,gs_display_get_buffer_address(1),-1,1,
                -(screen_filter_shift_offset_x/10000.0f)*scale[4],-(screen_filter_shift_offset_y/10000.0f)*scale[5]);
            dma_server_queue_packet(1, base);
            break;
        }
        case 3: case 4: case 5:
            if(screen_filter_blur_count){
                start=packet;
                screen_filter_blur_depth=0;
                screen_filter_build_copy_packet((Packet **)&packet,256,256,gs_display_get_buffer_address(1)/32);
                packet--;
                screen_filter_build_blur_packet(&packet,screen_filter_blur_count,screen_filter_blur_spacing,screen_filter_blur_strength,screen_filter_blur_alpha_ref,screen_filter_blur_test_mode);
                dma_server_queue_packet(1, start);
            }
            break;
        case 7:
            start=packet;
            if(screen_filter_blur_count){
                screen_filter_build_copy_packet((Packet **)&packet,256,256,gs_display_get_buffer_address(1)/32);
                packet--;
                screen_filter_build_blur_packet(&packet,screen_filter_blur_count,screen_filter_blur_spacing,screen_filter_blur_strength,screen_filter_blur_alpha_ref,screen_filter_blur_test_mode);
                packet--;
            }
            screen_filter_build_afterimage_packet((Packet **)&packet);
            dma_server_queue_packet(1, start);
            break;
        case 6:
            if(screen_filter_blur_count){
                start=packet;
                screen_filter_build_copy_packet((Packet **)&packet,256,256,gs_display_get_buffer_address(1)/32);
                packet--;
                screen_filter_build_blur_packet(&packet,screen_filter_blur_count,screen_filter_blur_spacing,screen_filter_blur_strength,screen_filter_blur_alpha_ref,screen_filter_blur_test_mode);
                dma_server_queue_packet(1, start);
            }
            break;
        }
        if(screen_filter_default_afterimage_was_applied)screen_filter_settings=0;
    }
    return packet;
}

 void * screen_filter_get_snapshot_texture(void) {
    extern char screen_filter_snapshot_texture_register; return &screen_filter_snapshot_texture_register; }

void screen_filter_request_snapshot(void) {
    extern unsigned short screen_filter_snapshot_was_requested; screen_filter_snapshot_was_requested = 1; }

int screen_is_brightness_disabled_room(void) {
    if (global_flag_is_set(2) != 0) {
        return 0;
    }
    switch (room_draw_get_room()) {
        case 0x11:
        case 0x7:
        case 0x47:
        case 0x5E:
        case 0x7B:
        case 0x108:
            return 1;
        default:
            return 0;
    }
}
