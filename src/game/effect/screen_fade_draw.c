/* effect/screen_fade_draw: 0x001ccbd0 to 0x001cdab0. The grouping is likely. */

#include "basic.h"
#include "vector.h"
#include "game/effect/screen_fade_draw.h"
#include "game/effect/screen_filter.h"
#include "game/graphics/dma_server.h"
#include "game/graphics/gs_display.h"
#include "game/main/global_flags.h"

typedef struct Page Page;

#define DMA(t,n) do { (t).w[0]=0x10000000|(n); (t).w[1]=0; (t).w[2]=0; (t).w[3]=0x50000000|(n); } while(0)
#define HEADER(t,n) do { (t).w[3]=0; (t).w[2]=14; (t).w[1]=0x10000000; (t).w[0]=0x8000|(n); } while(0)
#define STATE(t,r,v) do { (t).d[1]=(r); (t).d[0]=(v); } while(0)
#define COLOR(t) do { (t).w[0]=red; (t).w[1]=green; (t).w[2]=blue; (t).w[3]=128; } while(0)
#define XY(n) ((u64)(x+(n))|((u64)(y+(n))<<32))

/* Two 64-byte pages with four component values at offset 32. */
struct Page {
    short mode;
    short b;
    float initial;
    float amount;
    unsigned int *current;
    unsigned int *target;
    char reserved14[0xc];
    int r;
    int g;
    int b_28;
    int a;
    int scratch[4];
};
typedef struct { Page pages[2]; unsigned current_page, brightness_level, unused[2]; } State;
typedef unsigned int quad __attribute__((mode(TI)));
typedef struct {
    unsigned char prefix[0x20];
    unsigned int brightness_color[4];
} State_1ccd10;
/* Inferred DMA packet cursor, color and GS command layouts.
   Same packet vocabulary as the following function 001ccf80. */

typedef union { __int128 q; u64 d[2]; unsigned w[4]; } Tag;
/* Screen fade packet builder. State numbers and field roles are inferred. */
typedef struct {
    short fade_mode;
    short point_filter_is_on;
    float fade_amount;
    int reserved08;
    int packet_end;
    int packet_start;
} State_1cd6f0;
/* The callees advance this cursor in place. */
typedef union { __int128 aligned; int address; } Cursor;
/* The two bank pointers are exchanged each call. The flag reload is observed. */
typedef struct { unsigned char cells[64]; } Bank;
typedef struct {
    short fade_mode;
    unsigned char rest[62];
} Bank_1cd920;

/* Number of used entries is provisional in the source table. The caller supplies an in-range index. */
typedef struct { int value[8]; } Table;
typedef struct { int a, b, c, unused[13], d, e, f, reserved[6], brightness_level; } State_1cda10;

extern void *memset(void *, int, unsigned);
extern void screen_fade_subtract_shown_frame(Tag **out, int red, int green, int blue);
extern void screen_output_draw_picture(Tag **out);
extern void dma_list_add_ref(Tag **, void *);
extern void screen_grid_build(int, int, int, int, void *);
extern void *screen_grid_get_color_list(unsigned *);
extern void gs_display_set_clear_color(int, int, int, int);
extern Table screen_brightness_level_table;
extern int screen_output_picture_offset_x;
extern int screen_output_picture_offset_y;
extern volatile unsigned int screen_output_current_page;
extern Page *screen_output_next_page;

