/* graphics/marker_sprites: 0x002a8bd0 to 0x002a9720. The grouping is likely. */

#include "basic.h"
#include "ps2-helpers/ee-floatword-v1.h"
#include "ps2-helpers/vu-projection-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/graphics/marker_sprites.h"
#include "game/graphics/draw_packet_list.h"
#include "game/graphics/gs_display.h"
#include "game/main/global_flags.h"
#include "game/stage/scene_environment.h"

typedef struct Node Node;

/* Texture and palette field types follow the matching 001701d0 upload. */

typedef struct {
    int type, size, offset;
} Image;
typedef struct {
    int header[2];
    unsigned short width, height;
    unsigned char flags, start;
    short layer;
    unsigned int size;
    int reserved;
    unsigned char format, indexed, shift;
} Texture;
typedef struct {
    int header[2], start;
    unsigned short flags;
    unsigned char width, height;
} Palette;
struct Node {
    Node *next;
    Image *texture_file;
    int pad8[2];
    int base;
    short clut;
    unsigned char pad16[22];
    int order;
};

typedef union { float f[4]; int i[4]; __int128 packed; } Vector;
typedef struct { Vector row[4]; } Matrix;
typedef struct { int unused, u, v, width, height; } Region;
typedef struct {
    char reserved00[8];
    unsigned short width;
    char reserved0a[15];
    unsigned char format;
    char reserved1a[2];
    unsigned char log_width, log_height;
} Texture_2a8df0;
typedef struct {
    int next;
    const char *texture_file;
    const Region *type_info;
    int type, base, mode;
    float x, y, angle, scale_x, scale_y;
    int transparency;
    unsigned char alpha_enabled, alpha_a, alpha_b, opacity;
} Sprite;
typedef struct {
    int type;
    unsigned char pad4[0x10];
} Info;
typedef struct {
    unsigned char pad0[0x4];
    void *f4;
    Info *f8;
    int type;
    int f10;
    int f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    int f2c;
    unsigned char f30;
    unsigned char f31;
    unsigned char f32;
    unsigned char f33;
} Slot;
/* Slots are numbered from one. The two float fields follow position. */
typedef struct {
    unsigned char pad00[0x24];
    float firstScale;
    float secondScale;
    unsigned char pad2c[8];
} Slot_2a9720;

extern void gs_packet_open(u64 tag, u64 count, unsigned int field, int type);
extern void gs_packet_next_tag(u64 tag, u64 registers);
extern void draw_packet_begin_state(unsigned short);
extern float math_wrap_angle(float);
extern void math_matrix_rotate_z(Matrix *, const Matrix *, float);
extern void memory_clear(void *, int);
extern void math_matrix_multiply(Matrix *, const Matrix *, const Matrix *);
extern void deferred_callback_add(const char *, void *, int);
extern void marker_upload_texture(Node *u);
extern void marker_draw(const Sprite *sprite);
extern char marker_draw_all_alt[];
extern void marker_insert_sorted(Node *n);
extern char marker_texture_file[];
extern Info marker_type_table[];
extern Slot marker_slot_table_alt[];
extern int marker_draw_list_head_alt;
extern Node *marker_draw_list_head;

void marker_reset(void)
{
    extern unsigned char marker_slot_table[];
    memory_clear(marker_slot_table, 0x3400);
    marker_draw_list_head_alt = 0;
}

#pragma divbyzerocheck on
void marker_upload_texture(Node *u)
{
    extern u64 *draw_packet_write_cursor;
    int order = u->order - 1;
    Texture *texture = (Texture *)((char *)u->texture_file + u->texture_file->offset);
    Palette *palette = (Palette *)((char *)texture + texture->start + texture->size + 0x30);
    int width = texture->width >> texture->shift;
    int count = texture->size >> 2;
    int base;
    int offset;
    int chunk;
    draw_packet_begin_state(order + 16);
    if (count != 0) {
        base = 0;
        offset = 0;
        do {
            chunk = count > 65536 ? 65536 : count;
            count -= chunk;
            draw_packet_add_texture_upload((char *)texture + texture->start + offset + 0x30,
                         u->base + base, width >> 6, texture->format, 0, 0,
                         width, chunk / width);
            base += 0x400;
            offset += 0x40000;
        } while (count != 0);
    }
    if (texture->indexed) {
        draw_packet_add_texture_upload((char *)palette + palette->start + 0x30, u->clut,
                     palette->width >> 6, 0, 0, 0, palette->width,
                     palette->height);
    }
    draw_packet_end_state();
    gs_packet_open(0x1000000000008000ULL, 14, ((256 - order) & 65535) - 65536,
                 (order + 16) & 65535);
    (draw_packet_write_cursor += 1)[-1] = 0;
    (draw_packet_write_cursor += 1)[-1] = 63;
    gs_packet_close();
}
#pragma divbyzerocheck reset

