/* inventory/item_menu_frame_draw: 0x002ec9d0 to 0x002ee460. The grouping is likely. */

#include "basic.h"
#include "ps2-helpers/ee-fpr-v1.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-product-v1.h"
#include "game/inventory/item_menu_frame_draw.h"
#include "game/effect/screen_filter.h"
#include "game/graphics/draw_packet_list.h"
#include "game/main/global_flags.h"

/* GS packet for corner markers. Color and ordering roles provisional. */

#define XYZ(x,y) ((u64)(x) | ((u64)(y) << 16) | 0xfffd00000000ULL)
#define EMIT(value) ((draw_packet_write_cursor += 1)[-1] = (value))
typedef unsigned long long Word;
typedef union { Word word; unsigned int half[2]; float value[2]; } Reg;
typedef struct {
    int left, top, right, bottom;
    int color;
    int inverseAlpha;
    float increment;
} RectEffect;
typedef union {
    Word *word;
    __int128 *quad;
} PacketCursor;

extern void gs_packet_open(Word, Word, unsigned int, unsigned char);
extern void gs_packet_next_tag(u64, u64);
extern void deferred_callback_add(void (*)(void *),void *,int);
extern void item_menu_draw_cursor_corners(int *r);
extern void item_menu_draw_cursor_border(int *r);
extern void item_menu_draw_health_glow(const RectEffect *effect);
extern void item_menu_draw_volume_bars(int *r);
extern volatile float item_menu_health_glow_phase;

int item_menu_scale_y(int arg0) {
    if (global_flag_is_set(0x10)) {
        arg0 = ((arg0 - 0x8000) * 8) / 7 + 0x8000;
    }
    return arg0;
}

void item_menu_draw_cursor_corners(int *r)
{
    extern u64 *draw_packet_write_cursor;
    u64 vertices[6];
    int i;
    int x0 = r[0], y0 = r[1], x1 = r[2], y1 = r[3];
    int cx = (x0 + x1) / 2, cy = (y0 + y1) / 2;
    u64 color = r[4];
    int order = r[5];
    cy = item_menu_scale_y(cy);
    y0 = item_menu_scale_y(y0);
    y1 = item_menu_scale_y(y1);
    vertices[0] = XYZ(x0, cy);
    vertices[1] = XYZ(x0, y0);
    vertices[2] = XYZ(cx, y0);
    vertices[3] = XYZ(x1, cy);
    vertices[4] = XYZ(x1, y1);
    vertices[5] = XYZ(cx, y1);
    gs_packet_open(0x1000000000008000ULL, 14, ((256 - order) & 65535) - 65536, 0);
    EMIT(0x30000);
    EMIT(0x47);
    gs_packet_next_tag(0x5400000000008000ULL, 0x55510);
    for (i = 0; i < 6; i += 3) {
        EMIT(0x10a);
        EMIT(color);
        EMIT(vertices[i]);
        EMIT(vertices[i + 1]);
        EMIT(vertices[i + 2]);
    }
    gs_packet_close();
}

void item_menu_draw_cursor_border(int *r)
{
    extern u64 *draw_packet_write_cursor;
    u64 vertices[10];
    int i;
    int x0 = r[0], y0 = r[1], x1 = r[2], y1 = r[3];
    int x2 = r[4], y2 = r[5], x3 = r[6], y3 = r[7];
    u64 inner = r[8], outer = r[9];
    int order = r[10];
    y0 = item_menu_scale_y(y0);
    y1 = item_menu_scale_y(y1);
    y2 = item_menu_scale_y(y2);
    y3 = item_menu_scale_y(y3);
    vertices[0] = XYZ(x0, y0);
    vertices[1] = XYZ(x2, y2);
    vertices[2] = XYZ(x1, y0);
    vertices[3] = XYZ(x3, y2);
    vertices[4] = XYZ(x1, y1);
    vertices[5] = XYZ(x3, y3);
    vertices[6] = XYZ(x0, y1);
    vertices[7] = XYZ(x2, y3);
    vertices[8] = vertices[0];
    vertices[9] = vertices[1];
    gs_packet_open(0x1000000000008000ULL, 14, ((256 - order) & 65535) - 65536, 0);
    EMIT(0x30000);
    EMIT(0x47);
    EMIT(0x44);
    EMIT(0x42);
    EMIT(0x14c);
    EMIT(0);
    gs_packet_next_tag(0x4400000000008000ULL, 0x5151);
    for (i = 0; i < 10; i += 2) {
        EMIT(inner);
        EMIT(vertices[i]);
        EMIT(outer);
        EMIT(vertices[i + 1]);
    }
    gs_packet_next_tag(0x7400000000008000ULL, 0x5555510);
    EMIT(0x102);
    EMIT(inner);
    for (i = 0; i < 10; i += 2) EMIT(vertices[i]);
    gs_packet_close();
}

