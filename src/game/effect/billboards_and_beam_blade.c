/* effect/billboards_and_beam_blade: 0x0023d760 to 0x0023ef10. The grouping is likely. */

#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-integer-v1.h"
#include "ps2-helpers/ee-quad-v1.h"
#include "ps2-helpers/ee-transfer-v1.h"
#include "ps2-helpers/vu-clip-reset-v1.h"
#include "ps2-helpers/vu-clip-reset-volatile-v1.h"
#include "ps2-helpers/vu-cross-v1.h"
#include "ps2-helpers/vu-scale-v1.h"
#include "ps2-helpers/vu-transform-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/effect/billboards_and_beam_blade.h"
#include "game/combat/battle_interface.h"
#include "game/combat/player_weapon.h"
#include "game/cutscene/cutscene_screen_effects.h"
#include "game/effect/effect_packet_queue.h"
#include "game/effect/screen_filter.h"
#include "game/graphics/gs_display.h"
#include "game/graphics/room_draw_programs.h"
#include "game/graphics/vram_setup.h"
#include "game/main/global_flags.h"
#include "game/map/background_model.h"
#include "game/stage/scene_environment.h"

typedef union Packet Packet;
typedef struct Model Model;
typedef struct Image Image;
typedef union VectorView VectorView;
typedef struct TrailPoint TrailPoint;

#define DMA(t,n) do { (t).w[0]=0x10000000|(n); (t).w[1]=0; (t).w[2]=0; (t).w[3]=0x50000000|(n); } while(0)
#define HEADER(t,n) do { (t).w[3]=0; (t).w[2]=14; (t).w[1]=0x10000000; (t).w[0]=0x8000|(n); } while(0)
#define STATE(t,r,v) do { (t).d[1]=(r); (t).d[0]=(v); } while(0)
#define IMAGE(t,n) do { (t).w[3]=0; (t).w[2]=0; (t).w[1]=0x8000000; (t).w[0]=0x8000|(n); } while(0)
#define REF(t,n,a) do { (t).w[0]=0x30000000|(n); (t).w[1]=(a)&0x7fffffff; (t).w[2]=0; (t).w[3]=0; (t).w[3]=0x50000000|(n); } while(0)

union VectorView {
    __int128 aligned;
    unsigned int word[4];
    unsigned long long doubleWord[2];
    float axis[4];
};
typedef struct { VectorView color, range; float distance; } EffectConfig;

typedef struct {
    unsigned int w0;
    unsigned int w1;
    unsigned int w2;
    unsigned int w3;
} Tag;

typedef float Vector_23db30[4] __attribute__((aligned(16)));
typedef struct { Vector_23db30 basis[3], position; } MatrixView;
union Packet {
    unsigned int words[4];
    unsigned long long d[2];
};
typedef union {
    unsigned int words[12];
    struct { Vector_23db30 position, color, attributes; } input;
} Primitive;
typedef struct { unsigned int words[12]; } Primitive_23de10;
/* Asset links are offsets relative to the slot's base address. */
struct Model {
    char reserved00[0x40];
    short instances;
    short perInstance;
    unsigned char rotate;
    unsigned char mode;
    short pad46;
    short texture;
    char pad4a[6];
    unsigned int instancesOffset;
    unsigned int graphicsOffset;
    int next;
    float angle;
};
typedef union { __int128 q; u64 d[2]; unsigned w[4]; } Tag_23e280;
/* Relative offset in an asset header. */
struct Image {
    unsigned int data[2];
    unsigned short w;
    unsigned short h;
    unsigned char id;
    unsigned char extra;
    unsigned char pw;
    unsigned char ph;
    unsigned int bytes;
    int offset;
    unsigned char src;
    unsigned char fmt;
    unsigned char half;
    unsigned char unused;
    unsigned char tw;
    unsigned char th;
};
#define COPYREG(page) (((u64)(width>>6)<<16)|((u64)tex->src<<24)|((u64)(page)<<32)|((u64)(width>>6)<<48)|((u64)tex->src<<56))
typedef unsigned int quad __attribute__((mode(TI)));
typedef struct {
    unsigned int w0[4];
    unsigned long long d10;
    unsigned long long d18;
    unsigned long long d20;
    unsigned long long d28;
    unsigned long long d30;
    unsigned long long d38;
    unsigned long long d40;
    unsigned long long d48;
    unsigned long long d50;
    unsigned long long d58;
} Pkt23;
typedef struct {
    int first;
} Index;
typedef int q128 __attribute__((mode(TI)));
typedef struct {
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned int d;
} Q __attribute__((aligned(16)));
typedef struct {
    Q *ptr;
} Buf;
struct TrailPoint {
    VectorView position;
    VectorView attributes;
};
typedef struct {
    VectorView *cursor;
} Packet_23e900;
typedef struct { VectorView column[4]; } Matrix_23eb70;

