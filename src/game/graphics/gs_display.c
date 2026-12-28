/* graphics/gs_display: 0x001ce3d0 to 0x001d0820. The grouping is well supported. */

#include "basic.h"
#include "ps2-helpers/ee-fence-v1.h"
#include "ps2-helpers/ee-fence-volatile-v1.h"
#include "game/graphics/gs_display.h"
#include "game/lighting/shadow_composite.h"
#include "game/main/global_flags.h"

typedef union Tag2 Tag2;

#define E_1cf730(n) gs_display_frame_count.env[n]
#define T_1cf730(n,i) E_1cf730(n).t[i]
#define FRAME(t,v) do { (t).w[0]=(v); (t).w[1]=0; (t).d[1]=0x4c; } while(0)

/* Provisional GS display and draw contexts. Three buffers, two
 * draw contexts each. The final packet describes a 4x4 grid. */

typedef struct {
    u64 loops:15, end:1, padding:44, count:4;
    u64 reg:4, rest:60;
} Gif;
typedef union { __int128 q; u64 d[2]; unsigned w[4]; Gif gif; } Tag;
typedef union {
    u64 d[2];
    struct { unsigned base:9, unused:7, width:6, pad:2, format:6; } frame;
} Register;
typedef struct { Register r[8]; } Draw;
typedef struct { u64 mode,scan; unsigned base:9; int more[5]; } Display;
typedef struct {
    Tag header;
    Draw main;
    Tag reg[5],clear[6],second;
    Draw copy;
    Tag more[5],masks[8];
} Env;
typedef struct {
    int data[4];
    unsigned drawPage[3],displayPage[3];
    char other[0x98];
    Display display[3];
    char gap[8];
    Env env[3];
} Gs;
#define E(i) gs_display_frame_count.env[i]
#define HEADER(t,n) do { (t).w[3]=0; (t).w[2]=14; (t).w[1]=0x10000000; (t).w[0]=0x8000|(n); } while(0)
#define STATE(t,r,v) do { (t).d[1]=(r); (t).d[0]=(v); } while(0)
#define PAGE(i) E(i).main.r[0].frame
#define MASK(i,n,v) do { E(i).masks[n].w[0]=PAGE(i).base|((PAGE(i).format<<24)|(PAGE(i).width<<16)); E(i).masks[n].w[1]=(v); E(i).masks[n].d[1]=0x4c; } while(0)
typedef union { u64 value; struct { unsigned low; unsigned x:11,y:11,rest:10; } field; } Frame;
typedef struct { u64 mode,scan; Frame frame; u64 display,background; } Display_1cea30;
typedef struct { short interlace,mode,frame; } Video;
#define DISPLAY(x,y,m,w,h) ((u64)(x) | ((u64)(y)<<12) | ((u64)(m)<<23) | ((u64)(w)<<32) | ((u64)(h)<<44))
#define PAL(x,y,m,w,h) ((((u64)(h)<<44) | ((u64)(m)<<23)) | (u64)(x) | ((u64)(y)<<12) | ((u64)(w)<<32))
 typedef long long S64;
typedef struct { union { u64 value; struct { u64 bit:1; } flags; } data; u64 reg; } Reg;
/* All three callers of gs_display_init_shadow_env set the final flag to one. */
typedef struct { unsigned long long value, reg; } Packet;
typedef union {
    __int128 q;
    u64 d[2];
    unsigned w[4];
    struct { unsigned base:9; } frame;
    Gif gif;
} Tag_1cf140;
typedef struct { Tag_1cf140 t[41]; } Env_1cf140;
typedef struct { char data[0x94]; unsigned addr[3]; char other[0x880]; Env_1cf140 draw[3]; } Gs_1cf140;
#define E_1cf140(i) gs_display_frame_count.draw[i]
#define T(i,n) E_1cf140(i).t[n]
#define INITIAL(i) do { \
    Tag_1cf140 *tag=&T(i,0); \
    tag->q=0; \
    tag->gif.loops=15; \
    T(i,0).gif.end=1; \
    T(i,0).gif.count=1; \
    T(i,0).gif.reg=14; \
    T(i,19).gif=tag->gif; \
    T(i,19).gif.loops=15; \
} while(0)
/* Register values built with the usual PS2 graphics register field order.
 * The routine resembles the SDK default draw environment setup. */
typedef unsigned long long RegisterValue;
typedef struct PacketEntry {
    union {
        RegisterValue whole;
        struct {
            unsigned char enabled : 1;
        } bit;
    } data;
    RegisterValue reg;
} PacketEntry;
union Tag2 {
    __int128 q;
    unsigned long long d[2];
    unsigned int w[4];
};
typedef struct { Tag2 t[12]; } Env_1cf730;
typedef struct { u64 mode,scan; unsigned short frame; char other[22]; } Display_1cf730;
typedef struct {
    char early[0xc0];
    Display_1cf730 display_envs[3];
    char other[0xf98];
    Env_1cf730 env[6];
} Gs_1cf730;