static inline void set_xyz(volatile Reg *out, int x, int y)
{
    out->word = (Word)(long long)x | ((Word)(long long)y << 16) | (0xfffdULL << 32);
}
static inline void set_uv(Reg *out, int u, int v)
{
    out->word = (Word)(u | (v << 16));
}
static inline Word shade(int alpha, Word rgb)
{
    return ((Word)(long long)alpha << 24) | rgb;
}
void item_menu_draw_health_glow(const RectEffect *effect)
{
    extern volatile PacketCursor draw_packet_write_cursor;
    long long inverseAlpha;
    Reg points[6], uv[6], inner[4];
    Reg *topLeft;
    unsigned int raw;
    int cx, cy;
    Word color, rgb;
    int y0, y1, x0, x1, i;
    Word shaded;
    float increment, factor;
    const __int128 *tag;

    x0 = effect->left;
    y0 = effect->top;
    x1 = effect->right;
    y1 = effect->bottom;
    raw = effect->color;
    inverseAlpha = effect->inverseAlpha;
    increment = effect->increment;
    y0 = item_menu_scale_y(y0);
    y1 = item_menu_scale_y(y1);
    cx = (x0 + x1) / 2;
    cy = (y0 + y1) / 2;
    rgb = raw & 0x00ffffffU;
    color = rgb | 0x28000000;
    item_menu_health_glow_phase += increment;
    while (item_menu_health_glow_phase > 1.0f)
        item_menu_health_glow_phase -= 1.0f;

    set_xyz(&points[0], cx, cy);
    set_xyz(&points[1], x0, y0);
    topLeft = &points[1];
    set_xyz(&points[2], x1, y0);
    set_xyz(&points[3], x1, y1);
    set_xyz(&points[4], x0, y1);
    points[5] = *topLeft;

    set_uv(&uv[0], 0x200, 0x1e0);
    set_uv(&uv[1], 0, 0x40);
    set_uv(&uv[2], 0x400, 0x40);
    set_uv(&uv[3], 0x400, 0x3c0);
    set_uv(&uv[4], 0, 0x3c0);
    {
        int blend = (int)(0xffff0000ULL + ((256 - inverseAlpha) & 0xffff));
        uv[5] = uv[1];
        gs_packet_open(0x1000000000008000ULL, 14, blend, 15);
    }
    *draw_packet_write_cursor.word++ = 0x30000;
    *draw_packet_write_cursor.word++ = 0x47;
    *draw_packet_write_cursor.word++ = 0x115;
    *draw_packet_write_cursor.word++ = 0;
    *draw_packet_write_cursor.word++ = 0;
    *draw_packet_write_cursor.word++ = 0x3f;

    tag = screen_filter_get_snapshot_texture();
    *draw_packet_write_cursor.quad++ = *tag;
    *draw_packet_write_cursor.word++ = 0x80808080;
    *draw_packet_write_cursor.word++ = 1;
    *draw_packet_write_cursor.word++ = uv[0].word;
    *draw_packet_write_cursor.word++ = 3;
    *draw_packet_write_cursor.word++ = points[0].word;
    *draw_packet_write_cursor.word++ = 5;
    *draw_packet_write_cursor.word++ = uv[1].word;
    *draw_packet_write_cursor.word++ = 3;
    *draw_packet_write_cursor.word++ = topLeft->word;
    *draw_packet_write_cursor.word++ = 5;
    *draw_packet_write_cursor.word++ = uv[2].word;
    *draw_packet_write_cursor.word++ = 3;
    *draw_packet_write_cursor.word++ = points[2].word;
    *draw_packet_write_cursor.word++ = 5;
    *draw_packet_write_cursor.word++ = uv[3].word;
    *draw_packet_write_cursor.word++ = 3;
    *draw_packet_write_cursor.word++ = points[3].word;
    *draw_packet_write_cursor.word++ = 5;
    *draw_packet_write_cursor.word++ = uv[4].word;
    *draw_packet_write_cursor.word++ = 3;
    *draw_packet_write_cursor.word++ = points[4].word;
    *draw_packet_write_cursor.word++ = 5;
    *draw_packet_write_cursor.word++ = uv[5].word;
    *draw_packet_write_cursor.word++ = 3;
    *draw_packet_write_cursor.word++ = points[5].word;
    *draw_packet_write_cursor.word++ = 5;
    *draw_packet_write_cursor.word++ = 0x14d;
    *draw_packet_write_cursor.word++ = 0;
    *draw_packet_write_cursor.word++ = 0x48;
    *draw_packet_write_cursor.word++ = 0x42;

    i = 0;
    do {
        if (i == 0)
            shaded = rgb;
        else
            shaded = color;
        *draw_packet_write_cursor.word++ = shaded;
        *draw_packet_write_cursor.word++ = 1;
        *draw_packet_write_cursor.word++ = points[i].word;
        *draw_packet_write_cursor.word++ = 5;
    } while (++i < 6);

    /* Inner rectangle: grows from the centre to the full size while it fades. */
    factor = 1.2f * item_menu_health_glow_phase;
    if (factor < 1.0f) {
        int left, top, right, bottom, alpha;
        int offset;
        float remaining;

        /* sh3_fpr_convert(sh3_fpr_bits(n)) is the signed int-to-float conversion. */
        offset = x0 - cx;
        offset = sh3_fpu_trunc_minus_sign(sh3_product(factor, sh3_fpr_convert(sh3_fpr_bits(offset))));
        left = cx + offset;
        offset = y0 - cy;
        offset = sh3_fpu_trunc_minus_sign(sh3_product(factor, sh3_fpr_convert(sh3_fpr_bits(offset))));
        top = cy + offset;
        offset = x1 - cx;
        offset = sh3_fpu_trunc_minus_sign(sh3_product(factor, sh3_fpr_convert(sh3_fpr_bits(offset))));
        right = cx + offset;
        offset = y1 - cy;
        offset = sh3_fpu_trunc_minus_sign(sh3_product(factor, sh3_fpr_convert(sh3_fpr_bits(offset))));
        bottom = cy + offset;

        /* The size factor is finished with; factor now holds the peak alpha
         * (0x28 in the outline colour). Sharing the variable fixes its register. */
        remaining = 1.0f - factor;
        factor = 40.0f;
        alpha = sh3_fpu_trunc_minus_sign(sh3_product(factor, remaining));

        /* The colour is built after the first corner only for instruction order. */
        set_xyz(&inner[0], left, top);
        shaded = shade(alpha, rgb);
        set_xyz(&inner[1], right, top);
        set_xyz(&inner[2], left, bottom);
        set_xyz(&inner[3], right, bottom);

        *draw_packet_write_cursor.word++ = 0x44;
        *draw_packet_write_cursor.word++ = 0;
        *draw_packet_write_cursor.word++ = 0x48;
        *draw_packet_write_cursor.word++ = 0x42;
        *draw_packet_write_cursor.word++ = shaded;
        *draw_packet_write_cursor.word++ = 1;
        *draw_packet_write_cursor.word++ = inner[0].word;
        *draw_packet_write_cursor.word++ = 5;
        *draw_packet_write_cursor.word++ = inner[1].word;
        *draw_packet_write_cursor.word++ = 5;
        *draw_packet_write_cursor.word++ = inner[2].word;
        *draw_packet_write_cursor.word++ = 5;
        *draw_packet_write_cursor.word++ = inner[3].word;
        *draw_packet_write_cursor.word++ = 5;
    }

    *draw_packet_write_cursor.word++ = 0x142;
    *draw_packet_write_cursor.word++ = 0;
    *draw_packet_write_cursor.word++ = color;
    *draw_packet_write_cursor.word++ = 1;
    *draw_packet_write_cursor.word++ = topLeft->word;
    *draw_packet_write_cursor.word++ = 5;
    *draw_packet_write_cursor.word++ = color;
    *draw_packet_write_cursor.word++ = 1;
    *draw_packet_write_cursor.word++ = points[2].word;
    *draw_packet_write_cursor.word++ = 5;
    *draw_packet_write_cursor.word++ = color;
    *draw_packet_write_cursor.word++ = 1;
    *draw_packet_write_cursor.word++ = points[3].word;
    *draw_packet_write_cursor.word++ = 5;
    *draw_packet_write_cursor.word++ = color;
    *draw_packet_write_cursor.word++ = 1;
    *draw_packet_write_cursor.word++ = points[4].word;
    *draw_packet_write_cursor.word++ = 5;
    *draw_packet_write_cursor.word++ = color;
    *draw_packet_write_cursor.word++ = 1;
    *draw_packet_write_cursor.word++ = points[5].word;
    *draw_packet_write_cursor.word++ = 5;
    gs_packet_close();
}