extern void sceVif1PkCnt(void *, int);
extern void sceVif1PkCall(void *, void *, int);
extern void sceVu0MulMatrix(MatrixView *, const MatrixView *, const MatrixView *);
extern void sceVu0CopyVector(Vector_23db30 *, const Vector_23db30 *);
extern void *effect_packet_get_current(int);
extern int player_get_weapon(void);
extern float math_random_float(void);
extern void math_matrix_multiply(MatrixView *, const MatrixView *, const MatrixView *);
extern void player_weapon_get_point(VectorView *, VectorView *, int);
extern void light_add_point_world(const VectorView *, const VectorView *, const VectorView *, int);
extern q128 *gs_display_get_rgb_frame_reg(void);
extern q128 *gs_display_get_full_frame_reg(void);
extern void effect_vu_load_matrices(const void *, const void *);
extern int effect_vu_transform_vertex(void *, const void *, const void *);
extern void effect_get_billboard_for_axis(MatrixView *, int);
extern void effect_get_axis_billboard_matrix(MatrixView *, Model *);
extern void effect_build_billboard_matrix(MatrixView *);
extern void effect_get_depth_biased_matrix(float, MatrixView *);
extern void effect_draw_oriented_billboards(const Vector_23db30 *positions, const Primitive *graphics, int count, int viewport, float distance);
extern void background_draw_billboard_set(Model *model, const char *data);
extern void effect_draw_room_203_quads(void);
extern void effect_packet_add_texture_upload(Image *tex,Image *pal,unsigned base,unsigned palette);
extern Pkt23 *effect_packet_add_billboard_state(Pkt23 *a0, int a1);
extern void effect_draw_beam_blade_trail(unsigned head, const TrailPoint *history);
extern VectorView effect_gunshot_light_range;
extern float effect_gunshot_light_distance;
extern VectorView effect_beam_blade_quad_vertices[10];
extern int effect_oriented_billboard_uses_alpha_blend;
extern float effect_billboard_set_depth_bias_scale;
extern VectorView effect_beam_blade_trail_vertices[3];
extern VectorView effect_beam_blade_trail_tip_color;
extern VectorView effect_beam_blade_trail_base_vertex[3];
extern const VectorView effect_beam_blade_quad_extents;
extern const VectorView effect_beam_blade_light_color;
extern const VectorView effect_beam_blade_light_range;
extern unsigned char effect_billboard_texture[];
extern unsigned char effect_beam_blade_hit_flash_is_requested;
extern unsigned char effect_beam_blade_was_drawn;
extern signed char effect_beam_blade_was_drawn_alt;
extern int effect_beam_blade_trail_index;
extern TrailPoint effect_beam_blade_trail_history[16];

void effect_add_gunshot_light(VectorView *origin, VectorView *direction, int unused3)
{
    extern EffectConfig effect_gunshot_light_settings;
    VectorView point;
    EffectConfig *config = &effect_gunshot_light_settings;
    origin->axis[3] = 1.0f;
    direction->axis[3] = 0.0f;
    sh3_vu_scale4(&point, direction, config->distance);
    sh3_vu_add4(&point, &point, origin);
    point.axis[1] -= 150.0f;
    point.axis[3] = 1.0f;
    light_add_point_world(&config->color, &config->range, &point, 0x400);
}