/* GS DISPLAY register fields. */
#define GS_DISPLAY(dx, dy, magh, dw, dh) \
    ((u64)(dx) | ((u64)(dy) << 12) | ((u64)(magh) << 23) | ((u64)(dw) << 32) | ((u64)(dh) << 44))
typedef struct { float fields[10]; } Parameters;
typedef struct {
    unsigned char pad0[0xC0];
    unsigned char unkC0[0x80];
    unsigned char unk140[0x20];
    unsigned long long unk160;
    unsigned long long unk168;
    unsigned char pad170[0x20];
} Slot;
typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int idx;
    unsigned char pad10[0xB0];
} Head;
typedef struct {
    int a;
    int b;
    float c;
} Vec;
typedef struct { __int128 words[42]; } Task;
typedef struct {
    char header[12];
    int current_buffer;
    char metadata[0x1120];
    struct {
        char part[3][32];
        char remainder[96];
    } entry[];
} Table;
typedef unsigned int quad __attribute__((mode(TI)));
typedef union {
    int number[3];
    struct { int first, second; float last; } layout;
} Mapping;
typedef struct { unsigned char bytes[0x2a0]; } Block;
typedef struct { unsigned char pre[0x390]; Block blocks[3]; } State;
typedef unsigned long long Word;
typedef struct {
    unsigned long long bits;
    unsigned long long code;
} Command;

extern Video *sceGsGetGParam(void);
extern void sceGsPutDispEnv(unsigned char *);
extern void sceGsSetDefClear(Tag *,short,short,short,short,short,int,int,int,int,int);
extern void dma_list_add_packet(void *);
extern void dma_list_add_texflush(void);
extern void gs_display_set_display_env(Display_1cea30 *d,short format,short width,short height,short x,short y);
extern int gs_display_set_draw_env(volatile Reg *d,short fmt,short width,short height,short test,short zfmt);
extern int gs_display_set_shadow_draw_env(PacketEntry *packet, short width, short height, short depth_test, short depth_format);
extern int gs_display_current_buffer_alt;
extern unsigned char gs_display_buffer_address_table[];
extern unsigned gs_display_shadow_draw_page_1;
extern unsigned gs_display_shadow_draw_page_2;
extern unsigned short gs_display_palette_base_table[];
extern Parameters gs_display_display_env_table[3];
extern u64 gs_display_display_register_0;
extern u64 gs_display_display_register_1;
extern u64 gs_display_display_register_2;
extern Task gs_display_draw_env_table[3];
extern Word gs_display_clear_color_0;
extern Word gs_display_clear_color_1;
extern Word gs_display_clear_color_2;
extern unsigned char gs_display_shadow_zbuf_reg_0[];
extern unsigned char gs_display_shadow_zbuf_reg_1[];
extern unsigned char gs_display_shadow_zbuf_reg_2[];
extern unsigned char gs_display_shadow_work_frame_regs[];
extern Tag2 gs_display_blend_packet_table[];
extern Tag2 gs_display_depth_write_packets[];
extern Tag2 gs_display_depth_mask_packets[];
extern Tag2 gs_display_label_packet[];
extern Tag2 gs_display_texture_flush_packet[];
extern Task gs_display_draw_env_copy;
extern char gs_display_copy_xyoffset_reg;
extern char gs_display_copy_scissor_reg;
extern char gs_display_copy_full_frame_packet;
extern char gs_display_copy_full_frame_reg;
extern char gs_display_copy_rgb_frame_packet;
extern char gs_display_copy_rgb_frame_reg;
extern char gs_display_copy_alpha_frame_reg;
extern Vec gs_display_begin_output_buffer_map;
extern const Mapping gs_display_output_frame_buffer_map;
extern int gs_display_screen_offset_x;
extern int gs_display_screen_offset_y;
extern unsigned gs_display_buffer_change_count;

 void * gs_display_get_clear_grid(void) {
    extern char gs_display_clear_grid_packet; return &gs_display_clear_grid_packet; }

