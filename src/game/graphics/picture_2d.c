/* graphics/picture_2d: 0x0016f420 to 0x00170470. The grouping is well supported. */

#include "basic.h"
#include "game/graphics/picture_2d.h"
#include "game/file/file_server_requests.h"
#include "game/file/fsserve.h"
#include "game/graphics/draw_packet_list.h"
#include "game/graphics/gs_display.h"
#include "game/main/global_flags.h"
#include "game/memory/memory_segments.h"

/* GS packet builder. Sprite and texture fields inferred from their register layouts. */

typedef struct { int header[2], offset; } Image;
typedef struct {
    int header[2];
    unsigned short width, height;
    int extra[3];
    unsigned char channel, format, packed, reserved, tw, th;
} Texture;
typedef union { float st; int uv; } Coord;
typedef struct {
    Image *image;
    int base, clut;
    short x0, y0, x1, y1, x2, y2, x3, y3;
    Coord u0, v0, u1, v1;
    unsigned char r, g, b, a;
    unsigned char blend[5], test[8], mask, padding[2];
    short order, flags;
} Sprite;
/* IEEE bit patterns written to integer fields. The enum type is inferred: it
 * explains the sign extension of the 1.0f word in both RGBAQ packets. */
typedef enum { FLOAT_ZERO = 0, FLOAT_ONE = 0x3f800000 } FloatBits;
#define EMIT(value) ((draw_packet_write_cursor += 1)[-1] = (value))
#define FIELD(value,shift) ((u64)(value) << (shift))
#define XYZ(x,y) ((u64)((x) + 32768) | FIELD((y) + 32768, 16) | 0xfffd00000000ULL)
#define RGBA(s) ((u64)(s)->r | FIELD((s)->g, 8) | FIELD((s)->b, 16) | FIELD((s)->a, 24))
#define BLEND(s) ((u64)(s)->blend[0] | FIELD((s)->blend[1], 2) | FIELD((s)->blend[2], 4) | FIELD((s)->blend[3], 6) | FIELD((s)->blend[4], 32))
#define TEST(s) ((u64)(s)->test[0] | FIELD((s)->test[1], 1) | FIELD((s)->test[2], 4) | FIELD((s)->test[3], 12) | FIELD((s)->test[4], 14) | FIELD((s)->test[5], 15) | FIELD((s)->test[6], 16) | FIELD((s)->test[7], 17))
#define TEX(u,v) do { \
    if (fixed) EMIT((u64)s->u.uv | FIELD(s->v.uv, 16)); \
    else EMIT((u64)s->u.uv | FIELD(s->v.uv, 32)); \
} while (0)
typedef struct { int type, size, offset; } Image_1701d0;
typedef struct {
    int header[2];
    unsigned short width, height;
    unsigned char flags, start;
    short layer;
    int size, reserved;
    unsigned char format, indexed, packed;
} Texture_1701d0;
typedef struct {
    int header[2], start;
    unsigned short flags;
    unsigned char width, height;
} Palette;
typedef struct { Image_1701d0 *image; int base, clut; short order; } Upload;
typedef unsigned int quad __attribute__((mode(TI)));
struct S { int a[17]; };

extern void gs_packet_open(u64, u64, int, int);
extern void gs_packet_next_tag(u64, u64);
extern void draw_packet_begin_state(unsigned short);
extern char picture_draw_alt;
extern char picture_upload_alt;
extern void deferred_callback_add(void *, void *, int);
extern int picture_file_path_table[];
extern u64 *draw_packet_write_cursor;
extern struct S picture_sprite_request_table[];
extern quad picture_upload_request_table[];
extern int picture_loaded_ids_alt[];
extern int picture_loaded_id_1;
extern int picture_loaded_id_2;
extern int picture_loaded_id_3;
extern int picture_loaded_id_4;
extern char *picture_buffer_1;
extern char *picture_buffer_2;
extern char *picture_buffer_3;
extern char *picture_buffer_4;