void effect_add_fading_gunshot_light(VectorView *origin, VectorView *direction, float strength)
{
    extern VectorView effect_gunshot_light_settings;
    VectorView point, initial;

    if (strength < 0.001f)
        return;

    origin->axis[3] = 1.0f;
    direction->axis[3] = 0.0f;
    sh3_vu_scale4(&point, direction, effect_gunshot_light_distance);
    sh3_vu_add4(&point, &point, origin);
    point.axis[1] -= 150.0f;
    point.axis[3] = 1.0f;
    sh3_vu_scale4(&initial, &effect_gunshot_light_settings, strength);
    light_add_point_world(&initial, &effect_gunshot_light_range, &point, 0x400);
}

/* Signature provisional. */ void effect_bullet_hit_hook_empty(const void *unused1, const void *unused2, int unused3) {  }

void effect_calc_depth_fog_params(Vec4 *arg0, Vec4 *arg1) {
    float near_z = scene_get_fog_near();
    float far_z = 0.9f * scene_get_fog_far();
    if (far_z <= near_z) {
        near_z = far_z - 1500.0f;
    } else if (far_z - near_z > 4000.0f) {
        near_z = far_z - 2500.0f;
    }
    arg0->z = 1.0f / (far_z - near_z);
    arg0->y = arg1->w;
    arg0->x = arg0->z * (-arg0->y * near_z);
    arg0->w = arg0->z * (arg0->y * (far_z * near_z));
}

unsigned char *effect_packet_add_flare_state(unsigned char *arg0, int arg1) {
    Tag *t = (Tag *)arg0;
    t->w3 = 0;
    t->w2 = 0xE;
    t->w1 = 0x10000000;
    t->w0 = 0x8004;
    if (arg1 != 0) {
        ((unsigned long long *)(arg0 + 0x10))[1] = 0x47;
        ((unsigned long long *)(arg0 + 0x10))[0] = 0x58002ULL;
        arg0 += 0x20;
    } else {
        ((unsigned long long *)(arg0 + 0x10))[1] = 0x47;
        ((unsigned long long *)(arg0 + 0x10))[0] = 0x38002ULL;
        arg0 += 0x20;
    }
    ((unsigned long long *)arg0)[1] = 0x4E;
    ((unsigned long long *)arg0)[0] = (unsigned long long)(int)gs_display_get_zbuf_page() | 0x000000013A000000ULL;
    ((unsigned long long *)arg0)[3] = 0x42;
    ((unsigned long long *)arg0)[2] = 0x0000004000000048ULL;
    ((unsigned long long *)arg0)[4] = highlight_texture_get_tex0();
    ((unsigned long long *)arg0)[5] = 0x06;
    return arg0 + 0x30;
}

void effect_draw_oriented_billboards(const Vector_23db30 *positions, const Primitive *graphics, int count, int viewport, float distance)
{
    extern const MatrixView effect_beam_blade_matrix;
    /* The declaration order of these locals was chosen to fit the registers. */
    Packet *packet;
    float fog[4];
    MatrixView base, projection, local_projection, view, local_view;
    int i, j;
    Packet **cursor;
    float far_depth, near_depth;

    cursor = effect_packet_get_current(3);
    packet = *cursor;
    if (distance < 5000.0f)
        packet = (Packet *)effect_packet_add_flare_state((unsigned char *)packet, 1);
    else
        packet = (Packet *)effect_packet_add_flare_state((unsigned char *)packet, 0);

    if (viewport < 4 && viewport > 0) {
        effect_get_billboard_for_axis(&base, viewport - 1);
    } else if (viewport == 0) {
        effect_build_billboard_matrix(&base);
    } else {
        effect_build_billboard_matrix(&base);
        math_matrix_multiply(&base, &base, &effect_beam_blade_matrix);
    }

    scene_get_world_clip_matrix(&view);
    effect_get_depth_biased_matrix(distance, &projection);
    near_depth = scene_get_fog_near();
    far_depth = 0.9f * scene_get_fog_far();
    if (far_depth <= near_depth)
        near_depth = far_depth - 1500.0f;
    else if (far_depth - near_depth > 4000.0f)
        near_depth = far_depth - 2500.0f;
    fog[2] = 1.0f / (far_depth - near_depth);

    for (i = 0; i < count; i++) {
        float scale;

        sceVu0CopyVector(&base.position, &positions[i]);
        sceVu0MulMatrix(&local_view, &view, &base);
        sceVu0MulMatrix(&local_projection, &projection, &base);
        effect_vu_load_matrices(&local_projection, &local_view);

        scale = graphics->input.attributes[3];
        fog[1] = scale;
        fog[0] = fog[2] * (-scale * near_depth);
        fog[3] = fog[2] * (scale * (far_depth * near_depth));
        packet->d[0] = 0x3000400000008004ULL | ((((u64)effect_oriented_billboard_uses_alpha_blend << 6) | 0x1c) << 47);
        packet->d[1] = 0x412;
        packet++;

        sh3_reset_clip_volatile();
        for (j = 0; j < 4; j++, packet += 3) {
            if (effect_vu_transform_vertex((Primitive *)packet, &graphics[j], fog))
                ((Primitive *)packet)->words[11] |= 0x8000;
        }
    }
    *cursor = packet;
}

