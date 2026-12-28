/* map/map_draw: 0x001b0c50 to 0x001b2280. The grouping is likely. */

#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-packed-v1.h"
#include "game/map/map_draw.h"
#include "game/graphics/dma_server.h"
#include "game/graphics/draw_packet_list.h"
#include "game/graphics/room_draw_programs.h"
#include "game/graphics/transfer_channels.h"
#include "game/graphics/vram_setup.h"
#include "game/lighting/flashlight.h"
#include "game/lighting/light_manager.h"
#include "game/map/background_model.h"
#include "game/map/map_draw_records.h"
#include "game/map/map_vu_program.h"
#include "game/texture/background_texture.h"

typedef union QuadView QuadView;

#define W background_transparent_scratchpad_work
#define SET(p,v,r) ((p).d[1]=(r),(p).d[0]=(v))

/* Two DMA tags, the first references the VIF upload packet. */
typedef union { __int128 q; struct { unsigned tag; void *addr; unsigned a, b; } fields; } Tag;
typedef struct { unsigned short u0; unsigned char u2; unsigned char u3; int u4; int u8; int uC; } Tag_1b0df0;
/* Packet layout and field names inferred from GS transfers. */

typedef union { __int128 q; u64 d[2]; unsigned char b[16]; } Packet;
typedef struct { Packet p[13]; } A;
typedef struct { Packet p[27]; } B;
typedef struct { Packet p[29]; } C;
typedef struct { Packet p[40]; } D;
typedef struct {
    Packet tag;
    int state, count, remaining;
    unsigned address;
    Packet params[2];
    A a[2];
    B b[2];
    C c[2];
    D d[2];
} Work;
union QuadView {
    __int128 data;
    unsigned int word[4];
};
typedef struct {
    QuadView header;
    QuadView payload;
    QuadView control;
} Packet_1b12e0;
typedef struct {
    QuadView blocks[13];
} TransferList;
/* Volatile cursor is provisional: callers append packet entries and expose an uncached alias. Quadwords require 16-byte alignment. */

/* Triangle strip transfer. Vertex layout and scratchpad organization inferred. */
typedef union { __int128 all; float f[4]; int i[4]; } Quad_1b14d0;
typedef struct { Quad_1b14d0 position, color, xyz; } Vertex;
#define REG(address) (*(volatile unsigned *)(address))
typedef struct { int pad[6]; int f18; int f1c; } G;
typedef void (*Transfer)(void);
typedef struct Node {
    int a;
    int b;
    struct Node *next;
    int padC;
} Node;
typedef struct {
    QuadView first;
    QuadView second;
    QuadView third;
    QuadView fourth;
    unsigned char payload[16];
} Packet_1b1ed0;
typedef struct {
    unsigned char pad0[0x760];
    void *f760;
    unsigned char pad764[0x4];
    int f768;
    int f76c;
    unsigned char pad770[0x8];
    short f778;
    unsigned char pad77a[0x6];
    unsigned char f780[1];
} Arg;

extern void FlushCache(int);
extern void SyncDCache(void *, void *);
extern int memset(int, int, int);
extern const QuadView *background_node_get_matrix_tag(const void *);
extern const QuadView *background_node_get_light_tag(const void *);
static void background_transparent_kick_dma(const void *descriptor);
static int background_transparent_start_batch(void);
extern void *background_transparent_draw_map(void *a0, Arg *a1);
extern void map_vu_write_matrices(void *);
extern Packet *texture_get_register_entry(void *, int, int);
extern int texture_upload(void *, int, unsigned *, unsigned *);
extern Packet *gs_display_get_frame_reg(void);
extern Packet *gs_display_get_frame_reg_rgb(void);
extern void room_draw_get_layer_texture(Packet *);
extern void room_draw_get_layer_blend(Packet *);
extern void room_draw_get_layer_rgba(Packet *);
extern void room_draw_get_layer_offset_scale(Packet *);
extern unsigned char *background_transparent_scratchpad_work_alt;
extern int background_transparent_vertex_bank;
extern int background_transparent_vertex_bank;
extern int background_transparent_packet_bank;
extern int background_transparent_packet_bank;
extern QuadView background_transparent_matrix_packet[];
extern int background_transparent_compared_group_kind;
extern int background_transparent_compared_group_kind;
extern unsigned char background_transparent_constants_packet[];
extern unsigned char background_transparent_program_packet[];
extern Packet_1b12e0 *background_transparent_vertices_alt;
extern unsigned char background_transparent_list_state[];
extern Node *background_transparent_batch_cursor_alt;
extern int background_transparent_list_start;
extern Node *background_transparent_group_cursor_alt;
extern int background_transparent_vertex_counts[];
extern int background_transparent_vertex_counts[];
extern Vertex *background_transparent_vertices;