void gs_display_init(short fmt, short outfmt, short width, short height, short test, short zfmt, int unused7)
{
    extern Gs gs_display_frame_count;
    extern Tag gs_display_clear_grid_packet[];
    unsigned i;
    Tag *p;
    int n,x,y;
    gs_display_screen_offset_x=gs_display_screen_offset_y=0;
    for(i=0;i<3;i++) gs_display_set_display_env((Display_1cea30 *)(&gs_display_frame_count.display[i]),outfmt,width,height,0,0);
    for(i=0;i<3;i++) gs_display_set_draw_env((volatile Reg *)&E(i).main,fmt,width,height,test,zfmt);
    for(i=0;i<3;i++)
        sceGsSetDefClear(E(i).clear,test,2048-(width>>1),2048-(height>>1),width,height,0,0,0,0,0);
    for(i=0;i<3;i++) {
        E(i).header.q=0;
        E(i).header.gif.loops=19;
        E(i).header.gif.end=1;
        E(i).header.gif.count=1;
        E(i).header.gif.reg=14;
        E(i).second.gif=E(i).header.gif;
        E(i).second.gif.loops=13;
        E(i).copy=E(i).main;
    }
    for(i=0;i<3;i++) {
        gs_display_frame_count.display[i].base=gs_display_frame_count.displayPage[i];
        PAGE(i).base=gs_display_frame_count.drawPage[i];
        E(i).copy.r[0].frame.base=gs_display_frame_count.drawPage[i];
        HEADER(E(i).masks[0],1);
        MASK(i,1,0);
        E(i).masks[2]=E(i).masks[0];
        MASK(i,3,0xff000000);
        E(i).masks[4]=E(i).masks[0];
        MASK(i,5,0x80000000);
        E(i).masks[6]=E(i).masks[0];
        MASK(i,7,0xffffff);
    }
    for(i=0;i<3;i++) {
        E(i).reg[0].w[0]=gs_display_frame_count.drawPage[i]|((fmt<<24)|((width/64)<<16));
        E(i).reg[0].w[1]=0;
        E(i).reg[0].d[1]=0x4d;
        STATE(E(i).reg[1],0x4f,((u64)(zfmt&15)<<24)|0x1000001c0ULL);
        STATE(E(i).reg[2],0x19,E(i).main.r[2].d[0]);
        STATE(E(i).reg[3],0x41,E(i).main.r[3].d[0]);
        STATE(E(i).reg[4],0x48,E(i).main.r[7].d[0]);
        E(i).more[0]=E(i).reg[0];
        E(i).more[1]=E(i).reg[1];
        E(i).more[2]=E(i).reg[2];
        E(i).more[3]=E(i).reg[3];
        E(i).more[4]=E(i).reg[4];
    }
    p=gs_display_clear_grid_packet;
    n=1;
    HEADER(gs_display_clear_grid_packet[1],1);
    STATE(gs_display_clear_grid_packet[2],0x47,0x38002);
    gs_display_clear_grid_packet[3].d[0]=0x3003400000008010ULL;
    gs_display_clear_grid_packet[3].d[1]=0x551;
    n+=3;
    for(y=0;y<4;y++) {
        for(x=0;x<4;x++) {
            p[n].w[0]=128;
            p[n].w[1]=128;
            p[n].w[2]=128;
            p[n].w[3]=112;
            ++n;
            p[n].d[0]=((1920+x*64)<<4)|((u64)((1920+y*64)<<4)<<32);
            p[n].d[1]=16;
            ++n;
            p[n].d[0]=((1984+x*64)<<4)|((u64)((1984+y*64)<<4)<<32);
            p[n].d[1]=16;
            ++n;
        }
    }
    p[0].q=0;
    p[0].w[0]=(n-1)|0x60000000;
    p[0].w[3]=(n-1)|0x50000000;
}

#pragma divbyzerocheck on
void gs_display_set_display_env(Display_1cea30 *d,short format,short width,short height,short x,short y)
{
    gs_display_screen_offset_x=x;
    gs_display_screen_offset_y=y;
    if(width%64)return;
    d->mode=0x66;
    if(sceGsGetGParam()->interlace) {
        if(sceGsGetGParam()->frame)d->scan=3;
        else d->scan=1;
    } else d->scan=2;
    if(sceGsGetGParam()->mode==2) {
        d->frame.value=(((u64)format&15)<<15)|((u64)(width>>6&63)<<9);
        d->frame.field.y=32;
    } else {
        d->frame.value=(((u64)format&15)<<15)|((u64)(width>>6&63)<<9);
        d->frame.field.y=0;
    }
    if(sceGsGetGParam()->mode==2) {
        if(sceGsGetGParam()->interlace==1)
            d->display=PAL(((u64)(x*(2560/width))+652)&4095,(y+50)&4095,
                               (width+2559)/width-1,2559,(height-64)*2-1);
        else
            d->display=PAL(((u64)(x*(2560/width))+652)&4095,(y+25)&4095,
                               (width+2559)/width-1,2559,height-1);
    } else {
        if(sceGsGetGParam()->interlace==1)
            d->display=DISPLAY(x+656,y+72,(width+2559)/width-1,
                               width*((width+2559)/width)-1,height-1);
        else
            d->display=DISPLAY(x+656,y+36,(width+2559)/width-1,
                               width*((width+2559)/width)-1,height-1);
    }
    d->background=0;
}
#pragma divbyzerocheck reset