/* Draws every instance of a camera-facing primitive strip model. Structure
   fields and the meaning of the draw modes are provisional. */
void background_draw_billboard_set(Model *model, const char *data)
{
    /* The declaration order of these locals was chosen to fit the registers. */
    Vector_23db30 fog;
    MatrixView base, camera, rotate, localCamera, localAlt;
    int i, count, perInstance;
    Packet *packet;
    const Primitive_23de10 *graphics;
    int j;
    const Vector_23db30 *positions;
    Packet **cursor;

    cursor = effect_packet_get_current(2);
    packet = *cursor;
    positions = (const Vector_23db30 *)(data + model->instancesOffset);
    graphics = (const Primitive_23de10 *)(data + model->graphicsOffset);
    packet = (Packet *)effect_packet_add_billboard_state((Pkt23 *)packet, model->texture);
    effect_calc_depth_fog_params((Vec4 *)fog, (Vec4 *)((const Vector_23db30 *)&graphics->words[8]));
    scene_get_world_clip_matrix(&camera);
    if (model->rotate) {
        effect_get_depth_biased_matrix(model->angle * effect_billboard_set_depth_bias_scale, &rotate);
    } else {
        effect_get_depth_biased_matrix(0.0f, &rotate);
    }
    /* Mode 2 leaves base unset, as the original does. */
    switch (model->mode) {
    case 0:
        effect_build_billboard_matrix(&base);
        break;
    case 1:
        effect_get_axis_billboard_matrix(&base, model);
        break;
    case 2:
        break;
    }
    count = model->instances;
    perInstance = model->perInstance;
    packet->d[0] = 0x302e400000008000ULL | (long long)(count * perInstance);
    packet->d[1] = 0x412;
    ++packet;
    for (i = 0; i < count; ++i) {
        sceVu0CopyVector(&base.position, &positions[i]);
        sceVu0MulMatrix(&localCamera, &camera, &base);
        sceVu0MulMatrix(&localAlt, &rotate, &base);
        effect_vu_load_matrices(&localAlt, &localCamera);
        sh3_reset_clip_volatile();
        for (j = 0; j < 2; ++j) {
            effect_vu_transform_vertex((Primitive_23de10 *)packet, &graphics[j], fog);
            ((Primitive_23de10 *)packet)->words[11] |= 0x8000;
            packet += 3;
        }
        while (j < perInstance) {
            if (effect_vu_transform_vertex((Primitive_23de10 *)packet, &graphics[j], fog)) {
                ((Primitive_23de10 *)packet)->words[11] |= 0x8000;
            }
            ++j;
            packet += 3;
        }
    }
    packet->words[3] = 0;
    packet->words[2] = 14;
    packet->words[1] = 0x10000000;
    packet->words[0] = 0x8001;
    ++packet;
    packet->d[1] = 0x4a;
    packet->d[0] = 0;
    ++packet;
    *cursor = packet;
}

void effect_draw_room_203_special(void)
{
    int result0;

    result0 = room_draw_get_room();
    if (result0 == 0xcb) {
        effect_packet_set_color_only_write(0, 2);
        effect_draw_room_203_quads();
        effect_packet_set_color_only_write(1, 2);
    }
}