void item_menu_draw_volume_bars(int *r)
{
    extern u64 *draw_packet_write_cursor;
    int x = r[0], y = r[1], spacing = r[2], step = r[3], width = r[4];
    int first = r[5], end1 = r[6], second = r[7], end2 = r[8], third = r[9];
    int count = r[10], shadow = r[11], order = r[12];
    int i, right3, right2, right1;
    gs_packet_open(0x1000000000008000ULL, 14, ((256 - order) & 65535) - 65536, 0);
    EMIT(0x30000);
    EMIT(0x47);
    EMIT(0x146);
    EMIT(0);
    EMIT(0x48);
    EMIT(0x42);
    EMIT(shadow);
    EMIT(1);
    for (i = 0; i < count; ++i) {
        int left = x + i * spacing;
        int top = y - (i + 2) * step;
        int right = left + width;
        int bottom = y;
        int gap = spacing - width;
        left -= gap / 2;
        right += (gap + 1) / 2;
        top = item_menu_scale_y(top - 32);
        bottom = item_menu_scale_y(bottom + 32);
        EMIT(XYZ(left, top));
        EMIT(5);
        EMIT(XYZ(right, bottom));
        EMIT(5);
    }
    EMIT(0x44);
    EMIT(0x42);
    EMIT(first);
    EMIT(1);
    for (i = 0; i < end1; ++i) {
        int left = x + i * spacing;
        int top = y - (i + 2) * step;
        int bottom = y;
        right1 = left;
        right1 += width;
        top = item_menu_scale_y(top);
        bottom = item_menu_scale_y(bottom);
        EMIT(XYZ(left, top));
        EMIT(5);
        EMIT(XYZ(right1, bottom));
        EMIT(5);
    }
    EMIT(second);
    EMIT(1);
    for (; i < end2; ++i) {
        int left = x + i * spacing;
        int top = y - (i + 2) * step;
        int bottom = y;
        right2 = left;
        right2 += width;
        top = item_menu_scale_y(top);
        bottom = item_menu_scale_y(bottom);
        EMIT(XYZ(left, top));
        EMIT(5);
        EMIT(XYZ(right2, bottom));
        EMIT(5);
    }
    EMIT(third);
    EMIT(1);
    for (; i < count; ++i) {
        int left = x + i * spacing;
        int top = y - (i + 2) * step;
        int bottom = y;
        right3 = left;
        right3 += width;
        top = item_menu_scale_y(top);
        bottom = item_menu_scale_y(bottom);
        EMIT(XYZ(left, top));
        EMIT(5);
        EMIT(XYZ(right3, bottom));
        EMIT(5);
    }
    gs_packet_close();
}