static inline u64 pack_xyz(const Vector *p)
{
    return (u64)(long long)p->i[0] |
           (u64)(long long)p->i[1] << 16 |
           (u64)(long long)p->i[2] << 32;
}
void marker_draw(const Sprite *sprite)
{
    extern u64 *volatile draw_packet_write_cursor;
    Matrix projection, local, axes, view;
    Vector points[4], projected[4];
    const char *resource = sprite->texture_file;
    const Region *region = sprite->type_info;
    int u1, v1;
    const Texture_2a8df0 *texture;
    int u0, v0, width, height, texture_offset;
    float fw, fh, left, top, right, bottom, angle;
    float q;
    int i;
    u64 tex, uv3, uv2, uv1, uv0, fixed_v0, fixed_v1, first_vertex;
    int fixed_u0, fixed_u1, v0_shifted, v1_shifted;

    u0 = region->u;
    width = region->width;
    v0 = region->v;
    texture_offset = *(const int *)(resource + 8);
    u1 = u0 + width;
    height = region->height;
    texture = (const Texture_2a8df0 *)(resource + texture_offset);
    v1 = v0 + height;
    fw = (float)region->width;
    fh = (float)region->height;
    left = -1.0f * fw / 2.0f;
    top = -1.0f * fh / 2.0f;
    right = left + fw;
    bottom = top + fh;
    angle = math_wrap_angle(sprite->angle);

    sh3_vu_identity4(&axes);
    axes.row[0].f[0] = sprite->scale_x;
    axes.row[1].f[1] = sprite->scale_y;
    math_matrix_rotate_z(&local, &axes, angle);
    sh3_vu_identity4(&view);
    view.row[0].f[0] = scene_get_screen_scale_x();
    view.row[1].f[1] = scene_get_screen_scale_y();
    math_matrix_multiply(&projection, &view, &local);
    projection.row[3].f[0] = 1792.0f + sprite->x;
    projection.row[3].f[1] = 1792.0f + sprite->y;
    projection.row[3].f[2] = 0.0f;

    q = 1.0f;
    points[2].f[0] = left;
    points[0].f[0] = left;
    points[3].f[0] = right;
    points[1].f[0] = right;
    points[1].f[1] = top;
    points[0].f[1] = top;
    points[3].f[1] = bottom;
    points[2].f[1] = bottom;
    points[3].f[2] = 0.0f;
    points[2].f[2] = 0.0f;
    points[1].f[2] = 0.0f;
    points[0].f[2] = 0.0f;
    points[3].f[3] = q;
    points[2].f[3] = q;
    points[1].f[3] = q;
    points[0].f[3] = q;

    for (i = 0; i < 4; ++i)
        sh3_project_vertex(&points[i], &projection, &projected[i]);

    gs_packet_open(0x1000000000008000ULL, 14,
                 ((256 - sprite->transparency) & 0xffff) - 0x10000, 0);
    *draw_packet_write_cursor++ = 0;
    *draw_packet_write_cursor++ = 0x3f;
    *draw_packet_write_cursor++ = 0x3000d;
    *draw_packet_write_cursor++ = 0x47;
    if (sprite->alpha_enabled) {
        *draw_packet_write_cursor++ = (u64)sprite->alpha_a | (u64)sprite->alpha_b << 32;
        *draw_packet_write_cursor++ = 0x42;
    }
    gs_packet_next_tag(0xb400000000008000ULL, 0x53535353106ULL);
    tex = (u64)(long long)sprite->base |
          (u64)(long long)((int)texture->width / 64) << 14 |
          (u64)texture->format << 20 |
          (u64)texture->log_width << 26 |
          (u64)texture->log_height << 30 |
          0x400000000ULL | (u64)(long long)sprite->mode << 37 |
          0x2000000000000000ULL;
    *draw_packet_write_cursor++ = tex;
    *draw_packet_write_cursor++ = 0x114ull | (u64)sprite->alpha_enabled << 6;
    if (sprite->alpha_enabled) {
        u64 color = (u64)sprite->opacity << 24 | 0x808080ULL;
        *draw_packet_write_cursor++ = color | (u64)sh3_float_word(q) << 32;
    } else
        *draw_packet_write_cursor++ = (u64)sh3_float_word(q) << 32 | 0x80808080ULL;

    uv0 = (u64)(long long)(int)((unsigned int)u0 << 4) | (u64)(long long)(int)((unsigned int)v0 << 4) << 16;
    uv1 = (u64)(long long)(int)((unsigned int)u1 << 4) | (u64)(long long)(int)((unsigned int)v0 << 4) << 16;
    uv2 = (u64)(long long)(int)((unsigned int)u0 << 4) | (u64)(long long)(int)((unsigned int)v1 << 4) << 16;
    uv3 = (u64)(long long)(int)((unsigned int)u1 << 4) | (u64)(long long)(int)((unsigned int)v1 << 4) << 16;
    *draw_packet_write_cursor++ = uv0;
    *draw_packet_write_cursor++ = pack_xyz(&projected[0]);
    *draw_packet_write_cursor++ = uv1;
    *draw_packet_write_cursor++ = pack_xyz(&projected[1]);
    *draw_packet_write_cursor++ = uv2;
    *draw_packet_write_cursor++ = pack_xyz(&projected[2]);
    *draw_packet_write_cursor++ = uv3;
    *draw_packet_write_cursor++ = pack_xyz(&projected[3]);
    gs_packet_close();
}

