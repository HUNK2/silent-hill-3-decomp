/* graphics/screen_tile_layer: 0x00256e80 to 0x00258870. The grouping is likely. */

#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-iabs-v1.h"
#include "game/graphics/screen_tile_layer.h"
#include "game/graphics/gs_display.h"
#include "game/graphics/room_draw_programs.h"
#include "game/texture/noise_texture_layers.h"

typedef union QuadView QuadView;
typedef struct Settings Settings;
typedef struct Status Status;

/* Inferred packet layout. Caller uses the returned end pointer. */

typedef union { __int128 q; u64 d[2]; unsigned int w[4]; } Packet;
typedef struct { Packet first,second,third,color; } State;
/* DMA packet dispatch. Render state and helper signatures provisional. */
union QuadView {
    unsigned int word[4];
    unsigned long long halves[2];
    __int128 all;
    unsigned char bytes[16];
    int words[4];
};
struct Settings {
    unsigned short draw_mode;
    unsigned char noise_layer;
    signed char repeat_level;
    unsigned char extra[3];
    unsigned char grain_is_on;
    unsigned char alt_palette_is_requested;
    QuadView blend;
    QuadView state;
    QuadView color;
};
typedef union { unsigned word[4]; u64 half[2]; __int128 all; unsigned char bytes[16]; struct { u64 reserved:26, tw:4, th:4; } tex0; } Quad_257710;
typedef struct { Quad_257710 header, blend, state, color; } Settings_257710;
/* Retain the current mode across reset, then copy the default draw settings. */
typedef struct {
    unsigned char data[7], mode, rest[8];
    unsigned long long alpha, alphaReg, test, testReg;
    unsigned r, g, b, a;
    float scale[4];
} Settings_257b60;
typedef struct { unsigned int *cur; } Buf;
/* Packet cursor occupies its own aligned slot. */
typedef struct { int value; } __attribute__((aligned(16))) Cursor;
typedef struct { unsigned int word[4]; } __attribute__((aligned(16))) Setting;
/* Quadword contents are opaque and require 16-byte alignment. */

struct Status {
    int unknown;
    unsigned char mode;
};

extern void *memset(void *, int, unsigned);
extern int dma_server_queue_packet(int, QuadView *);
extern void dma_list_add_ref(void *, void *);
extern QuadView *gs_display_get_rgb_frame_reg(void);
extern Quad_257710 *gs_display_get_full_frame_reg(void);
extern Quad_257710 *gs_display_get_frame_reg_alpha(void);
extern Packet *gs_display_get_output_frame_reg(void);
extern void screen_tile_build_grid(Settings *s, QuadView *tex, QuadView **output);
extern void screen_tile_build_grain_grid(Settings *s, QuadView *tex, QuadView *blend, QuadView *color, QuadView **output);
extern void screen_tile_build_repeat_grid(Settings_257710 *s, const Quad_257710 *texture, Quad_257710 **output, int level, int mode);
extern void screen_tile_add_palette_upload(Buf *b);
extern Setting *noise_layer_get_target_texture(void);
extern Setting *noise_layer_get_target_texture(void);
extern void noise_layer_get_texture(QuadView *);
extern void noise_layer_select(int);
extern void noise_layer_restore(void);
extern unsigned int screen_tile_palette[];
extern unsigned int screen_tile_alt_palette[];
extern int screen_tile_state_alt;
extern unsigned char screen_tile_second_pass_mode;
extern signed char screen_tile_second_pass_repeat_level;
extern unsigned char screen_tile_second_pass_noise_layer;
extern unsigned char screen_tile_grain_is_on;
extern unsigned char screen_tile_alt_palette_is_requested;
extern volatile unsigned char screen_tile_blend_strength;
extern int screen_tile_color_green;
extern int screen_tile_color_blue;
extern unsigned screen_tile_color_alpha;