void effect_packet_add_texture_upload(Image *tex,Image *pal,unsigned base,unsigned palette)
{
    extern Tag_23e280 effect_billboard_upload_packet[];
    extern Tag_23e280 effect_billboard_texture_states[];
    unsigned char *pixels=(unsigned char*)tex+tex->extra+48;
    unsigned width=tex->w>>(tex->half?1:0);
    unsigned height=tex->h>>tex->half;
    unsigned n,i;
    Tag_23e280 *p=effect_billboard_upload_packet;
    DMA(effect_billboard_upload_packet[0],6);
    p++;
    HEADER(*p,4);
    p++;
    STATE(*p,0x50,COPYREG(base));
    p++;
    STATE(*p,0x51,0);
    p++;
    p->d[1]=0x52;
    p->w[0]=width;
    p->w[1]=height;
    p++;
    STATE(*p,0x53,0);
    p++;
    IMAGE(*p,tex->bytes>>4);
    p++;
    REF(*p,tex->bytes>>4,(unsigned)pixels);
    p++;
    DMA(*p,6);
    p++;
    HEADER(*p,4);
    p++;
    STATE(*p,0x50,COPYREG(palette));
    p++;
    STATE(*p,0x51,0);
    p++;
    p->d[1]=0x52;
    p->w[0]=pal->pw;
    p->w[1]=pal->ph/2;
    p++;
    STATE(*p,0x53,0);
    p++;
    n=pal->data[0]>>5;
    IMAGE(*p,n);
    p++;
    REF(*p,n,(unsigned)((char *)pal+48));
    p++;
    p->q=0;
    p->w[0]=0x60000000;
    for(i=0;i<4;i++,palette+=4) {
        effect_billboard_texture_states[i].d[1]=6;
        effect_billboard_texture_states[i].d[0]=(u64)base|((u64)(tex->w>>6)<<14)|((u64)tex->fmt<<20)|
            ((u64)tex->tw<<26)|((u64)tex->th<<30)|(4ULL<<32)|((u64)palette<<37)|(1ULL<<61);
    }
}

Pkt23 *effect_packet_add_billboard_state(Pkt23 *a0, int a1) {
    extern quad effect_billboard_texture_states[];
    a0->w0[3] = 0;
    a0->w0[2] = 0xe;
    a0->w0[1] = 0x10000000;
    a0->w0[0] = 0x8005;
    a0->d18 = 0x3fULL;
    a0->d10 = 0ULL;
    a0->d28 = 0x47ULL;
    a0->d20 = 0x5801bULL;
    a0->d38 = 0x4eULL;
    a0->d30 = (unsigned long long)(long long)gs_display_get_zbuf_page() | (1ULL << 32) | 0x3a000000ULL;
    a0->d48 = 0x42ULL;
    a0->d40 = (0x40ULL << 32) | 0x48ULL;
    if (a1 < 0) {
        a0->d50 = highlight_texture_get_tex0();
        a0->d58 = 6ULL;
    } else {
        *(quad *)&a0->d50 = effect_billboard_texture_states[a1];
    }
    return a0 + 1;
}

void effect_billboard_load_texture(void)
{
    extern unsigned char effect_billboard_upload_packet[];
    void *p = effect_packet_get_current(2);
    Image *base;
    effect_packet_suspend_direct(p);
    base = (Image *)effect_billboard_texture;
    effect_packet_add_texture_upload(base, (Image *)((unsigned char *)base + base->offset), 0x3440, 0x3400);
    sceVif1PkCall(p, effect_billboard_upload_packet, 0);
    sceVif1PkCnt(p, 0);
    effect_packet_reopen_direct(p);
}

int effect_is_billboard_hidden_by_cutscene(void) {
    int id = cutscene_effect_get_scene();
    float f = cutscene_effect_get_frame();
    if (id != 0x42) {
        return 0;
    }
    if (f >= 2667.0f && f < 4123.0f) {
        return 1;
    }
    return 0;
}

void background_draw_billboards(void)
{
    Index *index = background_get_billboard_data(0);
    Model *asset;
    unsigned char *base;

    if (!index)
        return;
    switch (effect_is_billboard_hidden_by_cutscene()) {
    case 0:
        break;
    default:
        return;
    }
    base = background_get_data(0);
    effect_billboard_load_texture();
    asset = (Model *)(base + index->first);
    for (;;) {
        background_draw_billboard_set(asset, (const char *)base);
        if (!asset->next)
            break;
        asset = (Model *)(base + asset->next);
    }
}