void picture_init(void) {
    extern char *picture_buffer_table;
    picture_buffer_table = memory_segment_get_address(3);
    picture_buffer_1 = picture_buffer_table + 0x42800;
    picture_buffer_2 = picture_buffer_1 + 0x42800;
    picture_buffer_3 = picture_buffer_2 + 0x42800;
    picture_buffer_4 = picture_buffer_3 + 0x42800;
    picture_forget_loaded();
}

void picture_load(int arg0)
{
    picture_load_to_buffer(arg0, 0);
}

int picture_load_to_address(int a0, void *buffer) {
    extern void *picture_buffer_table[5];
    int i;

    for (i = 0; i < 5; i++) {
        if (buffer == picture_buffer_table[i]) {
            return picture_load_to_buffer(a0, i);
        }
    }
    file_server_read_file((void *)picture_file_path_table[a0], 0, (void *)((int)buffer));
    return 1;
}

int picture_load_to_buffer(int a0, int a1) {
    extern int picture_buffer_table[];
    int count;
    register int *slots;
    register int i;
    register int changed;
    int *entry = &picture_file_path_table[a0];

    count = fsserve_get_file_size((void *)(*entry));
    count /= 0x42800;
    changed = 0;
    i = 0;
    slots = picture_loaded_ids_alt;
    goto check;
loop:
    {
        int *slot = &slots[a1 + i];
        if (a0 != *slot) {
            changed = 1;
        }
        *slot = a0;
        ++i;
    }
check:
    if (i <= count)
        goto loop;
    if (!changed) {
        return 0;
    }
    file_server_read_file((void *)(*entry), 0, (void *)picture_buffer_table[a1]);
    return 1;
}

void picture_forget_loaded(void)
{
    extern int picture_loaded_ids;
    picture_loaded_ids = 0;
    picture_loaded_id_1 = 0;
    picture_loaded_id_2 = 0;
    picture_loaded_id_3 = 0;
    picture_loaded_id_4 = 0;
}

 void picture_queue_draw(void *p) { deferred_callback_add(&picture_draw_alt, p, 0x1); }

 void picture_queue_upload(void *p) { deferred_callback_add(&picture_upload_alt, p, 0x1); }

