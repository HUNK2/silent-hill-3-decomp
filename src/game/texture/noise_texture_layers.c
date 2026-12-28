/* texture/noise_texture_layers: 0x00258910 to 0x0025b130. The grouping is likely. */

#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-integer-v1.h"
#include "game/texture/noise_texture_layers.h"
#include "game/effect/noise_filter.h"
#include "game/effect/room_screen_effects.h"
#include "game/graphics/gs_display.h"
#include "game/graphics/room_draw_programs.h"
#include "game/graphics/screen_tile_layer.h"
#include "game/main/frame_time.h"
#include "game/main/global_flags.h"
#include "game/memory/work_buffers.h"
#include "game/model/character_texture_layer.h"
#include "game/texture/texture_particle_draw.h"

typedef union {
    unsigned word[4];
    unsigned short shorts[8];
    unsigned char bytes[16];
    unsigned long long halves[2];
    __int128 quad;
} Qword;
typedef struct {
    Qword header[6];
} Packet;
/* GS register packet for a layer: FRAME_1, FRAME_2, XYOFFSET_1, SCISSOR_1 and TEX0_1, each followed by its address. */
typedef struct {
    unsigned int frame[2];
    unsigned long long frameRegister;
    unsigned int alternateFrame[2];
    unsigned long long alternateFrameRegister;
    unsigned long long origin;
    unsigned long long originRegister;
    unsigned long long scissor;
    unsigned long long scissorRegister;
    unsigned long long texture;
    unsigned long long textureRegister;
} Layer;
/* Builds a 256-entry RGBA palette by interpolating between colour key points.
 * The key and ramp types are inferred from field accesses. The caller's v0 use
 * is uncertain, as this routine does not assign v0 on either path. */
typedef struct { short index, r, g, b; } RampKey;
typedef struct { short count, mode; RampKey point[1]; } ColorRamp;
/* Inferred DMA packet cursor, color and GS command layouts. */

typedef union { __int128 q; u64 d[2]; unsigned w[4]; struct { u64 base:26,tw:4,th:4,rest:30; } tex; } Tag;
#define DMA(t,n) do { (t).w[0]=0x10000000|(n); (t).w[1]=0; (t).w[2]=0; (t).w[3]=0x50000000|(n); } while(0)
#define HEADER(t,n) do { (t).w[3]=0; (t).w[2]=14; (t).w[1]=0x10000000; (t).w[0]=0x8000|(n); } while(0)
#define STATE(t,r,v) do { (t).d[1]=(r); (t).d[0]=(v); } while(0)
#define XYZ(x,y) ((u64)((x)*16)|((u64)((y)*16)<<32))
typedef union { __int128 q; u64 d[2]; unsigned w[4]; struct { u64 base:14,width:6,fmt:6,tw:4,th:4,mode:3,palette:14,rest:13; } tex; } Tag_2593c0;
#define IMAGE(t,n) do { (t).w[3]=0; (t).w[2]=0; (t).w[1]=0x8000000; (t).w[0]=0x8000|(n); } while(0)
#define REF(t,n,a) do { (t).w[0]=0x30000000|(n); (t).w[1]=(a)&0x7fffffff; (t).w[2]=0; (t).w[3]=0; (t).w[3]=0x50000000|(n); } while(0)
typedef struct {
    unsigned char f00;
    char pad01[7];
    unsigned int f08;
} Arg;
typedef union { __int128 q; u64 d[2]; unsigned w[4]; unsigned char b[16]; struct { u64 page:16,width:6; } frame; struct { u64 base:26,tw:4,th:4,rest:30; } tex; } Tag_259800;
typedef unsigned int quad __attribute__((mode(TI)));
typedef struct { unsigned char filter_mode; char pad[0x10f]; } E;
 typedef struct { char pad[0x1c0]; E entries[]; } S;
/* Inferred texture and packet setup. GS register values are kept packed. */
typedef unsigned char Byte;

typedef struct {
    int word;
    Byte index, id, mode, opacity;
    int work[2];
    short amount;
    Byte level, flags;
    int data[2];
    Byte intensity, rest[0x43];
} Texture;
typedef struct {
    Byte work[0x50];
    Texture tex;
    Byte field[0x40];
    u64 alpha, reg;
    int red, green, blue, flags;
} Layer_259d40;
typedef struct { int tag; Byte amount, work[31]; } Slot;
typedef struct { u64 alpha, aReg, test, tReg, work[2]; } Setup;
typedef struct {
    Slot slots[10];
    int work[2];
    Layer_259d40 layers[5];
    Layer_259d40 *current, *previous;
    int fields[6];
    Setup setup[2];
} State;

typedef union { Quad *next; Quad value; } PacketCursor;
/* Render bank fields provisional. Two sets of nine floats are copied for updates. */
typedef union { unsigned int words[4]; unsigned long long halves[2]; } Quad_25a640;
typedef struct { float values[9]; } Parameters;
typedef struct { Parameters primary, alternate; } Cache;
typedef struct {
    char data[0x50];
    Parameters primary;
    char fields[0x3c];
    Parameters alternate;
    char extra[0x3c];
} Bank;
typedef struct { Cache previous[5]; int state[2]; Bank layers[5]; } Settings;
/* Quadword fields are opaque and require 16-byte alignment. */

/* The packed dimension fields and cache-call signatures are inferred. */
typedef struct {
    char reserved0[0x58];
    unsigned char *pixels;
    char reserved1[0x24];
    unsigned long long reservedBits : 26;
    unsigned long long rowLog : 4;
    unsigned long long columnLog : 4;
} Surface;