#pragma divbyzerocheck on
Packet *screen_tile_build_loading_grid(Packet *state,Packet *out,int n)
{
    extern State screen_tile_loading_state;
    int k=0, i,j;
    State *settings=&screen_tile_loading_state;
    out[k].w[0]=0x10000009;
    out[k].w[1]=0;
    out[k].w[2]=0;
    out[k].w[3]=0x50000009;
    out[k+1].w[3]=0;
    out[k+1].w[2]=14;
    out[k+1].w[1]=0x10000000;
    out[k+1].w[0]=0x8008;
    out[k+2].d[1]=63;
    out[k+2].d[0]=0;
    out[k+3]=screen_tile_loading_state.third;
    out[k+4].d[1]=78;
    out[k+4].d[0]=0x13a0001c0ULL;
    out[k+5].q=state->q;
    out[k+6].d[0]=96;
    out[k+6].d[1]=20;
    out[k+7].d[1]=8;
    out[k+7].d[0]=0;
    out[k+8]=screen_tile_loading_state.second;
    out[k+9].q=gs_display_get_output_frame_reg()->q;
    k+=10;
    for(i=0;i<n;i++){
        for(j=0;j<n;j++){
            out[k].w[0]=0x10000007;
            out[k].w[1]=0;
            out[k].w[2]=0;
            out[k].w[3]=0x50000007;
            k++;
            out[k].d[0]=0x60ab400000008001ULL;
            out[k++].d[1]=0x513513;
            out[k].d[0]=0;
            out[k++].d[1]=0;
            out[k++]=settings->color;
            out[k].d[0]=(u64)(i*(512/n)*16+0x7000) | ((u64)(j*(512/n)*16+0x7000)<<32);
            out[k++].d[1]=16;
            out[k].d[0]=0x80000000800ULL;
            out[k++].d[1]=0;
            out[k++]=settings->color;
            out[k].d[0]=(u64)(((512/n)+i*(512/n))*16+0x6fff) | ((u64)(((512/n)+j*(512/n))*16+0x6fff)<<32);
            out[k++].d[1]=16;
        }
    }
    out[k].w[0]=0x70000000;
    out[k].w[1]=0;
    out[k].d[1]=0;
    return &out[k+1];
}
#pragma divbyzerocheck reset

void screen_tile_build_grid(Settings *s, QuadView *tex, QuadView **output)
{
    union { QuadView *ptr; QuadView tag; } cursor;
    QuadView *q;
    int n = 0, i, j;
    cursor.ptr = *output;
    q = cursor.ptr;
    q[n].word[0] = 0x10000009;
    q[n].word[1] = 0;
    q[n].word[2] = 0;
    q[n].word[3] = 0x50000009;
    q[n+1].word[3] = 0;
    q[n+1].word[2] = 14;
    q[n+1].word[1] = 0x10000000;
    q[n+1].word[0] = 0x8008;
    q[n+2].halves[1] = 63;
    q[n+2].halves[0] = 0;
    q[n+3].all = s->state.all;
    q[n+4].halves[1] = 0x4e;
    q[n+4].halves[0] = 0x13a0001c0ULL;
    q[n+5].all = tex->all;
    q[n+6].halves[0] = 0x60;
    q[n+6].halves[1] = 0x14;
    q[n+7].halves[1] = 8;
    q[n+7].halves[0] = 0;
    q[n+8].all = s->blend.all;
    q[n+9].all = gs_display_get_rgb_frame_reg()->all;
    n += 10;
    if (s->blend.bytes[4] != 128)
    for (i = 0; i < 4; ++i) {
        for (j = 0; j < 4; ++j) {
            int x, y;
            q[n].word[0] = 0x10000007;
            q[n].word[1] = 0;
            q[n].word[2] = 0;
            q[n].word[3] = 0x50000007;
            ++n;
            q[n].halves[0] = 0x60ab400000008001ULL;
            q[n].halves[1] = 0x513513;
            ++n;
            q[n].halves[0] = 0;
            q[n].halves[1] = 0;
            ++n;
            q[n] = s->color;
            ++n;
            x = i * 128;
            y = j * 128;
            q[n].halves[0] = (u64)(x * 16 + 0x7000) | (u64)(y * 16 + 0x7000) << 32;
            q[n].halves[1] = 16;
            ++n;
            q[n].halves[0] = 0x80000000800ULL;
            q[n].halves[1] = 0;
            ++n;
            q[n] = s->color;
            ++n;
            q[n].halves[0] = (u64)((x + 128) * 16 + 0x6fff) | (u64)((y + 128) * 16 + 0x6fff) << 32;
            q[n].halves[1] = 16;
            ++n;
        }
    }
    cursor.ptr = q + n;
    dma_list_add_ref(&cursor.ptr, gs_display_get_state_packet());
    cursor.ptr->word[0] = 0x70000000;
    cursor.ptr->word[1] = 0;
    cursor.ptr->halves[1] = 0;
    ++cursor.ptr;
    *output = cursor.ptr;
}

