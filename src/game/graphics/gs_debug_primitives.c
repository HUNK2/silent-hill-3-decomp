/* graphics/gs_debug_primitives: 0x001dde00 to 0x001de0e0. The grouping is likely. */

#include "basic.h"
#include "vector.h"
#include "game/graphics/gs_debug_primitives.h"
#include "game/graphics/draw_packet_list.h"

/* GS triangle packet. Integer color channels and fixed-point positions. */

typedef struct { int r, g, b, a; } Color;
typedef struct { int x, y, z, w; } Point;

#define EMIT(value) ((draw_packet_write_cursor += 1)[-1] = (value))
#define XYZ(p) ((u64)(p)->x | ((u64)(p)->y << 16) | ((u64)(p)->z << 32))

extern void gs_packet_open(u64, u64, unsigned int, unsigned char);
extern u64 *draw_packet_write_cursor;

void gs_draw_triangle(const Color *color, const Point *a, const Point *b, const Point *c, int order)
{
    FloatBits q;
    q.f = 1.0f;
    gs_packet_open(0x5400000000008000ULL, 0x55510, (int)((256u - (unsigned)order) & 65535u) - 65536, 0);
    EMIT(3);
    EMIT((u64)color->r | ((u64)color->g << 8) | ((u64)color->b << 16) |
         ((u64)color->a << 24) | ((u64)q.bits << 32));
    EMIT(XYZ(a));
    EMIT(XYZ(b));
    EMIT(XYZ(c));
    gs_packet_close();
}

void gs_debug_draw_line(const Color *color, const Point *a, const Point *b, int order)
{
    FloatBits q;
    q.f = 1.0f;
    gs_packet_open(0x4400000000008000ULL, 0x5510, (int)((256u - (unsigned)order) & 65535u) - 65536, 0);
    EMIT(1);
    EMIT((u64)color->r | ((u64)color->g << 8) | ((u64)color->b << 16) |
         ((u64)color->a << 24) | ((u64)q.bits << 32));
    EMIT(XYZ(a));
    EMIT(XYZ(b));
    gs_packet_close();
}

void gs_draw_rectangle(const Color *color, const Point *a, const Point *b, int order)
{
    FloatBits q;
    q.f = 1.0f;
    gs_packet_open(0x4400000000008000ULL, 0x4410, (int)((256u - (unsigned)order) & 65535u) - 65536, 0);
    if (color->a >= 128) EMIT(6);
    else EMIT(0x46);
    EMIT((u64)color->r | ((u64)color->g << 8) | ((u64)color->b << 16) |
         ((u64)color->a << 24) | ((u64)q.bits << 32));
    EMIT(XYZ(a));
    EMIT(XYZ(b));
    gs_packet_close();
}