void background_transparent_begin_list(int arg0)
{
    extern int background_transparent_batch_cursor;
    extern int background_transparent_group_cursor;
    memset((int)background_transparent_list_state,0,0x1c);
    background_transparent_batch_cursor = arg0;
    background_transparent_list_start = arg0;
    background_transparent_group_cursor = arg0;
}

static void background_transparent_kick_dma(const void *descriptor) {
    while (*(volatile unsigned int *)0x10008000 & 0x100) {}
    *(volatile unsigned int *)0x10008030 = (unsigned)descriptor & 0x0fffffffu;
    *(volatile unsigned int *)0x10008020 = 0;
    *(volatile unsigned int *)0x10008000 = 0x145;
}

void background_transparent_load_vu_program(int unused1)
{
    Tag *tags = (Tag *)background_transparent_program_packet;
    ((Tag *)background_transparent_program_packet)[0].fields.addr = map_vu_get_transparent_program();
    ((Tag *)background_transparent_program_packet)[0].fields.tag = 0x50000000;
    ((Tag *)background_transparent_program_packet)[0].fields.a = 0;
    ((Tag *)background_transparent_program_packet)[0].fields.b = 0;
    tags[1].q = 0;
    tags[1].fields.tag = 0x70000000;
    SyncDCache(tags, tags + 2);
    background_transparent_kick_dma(tags);
}

void background_transparent_send_constants(void) {
    unsigned char *p[4];
    p[0] = background_transparent_constants_packet;
    map_vu_write_matrices(p);
    *(__int128 *)p[0] = 0;
    *(int *)p[0] = 0x70000000;
    p[0] += 0x10;
    SyncDCache(background_transparent_constants_packet, p[0]);
    {
        const volatile int *reg = (const volatile int *)0x10003800;
        int status;
        do {
            status = *reg;
        } while ((status & 0x0f000003) != 0);
    }
    background_transparent_kick_dma(background_transparent_constants_packet);
}

static int background_transparent_start_batch(void) {
    extern Tag_1b0df0 *background_transparent_batch_cursor;
    Tag_1b0df0 *t = background_transparent_batch_cursor;
    while (*(volatile unsigned int *)0x10008000 & 0x100) {}
    while (*(volatile unsigned int *)0x10003800 & 0x0f000003) {}
    *(volatile unsigned int *)0x10008020 = 0;
    *(volatile Tag_1b0df0 **)0x10008030 = t;
    t = t + t->u2;
    background_transparent_batch_cursor = t + 1;
    background_transparent_vertex_counts[background_transparent_vertex_bank] = t->u8;
    while (*(volatile unsigned int *)0x1000d400 & 0x100) {}
    *(volatile unsigned int *)0x10008000 = 0x145;
    background_transparent_vertex_bank ^= 1;
    return t->u3 & 1;
}