int gs_display_set_draw_env(volatile Reg *d,short fmt,short width,short height,short test,short zfmt)
{
    unsigned zbase;
    d[0].reg=0x4c;
    d[0].data.value=((S64)(((short)width>>6)&63)<<16)|((S64)((short)fmt&15)<<24);
    d[1].reg=0x4e;
    if((short)zfmt&2) zbase=64;
    else zbase=128;
    zbase=512-zbase;
    if(test==0) d[1].data.value=zbase|((S64)((short)zfmt&15)<<24)|0x100000000ULL;
    else d[1].data.value=zbase|((S64)((short)zfmt&15)<<24);
    d[2].reg=0x18;
    d[2].data.value=((S64)(2048-(S64)((short)width>>1))<<4)|((S64)((2048-(S64)((short)height>>1))<<4)<<32);
    d[3].reg=0x40;
    d[3].data.value=((u64)((short)width-1)<<16)|((u64)((short)height-1)<<48);
    d[4].reg=0x1a;
    d[4].data.flags.bit=1;
    d[5].reg=0x46;
    d[5].data.flags.bit=1;
    d[6].reg=0x45;
    if((short)fmt&2) d[6].data.flags.bit=1;
    else d[6].data.flags.bit=0;
    d[7].reg=0x47;
    if(test) d[7].data.value=((S64)((short)test&3)<<17)|0x10000;
    else d[7].data.value=0;
    sh3_load_fence_volatile();
    return 8;
}

void gs_display_use_large_shadow_buffer(void)
{
    gs_display_init_shadow_env(0x200, 0x200, 2, 0x3a, 1);
}

void gs_display_use_small_shadow_buffer(void)
{
    extern unsigned gs_display_shadow_draw_pages;
    Packet *p;
    gs_display_init_shadow_env(256, 256, 2, 0x3a, 1);
    p = (Packet *)gs_display_shadow_zbuf_reg_0;
    p->reg = 0x4e;
    p->value = (gs_display_shadow_draw_pages + 16) | 0x13a000000ULL;
    p = (Packet *)gs_display_shadow_zbuf_reg_1;
    p->reg = 0x4e;
    p->value = (gs_display_shadow_draw_page_1 + 16) | 0x13a000000ULL;
    p = (Packet *)gs_display_shadow_zbuf_reg_2;
    p->reg = 0x4e;
    p->value = (gs_display_shadow_draw_page_2 + 16) | 0x13a000000ULL;
}

void gs_display_init_shadow_env(short width, short height, short format, short depth, int unused5)
{
    extern Gs_1cf140 gs_display_frame_count;
    unsigned i,addrOffset,envOffset;
    for(i=0;i<3;i++) {
        gs_display_set_shadow_draw_env((PacketEntry *)&E_1cf140(i),width,height,format,depth);
        HEADER(T(i,16),2);
        STATE(T(i,17),0x47,0x58002);
    }
    INITIAL(0);
    INITIAL(1);
    INITIAL(2);
    for(i=0,addrOffset=0,envOffset=0;i<3;i++,addrOffset+=4,envOffset+=sizeof(Env_1cf140)) {
        ((Gs_1cf140 *)((char *)&gs_display_frame_count+envOffset))->draw[0].t[1].frame.base=*(unsigned *)((char *)&gs_display_frame_count+addrOffset+0x94);
        ((Gs_1cf140 *)((char *)&gs_display_frame_count+envOffset))->draw[0].t[20].frame.base=*(unsigned *)((char *)&gs_display_frame_count+addrOffset+0x94);
        ((Gs_1cf140 *)((char *)&gs_display_frame_count+envOffset))->draw[0].t[18].w[0]=0x0a000000|((width/64)<<16)|*(unsigned *)((char *)&gs_display_frame_count+addrOffset+0x94);
        ((Gs_1cf140 *)((char *)&gs_display_frame_count+envOffset))->draw[0].t[18].w[1]=0xff000000;
        ((Gs_1cf140 *)((char *)&gs_display_frame_count+envOffset))->draw[0].t[18].d[1]=0x4c;
        HEADER(((Gs_1cf140 *)((char *)&gs_display_frame_count+envOffset))->draw[0].t[35],1);
        ((Gs_1cf140 *)((char *)&gs_display_frame_count+envOffset))->draw[0].t[36]=((Gs_1cf140 *)((char *)&gs_display_frame_count+envOffset))->draw[0].t[18];
        ((Gs_1cf140 *)((char *)&gs_display_frame_count+envOffset))->draw[0].t[36].w[1]=0;
        HEADER(((Gs_1cf140 *)((char *)&gs_display_frame_count+envOffset))->draw[0].t[37],1);
        ((Gs_1cf140 *)((char *)&gs_display_frame_count+envOffset))->draw[0].t[38]=((Gs_1cf140 *)((char *)&gs_display_frame_count+envOffset))->draw[0].t[18];
        HEADER(((Gs_1cf140 *)((char *)&gs_display_frame_count+envOffset))->draw[0].t[39],1);
        ((Gs_1cf140 *)((char *)&gs_display_frame_count+envOffset))->draw[0].t[40]=((Gs_1cf140 *)((char *)&gs_display_frame_count+envOffset))->draw[0].t[18];
        ((Gs_1cf140 *)((char *)&gs_display_frame_count+envOffset))->draw[0].t[40].w[1]=0x80000000;
    }
    for(i=0;i<3;i++) {
        STATE(T(i,9),0x42,0x48);
        T(i,28)=T(i,9);
        STATE(T(i,10),0x4d,T(i,18).d[0]);
        STATE(T(i,11),0x4f,T(i,2).d[0]);
        STATE(T(i,12),0x19,T(i,3).d[0]);
        STATE(T(i,13),0x41,T(i,4).d[0]);
        STATE(T(i,14),0x43,0x42);
        STATE(T(i,15),0x48,T(i,8).d[0]);
        T(i,28)=T(i,9);
        T(i,29)=T(i,10);
        T(i,30)=T(i,11);
        T(i,31)=T(i,12);
        T(i,32)=T(i,13);
        T(i,33)=T(i,14);
        T(i,34)=T(i,15);
    }
    shadow_composite_init_subtract_grid();
    shadow_composite_init_white_grid();
}