void screen_tile_build_grain_grid(Settings *s, QuadView *tex, QuadView *blend, QuadView *color, QuadView **output)
{
    union { QuadView *ptr; QuadView tag; } cursor;
    QuadView *q;
    int n = 0, i, j;
    cursor.ptr = *output;
    q = cursor.ptr;
    q[n].word[0] = 0x10000009;
    q[n].word[1] = 0;
    q[n].word[2] = 0;
    q[n].word[3] = 0x50000009;
    q[n+1].word[3] = 0;
    q[n+1].word[2] = 14;
    q[n+1].word[1] = 0x10000000;
    q[n+1].word[0] = 0x8008;
    q[n+2].halves[1] = 63;
    q[n+2].halves[0] = 0;
    q[n+3].all = s->state.all;
    q[n+4].halves[1] = 0x4e;
    q[n+4].halves[0] = 0x13a0001c0ULL;
    q[n+5].all = tex->all;
    q[n+6].halves[0] = 0x60;
    q[n+6].halves[1] = 0x14;
    q[n+7].halves[1] = 8;
    q[n+7].halves[0] = 0;
    q[n+8].all = blend->all;
    q[n+9].all = gs_display_get_rgb_frame_reg()->all;
    n += 10;
    for (i = 0; i < 4; ++i) {
        for (j = 0; j < 4; ++j) {
            int x, y;
            q[n].word[0] = 0x10000007;
            q[n].word[1] = 0;
            q[n].word[2] = 0;
            q[n].word[3] = 0x50000007;
            ++n;
            q[n].halves[0] = 0x60ab400000008001ULL;
            q[n].halves[1] = 0x513513;
            ++n;
            q[n].halves[0] = 0;
            q[n].halves[1] = 0;
            ++n;
            q[n] = *color;
            ++n;
            x = i * 128;
            y = j * 128;
            q[n].halves[0] = (u64)(x * 16 + 0x7000) | (u64)(y * 16 + 0x7000) << 32;
            q[n].halves[1] = 16;
            ++n;
            q[n].halves[0] = 0x80000000800ULL;
            q[n].halves[1] = 0;
            ++n;
            q[n] = *color;
            ++n;
            q[n].halves[0] = (u64)((x + 128) * 16 + 0x6fff) | (u64)((y + 128) * 16 + 0x6fff) << 32;
            q[n].halves[1] = 16;
            ++n;
        }
    }
    cursor.ptr = q + n;
    dma_list_add_ref(&cursor.ptr, gs_display_get_state_packet());
    cursor.ptr->word[0] = 0x70000000;
    cursor.ptr->word[1] = 0;
    cursor.ptr->halves[1] = 0;
    ++cursor.ptr;
    *output = cursor.ptr;
}