void background_transparent_init_templates(void *table)
{
    extern Work *background_transparent_scratchpad_work;
    extern Packet *background_transparent_group_cursor;
    A *a;
    B *b;
    C *c;
    D *d;
    Packet *tex;
    while (*(volatile unsigned int *)0x1000d400 & 0x100) {}
    while (*(volatile unsigned int *)0x1000d000 & 0x100) {}
    W->tag=*background_transparent_group_cursor;
    a=&W->a[0];
    tex=texture_get_register_entry(table,W->tag.b[0],1);
    map_vu_get_transparent_offsets(W->tag.b[1],W->tag.b[2],&W->count,&W->remaining);
    W->remaining=256-W->count;
    W->address=(W->count<<4)+0x11004000;
    a->p[1].q=tex->q;
    SET(a->p[2],0x8000000044ULL,0x42);
    SET(a->p[0],0xc03dc00000008001ULL,0x412412412eeeULL);
    SET(a->p[3],0x53000,0x47);
    W->a[1]=*a;

    b=&W->b[0];
    SET(b->p[0],0xd03dc00000008002ULL,0x412412412eeeeULL);
    b->p[1].q=a->p[1].q;
    b->p[2].q=a->p[2].q;
    b->p[3].q=a->p[3].q;
    SET(b->p[4],5,8);
    b->p[14].d[0]=highlight_texture_get_tex0();
    b->p[14].d[1]=6;
    SET(b->p[15],0x58,0x42);
    b->p[16].q=0;
    b->p[16].d[1]=0x3d;
    SET(b->p[17],5,8);
    W->b[1]=*b;

    room_draw_select_layer(W->tag.b[3]);
    c=&W->c[0];
    SET(c->p[0],0xe03dc00000008002ULL,0x412412412eeeeeULL);
    SET(c->p[2],0x8000000044ULL,0x42);
    SET(c->p[3],0x53000,0x47);
    c->p[1].q=a->p[1].q;
    SET(c->p[4],5,8);
    c->p[5].q=gs_display_get_frame_reg_rgb()->q;
    room_draw_get_layer_texture(c->p+15);
    room_draw_get_layer_blend(c->p+16);
    c->p[19].q=gs_display_get_frame_reg()->q;
    SET(c->p[17],0x5800d,0x47);
    SET(c->p[18],0,8);
    room_draw_get_layer_rgba(c->p+21);
    room_draw_get_layer_rgba(c->p+24);
    room_draw_get_layer_rgba(c->p+27);
    room_draw_get_layer_offset_scale(W->params);
    W->c[1]=*c;

    d=&W->d[0];
    room_draw_get_layer_texture(d->p+14);
    d->p[16].q=gs_display_get_frame_reg_rgb()->q;
    d->p[29].q=gs_display_get_frame_reg()->q;
    d->p[27].q=b->p[14].q;
    d->p[28].q=b->p[15].q;
    d->p[30].q=b->p[17].q;
    W->d[1]=*d;
    room_draw_restore_layer();
}

void background_transparent_emit_triangles(void)
{
    Packet_1b12e0 *current;
    Packet_1b12e0 *middle;
    Packet_1b12e0 *oldest;
    int i;
    int count;
    int bank;
    TransferList *transfer;
    TransferList *base;
    volatile QuadView pair;
    volatile QuadView combined;

    i = 2;
    base = (TransferList *)(background_transparent_scratchpad_work_alt + 0x40);
    current = (Packet_1b12e0 *)((unsigned char *)background_transparent_vertices_alt + 0x60);
    middle = current - 1;
    count = background_transparent_vertex_counts[background_transparent_vertex_bank];
    oldest = current - 2;
    if (count > 2) {
        do {
            if ((current->control.word[3] & 0x8000) == 0) {
                __int128 prefix = background_packed_max(current->header.data, middle->header.data);
                pair.data = prefix;
                combined.data = background_packed_max(prefix, oldest->header.data);
                bank = background_transparent_packet_bank ^ 1;
                background_transparent_packet_bank = bank;
                transfer = &base[bank];
                draw_packet_open_with_tag(transfer, combined.word[3], 3);
                background_transparent_push_quad((__int128 *)&transfer->blocks[1]);
                background_transparent_push_quad((__int128 *)&transfer->blocks[2]);
                background_transparent_push_quad((__int128 *)&transfer->blocks[3]);

                {
                    volatile unsigned int *const status = (volatile unsigned int *)0x1000d000;
                    while (*status & 0x100) {
                    }
                    *(volatile unsigned int *)0x1000d080 = (unsigned int)oldest & 0x7fff;
                    *(volatile unsigned int *)0x1000d020 = 9;
                    *(volatile unsigned int *)0x1000d010 = (unsigned int)(void *)background_transparent_reserve_packet(9) & 0x0fffffff;
                    *status = 0x100;
                    gs_packet_close();
                }
            }
            oldest = middle;
            ++i;
            middle = current;
            ++current;
        } while (i < count);
    }
}