static inline int set_draw_environment(PacketEntry *packet, short width, short height,
                 short depth_test, short depth_format)
{
    RegisterValue x;
    short depth_base;

    packet[1].reg = 0x4c;
    packet[1].data.whole = (RegisterValue)((width >> 6) & 63) << 16 | (RegisterValue)10 << 24;
    packet[2].reg = 0x4e;
    packet[2].data.whole = (RegisterValue)(unsigned int)(depth_base = 0x1c0) | (RegisterValue)(depth_format & 15) << 24 | (RegisterValue)1 << 32;
    packet[3].reg = 0x18;
    x = 2048LL - (width >> 1);
    x <<= 4;
    packet[3].data.whole = x | (RegisterValue)((2048LL - (height >> 1)) << 4) << 32;
    packet[4].reg = 0x40;
    packet[4].data.whole = (RegisterValue)(width - 1) << 16 | (RegisterValue)(height - 1) << 48;
    packet[5].reg = 0x1a;
    packet[5].data.bit.enabled = 1;
    packet[6].reg = 0x46;
    packet[6].data.bit.enabled = 1;
    packet[7].reg = 0x45;
    packet[7].data.bit.enabled = 0;
    packet[8].reg = 0x47;
    packet[8].data.whole = (RegisterValue)1 << 16 | (RegisterValue)(depth_test & 3) << 17;
    sh3_load_fence();
    return 8;
}
int gs_display_set_shadow_draw_env(PacketEntry *packet, short width, short height,
                 short depth_test, short depth_format)
{
    return set_draw_environment(packet, (int)width, (int)height, (int)depth_test, (int)depth_format);
}

void gs_display_init_shadow_work_buffers(short width, short height, int unused3)
{
    extern Gs_1cf730 gs_display_frame_count;
    unsigned i,j;
    u64 ox,oy;
    HEADER(T_1cf730(0,0),5);
    FRAME(T_1cf730(0,1),((width>>6)<<16));
    T_1cf730(0,2).d[0]=((u64)(width-1)<<16)|((u64)(height-1)<<48);
    T_1cf730(0,2).d[1]=0x40;
    ox=(2048-(u64)(width>>1))<<4;
    oy=(2048-(u64)(height>>1))<<4;
    STATE(T_1cf730(0,3),0x18,ox|(oy<<32));
    STATE(T_1cf730(0,4),0x4e,0x10a0001c0ULL);
    STATE(T_1cf730(0,5),0x47,0x38002);
    HEADER(T_1cf730(0,6),1);
    T_1cf730(0,7)=T_1cf730(0,1);
    T_1cf730(0,8)=T_1cf730(0,6);
    T_1cf730(0,9)=T_1cf730(0,1);
    T_1cf730(0,9).w[1]=0xff000000;
    T_1cf730(0,10)=T_1cf730(0,6);
    T_1cf730(0,11)=T_1cf730(0,1);
    T_1cf730(0,11).w[1]=0x80000000;
    E_1cf730(1)=E_1cf730(0);
    E_1cf730(2)=E_1cf730(0);
    E_1cf730(3)=E_1cf730(0);
    E_1cf730(4)=E_1cf730(0);
    E_1cf730(5)=E_1cf730(0);
    for(i=0,j=0;i<6;j++,i+=2) {
        unsigned page=(gs_display_frame_count.display_envs[(j+1)%3].frame&511)+64;
        FRAME(T_1cf730(i,1),((width>>6)<<16)|page);
        FRAME(T_1cf730(i+1,1),((width>>6)<<16)|(page+32));
        T_1cf730(i,7)=T_1cf730(i,1);
        T_1cf730(i+1,7)=T_1cf730(i+1,1);
        T_1cf730(i,9)=T_1cf730(i,1);
        T_1cf730(i,9).w[1]=0xff000000;
        T_1cf730(i+1,9)=T_1cf730(i+1,1);
        T_1cf730(i+1,9).w[1]=0xff000000;
        T_1cf730(i,11)=T_1cf730(i,1);
        T_1cf730(i,11).w[1]=0x80000000;
        T_1cf730(i+1,11)=T_1cf730(i+1,1);
        T_1cf730(i+1,11).w[1]=0x80000000;
    }
}