struct Data25A {
    Vec4 blocks[2];
    float tail;
};

extern void SyncDCache(void *, void *);
extern void InvalidDCache(void *, void *);
extern int memset(void *, int, int);
extern unsigned int game_data_get_clear_count(void);
extern int math_random_int(void);
extern float math_random_float(void);
extern void memory_fill_words(void *, unsigned int, unsigned int);
extern void dma_server_wait(int,int,int);
extern int dma_server_queue_packet(int, void *);
extern void dma_list_add_ref(void *, void *);
extern Tag_259800 *gs_display_get_rgb_frame_reg(void);
extern int screen_tile_build_loading_grid(char *, unsigned int, int);
extern Quad_25a640 *screen_tile_draw(Quad_25a640 *);
static void screen_tile_set_loading_strength(int value);
extern void noise_layer_init_texture(Packet *out, void *address, void *clut, int page, int width, int height, int format, int palette);
extern void noise_layer_init_target(Layer *layer, int base, int alternateBase, int mode, int width, int height);
extern void noise_layer_build_color_ramp(ColorRamp *ramp, unsigned int *palette);
extern void noise_layer_clear_target(Tag *env,Tag *color,Tag **out);
extern void noise_grain_generate(Arg *input);
extern char *noise_layer_get_target_texture(void);
extern Quad_25a640 *noise_layer_build_packets(Parameters *, Bank *, Parameters *, Quad_25a640 *);
extern void noise_layer_select(int arg0);
extern void noise_layer_restore(void);
extern void noise_layer_set_first_alpha(char x);
extern void noise_color_ramp_set_mode(int arg0, int arg1);
extern void noise_layer_set_filter_mode(char x);
extern void noise_filter_update_static_layer(void *);
extern void noise_filter_update_buffered_layer(void *);
extern Byte noise_first_layer_palette[];
extern unsigned int noise_grain_random_seed;
extern Byte noise_color_ramp_table[][76];
extern unsigned char noise_first_color_ramp_mode[];
extern int noise_ramp_mode_2_alpha_threshold;
extern short noise_ramp_mode_3_alpha_cutoff;
extern unsigned char screen_tile_loading_strength;
extern unsigned int noise_layers_update_ticks;
extern int noise_filter_mode_5_draw_offset;
extern int noise_layer_draw_offset;
extern Vector noise_layer_clear_color;
extern unsigned char loading_noise_state_alt;
extern unsigned char loading_noise_is_locked;
extern unsigned char loading_noise_strength;
extern unsigned char loading_noise_strength;
extern signed char loading_noise_fixed_pattern;
extern signed char loading_noise_fixed_pattern;
extern Byte noise_layer_texture_memory[];
extern unsigned char noise_layer_state_alt[];
extern unsigned short noise_first_layer_dot_count;
extern long long noise_first_layer_blend_register;
extern long long noise_first_layer_blend_register_number;
extern int noise_first_layer_red;
extern int noise_first_layer_green;
extern int noise_first_layer_blue;
extern int noise_first_layer_alpha;
extern char noise_first_layer_grain_is_enabled;
extern char noise_first_layer_grain_texture_register;
extern char noise_first_layer_grain_blend_register;
extern char noise_first_layer_grain_color;
extern signed char noise_second_layer_filter_mode;
extern signed char noise_second_layer_draw_mode;
extern signed char noise_third_layer_filter_mode;
extern signed char noise_third_layer_draw_mode;
extern signed char noise_fourth_layer_filter_mode;
extern signed char noise_fourth_layer_draw_mode;
extern signed char noise_fifth_layer_draw_mode;
extern unsigned char * noise_layer_saved_current;

void noise_layer_upload_texture(Tag_2593c0 *src,Tag_2593c0 **out)
{
    Tag_2593c0 *p=*out;
    Tag_2593c0 *tex=&src[3];
    int shift,w,h;
    w=1<<tex->tex.tw;
    h=1<<tex->tex.th;
    if((tex->tex.fmt&0x13)==0x13) shift=4;
    else shift=5;
    DMA(p[0],6);
    HEADER(p[1],4);
    STATE(p[2],0x50,((u64)tex->tex.width<<16)|((u64)tex->tex.fmt<<24)|((u64)tex->tex.base<<32)|((u64)tex->tex.width<<48)|((u64)tex->tex.fmt<<56));
    STATE(p[3],0x51,0);
    p[4].d[1]=0x52;
    p[4].w[0]=w;
    p[4].w[1]=h;
    STATE(p[5],0x53,0);
    IMAGE(p[6],(w*h>>shift));
    REF(p[7],(w*h>>shift),(unsigned)src->w[2]);
    DMA(p[8],6);
    HEADER(p[9],4);
    STATE(p[10],0x50,0x1000000010000ULL|((u64)tex->tex.palette<<32));
    STATE(p[11],0x51,0);
    if(shift==5) {
        p[12].w[0]=8;
        p[12].w[1]=2;
    } else {
        p[12].w[0]=16;
        p[12].w[1]=16;
    }
    p[12].d[1]=0x52;
    STATE(p[13],0x53,0);
    if(shift==5) {
        IMAGE(p[14],4);
        REF(p[15],4,(unsigned)src->w[3]);
        p+=16;
    } else {
        IMAGE(p[14],64);
        REF(p[15],64,(unsigned)src->w[3]);
        p+=16;
    }
    DMA(p[0],2);
    HEADER(p[1],1);
    STATE(p[2],0x3f,0);
    p[3].w[0]=0x70000000;
    p[3].w[1]=0;
    p[3].d[1]=0;
    *out=p+3;
}