int item_menu_queue_cursor_corners(int *p, int v0, int v1, int v2, int v3, int v4, int v5)
{
    extern void item_menu_draw_cursor_corners(void *);
    int *out=p;
    *out++=v0;
    *out++=v1;
    *out++=v2;
    *out++=v3;
    *out++=v4;
    *out++=v5;
    deferred_callback_add(item_menu_draw_cursor_corners,p,1);
    return (char *)out-(char *)p;
}

int item_menu_queue_cursor_border(int *p, int v0, int v1, int v2, int v3, int v4, int v5, int v6, int v7, int v8, int v9, int v10)
{
    extern void item_menu_draw_cursor_border(void *);
    int *out=p;
    *out++=v0;
    *out++=v1;
    *out++=v2;
    *out++=v3;
    *out++=v4;
    *out++=v5;
    *out++=v6;
    *out++=v7;
    *out++=v8;
    *out++=v9;
    *out++=v10;
    deferred_callback_add(item_menu_draw_cursor_border,p,1);
    return (char *)out-(char *)p;
}

int item_menu_queue_health_glow(int *p, int v0, int v1, int v2, int v3, int v4, int v5, float width,float height)
{
    extern void item_menu_draw_health_glow(void *);
    int *out=p;
    *out++=v0;
    *out++=v1;
    *out++=v2;
    *out++=v3;
    *out++=v4;
    *out++=v5;
    *(float *)out++=width;
    *(float *)out++=height;
    deferred_callback_add(item_menu_draw_health_glow,p,1);
    return (char *)out-(char *)p;
}

int item_menu_queue_volume_bars(int *p, int v0, int v1, int v2, int v3, int v4, int v5, int v6, int v7, int v8, int v9, int v10, int v11, int v12)
{
    extern void item_menu_draw_volume_bars(void *);
    int *out=p;
    *out++=v0;
    *out++=v1;
    *out++=v2;
    *out++=v3;
    *out++=v4;
    *out++=v5;
    *out++=v6;
    *out++=v7;
    *out++=v8;
    *out++=v9;
    *out++=v10;
    *out++=v11;
    *out++=v12;
    deferred_callback_add(item_menu_draw_volume_bars,p,1);
    return (char *)out-(char *)p;
}