void gs_display_init_state_packets(void)
{
    extern Tag2 gs_display_state_packet_table[];
    extern Tag2 gs_display_test_packets[];
    unsigned i;
    STATE(gs_display_state_packet_table[1],0x42,0x44);
    STATE(gs_display_state_packet_table[2],0x47,0x5000d);
    STATE(gs_display_state_packet_table[3],0x08,0);
    STATE(gs_display_state_packet_table[4],0x46,1);
    STATE(gs_display_state_packet_table[5],0x4e,0x3a0001c0);
    gs_display_state_packet_table[6].d[0]=0x60;
    gs_display_state_packet_table[6].d[1]=0x14;
    STATE(gs_display_state_packet_table[7],0x3d,0);
    STATE(gs_display_state_packet_table[8],0x3b,0x8000000040ULL);
    STATE(gs_display_state_packet_table[9],0x4a,0);
    HEADER(gs_display_state_packet_table[0],9);
    HEADER(gs_display_blend_packet_table[0],1);
    gs_display_blend_packet_table[1]=gs_display_state_packet_table[1];
    {
        Tag2 *base=gs_display_blend_packet_table;
        for(i=2;i<10;i+=2) {
            base[i].q=base[0].q;
            base[i+1].q=base[1].q;
        }
    }
    STATE(gs_display_blend_packet_table[3],0x42,0x48);
    STATE(gs_display_blend_packet_table[5],0x42,0x42);
    STATE(gs_display_blend_packet_table[7],0x42,0x88);
    gs_display_test_packets[0]=gs_display_blend_packet_table[0];
    gs_display_test_packets[1]=gs_display_state_packet_table[2];
    {
        Tag2 *base=gs_display_test_packets;
        for(i=2;i<10;i+=2) {
            base[i].q=base[0].q;
            base[i+1].q=base[1].q;
        }
    }
    STATE(gs_display_test_packets[3],0x47,0x38000);
    STATE(gs_display_test_packets[5],0x47,0x3c000);
    STATE(gs_display_test_packets[7],0x47,0x34000);
    gs_display_test_packets[16]=gs_display_test_packets[0];
    STATE(gs_display_test_packets[17],0x4a,0);
    gs_display_test_packets[18]=gs_display_test_packets[0];
    STATE(gs_display_test_packets[19],0x4a,1);
    gs_display_test_packets[8]=gs_display_test_packets[0];
    STATE(gs_display_test_packets[9],0x3b,0x8080);
    {
        unsigned bytes;
        Tag2 *base=&gs_display_test_packets[8];
        for(i=2,bytes=32;i<4;i+=2,bytes+=32) {
            Tag2 *copy=(Tag2 *)((char *)base+bytes);
            copy[0].q=base[0].q;
            copy[1].q=base[1].q;
        }
    }
    STATE(gs_display_test_packets[11],0x3b,0x80);
    gs_display_depth_write_packets[0]=gs_display_test_packets[8];
    gs_display_depth_write_packets[1]=gs_display_state_packet_table[5];
    gs_display_depth_mask_packets[0]=gs_display_depth_write_packets[0];
    STATE(gs_display_depth_mask_packets[1],0x4e,0x10a0001c0ULL);
    HEADER(gs_display_label_packet[0],1);
    gs_display_label_packet[1].d[1]=0x62;
    gs_display_label_packet[1].w[1]=0;
    gs_display_label_packet[1].w[0]=0;
    HEADER(gs_display_texture_flush_packet[0],1);
    STATE(gs_display_texture_flush_packet[1],0x3f,0);
}

#pragma divbyzerocheck on
void gs_display_set_screen_position(int x, int y)
{
    int width;
    int scale;
    int magh;
    u64 display;

    gs_display_screen_offset_y = y;
    gs_display_screen_offset_x = x;
    width = scale = 0x200;
    if (!global_flag_is_set(0x10)) {
        scale = 0xa00 / width;
        display = ((u64)((y + 0x32) & 0xfff) << 12)
            | ((((u64)((width + 0x9ff) / width - 1) << 23) | (0x37fULL << 44))
               | (((u64)(x * scale) + 0x28c) & 0xfff))
            | (0x9ffULL << 32);
        gs_display_display_register_0 = display;
        gs_display_display_register_1 = display;
        gs_display_display_register_2 = display;
    } else {
        magh = (width + 0x9ff) / width;
        display = GS_DISPLAY(x + 0x290, y + 0x48, ((width + 0x9ff) / width) - 1, width * magh - 1, 0x1ff);
        gs_display_display_register_0 = display;
        gs_display_display_register_1 = display;
        gs_display_display_register_2 = display;
    }
}
#pragma divbyzerocheck reset