void noise_layer_get_texture(quad *p) {
    extern quad *noise_layer_current; *p = noise_layer_current[8]; }

void noise_layer_get_blend(quad *p) {
    extern quad *noise_layer_current; *p = noise_layer_current[9]; }

void noise_layer_get_color(quad *p) {
    extern quad *noise_layer_current; *p = noise_layer_current[10]; }

void noise_layer_request_update(void)
{
    extern signed char noise_layers_update_is_requested;
    noise_layers_update_is_requested = 1;
}

/* Width and height are the nonzero texture dimensions used to build the tag. */
void noise_layer_init_texture(Packet *out, void *address, void *clut, int page,
                  int width, int height, int format, int palette)
{
    int w, dim, h;
    dim = width;
    w = 0;
    while (!(dim & 1)) {
        ++w;
        dim >>= 1;
    }
    h = 0;
    while (!(height & 1)) {
        ++h;
        height >>= 1;
    }
    out->header[3].halves[1] = 6;
    out->header[3].halves[0] = (unsigned long long)page |
                              ((unsigned long long)(width / 64) << 14) |
                              ((unsigned long long)format << 20) |
                              ((unsigned long long)w << 26) |
                              ((unsigned long long)h << 30) |
                              (4ULL << 32) |
                              ((unsigned long long)palette << 37) |
                              0x2000000000000000ULL;
    out->header[0].word[2] = (unsigned)address;
    out->header[0].word[3] = (unsigned)clut;
    out->header[5].word[3] = 0x80;
    out->header[5].word[2] = 0x80;
    out->header[5].word[1] = 0x80;
    out->header[5].word[0] = 0x80;
    out->header[4].halves[1] = 0x42;
    out->header[4].halves[0] = 0x4000000064ULL;
    out->header[1].shorts[4] = 1;
    out->header[1].bytes[14] = 0xff;
}

/* Index of the lowest set bit: the base-2 logarithm of a power of two. */
static inline unsigned int getLog2(int size)
{
    int log = 0;

    while (!(size & 1)) {
        log++;
        size >>= 1;
    }
    return log;
}
void noise_layer_init_target(Layer *layer, int base, int alternateBase, int mode, int width, int height)
{
    int log, widthLog, heightLog;
    unsigned int frameBits;
    unsigned long long originX, originY;

    memset(layer, 0, sizeof(*layer));
    /* The shared temporary only fixes the register choice. */
    log = getLog2(width);
    widthLog = log;
    log = getLog2(height);
    heightLog = log;

    layer->textureRegister = 6;
    layer->texture = (((long long)heightLog << 30) |
                      (((long long)widthLog << 26) |
                       (((long long)mode << 20) |
                        ((long long)base | ((long long)(width / 64) << 14))))) |
                     (0x6f8a4ULL << 32);

    frameBits = (unsigned int)mode << 24 | (unsigned int)(width / 64) << 16;
    layer->frame[0] = base / 32 | frameBits;
    layer->frame[1] = 0;
    layer->frameRegister = 0x4c;
    layer->alternateFrame[0] = alternateBase / 32 | frameBits;
    layer->alternateFrame[1] = 0;
    layer->alternateFrameRegister = 0x4c;

    layer->scissor = ((unsigned long long)(long long)(width - 1) << 16) |
                     ((unsigned long long)(long long)(height - 1) << 48);
    layer->scissorRegister = 0x40;

    layer->originRegister = 0x18;
    originY = (2048 - (long long)(height >> 1)) << 4;
    originX = (2048 - (long long)(width >> 1)) << 4;
    layer->origin = originX | (originY << 32);
}

/* SH3_RODATA 0x003c5a20 */
#pragma divbyzerocheck on
static inline int clamp_alpha(int value, int low)
{
    int high = 255;
    value = sh3_int_clamp(value, low, high);
    return value;
}
static inline int clamp_upper_half(int value)
{
    int low = 128;
    return clamp_alpha(value, low);
}
static inline unsigned int pack_rgba(int r, int g, int b, int a)
{
    return r | (g << 8 | (a << 24 | b << 16));
}
void noise_layer_build_color_ramp(ColorRamp *ramp, unsigned int *palette)
{
    int a, i, x, r, g, b, start, end;

    switch (ramp->mode) {
    case 0:
    case 1:
    default:
        for (i = 0; i < ramp->count - 1; i++) {
            int start = ramp->point[i].index, end = ramp->point[i + 1].index;
            for (x = start; x <= end; x++) {
                r = ramp->point[i].r + (ramp->point[i + 1].r - ramp->point[i].r) * (x - start) / (end - start);
                g = ramp->point[i].g + (ramp->point[i + 1].g - ramp->point[i].g) * (x - start) / (end - start);
                b = ramp->point[i].b + (ramp->point[i + 1].b - ramp->point[i].b) * (x - start) / (end - start);
                switch (ramp->mode) {
                case 0:
                default:
                    a = sh3_int_clamp(a = x, 4, 255);
                    break;
                case 1:
                    a = sh3_int_clamp(a = 255 - x, 4, 255);
                    break;
                case 3:
                    a = clamp_upper_half(a = 255 - x / 2);
                    if (a < noise_ramp_mode_3_alpha_cutoff)
                        a = 0;
                    break;
                case 4:
                    a = (b + (r + g)) / 4;
                    break;
                case 5:
                    a = clamp_alpha(a = 255 - (b + (r + g)) / 3, 130);
                    break;
                case 6:
                    a = clamp_upper_half(a = x / 2 + 128);
                    break;
                case 7:
                    if (x < 128)
                        a = x / 4 + 128;
                    else
                        a = x / 2 + 127;
                    break;
                case 8:
                    a = (x >> 2) + 1;
                    break;
                }
                palette[x] = pack_rgba(r, g, b, a);
            }
        }
        break;
    case 2:
        for (i = 0; i < ramp->count - 1; i++) {
            start = ramp->point[i].index;
            end = ramp->point[i + 1].index;
            for (x = start; x <= end; x++) {
                r = ramp->point[i].r + (ramp->point[i + 1].r - ramp->point[i].r) * (x - start) / (end - start);
                g = ramp->point[i].g + (ramp->point[i + 1].g - ramp->point[i].g) * (x - start) / (end - start);
                b = ramp->point[i].b + (ramp->point[i + 1].b - ramp->point[i].b) * (x - start) / (end - start);
                a = x < noise_ramp_mode_2_alpha_threshold ? 4 : x;
                palette[x] = pack_rgba(r, g, b, a);
            }
        }
        break;
    }
}
#pragma divbyzerocheck reset