/* step is the tile size in pixels. The int casts keep the tile products signed. */
void screen_tile_build_repeat_grid(Settings_257710 *s, const Quad_257710 *texture, Quad_257710 **output, int level, int mode)
{
    extern Quad_257710 *gs_display_get_rgb_frame_reg(void);
    union { Quad_257710 *ptr; Quad_257710 tag; } cursor;
    Quad_257710 *q;
    int n = 0, i, j, w, h, count;
    unsigned step;
    Quad_257710 tag;
    cursor.ptr = *output;
    q = cursor.ptr;
    q[n].word[0] = 0x10000009;
    q[n].word[1] = 0;
    q[n].word[2] = 0;
    q[n].word[3] = 0x50000009;
    q[n+1].word[3] = 0;
    q[n+1].word[2] = 14;
    q[n+1].word[1] = 0x10000000;
    q[n+1].word[0] = 0x8008;
    q[n+2].half[1] = 63;
    q[n+2].half[0] = 0;
    q[n+3].half[1] = 0x47;
    q[n+3].half[0] = 0x3001c;
    q[n+4].half[1] = 0x4e;
    q[n+4].half[0] = 0x13a0001c0ULL;
    q[n+5].all = texture->all;
    q[n+6].half[0] = 0x60;
    q[n+6].half[1] = 0x14;
    q[n+7].half[1] = 8;
    q[n+7].half[0] = 0;
    q[n+8].all = s->blend.all;
    if (!mode) {
        q[n+9].all = gs_display_get_frame_reg_alpha()->all;
        n += 10;
    } else if (mode < 0) {
        q[n+9].all = gs_display_get_full_frame_reg()->all;
        n += 10;
    } else {
        q[n+9].half[1] = 15;
        n += 10;
    }
    if (level < 0) {
        count = 1;
        w = (1 << texture->tex0.tw) >> sh3_iabs(level);
        level = sh3_iabs(level);
        h = (1 << texture->tex0.th) >> level;
        step = 512;
    } else {
        count = 1 << level;
        w = 1 << texture->tex0.tw;
        h = 1 << texture->tex0.th;
        step = 512 >> level;
    }
    if (!mode) tag.half[0] = 0x508b400000008001ULL;
    else tag.half[0] = 0x50ab400000008001ULL;
    tag.half[1] = 0x53531;
    for (i = 0; i < count; ++i) {
        for (j = 0; j < count; ++j) {
            q[n].word[0] = 0x10000006;
            q[n].word[1] = 0;
            q[n].word[2] = 0;
            q[n].word[3] = 0x50000006;
            ++n;
            q[n++] = tag;
            q[n++] = s->color;
            q[n].half[0] = 0;
            q[n].half[1] = 0;
            ++n;
            q[n].half[0] = (u64)(i * (int)step * 16 + 0x7000) | (u64)(j * (int)step * 16 + 0x7000) << 32;
            q[n].half[1] = 16;
            ++n;
            q[n].half[0] = (u64)(w * 16) | (u64)(h * 16) << 32;
            q[n].half[1] = 0;
            ++n;
            q[n].half[0] = (u64)((i+1) * (int)step * 16 + 0x7000) | (u64)((j+1) * (int)step * 16 + 0x7000) << 32;
            q[n].half[1] = 16;
            ++n;
        }
    }
    q[n].word[0] = 0x10000002;
    q[n].word[1] = 0;
    q[n].word[2] = 0;
    q[n].word[3] = 0x50000002;
    ++n;
    q[n].word[3] = 0;
    q[n].word[2] = 14;
    q[n].word[1] = 0x10000000;
    q[n].word[0] = 0x8001;
    ++n;
    q[n] = *gs_display_get_rgb_frame_reg();
    ++n;
    cursor.ptr = q + n;
    dma_list_add_ref(&cursor.ptr, gs_display_get_state_packet());
    cursor.ptr->word[0] = 0x70000000;
    cursor.ptr->word[1] = 0;
    cursor.ptr->half[1] = 0;
    ++cursor.ptr;
    *output = cursor.ptr;
}

void screen_tile_init(void)
{
    extern Settings_257b60 screen_tile_state;
    extern Settings_257b60 screen_tile_loading_state;
    unsigned char mode = screen_tile_state.mode;
    memset(&screen_tile_state, 0, sizeof(Settings_257b60));
    screen_tile_state.mode = mode;
    screen_tile_state.r = screen_tile_state.g = screen_tile_state.b = 128;
    screen_tile_state.a = 220;
    screen_tile_state.alphaReg = 0x42;
    screen_tile_state.testReg = 0x47;
    screen_tile_state.test = 0x3001c;
    screen_tile_state.scale[0] = screen_tile_state.scale[1] =
        screen_tile_state.scale[2] = screen_tile_state.scale[3] = 1.0f;
    screen_tile_state.alpha = ((unsigned long long)screen_tile_state.a << 32) | 0x21;
    screen_tile_loading_state = screen_tile_state;
    screen_tile_loading_state.alphaReg = 0x42;
    screen_tile_loading_state.alpha = 0x8000000064ULL;
}

/* Review inferred 64-bit widths, shift signedness and argument types. */