void gs_display_get_display_env(Parameters *out)
{
    extern unsigned int gs_display_current_buffer;
    *out = gs_display_display_env_table[gs_display_current_buffer];
}

int gs_display_begin_frame(int arg0) {
    extern Slot gs_display_frame_count[];
    unsigned long long *p;
    sceGsPutDispEnv((unsigned char *)gs_display_frame_count + gs_display_current_buffer_alt * 0x28 + 0xC0);
    dma_list_add_packet((unsigned char *)gs_display_frame_count + gs_display_current_buffer_alt * 0x2A0 + 0x140);
    dma_list_add_texflush();
    p = (unsigned long long *)((unsigned char *)gs_display_frame_count + gs_display_current_buffer_alt * 0x2A0 + 0x160);
    if (arg0 == 0) {
        p[1] = 0x4E;
        p[0] = (unsigned long long)(int)gs_display_get_zbuf_page() | 0x3A000000ULL;
    } else {
        p[1] = 0x4E;
        p[0] = (unsigned long long)(int)gs_display_get_zbuf_page() | 0x000000013A000000ULL;
    }
    return gs_display_current_buffer_alt;
}

unsigned char * gs_display_get_draw_env(void)
{
    extern int gs_display_current_buffer;
    extern unsigned char gs_display_frame_count[];
    int value0;

    value0 = gs_display_current_buffer;
    return ((gs_display_frame_count + ((unsigned)value0 * 0x2a0)) + 0x280);
}

int gs_display_begin_output(void) {
    extern unsigned char gs_display_frame_count[];
    extern void dma_list_add_texflush(Vec *);
    Vec tmp;
    int *sp10 = (int *)&tmp;
    tmp = gs_display_begin_output_buffer_map;
    dma_list_add_texflush(&gs_display_begin_output_buffer_map);
    dma_list_add_packet(gs_display_frame_count + 0x280 + sp10[gs_display_current_buffer_alt] * 0x2A0);
    return gs_display_current_buffer_alt;
}

void gs_display_update_draw_env_copy(void)
{
    extern unsigned int gs_display_current_buffer;
    gs_display_draw_env_copy = gs_display_draw_env_table[gs_display_current_buffer];
}

 void * gs_display_get_frame_reg(void) { return &gs_display_copy_full_frame_reg; }

 void * gs_display_get_frame_reg_rgb(void) { return &gs_display_copy_rgb_frame_reg; }

 void * gs_display_get_scissor_reg(void) { return &gs_display_copy_scissor_reg; }

 void * gs_display_get_xyoffset_reg(void) { return &gs_display_copy_xyoffset_reg; }

unsigned char * gs_display_get_shadow_draw_env(void)
{
    extern int gs_display_current_buffer;
    extern unsigned char gs_display_frame_count[];
    int value0;

    value0 = gs_display_current_buffer;
    return ((gs_display_frame_count + ((unsigned)value0 * 0x290)) + 0x920);
}

int gs_display_get_shadow_page(void)
{
    extern int gs_display_current_buffer;
    extern unsigned char gs_display_frame_count[];
    int value0;
    unsigned short value1;

    value0 = gs_display_current_buffer;
    value1 = *(unsigned short *)((gs_display_frame_count + ((unsigned)value0 * 0x290)) + 0x930);
    return (value1 & 0x1ff);
}

int gs_display_get_shadow_work_page(int arg0)
{
    extern int gs_display_current_buffer;
    int value0;
    int value1;

    value0 = gs_display_current_buffer;
    value1 = *(int *)((gs_display_shadow_work_frame_regs + ((unsigned)(arg0 + ((unsigned)value0 * 2)) * 0xc0)));
    return (value1 & 0x1ff);
}

unsigned char * gs_display_get_shadow_work_env(int arg0)
{
    extern int gs_display_current_buffer;
    extern unsigned char gs_display_frame_count[];
    int value0;

    value0 = gs_display_current_buffer;
    return ((gs_display_frame_count + ((unsigned)(arg0 + ((unsigned)value0 * 2)) * 0xc0)) + 0x10d0);
}

unsigned char * gs_display_get_shadow_rgb_state(void)
{
    extern int gs_display_current_buffer;
    extern unsigned char gs_display_frame_count[];
    int value0;

    value0 = gs_display_current_buffer;
    return ((gs_display_frame_count + ((unsigned)value0 * 0x290)) + 0xa20);
}

void *gs_display_get_shadow_clear_packet(void) { return gs_display_get_clear_grid(); }