void noise_layer_clear_target(Tag *env,Tag *color,Tag **out)
{
    union { Tag *ptr; Tag tag; } cursor;
#define p cursor.ptr
    int w,h;
    p=*out;
    w=1<<env[4].tex.tw;
    h=1<<env[4].tex.th;
    DMA(*p,6);
    p++;
    HEADER(*p,5);
    p++;
    *p=env[0];
    p++;
    *p=env[2];
    p++;
    *p=env[3];
    p++;
    STATE(*p,0x4e,0x13a0001c0ULL);
    p++;
    STATE(*p,0x47,0x3001c);
    p++;
    DMA(*p,5);
    p++;
    p->d[0]=0x4003400000008001ULL;
    p->d[1]=0x5151;
    p++;
    *p=*color;
    p++;
    p->d[0]=XYZ(2048-w/2,2048-h/2);
    p->d[1]=16;
    p++;
    *p=*color;
    p++;
    p->d[0]=XYZ(2048+w/2,2048+h/2);
    p->d[1]=16;
    p++;
    dma_list_add_ref(&p, (void *)(gs_display_get_state_packet()));
    DMA(*p,3);
    p++;
    HEADER(*p,2);
    p++;
    STATE(*p,0x18,0x700000007000ULL);
    p++;
    p->d[0]=0x1ff000001ff0000ULL;
    p->d[1]=0x40;
    p++;
    p->w[0]=0x70000000;
    p->w[1]=0;
    p->d[1]=0;
    p++;
    *out=p;
}

/* The output buffer is the EE scratchpad and the hardware words are DMA registers. */
void noise_grain_generate(Arg *input)
{
    unsigned int seed;
    int i;
    unsigned int byteOffset;
    if (!input->f00)
        return;

    i = 0x7ff;
    seed = noise_grain_random_seed;
    byteOffset = 0x1ffc;
    do {
        unsigned int value;

        seed = seed * 0x19660d + 0x3c6ef35f;
        value = seed >> 24;
        seed = seed * 0x19660d + 0x3c6ef35f;
        value <<= 8;
        value |= seed >> 24;
        seed = seed * 0x19660d + 0x3c6ef35f;
        value <<= 8;
        value |= seed >> 24;
        seed = seed * 0x19660d + 0x3c6ef35f;
        value <<= 8;
        *(volatile unsigned int *)((volatile unsigned char *)0x70000000 + byteOffset) = value | (seed >> 24);
        byteOffset -= 4;
    } while (--i >= 0);
    noise_grain_random_seed = seed;

    while (*(volatile unsigned int *)0x1000d000 & 0x100) {}
    *(volatile unsigned int *)0x1000d020 = 0x200;
    *(volatile unsigned int *)0x1000d010 = input->f08;
    *(volatile unsigned int *)0x1000d080 = 0;
    *(volatile unsigned int *)0x1000d000 = 0x100;
    while (*(volatile unsigned int *)0x1000d000 & 0x100) {
        seed += 3;
    }
}