unsigned background_transparent_reserve_packet(int arg0)
{
    extern int draw_packet_write_cursor;
    unsigned uVar1;

    uVar1 = draw_packet_write_cursor;
    draw_packet_write_cursor = draw_packet_write_cursor + arg0 * 0x10;
    return uVar1 & 0xfffffff;
}

void background_transparent_push_quad(const Quad *p) {
    extern Quad *volatile draw_packet_write_cursor; *draw_packet_write_cursor++ = *p; }

__int128 background_packed_max(__int128 a, __int128 b)
{
    return sh3_packed_max(a, b);
}

void background_transparent_emit_highlight(void)
{
    extern struct { char header[32]; float tx, ty, scale; } *background_transparent_scratchpad_work;
    Vertex *cur, *previous, *first;
    int i, count;
    Quad_1b14d0 *packet;
    Quad_1b14d0 (*packets)[27] = (void *)((char *)background_transparent_scratchpad_work + 0x1e0);
    Quad_1b14d0 extrema[2];
    cur = background_transparent_vertices + 2;
    previous = cur - 1;
    first = cur - 2;
    count = background_transparent_vertex_counts[background_transparent_vertex_bank];
    for (i = 2; i < count; ++i) {
        if (!(cur->xyz.i[3] & 0x8000)) {
            extrema[0].all = background_packed_max(cur->position.all, previous->position.all);
            extrema[1].all = background_packed_max(extrema[0].all, first->position.all);
            packet = packets[background_transparent_packet_bank ^= 1];
            draw_packet_open_with_tag(packet,extrema[1].i[3],3);
            background_transparent_push_quad((__int128 *)(packet+1));
            background_transparent_push_quad((__int128 *)(packet+2));
            background_transparent_push_quad((__int128 *)(packet+3));
            background_transparent_push_quad((__int128 *)(packet+4));
            {
                volatile unsigned * const p = (volatile unsigned *)0x1000d000;
                while (*p & 0x100) {}
                REG(0x1000d080) = (unsigned)first & 0x7fff;
                REG(0x1000d020) = 9;
                REG(0x1000d010) = background_transparent_reserve_packet(9) & 0x0fffffff;
                *p = 0x100;
            }
            background_transparent_push_quad((__int128 *)(packet+14));
            background_transparent_push_quad((__int128 *)(packet+15));
            background_transparent_push_quad((__int128 *)(packet+16));
            background_transparent_push_quad((__int128 *)(packet+17));
            while (REG(0x1000d000) & 0x100) {}
            REG(0x1000d080) = (unsigned)(first + 20) & 0x7fff;
            REG(0x1000d020) = 9;
            REG(0x1000d010) = background_transparent_reserve_packet(9) & 0x0fffffff;
            REG(0x1000d000) = 0x100;
            gs_packet_close();
        }
        first = previous;
        previous = cur;
        ++cur;
    }
}