void effect_packet_set_color_only_write(int a0, int a1) {
    Buf *buf = effect_packet_get_current(a1);
    Q *p = buf->ptr;
    p[0].d = 0;
    p[0].c = 0x0e;
    p[0].b = 0x10000000;
    p[0].a = 0x8001;
    if (a0 != 0) {
        *(q128 *)(p + 1) = *gs_display_get_rgb_frame_reg();
        p += 2;
    } else {
        *(q128 *)(p + 1) = *gs_display_get_full_frame_reg();
        p += 2;
    }
    buf->ptr = p;
}

void effect_draw_billboards(void)
{
    effect_packet_set_color_only_write(1, 2);
    background_draw_billboards();
    effect_draw_room_203_special();
    effect_packet_set_color_only_write(0, 2);
}

static inline void put_pair(VectorView *q, u64 low, u64 high)
{
    q->doubleWord[0] = low;
    q->doubleWord[1] = high;
}
/* limit and side are signed in some expressions of the original and unsigned
 * in others, so their declared types are uncertain. */
void effect_draw_beam_blade_trail(unsigned head, const TrailPoint *history)
{
    unsigned i, side;
    int limit;
    VectorView *cursor;
    u64 tag;
    VectorView projection[4], view[4], params;
    int high, low;
    Packet_23e900 *packet = effect_packet_get_current(3);

    cursor = packet->cursor;
    if (head < 16) {
        limit = head + 1;
    } else {
        head &= 15;
        limit = 16;
    }
    if (!battle_is_player_attacking()) {
        low = 0;
        high = 4;
        limit = sh3_int_clamp(limit, low, high);
    }

    effect_calc_depth_fog_params((Vec4 *)&params, (Vec4 *)&effect_beam_blade_trail_tip_color);
    scene_get_world_clip_matrix(view);
    scene_get_world_screen_matrix(projection);
    effect_vu_load_matrices(projection, view);
    sh3_reset_clip();

    cursor->word[3] = 0;
    cursor->word[2] = 14;
    cursor->word[1] = 0x10000000;
    cursor->word[0] = 0x8005;
    (++cursor)->doubleWord[1] = 0x47;
    cursor->doubleWord[0] = 0x50002;
    (++cursor)->doubleWord[1] = 0x4e;
    cursor->doubleWord[0] = (u64)gs_display_get_zbuf_page() | 0x13a000000ULL;
    (++cursor)->doubleWord[1] = 0x42;
    cursor->doubleWord[0] = 0x4000000048ULL;
    (++cursor)->doubleWord[1] = 0x4a;
    cursor->doubleWord[0] = 1;
    ++cursor;
    cursor->doubleWord[0] = highlight_texture_get_tex0();
    cursor->doubleWord[1] = 6;
    tag = (unsigned)limit * 2;
    tag |= 0x302e400000008000ULL;
    put_pair(++cursor, tag, 0x412);
    ++cursor;

    i = 0;
    goto trail_check;
trail_body:
    {
        /* This local only affects address register choice. */
        void *out;

        out = &effect_beam_blade_trail_vertices[0];
        sh3_copy_quad(out, &history[head].position);
        out = &effect_beam_blade_trail_base_vertex[0];
        sh3_copy_quad(out, &history[head].attributes);
    }
    side = 0;
    goto side_check;
side_body:
    if (effect_vu_transform_vertex(cursor, &effect_beam_blade_trail_vertices[(int)side * 3], &params))
        cursor[2].word[3] |= 0x8000;
    ++side;
    cursor += 3;
side_check:
    if ((int)side < 2)
        goto side_body;
    ++i;
    head = (head - 1) & 15;
trail_check:
    if (i < (unsigned)limit)
        goto trail_body;
    packet->cursor = cursor;
}

void effect_set_beam_blade_hit_flash(void) { effect_beam_blade_hit_flash_is_requested = 1; }

/* Signature and global addresses provisional. */  unsigned char effect_is_beam_blade_drawn(void) { return *(unsigned char *)0x1f2f960; }