void screen_tile_reset_blend_color(void)
{
    extern long long screen_tile_blend_register_number;
    extern int screen_tile_color;
    extern long long screen_tile_blend_register;
    unsigned long long uVar1;

    screen_tile_blend_register_number = 0x42;
    screen_tile_color_blue = 0x80;
    screen_tile_color_green = 0x80;
    screen_tile_color = 0x80;
    uVar1 = (unsigned long long)screen_tile_color_alpha;
    screen_tile_color_alpha = 0xdc;
    screen_tile_blend_register = uVar1 << 0x20 | 0x21;
}

void screen_tile_reset_blend(void)
{
    extern volatile unsigned long long screen_tile_blend_register_number;
    extern unsigned long long screen_tile_blend_register;
    int x = screen_tile_blend_strength;
    screen_tile_blend_register_number = 66;
    screen_tile_blend_register = ((unsigned long long)(long long)x << 32) | 33;
}

void screen_tile_add_palette_upload(Buf *b) {
    unsigned int *p = b->cur;
    p[0] = 0x10000006;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x50000006;
    p[7] = 0;
    p[6] = 0xe;
    p[5] = 0x10000000;
    p[4] = 0x8004;
    *(unsigned long long *)(p + 10) = 0x50ULL;
    *(unsigned long long *)(p + 8) = 0x000137c400010000ULL;
    *(unsigned long long *)(p + 14) = 0x51ULL;
    *(unsigned long long *)(p + 12) = 0ULL;
    *(unsigned long long *)(p + 18) = 0x52ULL;
    p[16] = 8;
    p[17] = 2;
    *(unsigned long long *)(p + 22) = 0x53ULL;
    *(unsigned long long *)(p + 20) = 0ULL;
    p[27] = 0;
    p[26] = 0;
    p[25] = 0x08000000;
    p[24] = 0x8004;
    if (screen_tile_alt_palette_is_requested == 0) {
        p[28] = 0x30000004;
        p[29] = (unsigned int)screen_tile_palette & 0x7FFFFFFFu;
        p[30] = 0;
        p[31] = 0;
        p[31] = 0x50000004;
        p += 32;
    } else {
        p[28] = 0x30000004;
        p[29] = (unsigned int)screen_tile_alt_palette & 0x7FFFFFFFu;
        p[30] = 0;
        p[31] = 0;
        p[31] = 0x50000004;
        screen_tile_alt_palette_is_requested = 0;
        p += 32;
    }
    b->cur = p;
}

/* SH3_RODATA 0x003c5a00 */
QuadView *screen_tile_draw(QuadView *start)
{
    extern Settings screen_tile_state;
    union { QuadView *cursor; QuadView tag; } work;
    work.cursor = start;
    if (!screen_tile_state.grain_is_on && !screen_tile_state.alt_palette_is_requested) screen_tile_disable_grain();
    noise_layer_select(screen_tile_state.noise_layer);
    switch (screen_tile_state.draw_mode) {
    default:
    case 0:
        screen_tile_add_palette_upload((Buf *)&work.cursor);
        work.cursor->words[0] = 0x70000000;
        work.cursor->words[1] = 0;
        work.cursor->halves[1] = 0;
        ++work.cursor;
        dma_server_queue_packet(1, start);
        break;
    case 1:
        screen_tile_add_palette_upload((Buf *)&work.cursor);
        screen_tile_build_grid(&screen_tile_state, (QuadView *)(noise_grain_get_texture()), &work.cursor);
        dma_server_queue_packet(1, start);
        break;
    case 2: {
        QuadView params;
        screen_tile_add_palette_upload((Buf *)&work.cursor);
        noise_layer_get_texture(&params);
        screen_tile_build_repeat_grid((Settings_257710 *)&screen_tile_state, (const Quad_257710 *)&params, (Quad_257710 **)&work.cursor, screen_tile_state.repeat_level, 1);
        dma_server_queue_packet(1, start);
        break;
    }
    case 3:
        screen_tile_add_palette_upload((Buf *)&work.cursor);
        screen_tile_build_grid(&screen_tile_state, (QuadView *)(noise_layer_get_target_texture()), &work.cursor);
        dma_server_queue_packet(1, start);
        break;
    case 5: {
        QuadView params;
        screen_tile_add_palette_upload((Buf *)&work.cursor);
        screen_tile_build_grain_grid(&screen_tile_state, (QuadView *)(noise_grain_get_texture()), (QuadView *)(noise_grain_get_blend()), (QuadView *)(noise_grain_get_color()), &work.cursor);
        --work.cursor;
        noise_layer_get_texture(&params);
        screen_tile_build_repeat_grid((Settings_257710 *)&screen_tile_state, (const Quad_257710 *)&params, (Quad_257710 **)&work.cursor, screen_tile_state.repeat_level, 1);
        dma_server_queue_packet(1, start);
        break;
    }
    case 4: {
        QuadView params;
        noise_layer_get_texture(&params);
        screen_tile_build_repeat_grid((Settings_257710 *)&screen_tile_state, (const Quad_257710 *)&params, (Quad_257710 **)&work.cursor, screen_tile_state.repeat_level, 1);
        --work.cursor;
        screen_tile_add_palette_upload((Buf *)&work.cursor);
        screen_tile_build_grain_grid(&screen_tile_state, (QuadView *)(noise_grain_get_texture()), (QuadView *)(noise_grain_get_blend()), (QuadView *)(noise_grain_get_color()), &work.cursor);
        dma_server_queue_packet(1, start);
        break;
    }
    }
    noise_layer_restore();
    return work.cursor;
}