void background_transparent_emit_layered(void)
{
    extern struct { char header[32]; float tx, ty, scale; } *background_transparent_scratchpad_work;
    Vertex *cur, *previous, *first;
    int i, count;
    Quad_1b14d0 *packet;
    Quad_1b14d0 (*packets)[29] = (void *)((char *)background_transparent_scratchpad_work + 0x540);
    Quad_1b14d0 extrema[2];
    cur = background_transparent_vertices + 2;
    previous = cur - 1;
    first = cur - 2;
    count = background_transparent_vertex_counts[background_transparent_vertex_bank];
    for (i = 2; i < count; ++i) {
        if (!(cur->xyz.i[3] & 0x8000)) {
            extrema[0].all = background_packed_max(cur->position.all, previous->position.all);
            extrema[1].all = background_packed_max(extrema[0].all, first->position.all);
            packet = packets[background_transparent_packet_bank ^= 1];
            draw_packet_open_with_tag(packet,extrema[1].i[3],3);
            {
                Vertex *v = (Vertex *)(packet + 6);
                Vertex *w = (Vertex *)(packet + 20);
                int j;
                for (j = 0; j < 3; ++j) {
                    v->position.all = first->position.all;
                    w->position.f[0] = first->position.f[0] * background_transparent_scratchpad_work->scale + first->position.f[2] * background_transparent_scratchpad_work->tx;
                    w->position.f[1] = first->position.f[1] * background_transparent_scratchpad_work->scale + first->position.f[2] * background_transparent_scratchpad_work->ty;
                    w->position.f[2] = first->position.f[2];
                    v->color.all = first->color.all;
                    v->xyz.all = first->xyz.all;
                    w->xyz.all = first->xyz.all;
                    ++first; ++v; ++w;
                }
            }
            {
                volatile unsigned * const p = (volatile unsigned *)0x1000d000;
                while (*p & 0x100) {}
                REG(0x1000d080) = (unsigned)(packet + 1) & 0x7fff;
                REG(0x1000d020) = 28;
                REG(0x1000d010) = background_transparent_reserve_packet(28) & 0x0fffffff;
                *p = 0x100;
            }
            gs_packet_close();
        }
        first = previous;
        previous = cur;
        ++cur;
    }
}

void background_transparent_emit_both(void)
{
    extern struct { char header[32]; float tx, ty, scale; } *background_transparent_scratchpad_work;
    Vertex *cur, *previous, *first;
    int i, count;
    Quad_1b14d0 *packet;
    Quad_1b14d0 (*packets)[40] = (void *)((char *)background_transparent_scratchpad_work + 0x8e0);
    Quad_1b14d0 extrema[2];
    cur = background_transparent_vertices + 2;
    previous = cur - 1;
    first = cur - 2;
    count = background_transparent_vertex_counts[background_transparent_vertex_bank];
    for (i = 2; i < count; ++i) {
        if (!(cur->xyz.i[3] & 0x8000)) {
            extrema[0].all = background_packed_max(cur->position.all, previous->position.all);
            extrema[1].all = background_packed_max(extrema[0].all, first->position.all);
            packet = packets[background_transparent_packet_bank ^= 1];
            draw_packet_open_with_tag(packet,extrema[1].i[3],3);
            {
                Vertex *src = first;
                Vertex *v = (Vertex *)(packet + 5);
                Vertex *w = (Vertex *)(packet + 18);
                Vertex *z = (Vertex *)(packet + 31);
                int j;
                for (j = 0; j < 3; ++j) {
                    v->position.all = src->position.all;
                    w->position.f[0] = src->position.f[0] * background_transparent_scratchpad_work->scale + src->position.f[2] * background_transparent_scratchpad_work->tx;
                    w->position.f[1] = src->position.f[1] * background_transparent_scratchpad_work->scale + src->position.f[2] * background_transparent_scratchpad_work->ty;
                    w->position.f[2] = src->position.f[2];
                    v->color.all = src->color.all;
                    v->xyz.all = src->xyz.all;
                    w->xyz.all = src->xyz.all;
                    z->position.all = first[20].position.all;
                    z->color.all = first[20].color.all;
                    z->xyz.all = first[20].xyz.all;
                    ++src; ++v; ++w; ++z;
                }
            }
            {
                volatile unsigned * const p = (volatile unsigned *)0x1000d000;
                while (*p & 0x100) {}
                REG(0x1000d080) = (unsigned)(packet + 1) & 0x7fff;
                REG(0x1000d020) = 39;
                REG(0x1000d010) = background_transparent_reserve_packet(39) & 0x0fffffff;
                *p = 0x100;
            }
            gs_packet_close();
        }
        first = previous;
        previous = cur;
        ++cur;
    }
}