int screen_fade_build_packet(unsigned int **cursor, unsigned int r, unsigned int g,
                 unsigned int b, float alpha, int blend)
{
    unsigned int *p = *cursor;
    int level = (int)(128.0f * alpha);
    if (level > 128)
        level = 128;
    else if (level < 0)
        level = 0;

    p[0] = 0x10000005;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x50000005;
    p[7] = 0;
    p[6] = 0xe;
    p[5] = 0x10000000;
    p[4] = 0x8004;
    *(unsigned long long *)(p + 10) = 0x3f;
    *(unsigned long long *)(p + 8) = 0;
    *(unsigned long long *)(p + 14) = 0x47;
    *(unsigned long long *)(p + 12) = 0x38002;
    *(unsigned long long *)(p + 18) = 0x4e;
    *(unsigned long long *)(p + 16) = 0x13a0001c0ULL;
    switch (blend) {
    case 0:
        *(unsigned long long *)(p + 22) = 0x42;
        *(unsigned long long *)(p + 20) = ((unsigned long long)(long long)level << 32) | 0x64;
        break;
    case 1:
        *(unsigned long long *)(p + 22) = 0x42;
        *(unsigned long long *)(p + 20) = ((unsigned long long)(long long)level << 32) | 0x68;
        break;
    }
    p[24] = 0x10000005;
    p[25] = 0;
    p[26] = 0;
    p[27] = 0x50000005;
    *(unsigned long long *)(p + 28) = 0x4023400000008001ULL;
    *(unsigned long long *)(p + 30) = 0x5151;
    p[32] = r;
    p[33] = g;
    p[34] = b;
    p[35] = 0x80;
    *(unsigned long long *)(p + 36) = 0x700000007000ULL;
    *(unsigned long long *)(p + 38) = 0x10;
    p[40] = r;
    p[41] = g;
    p[42] = b;
    p[43] = 0x80;
    *(unsigned long long *)(p + 44) = 0x900000009000ULL;
    *(unsigned long long *)(p + 46) = 0x10;
    *(__int128 *)(p + 48) = 0;
    p[48] = 0x70000000;
    *cursor = p + 52;
    return 1;
}

void screen_output_init(void)
{
    extern State screen_output_state;
    extern Page *screen_output_draw_page;
    memset(&screen_output_state, 0, sizeof(State));
    screen_output_state.pages[0].r = screen_output_state.pages[0].g =
        screen_output_state.pages[0].b_28 = screen_output_state.pages[0].a = 128;
    screen_output_state.pages[1].r = screen_output_state.pages[1].g =
        screen_output_state.pages[1].b_28 = screen_output_state.pages[1].a = 128;
    screen_output_draw_page = &screen_output_state.pages[screen_output_state.current_page];
    screen_output_next_page = &screen_output_state.pages[screen_output_state.current_page ^ 1];
    gs_display_set_clear_color(0, 0, 0, 1);
    screen_grid_build(512, 512, 0, 0, &screen_output_state.pages[0].r);
    screen_output_state.brightness_level = 4;
}

#pragma divbyzerocheck on
unsigned screen_brightness_unscale_value(unsigned x) {
    extern int screen_output_draw_page; unsigned v=(x<<7)/ *(unsigned *)(screen_output_draw_page+0x20); if (v>0x80) v=0x80; return v; }
#pragma divbyzerocheck reset

void screen_get_brightness_color(quad *p) {
    extern quad *screen_output_draw_page; *p = screen_output_draw_page[2]; }

#pragma divbyzerocheck on
void screen_get_brightness_inverse(unsigned int *output)
{
    extern State_1ccd10 *screen_output_draw_page;
    int index = 0;
    do {
        output[index] = 0x4000u / screen_output_draw_page->brightness_color[index];
        if (output[index] > 0x80u)
            output[index] = 0x80u;
        ++index;
    } while (index < 4);
}
#pragma divbyzerocheck reset

void screen_fade_subtract_shown_frame(Tag **out, int red, int green, int blue)
{
    int x,y;
    Tag *p=*out;

    x=y=0;
    DMA(p[0],7);
    HEADER(p[1],6);
    STATE(p[2],0x3f,0);
    STATE(p[3],0x47,0x38002);
    STATE(p[4],0x4e,0x13a0001c0ULL);
    p[5].d[0]=0;
    p[5].d[1]=0x14;
    STATE(p[6],6,(u64)(gs_display_get_shown_page()<<5)|0x664020000ULL);
    STATE(p[7],0x42,0x8000000062ULL);
    DMA(p[8],7);
    p[9].d[0]=0x608b400000008001ULL;
    p[9].d[1]=0x513513;
    p[10].d[0]=0;
    p[10].d[1]=0;
    COLOR(p[11]);
    p[12].d[0]=XY(0x7000);
    p[12].d[1]=0x10;
    p[13].d[0]=0x200000002000ULL;
    p[13].d[1]=0;
    COLOR(p[14]);
    p[15].d[0]=XY(0x9000);
    p[15].d[1]=0x10;
    p[16].w[0]=0x70000000;
    p[16].w[1]=0;
    p[16].d[1]=0;
    p+=17;
    *out=p;
}