void effect_draw_beam_blade(unsigned int index)
{
    extern Matrix_23eb70 effect_beam_blade_matrix;
    extern const VectorView effect_gunshot_light_settings;
    Matrix_23eb70 view;
    VectorView origin, tip, direction, middle, range, color;
    float distance = player_weapon_get_beam_length();
    VectorView *tipAddress;

    {
        const void *src;

        /* This local only affects address register choice. */
        src = &effect_beam_blade_quad_extents;
        sh3_scale_xyzw(src, &middle, 0.0025f * distance);
    }
    effect_beam_blade_quad_vertices[3].axis[0] = middle.axis[0];
    effect_beam_blade_quad_vertices[0].axis[0] = -middle.axis[0];
    effect_beam_blade_quad_vertices[0].axis[1] = middle.axis[1];
    effect_beam_blade_quad_vertices[3].axis[1] = middle.axis[1];
    effect_beam_blade_quad_vertices[6].axis[0] = -middle.axis[2];
    effect_beam_blade_quad_vertices[9].axis[0] = middle.axis[2];
    effect_beam_blade_quad_vertices[6].axis[1] = middle.axis[3];
    effect_beam_blade_quad_vertices[9].axis[1] = middle.axis[3];

    sh3_vu_identity4(&effect_beam_blade_matrix);
    scene_get_view_matrix(&view);
    player_weapon_get_point(&origin, &direction, 1);
    sh3_scale_xyzw(&direction, &middle, distance);
    sh3_vu_add4(tipAddress = &tip, &middle, &origin);
    sh3_transform_vector(&middle, &view, &effect_beam_blade_matrix.column[1]);
    if (sh3_fpu_dot3(effect_beam_blade_matrix.column[1].axis, view.column[1].axis) < 0.0f)
        effect_beam_blade_matrix.column[2].axis[2] *= -1.0f;

    {
        const void *b;
        const void *a;

        /* This assignment order only affects address register choice. */
        a = &effect_beam_blade_matrix.column[1];
        b = &effect_beam_blade_matrix.column[2];
        sh3_cross3(&effect_beam_blade_matrix.column[0], a, b);
    }
    sh3_vu_normalize3(&effect_beam_blade_matrix.column[0], &effect_beam_blade_matrix.column[0]);
    sh3_vu_normalize3(&effect_beam_blade_matrix.column[1], &effect_beam_blade_matrix.column[1]);

    sh3_vu_add4(&middle, tipAddress, &origin);
    sh3_scale_xyzw(&middle, &middle, 0.5f);
    effect_draw_oriented_billboards((const Vector_23db30 *)&middle, (const Primitive *)effect_beam_blade_quad_vertices, 1, 5, 200.0f);

    sh3_transfer_quad(tipAddress, &effect_beam_blade_trail_history[index & 15].position);
    sh3_transfer_quad(&origin, &effect_beam_blade_trail_history[index & 15].attributes);
    if (!(distance <= 0.05f)) {
        int randomColor;
        effect_draw_beam_blade_trail(index, (const TrailPoint *)effect_beam_blade_trail_history);
        randomColor = effect_beam_blade_hit_flash_is_requested;
        effect_beam_blade_was_drawn = 1;
        if (randomColor) {
            float brightness = 0.2f + math_random_float();
            sh3_scale_xyzw(&effect_gunshot_light_settings, &color, brightness);
            sh3_vu_add4(&color, &color, &effect_beam_blade_light_color);
        } else {
            sh3_transfer_quad(&effect_beam_blade_light_color, &color);
        }
        sh3_scale_xyzw(&effect_beam_blade_light_range, &range, 0.0025f * distance);
        light_add_point_world(&color, &range, &middle, 0x400);
    }
    effect_beam_blade_hit_flash_is_requested = 0;
}

void effect_update_beam_blade(void) {
    effect_beam_blade_was_drawn_alt = 0;
    if (global_flag_is_set(5) != 0) {
        effect_beam_blade_trail_index = 0;
        return;
    }
    if (player_get_weapon() != 9) {
        effect_beam_blade_trail_index = 0;
        return;
    }
    if (screen_filter_get_mode() == 0) {
        effect_draw_beam_blade(effect_beam_blade_trail_index++);
    } else {
        effect_packet_set_color_only_write(1, 3);
        effect_draw_beam_blade(effect_beam_blade_trail_index++);
        effect_packet_set_color_only_write(0, 3);
    }
}