void *gs_display_get_shadow_work_mask(int type, int index)
{
    extern Table gs_display_frame_count;
    int bank = gs_display_frame_count.current_buffer * 2;
    switch (type) {
    case 0:
        return gs_display_frame_count.entry[bank + index].part[0];
    case 1:
        return gs_display_frame_count.entry[bank + index].part[1];
    default:
        return gs_display_frame_count.entry[bank + index].part[2];
    }
}

unsigned gs_display_next_buffer(void) {
    extern unsigned gs_display_current_buffer;
    extern unsigned long long gs_display_frame_count;
    gs_display_current_buffer++;
    gs_display_current_buffer %= 3u;
    gs_display_frame_count++;
    gs_display_buffer_change_count++;
    return gs_display_buffer_change_count;
}

int gs_display_previous_buffer(void)
{
    extern long long gs_display_frame_count;
    extern int gs_display_current_buffer;
    if (gs_display_frame_count != 0) {
        if (gs_display_current_buffer == 0) {
            gs_display_current_buffer = 2;
        }
        else {
            gs_display_current_buffer = gs_display_current_buffer + -1;
        }
        gs_display_frame_count = gs_display_frame_count + -1;
        gs_display_buffer_change_count = (unsigned int)(((int)gs_display_buffer_change_count) + -1);
    }
    else {
        gs_display_current_buffer = 2;
        gs_display_frame_count = 2;
        gs_display_buffer_change_count = (unsigned int)(2);
    }
    return gs_display_current_buffer;
}

int gs_display_get_shown_page(void)
{
    extern int gs_display_current_buffer;
    extern unsigned char gs_display_frame_count[];
    int value0;
    unsigned short value1;

    value0 = gs_display_current_buffer;
    value1 = *(unsigned short *)((gs_display_frame_count + ((unsigned)value0 * 0x28)) + 0xd0);
    return (value1 & 0x1ff);
}

int gs_display_get_buffer_address(int arg0)
{
    extern int gs_display_current_buffer;
    int value0;
    int value1;

    value0 = gs_display_current_buffer;
    value1 = *(int *)((gs_display_buffer_address_table + ((unsigned)(arg0 + ((unsigned)value0 << 3)) << 2)));
    return value1;
}

unsigned int gs_display_get_palette_base(int i) { return gs_display_palette_base_table[i]; }

 int gs_display_get_picture_base(void) { return gs_display_get_buffer_address(0x1); }

/* Signature provisional. */ int gs_display_get_zbuf_page(void) { return 0x1c0; }

/* Signature provisional. */ int gs_display_get_font_base(void) { return 0x3000; }

int gs_display_get_shadow_depth_page(void)
{
    extern int gs_display_current_buffer;
    extern unsigned char gs_display_shadow_draw_pages[];
    int value0;
    int value1;

    value0 = gs_display_current_buffer;
    value1 = *(int *)((gs_display_shadow_draw_pages + ((unsigned)value0 << 2)));
    return (value1 + 16);
}

 void * gs_display_get_state_packet(void) {
    extern char gs_display_state_packet_table; return &gs_display_state_packet_table; }

char *gs_display_get_state_reg(int i) {
    extern char gs_display_frame_count[]; return gs_display_frame_count + i*16 + 0x1550; }

quad *gs_display_get_test_packet(int i) {
    extern quad gs_display_test_packets[]; return &gs_display_test_packets[i]; }

 void * gs_display_get_frame_packet_rgb(void) { return &gs_display_copy_rgb_frame_packet; }

 void * gs_display_get_rgb_frame_reg(void) { return &gs_display_copy_rgb_frame_reg; }

 void * gs_display_get_frame_packet(void) { return &gs_display_copy_full_frame_packet; }

 void * gs_display_get_full_frame_reg(void) { return &gs_display_copy_full_frame_reg; }

 void * gs_display_get_frame_reg_alpha(void) { return &gs_display_copy_alpha_frame_reg; }

Block *gs_display_get_output_frame_reg(void)
{
    extern State gs_display_frame_count;
    extern int gs_display_current_buffer;
    Mapping map = gs_display_output_frame_buffer_map;
    return &gs_display_frame_count.blocks[map.number[gs_display_current_buffer]];
}

void gs_display_set_clear_color(int first, int second, int third, int fourth)
{
    Word value = (Word)first | ((Word)second << 8) | ((Word)third << 16)
                           | ((Word)fourth << 24) | (0x3f80ULL << 48);
    gs_display_clear_color_0 = value;
    gs_display_clear_color_1 = value;
    gs_display_clear_color_2 = value;
}

void gs_display_set_fog_color(unsigned int red, unsigned int green, unsigned int blue)
{
    Command *command = (Command *)gs_display_get_state_reg(7);
    command->code = 0x3d;
    command->bits = (red & 0xff) |
                    ((unsigned long long)(green & 0xff) << 8) | ((unsigned long long)(blue & 0xff) << 16);
}