void noise_layer_draw_to_target(Tag_259800 *env,Tag_259800 *src,Tag_259800 **out)
{
    union { Tag_259800 *ptr; Tag_259800 tag; } cursor;
#define p cursor.ptr
    int size,w,h,offset;
    u64 start,end;
    int origin;
    p=*out;
    if(src->b[0]==5) offset=noise_filter_mode_5_draw_offset;
    else offset=noise_layer_draw_offset;
    w=1<<src[3].tex.tw;
    h=1<<src[3].tex.th;
    size=env[0].frame.width*64;
    DMA(*p,11);
    p++;
    HEADER(*p,10);
    p++;
    STATE(*p,0x3f,0);
    p++;
    *p=env[0];
    p++;
    *p=env[2];
    p++;
    *p=env[3];
    p++;
    STATE(*p,8,0);
    p++;
    if(src->b[2]==1) {
        p->d[0]=0;
        p->d[1]=0x14;
        p++;
    } else {
        p->d[0]=0x60;
        p->d[1]=0x14;
        p++;
    }
    STATE(*p,0x4e,0x13a0001c0ULL);
    p++;
    STATE(*p,0x47,0x3001c);
    p++;
    *p=src[3];
    p++;
    *p=src[4];
    p++;
    DMA(*p,7);
    p++;
    p->d[0]=0x60ab400000008001ULL;
    p->d[1]=0x513513;
    p++;
    p->d[0]=0;
    p->d[1]=0;
    p++;
    *p=src[5];
    p++;
    origin=(2048-size/2)*16;
    start=origin+offset;
    p->d[0]=start|(start<<32);
    p->d[1]=16;
    p++;
    p->d[0]=XYZ(w,h);
    p->d[1]=0;
    p++;
    *p=src[5];
    p++;
    end=(2048+size/2)*16;
    p->d[0]=end|(end<<32);
    p->d[1]=16;
    p++;
    dma_list_add_ref(&p, (void *)(gs_display_get_state_packet()));
    DMA(*p,4);
    p++;
    HEADER(*p,3);
    p++;
    STATE(*p,0x18,0x700000007000ULL);
    p++;
    p->d[0]=0x1ff000001ff0000ULL;
    p->d[1]=0x40;
    p++;
    *p=*gs_display_get_rgb_frame_reg();
    p++;
    p->w[0]=0x70000000;
    p->w[1]=0;
    p->d[1]=0;
    *out=p;
}

char *noise_layer_get_target_texture(void) {
    extern char *noise_layer_current; return noise_layer_current + 0x40; }

unsigned noise_layer_has_active(void) {
    extern S noise_layer_state; unsigned sum=0,i; for(i=0;i<5;i++) { if (i!=3) sum+=noise_layer_state.entries[i].filter_mode; } return sum; }

#define state noise_layer_state
#define pixels noise_layer_texture_memory
#define layerset state.layers
void noise_layer_init_all(void)
{
    extern State noise_layer_state;
    Vector header;
    Quad packets[64];
    PacketCursor cursor;
    int i;

    memset(&state,0,sizeof(state));
    state.setup[0].aReg=0x42;
    state.setup[1].aReg=0x42;
    state.setup[0].alpha=0x4000000064ULL;
    state.setup[1].alpha=0x4000000064ULL;
    state.setup[0].tReg=0x47;
    state.setup[1].tReg=0x47;
    state.setup[0].test=0x30002;
    state.setup[1].test=0x30002;
    noise_color_ramp_set_mode(0,0);
    state.current=&layerset[0];
    state.previous=&layerset[0];
    noise_layer_init_texture((Packet *)state.current->field,pixels,noise_first_layer_palette,0x3440,128,128,20,0x37c4);
    state.current->reg=0x42;
    state.current->alpha=0xdc00000021ULL;
    state.current->blue=128;
    state.current->green=128;
    state.current->red=128;
    noise_layer_init_texture((Packet *)&state.current->tex,pixels+0x2000,pixels+0x6000,0x3580,128,128,19,0x37c6);
    memset(pixels+0x2000,0,0x4000);
    state.current->tex.index=6;
    noise_layer_build_color_ramp((ColorRamp *)(noise_color_ramp_table[state.current->tex.index]),(unsigned int *)(pixels+0x6000));
    state.current->tex.level=127;
    state.current->tex.amount=0;
    noise_layer_init_target((Layer *)state.current,0x3480,gs_display_get_zbuf_page()*32+32,0,128,128);
    state.current->tex.id=0;
    state.current->tex.opacity=127;
    state.current->tex.mode=2;

    noise_layer_init_texture((Packet *)&layerset[1].tex,pixels+0x6400,pixels+0xa400,0x3600,128,128,19,0x37ca);
    memset(&pixels[0x6400],0,0x4000);
    layerset[1].tex.amount=0;
    layerset[1].tex.level=127;
    layerset[1].tex.index=6;
    noise_layer_build_color_ramp((ColorRamp *)(noise_color_ramp_table[layerset[1].tex.index]),(unsigned int *)&pixels[0xa400]);
    noise_layer_init_target((Layer *)&layerset[1],0x3400,gs_display_get_zbuf_page()*32+0x120,10,128,128);
    layerset[1].tex.id=1;
    layerset[1].tex.opacity=127;
    layerset[1].tex.mode=2;

    noise_layer_init_texture((Packet *)&layerset[2].tex,pixels+0xa800,pixels+0xe800,0x3400,128,128,19,0x37d4);
    memset(&pixels[0xa800],255,0x4000);
    layerset[2].tex.level=5;
    layerset[2].tex.amount=256;
    layerset[2].tex.index=6;
    noise_layer_build_color_ramp((ColorRamp *)(noise_color_ramp_table[layerset[2].tex.index]),(unsigned int *)&pixels[0xe800]);
    noise_layer_init_target((Layer *)&layerset[2],0x3480,gs_display_get_zbuf_page()*32+32,0,128,128);
    layerset[2].tex.id=2;
    layerset[2].tex.opacity=123;
    layerset[2].tex.mode=1;
    layerset[2].tex.intensity=255;

    noise_layer_init_texture((Packet *)&layerset[3].tex,pixels+0xec00,pixels+0x12c00,0x3440,128,128,19,0x37d8);
    memset(&pixels[0xec00],0,0x4000);
    layerset[3].tex.level=127;
    layerset[3].tex.amount=256;
    layerset[3].tex.index=1;
    noise_layer_build_color_ramp((ColorRamp *)(noise_color_ramp_table[layerset[3].tex.index]),(unsigned int *)&pixels[0x12c00]);
    noise_layer_init_target((Layer *)&layerset[3],0x3480,gs_display_get_zbuf_page()*32+32,0,128,128);
    layerset[3].tex.id=3;
    layerset[3].tex.opacity=123;
    layerset[3].tex.mode=1;

    noise_layer_init_texture((Packet *)&layerset[4].tex,work_buffer_get(0),pixels+0x13000,0x3480,256,256,19,0x37dc);
    layerset[4].tex.level=127;
    layerset[4].tex.amount=256;
    layerset[4].tex.index=2;
    noise_layer_build_color_ramp((ColorRamp *)(noise_color_ramp_table[layerset[4].tex.index]),(unsigned int *)&pixels[0x13000]);
    layerset[4].tex.id=4;
    layerset[4].tex.opacity=127;
    layerset[4].tex.mode=1;

    header=noise_layer_clear_color;
    cursor.next=packets;
    noise_layer_clear_target((Tag *)&layerset[0],(Tag *)&header,(Tag **)&cursor);
    dma_server_queue_packet(1,packets);
    dma_server_wait(1,0,1);
    cursor.next=packets;
    noise_layer_clear_target((Tag *)&layerset[1],(Tag *)&header,(Tag **)&cursor);
    dma_server_queue_packet(1,packets);
    dma_server_wait(1,0,1);
    screen_tile_init();
    room_draw_reset_state();
    texture_layer_init_all();
    noise_gaussian_init(3,-1);
    texture_particle_init_all();
    screen_tile_enable_grain();
    noise_grain_set_enabled(1);
    noise_grain_set_upload(1);
    for(i=0;i<10;i++) state.slots[i].amount=100;
    loading_noise_init();
}
#undef state
#undef pixels
#undef layerset