static inline u64 packRgbaq(u64 rgba, FloatBits q)
{
    return rgba | FIELD(q, 32);
}
void picture_draw(Sprite *s)
{
    Texture *t;
    int fixed, blend, strip, prim, count;
    u64 regs;
    FloatBits bits;
    if (!(s->flags & 2)) {
        s->x0 = s->y0 = -4096;
        s->x1 = s->y1 = 4096;
    }
    if (!(s->flags & 16)) {
        s->r = 128;
        s->g = 128;
        s->b = 128;
    }
    blend = 1;
    if (!(s->flags & 32)) {
        blend = 0;
        s->a = 128;
    }
    if (s->flags & 128) strip = 1;
    else strip = 0;
    if (s->flags & 1) {
        if (s->base == -1) s->base = gs_display_get_picture_base();
        if (s->clut == -1) s->clut = 0x3640;
        t = (Texture *)((char *)s->image + s->image->offset);
        if (!(s->flags & 4) && !(s->flags & 8)) {
            bits = FLOAT_ZERO;
            s->u0.uv = s->v0.uv = bits;
            s->u1.st = s->v1.st = 1.0f;
        }
        if (s->flags & 4) fixed = 1;
        else fixed = 0;
        gs_packet_open(0x1000000000008000ULL, 14, ((256 - s->order) & 65535) - 65536, 0);
        EMIT(0);
        EMIT(63);
        if (s->flags & 64) {
            EMIT(TEST(s));
            EMIT(0x47);
        }
        if (blend) {
            EMIT(BLEND(s));
            EMIT(0x42);
        }
        if (strip) {
            count = 11;
            prim = 4;
            if (fixed) regs = 0x53535353106ULL;
            else regs = 0x52525252106ULL;
        } else {
            count = 7;
            prim = 6;
            if (fixed) regs = 0x5353106;
            else regs = 0x5252106;
        }
        gs_packet_next_tag(FIELD(count, 60) | 0x0400000000008000ULL, regs);
        EMIT((u64)s->base | FIELD(t->width / 64, 14) | FIELD(t->format, 20)
             | FIELD(t->tw, 26) | FIELD(t->th, 30) | FIELD(4, 32) | FIELD(s->clut, 37) | FIELD(1, 61));
        EMIT((u64)prim | 16 | FIELD(blend, 6) | FIELD(fixed, 8));
        bits = FLOAT_ONE;
        EMIT(packRgbaq(RGBA(s), bits));
        TEX(u0, v0);
        EMIT(XYZ(s->x0, s->y0));
        if (strip) TEX(u1, v0);
        else TEX(u1, v1);
        EMIT(XYZ(s->x1, s->y1));
        if (strip) {
            TEX(u0, v1);
            EMIT(XYZ(s->x2, s->y2));
            TEX(u1, v1);
            EMIT(XYZ(s->x3, s->y3));
        }
        gs_packet_close();
    } else {
        gs_packet_open(0x1000000000008000ULL, 14, ((256 - s->order) & 65535) - 65536, 0);
        if (blend) {
            EMIT(1);
            EMIT(0x4a);
            EMIT(BLEND(s));
            EMIT(0x42);
        }
        if (s->flags & 64) {
            EMIT(TEST(s));
            EMIT(0x47);
        }
        if (s->flags & 256) {
            EMIT(FIELD(s->mask, 32) | 0x3a0001c0);
            EMIT(0x4e);
        }
        gs_packet_next_tag(0x4400000000008000ULL, 0x5510);
        if (s->flags & 512) EMIT(FIELD(blend, 6) | 1);
        else EMIT(FIELD(blend, 6) | 6);
        bits = FLOAT_ONE;
        EMIT(packRgbaq(RGBA(s), bits));
        EMIT(XYZ(s->x0, s->y0));
        EMIT(XYZ(s->x1, s->y1));
        if (s->flags & 64) {
            gs_packet_next_tag(0x1000000000008000ULL, 14);
            EMIT(0x5801b);
            EMIT(0x47);
        }
        gs_packet_close();
    }
    global_flag_set(2);
}

#pragma divbyzerocheck on
void picture_upload(Upload *u)
{
    Texture_1701d0 *t = (Texture_1701d0 *)((char *)u->image + u->image->offset);
    Palette *p = (Palette *)((char *)t + t->start + t->size + 48);
    int width = t->width >> (t->packed ? 1 : 0);
    int count = (unsigned)t->size >> 2;
    int i, chunk;
    if (u->base == -1) u->base = gs_display_get_picture_base();
    if (u->clut == -1) u->clut = 0x3640;
    draw_packet_begin_state(u->order + 16);
    for (i = 0; count != 0; ++i) {
        chunk = count > 65536 ? 65536 : count;
        count -= chunk;
        draw_packet_add_texture_upload((char *)t + t->start + i * 0x40000 + 48, u->base + i * 1024,
                     width >> 6, t->format, 0, 0, width, chunk / width);
    }
    if (t->indexed) {
        draw_packet_add_texture_upload((char *)p + p->start + 48, u->clut, p->width >> 6,
                     0, 0, 0, p->width, p->height);
    }
    draw_packet_end_state();
    gs_packet_open(0x1000000000008000ULL, 14, ((256 - u->order) & 65535) - 65536, (u->order + 16) & 65535);
    (draw_packet_write_cursor += 1)[-1] = 0;
    (draw_packet_write_cursor += 1)[-1] = 63;
    gs_packet_close();
    global_flag_set(2);
}
#pragma divbyzerocheck reset

void *picture_get_first_image(void)
{
    return (void *)((int)picture_get_buffer(0));
}

char *picture_get_buffer(int i) {
    extern char *picture_buffer_table[]; return picture_buffer_table[i]+64; }

quad *picture_get_upload(int i) { return &picture_upload_request_table[i]; }

struct S *picture_get_sprite(int i) { return &picture_sprite_request_table[i]; }

 int picture_get_loaded_id(int i) {
    extern int picture_loaded_ids[]; return picture_loaded_ids[i]; }