void screen_output_draw_picture(Tag **out)
{
    extern short *screen_output_draw_page;
    extern unsigned screen_output_brightness_color;
    union { Tag *ptr; Tag tag; } cursor;
#define p cursor.ptr
    Tag color;
    unsigned count;
    int x,y;
    p=*out;
    DMA(p[0],7);
    HEADER(p[1],6);
    STATE(p[2],0x3f,0);
    STATE(p[3],0x47,0x38002);
    STATE(p[4],0x4e,0x13a0001c0ULL);
    STATE(p[5],6,(u64)gs_display_get_buffer_address(7)|0x664020000ULL);
    if(!screen_output_draw_page[1]&&!screen_filter_get_point_output()) {
        p[6].d[0]=0x60;
        p[6].d[1]=0x14;
    } else {
        p[6].d[0]=0;
        p[6].d[1]=0x14;
    }
    x=screen_output_picture_offset_x;
    y=screen_output_picture_offset_y;
    STATE(p[7],8,5);
    if(screen_is_brightness_disabled_room()||global_flag_is_set(4)) {
        if(screen_is_brightness_disabled_room())
            color.w[0]=color.w[1]=color.w[2]=color.w[3]=128;
        else
            color.w[0]=color.w[1]=color.w[2]=color.w[3]=((screen_output_brightness_color-128)>>1)+128;
        DMA(p[8],8);
        p[9].d[0]=0x708b400000008001ULL;
        p[9].d[1]=0xe513513;
        p[10].d[0]=0;
        p[10].d[1]=0;
        p[11]=color;
        p[12].d[0]=XY(0x7000);
        p[12].d[1]=0x10;
        p[13].d[0]=0x200000002000ULL;
        p[13].d[1]=0;
        p[14]=color;
        p[15].d[0]=XY(0x9000);
        p[15].d[1]=0x10;
        p[16].d[1]=15;
        p+=17;
    } else {
        int addr=(int)screen_grid_get_color_list(&count);
        DMA(p[8],2);
        HEADER(p[9],1);
        STATE(p[10],0,0x116);
        p[11].w[0]=count|0x30000000;
        p[11].w[1]=(u64)addr&0x7fffffff;
        p[11].w[2]=0;
        p[11].w[3]=0;
        p[11].w[3]=count|0x50000000;
        p+=12;
    }
    dma_list_add_ref(&p, (void *)(gs_display_get_state_packet()));
    p->q=0;
    p->w[0]=0x70000000;
    p++;
    *out=p;
}

unsigned *screen_fade_draw_overlay(unsigned *original)
{
    extern Page *volatile screen_output_draw_page;
    Page *fade;
    float amount;
    unsigned green, red, blue;
    unsigned **drawingCursor;
    unsigned *cursor __attribute__((aligned(16)));
    screen_output_draw_page->target = original;
    screen_output_draw_page->current = original;
    fade = screen_output_draw_page;
    cursor = original;
    amount = fade->amount > 0.001f ? fade->amount : fade->initial;
    if (!(amount <= 0.001f)) {
        switch (fade->mode) {
        case 5:
        case 4:
            red = green = blue = 0;
            screen_fade_build_packet(&cursor, red, green, blue, amount, 0);
            dma_server_queue_packet(1, (void *)((unsigned)screen_output_draw_page->current));
            break;
        case 9:
        case 8:
            red = green = blue = 255;
            screen_fade_build_packet(&cursor, red, green, blue, amount, 0);
            dma_server_queue_packet(1, (void *)((unsigned)screen_output_draw_page->current));
            break;
        case 13:
        case 12:
            green = blue = 0;
            red = 255;
            screen_fade_build_packet(&cursor, red, green, blue, amount, 0);
            dma_server_queue_packet(1, (void *)((unsigned)screen_output_draw_page->current));
            break;
        }
    }
    screen_output_draw_page->current = cursor;
    screen_output_draw_page->amount = 0.0f;
    return cursor;
}