void background_transparent_read_vertices(void) {
    extern G *background_transparent_scratchpad_work;
    unsigned int a = background_transparent_vertex_bank << 12;
    background_transparent_vertices = (Vertex *)(a + 0x70000000);
    while (*(volatile unsigned int *)0x10008000 & 0x100) {}
    while (*(volatile unsigned int *)0x10003800 & 0x0f000003) {}
    while (*(volatile unsigned int *)0x1000d400 & 0x100) {}
    *(volatile unsigned int *)0x1000d480 = a;
    *(volatile unsigned int *)0x1000d410 = background_transparent_scratchpad_work->f1c;
    *(volatile unsigned int *)0x1000d420 = background_transparent_scratchpad_work->f18;
    *(volatile unsigned int *)0x1000d400 = 0x101;
}

int background_transparent_begin_group(void) {
    extern unsigned char *background_transparent_batch_cursor;
    extern unsigned char *background_transparent_group_cursor; unsigned char *p=background_transparent_batch_cursor; background_transparent_group_cursor=p; background_transparent_batch_cursor=p+16; if(background_transparent_compared_group_kind==p[2]) return 1; return 1; }

 int background_transparent_next_group(void) {
    extern int *background_transparent_group_cursor; int *p=(int *)background_transparent_group_cursor[2]; if (*p == -1) p+=4; background_transparent_group_cursor=p; return p[-3]; }

void background_transparent_draw_group(void *state)
{
    Transfer transfer;
    int mode;
    int finished;
    unsigned char *settings;

    finished = background_transparent_start_batch();
    background_transparent_init_templates(state);

    if (background_transparent_scratchpad_work_alt[2] == 2) {
        mode = light_count_spots_world();
        if (mode + flashlight_is_on() != 0)
            goto paired;
    }

    settings = background_transparent_scratchpad_work_alt;
    if (room_draw_has_transparent_layer(settings[0], settings[1], settings[2]) != 0)
        transfer = background_transparent_emit_layered;
    else
        transfer = background_transparent_emit_triangles;
    goto submit;

paired:
    settings = background_transparent_scratchpad_work_alt;
    if (room_draw_has_transparent_layer(settings[0], settings[1], settings[2]) != 0)
        transfer = background_transparent_emit_both;
    else
        transfer = background_transparent_emit_highlight;

submit:
    while (finished == 0) {
        background_transparent_read_vertices();
        finished = background_transparent_start_batch();
        transfer();
    }
    background_transparent_read_vertices();
    background_transparent_vertex_bank ^= 1;
    while (*(volatile unsigned int *)0x1000d400 & 0x100) {
    }
    transfer();
    while (*(volatile unsigned int *)0x1000d000 & 0x100) {
    }
}

int background_transparent_find_visible(int a0, char *a1, int a2) {
    Node *n;

    n = background_transparent_group_cursor_alt;
    while (background_transparent_is_visible(a2, n->b, a0, (signed char *)a1) == 0) {
        n = n->next;
        if (n->a == -1) {
            if (n->b == -1) {
                return 0;
            }
            n++;
            background_transparent_group_cursor_alt = n;
            background_transparent_batch_cursor_alt = n;
        }
    }
    background_transparent_group_cursor_alt = n;
    background_transparent_batch_cursor_alt = n;
    return 1;
}

unsigned int background_transparent_is_visible(unsigned int flags, unsigned int key, int useTable, const signed char *table)
{
    unsigned int type = key & 0xf0000u;
    unsigned int index = key & 0xffu;
    unsigned int result = 1;
    switch (type) {
    case 0:
        result = useTable ? table[index] - 16 : 1;
        break;
    case 0x10000:
        /* Bit-test keys use a bit index within the flag word. */
        result = (result << index) & flags;
        break;
    case 3:
        result = 1;
        break;
    default:
        result = 1;
        break;
    }
    return result;
}