int screen_tile_draw_second_pass(int arg0) {
    Cursor cursor;
    Setting setting;
    cursor.value = arg0;
    noise_layer_select(screen_tile_second_pass_noise_layer);
    switch (screen_tile_second_pass_mode) {
    case 0:
        break;
    case 1:
        setting = *noise_layer_get_target_texture();
        screen_tile_build_repeat_grid((Settings_257710 *)&screen_tile_state_alt, (const Quad_257710 *)&setting, (Quad_257710 **)&cursor.value, screen_tile_second_pass_repeat_level, 1);
        dma_server_queue_packet(1, (QuadView *)arg0);
        break;
    case 2:
        noise_layer_get_texture((QuadView *)&setting);
        screen_tile_build_repeat_grid((Settings_257710 *)&screen_tile_state_alt, (const Quad_257710 *)&setting, (Quad_257710 **)&cursor.value, screen_tile_second_pass_repeat_level, -1);
        dma_server_queue_packet(1, (QuadView *)arg0);
        break;
    case 3:
        noise_layer_get_texture((QuadView *)&setting);
        screen_tile_build_repeat_grid((Settings_257710 *)&screen_tile_state_alt, (const Quad_257710 *)&setting, (Quad_257710 **)&cursor.value, screen_tile_second_pass_repeat_level, screen_tile_second_pass_mode - 2);
        dma_server_queue_packet(1, (QuadView *)arg0);
        break;
    }
    noise_layer_restore();
    return cursor.value;
}

/* Signature and global addresses provisional. */  void screen_tile_set_draw_mode(short x) { *(short *)0x1f318f0 = x; }

void screen_tile_enable_grain(void) {
    extern unsigned short screen_tile_state; switch(screen_tile_state) { case 0: screen_tile_state=1; break; case 2: screen_tile_state=4; break; } }

void screen_tile_disable_grain(void)
{
    extern unsigned short screen_tile_state;
    unsigned short value0;

    value0 = screen_tile_state;
    switch (value0) {
    case 1:
        screen_tile_state = 0;
        break;
    case 4:
    case 5:
        screen_tile_state = 2;
        break;
    }
}

void screen_tile_disable_noise(void)
{
    extern unsigned short screen_tile_state;
    unsigned short value0;

    value0 = screen_tile_state;
    switch (value0) {
    case 2:
    case 3:
        screen_tile_state = 0;
        break;
    case 4:
    case 5:
        screen_tile_state = 1;
        break;
    }
}

/* Signature and global addresses provisional. */  void screen_tile_set_repeat_level(char x) { *(char *)0x1f318f3 = x; }

/* Signature and global addresses provisional. */  void screen_tile_set_noise_layer(char x) { *(char *)0x1f318f2 = x; }