int screen_output_draw_final(int packet)
{
    extern State_1cd6f0 *screen_output_draw_page;
    Cursor cursor;
    int red, green, blue;

    cursor.address = packet;
    screen_output_draw_page->packet_start = screen_output_draw_page->packet_end = cursor.address;
    switch (screen_output_draw_page->fade_mode) {
    case 7:
        red = green = blue = 0xff;
        screen_fade_subtract_shown_frame((Tag **)&cursor.address, 0x81, 0x81, 0x81);
        cursor.address -= 0x10;
        screen_fade_build_packet((unsigned int **)&cursor.address, red, green, blue, 0.1f * screen_output_draw_page->fade_amount, 1);
        break;
    case 11:
        screen_fade_subtract_shown_frame((Tag **)&cursor.address, 0x81, 0x7e, 0x7e);
        cursor.address -= 0x10;
        screen_fade_build_packet((unsigned int **)&cursor.address, 0xff, 0, 0, 0.1f * screen_output_draw_page->fade_amount, 1);
        break;
    case 3:
        green = blue = 0;
        red = blue = 0;
        screen_fade_subtract_shown_frame((Tag **)&cursor.address, 0x80, 0x80, 0x80);
        cursor.address -= 0x10;
        screen_fade_build_packet((unsigned int **)&cursor.address, red, green, 0, 0.1f * screen_output_draw_page->fade_amount, 0);
        break;
    default:
        screen_output_draw_picture((Tag **)&cursor.address);
        break;
    }
    dma_server_queue_packet(1, (void *)screen_output_draw_page->packet_start);
    screen_output_draw_page->packet_end = cursor.address;
    return cursor.address;
}

void screen_output_swap_bank(void)
{
    extern Bank screen_output_state[2];
    extern Bank *screen_output_draw_page;
    unsigned int next;
    screen_output_current_page ^= 1;
    next = screen_output_current_page;
    screen_output_draw_page = &screen_output_state[next];
    screen_output_next_page = (Page *)(&screen_output_state[next ^ 1]);
}

void screen_fade_set_draw(int a,float f) {
     screen_output_next_page->initial=f; screen_output_next_page->mode=a; }

/* SH3_RODATA 0x003bfa90 */
void screen_fade_get_color(Vec4 *color)
{
    extern Bank_1cd920 *screen_output_draw_page;
    color->w = 127.0f;
    switch (screen_output_draw_page->fade_mode) {
    case 3: case 4: case 5:
        color->z = 0.0f;
        color->y = 0.0f;
        color->x = 0.0f;
        break;
    case 11: case 12: case 13:
        color->x = 255.0f;
        color->z = 0.0f;
        color->y = 0.0f;
        break;
    case 7: case 8: case 9:
        color->z = 255.0f;
        color->y = 255.0f;
        color->x = 255.0f;
        break;
    }
}

void screen_output_set_point_filter(void)
{
    extern unsigned char * screen_output_draw_page;
    unsigned char * value0;
    unsigned char * value1;

    value0 = ((unsigned char *)screen_output_next_page);
    *(short *)(value0 + 2) = 1;
    value1 = screen_output_draw_page;
    *(short *)(value1 + 2) = 1;
}

void screen_output_clear_point_filter(void) {
    extern short *screen_output_draw_page; ((short *)screen_output_next_page)[1]=0; screen_output_draw_page[1]=0; }

/* Global type and signature provisional. */ short screen_output_get_point_filter(void) { return (*(short **)0x1ed4fd8)[1]; }

void screen_fade_set_override(int a,float f) {
     screen_output_next_page->mode=a; screen_output_next_page->amount=f; }

void screen_set_brightness(int index)
{
    extern State_1cda10 screen_output_brightness_color;
    Table t = screen_brightness_level_table;
    int value = t.value[index];
    screen_output_brightness_color.a = screen_output_brightness_color.b = screen_output_brightness_color.c = value;
    screen_output_brightness_color.d = screen_output_brightness_color.e = screen_output_brightness_color.f = value;
    screen_grid_build(512, 512, 0, 0, &screen_output_brightness_color);
    screen_output_brightness_color.brightness_level = index;
}

/* Signature and global addresses provisional. */  int screen_get_brightness(void) { return *(int *)0x1ed5064; }