void background_transparent_send_matrices(const void *context)
{
    Packet_1b1ed0 *packet = (Packet_1b1ed0 *)background_transparent_matrix_packet;
    background_transparent_matrix_packet[0] = *background_node_get_light_tag(context);
    packet->second = *background_node_get_matrix_tag(context);
    packet->third.word[0] = 0x70000000;
    packet->third.word[1] = 0;
    packet->third.word[2] = map_vu_entry_transparent_matrices() | 0x14000000;
    packet->third.word[3] = 0x10000000;
    packet->fourth.data = 0;
    packet->fourth.word[0] = 0x70000000;
    packet->fourth.word[2] = 0x01000202;
    SyncDCache(packet, packet->payload);
    while ((*(volatile int *)0x10003800 & 0x0f000003) != 0) {
    }
    background_transparent_kick_dma(background_transparent_matrix_packet);
}

void *background_transparent_draw_map(void *a0, Arg *a1) {
    int flag;
    void *dst = a1->f780;
    void *buf;
    int len;
    if (a1->f778)
        flag = 1;
    else
        flag = 0;
    buf = a1->f760;
    len = a1->f76c;
    if (buf == 0) {
        return 0;
    }
    background_transparent_compared_group_kind = -1;
    background_transparent_send_matrices((void *)a1->f768);
    FlushCache(0);
    background_transparent_begin_list((int)buf);
    while (background_transparent_find_visible(flag, dst, len)) {
        background_transparent_begin_group();
        background_transparent_draw_group(a0);
        if (background_transparent_next_group() == -1) {
            break;
        }
    }
    return buf;
}

int background_transparent_upload_textures(void)
{
    extern unsigned background_transparent_texture_transfers[];
    extern unsigned background_transparent_texture_channels[];
    int i, count;
    count = background_texture_get_transparent_count();
    for (i = 0; i < count; ++i) {
        void *object = background_texture_transparent_handle(i);
        texture_upload(object, 0, &background_transparent_texture_transfers[i], &background_transparent_texture_channels[i]);
    }
    return count;
}

int background_transparent_sync_textures(void)
{
    extern int background_transparent_texture_transfers[];
    int index;
    int count;
    int offset;

    count = background_texture_get_transparent_count();
    index = 0;
    if (0 < count) {
        offset = 0;
        do {
            dma_server_queue_wait_channel(1, 2, *(int *)((unsigned char *)background_transparent_texture_transfers + offset), 0);
            ++index;
            offset += sizeof(int);
        } while (index < count);
    }
    return count;
}

int background_transparent_draw(void)
{
    int group;
    int accepted;
    int i;
    int count;
    void *entry;

    accepted = 0;
    count = background_texture_get_transparent_count();
    if (!count) return 0;
    background_transparent_load_vu_program(0);
    background_transparent_record_update_all(0);
    for (group = 0; group < 4; ++group) {
        entry = background_get_slot(group);
        if (background_slot_get_data(entry) && background_slot_get_transparent_data(entry)) {
            for (i = 0; i < count; ++i) {
                background_transparent_send_constants();
                if ((int)background_transparent_draw_map(background_texture_transparent_handle(i), entry)) ++accepted;
            }
        }
    }
    return (count << 16) | accepted;
}

int background_transparent_release_textures(void)
{
    extern int background_transparent_texture_channels[];
    int index;
    int count;
    int offset;

    count = background_texture_get_transparent_count();
    index = 0;
    if (0 < count) {
        offset = 0;
        do {
            transfer_channel_queue_unlock(*(int *)((unsigned char *)background_transparent_texture_channels + offset));
            ++index;
            offset += sizeof(int);
        } while (index < count);
    }
    return count;
}