void noise_layers_update(void) {
    extern char noise_layer_state[];
    extern char noise_fifth_layer_filter_mode;
    unsigned int start;
    int i;

    start = *(volatile unsigned int *)0x10000000;
    if (frame_get_seconds() <= 0.00001f) {
        return;
    }
    texture_particle_update_all();
    for (i = 0; i < 4; i++) {
        noise_filter_update_static_layer(noise_layer_state + i * 0x110 + 0x1C0);
    }
    noise_grain_generate((Arg *)&noise_first_layer_grain_is_enabled);
    noise_filter_update_buffered_layer(&noise_fifth_layer_filter_mode);
    noise_layers_update_ticks = *(volatile unsigned int *)0x10000000 - start;
}

Quad_25a640 *noise_layer_update(Quad_25a640 *start)
{
    extern Settings noise_layer_state;
    extern unsigned char noise_layers_update_is_requested;
    Quad_25a640 *out = start;
    unsigned i;
    if (frame_get_seconds() > 0.00001f) {
        if (noise_layers_update_is_requested) noise_layers_update();
        else loading_noise_update();
        for (i = 0; i < 5; ++i) {
            out = noise_layer_build_packets(&noise_layer_state.previous[i].primary, &noise_layer_state.layers[i], &noise_layer_state.layers[i].primary, out);
            noise_layer_state.previous[i].primary = noise_layer_state.layers[i].primary;
        }
    }
    if (!global_flag_is_set(2) || noise_layers_update_is_requested)
        out = noise_layer_build_packets(&noise_layer_state.previous[0].alternate, &noise_layer_state.layers[0], &noise_layer_state.layers[0].alternate, out);
    noise_layer_state.previous[0].alternate = noise_layer_state.layers[0].alternate;
    if (out != start) {
        out->words[0] = 0x70000000;
        out->words[1] = 0;
        out->halves[1] = 0;
        ++out;
        dma_server_queue_packet(1, start);
    }
    if ((!global_flag_is_set(2) || noise_layers_update_is_requested) && !loading_noise_get_state()) out = screen_tile_draw(out);
    room_draw_update_layer_textures();
    texture_layer_update_all();
    noise_layers_update_is_requested = 0;
    return out;
}

void noise_layer_set_blend(const Vector *src) {
    extern Vector *noise_layer_current; noise_layer_current[9]=*src; }

void noise_layer_set_color(const Vector *src) {
    extern Vector *noise_layer_current; noise_layer_current[10]=*src; }

/* Global type and signature provisional. */ void noise_grain_set_enabled(char x) { (*(char **)0x1f45440)[176] = x; }

/* Global type and signature provisional. */ void noise_grain_set_upload(char x) { (*(char **)0x1f45440)[178] = x; }

/* Global type and signature provisional. */ unsigned short noise_layer_get_dot_count(void) { return (*(unsigned short **)0x1f45440)[48]; }

/* Global type and signature provisional. */ void noise_layer_set_dot_count(short x) { (*(short **)0x1f45440)[48] = x; }

/* Global type and signature provisional. */ void noise_layer_set_dot_mask(char x) { (*(char **)0x1f45440)[98] = x; }

/* Global type and signature provisional. */ void noise_layer_set_dot_base(char x) { (*(char **)0x1f45440)[99] = x; }

/* Global type and signature provisional. */ void noise_layer_set_pattern_interval(short x) { (*(short **)0x1f45440)[51] = x; }

/* Global type and signature provisional. */ void noise_layer_set_filter_interval(short x) { (*(short **)0x1f45440)[52] = x; }

/* Global type and signature provisional. */ void noise_layer_set_double_interval(short x) { (*(short **)0x1f45440)[53] = x; }