void screen_tile_get_blend(Vector *dst) {
    extern Vector screen_tile_blend_register; *dst=screen_tile_blend_register; }

void screen_tile_set_blend(const Vector *src) {
    extern Vector screen_tile_blend_register; screen_tile_blend_register=*src; }

void screen_tile_get_color(Vector *dst) {
    extern Vector screen_tile_color; *dst=screen_tile_color; }

void screen_tile_set_color(const Vector *src) {
    extern Vector screen_tile_color; screen_tile_color=*src; }

/* Signature and global addresses provisional. */  void screen_tile_set_loading_strength(char x) { *(char *)0x1f318b4 = x; }

/* Signature and global addresses provisional. */  void screen_tile_request_alt_palette(char x) { *(char *)0x1f318f8 = x; }

int screen_tile_get_strength(void)
{
    extern unsigned short screen_tile_state;
    extern unsigned char screen_tile_blend_register[];
    Status *state;

    switch (screen_tile_state) {
    case 1:
    default:
        state = (Status *)screen_tile_blend_register;
        return state->mode;
    case 5:
    case 4:
        state = noise_grain_get_blend();
        return state->mode;
    }
}

void screen_tile_apply_strength(int value)
{
    extern unsigned short screen_tile_state;
    extern unsigned char screen_tile_blend_register[];
    Status *state;

    if (value & 0x200) {
        state = noise_grain_get_blend();
        state->mode = value - 0x200;
        return;
    }
    switch (screen_tile_state) {
    case 1:
    default:
        state = (Status *)screen_tile_blend_register;
        state->mode = value;
        break;
    case 5:
    case 4:
        state = noise_grain_get_blend();
        state->mode = value;
        break;
    }
}

int screen_tile_get_room_strength(void)
{
    unsigned id = room_draw_get_room();
    int value;
    if (id < 20) value = 128;
    else if (id < 46) value = 170;
    else if (id < 71) {
        if (id >= 62 && id < 71) value = 90;
        else value = 150;
    }
    else if (id < 99) value = id == 99 ? 170 : 160;
    else if (id < 106) value = 170;
    else if (id < 126) value = 160;
    else if (id < 148) value = 190;
    else if (id < 149) value = 170;
    else if (id < 155) value = 170;
    else if (id < 156) value = 702;
    else if (id < 157) value = 180;
    else if (id < 158) value = 160;
    else if (id < 159) value = 180;
    else if (id < 186) value = 160;
    else if (id < 190) value = 200;
    else if (id < 209) value = id == 208 ? 200 : 180;
    else if (id < 238) {
        switch (id) {
        case 220: case 222: case 223: case 218: case 221: case 219:
            value = 190;
            break;
        case 230: case 231:
            value = 180;
            break;
        default:
            value = 220;
            break;
        }
    } else if (id < 241) value = 128;
    else if (id < 266) {
        switch (id) {
        case 256: case 264:
            value = 180;
            break;
        case 241: case 243: case 246: case 247: case 248:
        case 245: case 249: case 253: case 242: case 262:
            value = 190;
            break;
        default:
            value = 220;
            break;
        }
    } else value = 220;
    return value;
}

void screen_tile_set_strength(unsigned int selector)
{

    if (selector == 0) {
        screen_tile_apply_strength(screen_tile_get_room_strength());
    } else if ((selector & 0x200u) == 0) {
        screen_tile_apply_strength(selector);
    } else {
        Status *status = noise_grain_get_blend();
        status->mode = selector - 0x200;
    }
}

int screen_tile_get_current_strength(void) { return screen_tile_get_strength(); }

void screen_tile_set_grain_option(int x) { screen_tile_grain_is_on=x; if (x) noise_grain_start(); else noise_grain_stop(); }

int screen_tile_has_grain(void) {
    extern unsigned short screen_tile_state; switch(screen_tile_state) { case 1: case 5: case 4: return 1; default: return 0; } }

int screen_tile_adjust_filter_level(int a0) {
    if (screen_tile_has_grain() != 0) {
        int x = screen_tile_get_strength() - 0xDC;
        int v = (x * -20) / 60 + 40;
        if (v < 0) {
            v = 0;
        } else if (v > 60) {
            v = 60;
        }
        return v;
    }
    return a0;
}