void marker_draw_all(void) {
    int flags[256];
    Node *p;
    int i;
    if (marker_draw_list_head == 0) {
        return;
    }
    if (!global_flag_is_set(2)) {
        marker_reset();
        return;
    }
    for (i = 0; i < 256; i++) {
        flags[i] = 0;
    }
    for (p = marker_draw_list_head; p != 0; p = p->next) {
        if (flags[p->order - 1] == 0) {
            marker_upload_texture(p);
            flags[p->order - 1] = 1;
        }
        if (flags[p->order] == 0) {
            flags[p->order] = 2;
        }
        marker_draw((const Sprite *)p);
    }
    marker_reset();
}

void marker_insert_sorted(Node *n) {
    Node *cur;
    int priority;
    Node *prev;

    cur = marker_draw_list_head;
    prev = 0;
    if (cur == 0) {
        marker_draw_list_head = n;
        deferred_callback_add(marker_draw_all_alt, 0, 1);
        return;
    }
    if (cur != 0) {
        priority = n->order;
        do {
            if (priority < cur->order)
                break;
            prev = cur;
            cur = cur->next;
        } while (cur != 0);
    }
    if (prev != 0) {
        prev->next = n;
    } else {
        marker_draw_list_head = n;
    }
    if (cur != 0) {
        n->next = cur;
    }
}

int marker_add(int type, int life, unsigned char flag, float x, float y, float z) {
    int i;
    Slot *s;
    Info *info;
    if (type <= 0 || type >= 9) {
        return 0;
    }
    for (i = 0; i < 0x100; i++) {
        if (marker_slot_table_alt[i].type == 0) {
            break;
        }
    }
    if (i >= 0x100) {
        return 0;
    }
    s = &marker_slot_table_alt[i];
    s->f4 = marker_texture_file;
    s->f10 = gs_display_get_picture_base();
    s->f14 = 0x3640;
    s->type = type;
    s->f18 = x;
    s->f1c = y;
    s->f20 = z;
    if (life > 0) {
        s->f2c = life;
    } else {
        s->f2c = 1;
    }
    s->f24 = 1.0f;
    s->f28 = 1.0f;
    s->f30 = 1;
    s->f31 = 0x44;
    s->f32 = 0;
    s->f33 = flag;
    info = marker_type_table;
search:
    if (info->type != type) {
        info++;
        goto search;
    }
    s->f8 = info;
    marker_insert_sorted((Node *)s);
    return i + 1;
}

void marker_set_scale(int slot, float firstScale, float secondScale)
{
    extern Slot_2a9720 marker_slot_table[256];
    int index;
    Slot_2a9720 *entry;
    if (!(slot > 0 && slot <= 256))
        return;
    index = slot - 1;
    entry = &marker_slot_table[index];
    entry->firstScale = firstScale;
    entry->secondScale = secondScale;
}