/* Global type and signature provisional. */ void noise_layer_set_blend_weight(char x) { (*(char **)0x1f45440)[86] = x; }

/* Global type and signature provisional. */ void noise_layer_set_color_ramp(char x) { (*(char **)0x1f45440)[84] = x; }

 void * noise_grain_get_texture(void) { return &noise_first_layer_grain_texture_register; }

 void * noise_grain_get_blend(void) { return &noise_first_layer_grain_blend_register; }

 void * noise_grain_get_color(void) { return &noise_first_layer_grain_color; }

void noise_layer_select(int arg0)
{
    extern unsigned char * noise_layer_current;
    extern unsigned char noise_layer_state[];
    unsigned char * value0;

    value0 = noise_layer_current;
    noise_layer_saved_current = value0;
    noise_layer_current = ((noise_layer_state + ((unsigned)arg0 * 0x110)) + 0x170);
}

void noise_layer_restore(void) {
    extern int noise_layer_current; noise_layer_current=((int)noise_layer_saved_current); }

void noise_layer_reset_first_blend(void)
{
    noise_first_layer_alpha = 0x80;
    noise_first_layer_blend_register_number = 0x42;
    noise_first_layer_blue = 0x80;
    noise_first_layer_green = 0x80;
    noise_first_layer_red = 0x80;
    noise_first_layer_blend_register = 0x4000000064;
}

/* Signature and global addresses provisional. */  void noise_layer_set_first_alpha(char x) { *(char *)0x1f44f84 = x; }

/* Global type and signature provisional. */ unsigned char noise_layer_get_contrast_gain(void) { return (*(unsigned char **)0x1f45440)[87]; }

/* Global type and signature provisional. */ void noise_layer_set_contrast_gain(char x) { (*(char **)0x1f45440)[87] = x; }

/* Global type and signature provisional. */ void noise_layer_set_contrast_center(char x) { (*(char **)0x1f45440)[108] = x; }

/* Global type and signature provisional. */ unsigned char noise_layer_get_fill_level(void) { return (*(unsigned char **)0x1f45440)[109]; }

/* Global type and signature provisional. */ void noise_layer_set_fill_level(char x) { (*(char **)0x1f45440)[109] = x; }

/* Global type and signature provisional. */ void noise_layer_set_row_mask(char x) { (*(char **)0x1f45440)[110] = x; }

/* Global type and signature provisional. */ void noise_layer_set_row_base(char x) { (*(char **)0x1f45440)[111] = x; }

void noise_color_ramp_set_mode(int arg0, int arg1)
{
    *(short *)((noise_first_color_ramp_mode + ((unsigned)arg0 * 0x4c))) = arg1;
}

/* Global type and signature provisional. */ void noise_layer_set_filter_mode(char x) { (*(char **)0x1f45440)[80] = x; }

/* Global type and signature provisional. */ unsigned char noise_layer_get_filter_mode(void) { return (*(unsigned char **)0x1f45440)[80]; }

void noise_layer_disable_all(void)
{
    extern signed char noise_first_layer_filter_mode;
    extern signed char noise_first_layer_draw_mode;
    extern signed char noise_fifth_layer_filter_mode;
    noise_first_layer_filter_mode = 0;
    noise_first_layer_draw_mode = 0;
    noise_second_layer_filter_mode = 0;
    noise_second_layer_draw_mode = 0;
    noise_third_layer_filter_mode = 0;
    noise_third_layer_draw_mode = 0;
    noise_fourth_layer_filter_mode = 0;
    noise_fourth_layer_draw_mode = 0;
    noise_fifth_layer_filter_mode = 0;
    noise_fifth_layer_draw_mode = 0;
}

void noise_layer_disable(int arg0)
{
    extern unsigned char noise_first_layer_filter_mode[];
    extern unsigned char noise_first_layer_draw_mode[];
    *(signed char *)((noise_first_layer_filter_mode + ((unsigned)arg0 * 0x110))) = 0;
    *(signed char *)((noise_first_layer_draw_mode + ((unsigned)arg0 * 0x110))) = 0;
}

/* Global type and signature provisional. */ void noise_layer_set_draw_mode(char x) { (*(char **)0x1f45440)[82] = x; }

/* Global type and signature provisional. */ unsigned char noise_layer_get_draw_mode(void) { return (*(unsigned char **)0x1f45440)[82]; }

/* Global type and signature provisional. */ void noise_layer_set_flags(char x) { (*(char **)0x1f45440)[81] = x; }

/* Copies one byte into all four bytes of a word. The shift order, and
 * reusing each partial value for the next OR, were chosen only because they
 * give the original register assignment. */
static inline unsigned int repeatByte(unsigned int byte)
{
    unsigned int fill;
    unsigned int high;
    unsigned int low;

    fill = byte << 24;
    low = byte << 8;
    high = byte << 16;
    high = fill | high;
    low |= high;
    fill = byte | low;
    return fill;
}
static inline unsigned int wordCount(Surface *surface)
{
    return ((1u << surface->rowLog) * (1u << surface->columnLog)) >> 2;
}
void noise_layer_fill_pixels(int intensity)
{
    extern Surface *noise_layer_current;
    unsigned char *begin = noise_layer_current->pixels;
    unsigned char *end = begin + 0x4000;

    SyncDCache(begin, end);
    InvalidDCache(begin, end);
    memory_fill_words(begin, repeatByte(intensity & 0xff), wordCount(noise_layer_current));
}

void noise_grain_show(void) { screen_tile_enable_grain(); }

/* Signature and global addresses provisional. */  unsigned char noise_grain_is_enabled(void) { return *(unsigned char *)0x1f44fa0; }

void noise_grain_start(void)
{
    extern unsigned char * noise_layer_current;
    unsigned char * value2;
    unsigned char * value3;

    noise_layer_select(0);
    value2 = noise_layer_current;
    *(signed char *)(value2 + 0xb0) = 1;
    value3 = noise_layer_current;
    *(signed char *)(value3 + 0xb2) = 1;
    noise_layer_restore();
    screen_tile_enable_grain();
}

void noise_grain_stop(void)
{
    extern unsigned char * noise_layer_current;
    unsigned char * value2;
    unsigned char * value3;

    noise_layer_select(0);
    value2 = noise_layer_current;
    *(signed char *)(value2 + 0xb0) = 1;
    value3 = noise_layer_current;
    *(signed char *)(value3 + 0xb0) = 1;
    noise_layer_restore();
    screen_tile_disable_grain();
}

 void loading_noise_init(void) {
    extern unsigned char loading_noise_state[];
     memset((void *)((int)loading_noise_state),0,12); loading_noise_strength=0x80; loading_noise_fixed_pattern=-1; }

void loading_noise_start(void)
{
    extern unsigned char loading_noise_state;
    if ((loading_noise_state == '\0') && (loading_noise_is_locked == '\0')) {
        loading_noise_state = '\x01';
    }
}

void loading_noise_stop(void)
{
    extern unsigned char loading_noise_state;
    extern void noise_layer_restore(void);
    if ((loading_noise_state != '\0') && (loading_noise_is_locked == '\0')) {
        noise_layer_select(0);
        noise_layer_set_filter_mode(0);
        noise_layer_restore();
        loading_noise_state = '\0';
    }
}

void loading_noise_lock(void) { loading_noise_is_locked = 1; }

/* Signature and global addresses provisional. */  void loading_noise_unlock(void) { *(char *)0x1f31971 = 0; }

/* Signature and global addresses provisional. */  unsigned char loading_noise_get_state(void) { return *(unsigned char *)0x1f31970; }

/* Modes and units are provisional. */
int loading_noise_get_dot_count(int mode, int amount)
{
    int result;
    switch (mode) {
    case 4:
        result = sh3_int_min(200, amount + 10);
        break;
    case 5:
        result = 100;
        break;
    default:
        result = 40;
        break;
    }
    return result;
}

unsigned char loading_noise_update(void) {
    extern unsigned char noise_first_layer_filter_mode[];
    extern void noise_layer_set_first_alpha(int);
    switch (loading_noise_state_alt) {
    case 0:
        break;
    case 1: {
        struct Data25A *dst;
        const struct Data25A *src;
        if (loading_noise_fixed_pattern == -1) {
            loading_noise_set_pattern(math_random_int(), 0.0f);
        } else {
            loading_noise_set_pattern(loading_noise_fixed_pattern * 0x80, 0.0f);
        }
        src = (const struct Data25A *)noise_first_layer_filter_mode;
        dst = (struct Data25A *)noise_layer_state_alt;
        dst->blocks[0] = src->blocks[0];
        dst->blocks[1] = src->blocks[1];
        dst->tail = src->tail;
        noise_layers_update();
        break;
    }
    case 2:
        noise_layer_set_first_alpha(0x80);
        noise_layers_update();
        break;
    case 3:
        noise_layer_set_first_alpha(0x6);
        noise_first_layer_dot_count = loading_noise_get_dot_count(noise_first_layer_filter_mode[0], noise_first_layer_dot_count);
        noise_layers_update();
        break;
    }
    return loading_noise_state_alt;
}

void event_noise_begin(int id)
{
    int first, second, result, i;
    float chance;

    loading_noise_lock();
    if (room_effect_get_event_noise(id, &first, &second)) {
        texture_layer_start_event_preset(id, first, second);
        return;
    }
    chance = 0.25f * (float)game_data_get_clear_count();
    if (chance - math_random_float() > 0.0f) {
        result = room_effect_init_event_noise(id, &first, &second);
        if (result != 0) {
            texture_layer_start_random_preset(id, first, second, result);
            for (i = 0; i < 7; i++)
                noise_layers_update();
        }
        return;
    }
}

void event_noise_end(void) { loading_noise_unlock(); }

static void screen_tile_set_loading_strength(int value)
{
    screen_tile_loading_strength = value;
}
int loading_noise_draw(int arg0) {
    extern unsigned char noise_first_layer_filter_mode;
    unsigned int cur;
    char *entry;
    cur = arg0;
    noise_layer_select(0);
    switch (loading_noise_state_alt) {
    case 0:
        break;
    case 1:
        loading_noise_state_alt = 2;
        break;
    case 2:
    case 3:
        screen_tile_set_loading_strength((unsigned char)loading_noise_strength);
        entry = noise_layer_get_target_texture();
        cur = screen_tile_build_loading_grid(entry, cur, 1) - 0x10;
        if (noise_first_layer_filter_mode != 5 && noise_first_layer_filter_mode != 4) {
            screen_tile_set_loading_strength(loading_noise_strength / 3);
            cur = screen_tile_build_loading_grid(noise_layer_get_target_texture(), cur, 2) - 0x10;
        }
        dma_server_queue_packet(1, (void *)arg0);
        loading_noise_state_alt = 3;
        break;
    }
    noise_layer_restore();
    return cur;
}
