/* effect/light_lens_flare: 0x00239890 to 0x0023c8d0. The grouping is well supported. */

#include "basic.h"
#include "vector.h"
#include "ps2-helpers/ee-fence-v1.h"
#include "game/effect/light_lens_flare.h"
#include "game/camera/camera_modes.h"
#include "game/camera/view_matrix.h"
#include "game/cutscene/cutscene_screen_effects.h"
#include "game/graphics/dma_server.h"
#include "game/graphics/gs_display.h"
#include "game/lighting/flashlight.h"
#include "game/save/game_data.h"
#include "game/stage/scene_environment.h"
#include "game/unknown/unknown_002fe1e0.h"

typedef struct Params Params;
typedef struct Obj Obj;

/* VIF setup and a GIF packed register-write tag followed by five GS writes. */

typedef union {
    __int128 alignment;
    struct {
        u64 loops : 15;
        u64 end : 1;
        u64 reserved : 44;
        u64 registers : 4;
        u64 descriptor : 4;
        u64 padding : 60;
    } fields;
} GifTag;
typedef struct { u64 value, reg; } GsWrite;
typedef struct {
    unsigned int vif[4];
    GifTag tag;
    GsWrite writes[5];
} Packet;
typedef union {
    __int128 q;
    u64 d[2];
    unsigned short h[8];
    unsigned char b[16];
    struct { unsigned width:12; unsigned:20; unsigned height:12; } size;
} QuadView;
#define CHCR (*(volatile unsigned *)0x10009000)
#define MADR (*(volatile unsigned *)0x10009010)
#define QWC (*(volatile unsigned *)0x10009020)
#define STATUS (*(volatile unsigned *)0x10003c00)
#define FIFO (*(volatile __int128 *)0x10005000)
#define CSR (*(volatile u64 *)0x12001000)
#define DIR (*(volatile u64 *)0x12001040)
#define ADDRESS(p) do { \
    if(((unsigned)(p)&0x70000000)==0x70000000) \
        MADR=((unsigned)(p)&0xfffffff)|0x80000000; \
    else MADR=(unsigned)(p)&0xfffffff; \
} while(0)
#define SIZE(bytes,align,full) do { \
    int amount=(bytes); \
    tail=amount&15; \
    count=(amount>>4)&~7; \
    left=(amount>>4)&7; \
    if(!tail){ rows=height; discard=0; } \
    else { rows=(height+(align)-1)&-(align); discard=(full)-count-left-1; } \
} while(0)
/* 8-row formats. The unsigned quadword count and rounded height are inferred
 * from the original's register choice; the values are never negative. */
#define SIZE8(bytes,full) do { \
    int amount=(bytes); \
    unsigned quads; \
    tail=amount&15; \
    quads=amount>>4; \
    left=quads&7; \
    count=quads&~7; \
    if(!tail){ rows=height; discard=0; } \
    else { unsigned rounded=height+7; rows=rounded&~7; discard=(full)-count-left-1; } \
} while(0)
/* Asset table offset and descriptor fields inferred from 0023a120. */
typedef struct { unsigned char header[4]; unsigned short flag; char data[42]; void *handle; int reserved[3]; } Data;
typedef struct { int data[5]; int offset; } Source;
typedef struct Table Table;
typedef struct { int x,y,z,w; } IntVec;

typedef union { __int128 quad; u64 d[2]; } Tag;
struct Params {
    float data[2];
    float main_shown_brightness;
    float extra;
    float x;
    float y;
    float distance;
    float field1c;
    float theta;
    float phi;
    float field28[2];
    int sx;
    int sy;
    int z;
    int field3c;
};
/* Packet field names and callback types are inferred. */
typedef struct Packet_23a950 Packet_23a950;
typedef union { unsigned long long halves[2]; __int128 word; } Tag_23a950;
typedef struct { int first, result; int other[6]; } Stream;
typedef struct { Vec4 pair[7][2]; } UV;
typedef struct { float v[7]; } Scales;
typedef struct { int v[7]; } Indices;
typedef struct { IntVec v[7]; } Colors;
typedef struct { __int128 tag, extra; } EndTag;
#define CAP() \
    if (c.x > 255) c.x = 255; \
    if (c.y > 255) c.y = 255; \
    if (c.z > 255) c.z = 255
#define DIM() \
    if (i) { c.x *= lens_flare_second_color_scale; c.y *= lens_flare_second_color_scale; c.z *= lens_flare_second_color_scale; }
#define X(amount) ((int)(sx * (16.0f * (amount))))
#define Y(amount) ((int)(512.0f * (sy * (16.0f * (amount))) / 448.0f))
#define RECT(dx, dy, r) \
    p[0].x = l->sx - X(-(dx) + (r)); \
    p[0].y = l->sy - Y(-(dy) + (r)); \
    p[1].x = l->sx + X((dx) + (r)); \
    p[1].y = l->sy + Y((dy) + (r))
#define XR(r) ((int)(16.0f * (r) * sx))
#define YR(r) ((int)(512.0f * (16.0f * (r) * sy) / 448.0f))
/* Rotate the four corners and draw. Factor order varies between corners only for register choice. */
#define STAR(sn, co) { \
    p[0].x = l->sx + X(x0 * co - y0 * sn); \
    p[0].y = l->sy + Y(x0 * sn + y0 * co); \
    p[1].x = l->sx + X(x1 * co - y0 * sn); \
    p[1].y = l->sy + Y(x1 * sn + co * y0); \
    p[2].x = l->sx + X(co * x0 - y1 * sn); \
    p[2].y = l->sy + Y(sn * x0 + y1 * co); \
    p[3].x = l->sx + X(co * x1 - sn * y1); \
    p[3].y = l->sy + Y(x1 * sn + co * y1); \
    lens_flare_draw_quad(stream, c, p[0], p[1], p[2], p[3], uv.pair[4][0], uv.pair[4][1], uv.pair[5][0], uv.pair[5][1]); \
}
typedef struct {
    unsigned char pad0[3];
    unsigned char active;
    char pad4[0x2c];
    int x, y, depth;
} Sample;

struct Obj {
    unsigned char inactive;
    unsigned char reserved0;
    unsigned char was_updated;
    unsigned char f3;
    float target_brightness;
    char reserved08[0x8];
    float f10;
    float f14;
    float depth;
    char reserved1c[0x8];
    float f24;
    unsigned char pad28[8];
    union { Vec4 point; int words[4]; } projected;
};

typedef struct {
    unsigned char pad0[0x20];
    unsigned char lamp_position[0x10];
} Slot;

struct S { char x,pad[63]; };
/* Indexed projection and draw records. Field roles are provisional. */
typedef struct { unsigned char data[48]; } Projection;

extern void *memset(void *, int, unsigned);
extern unsigned sceGsPutIMR(unsigned);
extern unsigned sceGsGetIMR(void);
extern void sceVif1PkInit(Stream *, void *);
extern void sceVif1PkTerminate(Stream *);
extern void sceVif1PkCnt(Stream *, int);
extern void sceVif1PkEnd(Stream *, int);
extern void sceVif1PkOpenDirectCode(Stream *, int);
extern void sceVif1PkCloseDirectCode(Stream *);
extern void sceVif1PkOpenGifTag(void *, __int128);
extern void sceVif1PkCloseGifTag(void *);
extern void sceVif1PkAddCode(Stream *, int);
extern void sceVif1PkAddGsData(void *,u64);
extern void sceVif1PkAddGsAD(void *, int, unsigned long long);
extern void sceVu0ApplyMatrix(void *, void *, void *);
extern void sceVu0OuterProduct(Vec4 *, Vec4 *, Vec4 *);
extern float sceVu0InnerProduct(Vec4 *, Vec4 *);
extern void sceVu0Normalize(Vec4 *, Vec4 *);
extern void sceVu0RotTransPers(void *, void *, void *, int);
extern float cosf(float);
extern float sinf(float);
extern float atan2f(float, float);
extern void *texture_create(Source *, char *, Data *, unsigned short);
extern void *texture_get_register_entry(Table *, int, int);
extern int texture_upload(void *, int, int *, int *);
extern int transfer_channel_queue_packet(void *, int, int);
extern unsigned long long *gs_display_get_rgb_frame_reg(void);
extern unsigned long long *gs_display_get_full_frame_reg(void);
extern int lens_flare_build_capture_packet(Packet *packet, short base, short stride, short format, short x, short y, short width, short height);
extern unsigned lens_flare_read_back_image(QuadView *packet,QuadView *dst);
extern void lens_flare_draw_quad(void *s, IntVec color, IntVec p0, IntVec p1, IntVec p2, IntVec p3, Vec4 t0, Vec4 t1, Vec4 t2, Vec4 t3);
extern void lens_flare_draw_ghost(void *s, Params *p, Vec4 *c, IntVec *rgb, Vec4 uv0, Vec4 uv1, int depth, float size, float mix);
extern void lens_flare_set_draw_registers(Packet_23a950 *packet);
extern int lens_flare_build_packet(int overlay, Params *l, Vec4 *bounds, int unused4);
extern void lens_flare_draw_sprite(void *s, IntVec color, IntVec p0, IntVec p1, Vec4 t0, Vec4 t1);
extern int lens_flare_is_visible(const Sample *sample);
extern void lens_flare_project_light(Obj *obj, Vec4 *rect, int idx);
static float lens_flare_sample_curve(const float *samples, int count, float time, float first, float last);
extern float lens_flare_update_cutscene_lamp(Projection *, int);
extern QuadView lens_flare_path3_unmask_code;
extern float lens_flare_intensity_scale;
extern float lens_flare_intensity_scale;
extern Tag lens_flare_quad_giftag;
extern float lens_flare_glow_min_luminance;
extern UV lens_flare_sprite_uv_table;
extern Scales lens_flare_ghost_position_table;
extern Scales lens_flare_ghost_size_table;
extern Indices lens_flare_ghost_sprite_index_table;
extern Colors lens_flare_ghost_color_table;
extern unsigned short lens_flare_glow_depth_offset;
extern float lens_flare_star_angle_table[];
extern float lens_flare_streak_angle_table[];
extern EndTag lens_flare_restore_registers_tag;
extern Tag lens_flare_sprite_giftag;
extern char lens_flare_empty_dma_packet[];
extern int lens_flare_visible_delay_frames;
extern const float lens_flare_brightness_by_intensity_table[];
extern const float lens_flare_brightness_by_distance_table[];
extern const float lens_flare_brightness_by_angle_table[];
extern unsigned char lens_flare_texture_image[];
extern unsigned int inventory_owned_items_32;
extern float lens_flare_halo_radius;
extern int lens_flare_halo_radius_alt;
extern char lens_flare_packet_buffer[];
extern short lens_flare_unoccluded_frame_count;
extern short lens_flare_light_is_visible;
extern int lens_flare_occlusion_depth_margin;
extern float lens_flare_second_color_scale;
extern float lens_flare_screen_center_y;
extern float lens_flare_screen_width;
extern float lens_flare_screen_height;
extern Projection lens_flare_lamps[];
extern Slot lens_flare_lamps_alt[];
extern char lens_flare_main_lamp_direction[];
extern char lens_flare_main_lamp_position[];
extern char lens_flare_view_states_alt[];
extern float lens_flare_main_target_brightness;
extern int lens_flare_main_shown_brightness_alt;
extern signed char lens_flare_second_is_disabled;
extern signed char lens_flare_second_was_updated;
extern int lens_flare_second_shown_brightness;
extern Data lens_flare_texture;
extern int lens_flare_texture_transfer_id;
extern int lens_flare_texture_channel;
extern Table *lens_flare_texture_handle;
extern float sqrtf(float);

int lens_flare_build_capture_packet(Packet *packet, short base, short stride, short format,
                 short x, short y, short width, short height)
{
    u64 bitblt = ((u64)format << 24) | ((u64)base | ((u64)stride << 16));
    u64 position = (u64)x | ((u64)y << 16);
    u64 size = (u64)width | ((u64)height << 32);

    packet->vif[0] = 0;
    packet->vif[1] = 0;
    packet->vif[2] = 0x13000000;
    packet->vif[3] = 0x50000006;

    packet->tag.alignment = 0;
    packet->tag.fields.loops = 5;
    packet->tag.fields.end = 1;
    packet->tag.fields.registers = 1;
    packet->tag.fields.descriptor = 0xe;

    packet->writes[0].value = bitblt;
    packet->writes[0].reg = 0x50;
    packet->writes[1].value = position;
    packet->writes[1].reg = 0x51;
    packet->writes[2].value = size;
    packet->writes[2].reg = 0x52;
    packet->writes[3].value = 0;
    packet->writes[3].reg = 0x61;
    packet->writes[4].value = 1;
    packet->writes[4].reg = 0x53;
    sh3_load_fence();
    return 7;
}

unsigned lens_flare_read_back_image(QuadView *packet,QuadView *dst)
{
    int count,discard,left,tail;
    int height,rows,width,format,i;
    unsigned saved;
    QuadView last;
    height=packet[4].size.height;
    width=packet[4].size.width;
    format=packet[2].b[3]&63;
    switch(format){
    case 0: case 48:
        SIZE(width*height*4,4,width*rows>>2);
        break;
    case 1: case 49:
        SIZE(width*height*3,16,width*rows*3>>4);
        break;
    case 2: case 10: case 50: case 58:
        SIZE8(width*height*2,width*rows>>3);
        break;
    case 19: case 27:
        SIZE8(width*height,width*rows>>4);
        break;
    case 20: case 36: case 44:
        SIZE8(width*height>>1,width*rows>>5);
        break;
    }
    if(tail) *(u64 *)((unsigned)&packet[4]|0x20000000)=(u64)(unsigned short)width|((u64)rows<<32);
    dma_server_wait(2,0,1);
    dma_server_wait(1,0,1);
    saved=sceGsPutIMR(sceGsGetIMR()|0x200);
    CSR=2;
    QWC=7;
    ADDRESS(packet);
    CHCR=0x101;
    while(CHCR&0x100) {}
    while(!(CSR&2)) {}
    STATUS=0x800000;
    DIR=1;
    QWC=count;
    ADDRESS(dst);
    CHCR=0x100;
    while(CHCR&0x100) {}
    for(i=0;i<left;i++) dst[count+i].q=FIFO;
    if(tail){
        *(volatile __int128 *)&last=FIFO;
        for(i=0;i<tail;i++) dst[count+left].b[i]=last.b[i];
        for(i=0;i<discard;i++) *(volatile __int128 *)&last=FIFO;
    }
    STATUS=0;
    DIR=0;
    saved=sceGsPutIMR(saved);
    CSR=2;
    FIFO=lens_flare_path3_unmask_code.q;
    CHCR=0x45;
    return saved;
}

/* Signature and global addresses provisional. */  void lens_flare_set_intensity_scale(float x) { *(float *)0x38a3e0 = x; }

void lens_flare_init_texture(void)
{
    Source *source;
    char *body;
    memset(&lens_flare_texture, 0, sizeof(Data));
    source = (Source *)lens_flare_texture_image;
    body = (char *)source + source->offset;
    lens_flare_texture.flag = 0xef04;
    lens_flare_texture.handle = texture_create(source, body, &lens_flare_texture, lens_flare_texture.flag);
}

void lens_flare_upload_texture(void)
{
    extern __int128 lens_flare_texture_register;
    texture_upload(lens_flare_texture_handle, 0, &lens_flare_texture_transfer_id, &lens_flare_texture_channel);
    lens_flare_texture_register = *(const __int128 *)texture_get_register_entry(lens_flare_texture_handle, 0, 1);
}

void lens_flare_queue_draw(int arg0)
{
    int value0;
    int value1;

    value0 = lens_flare_texture_transfer_id;
    value1 = lens_flare_texture_channel;
    transfer_channel_queue_packet((void *)arg0, value0, value1);
}

void lens_flare_draw_quad(void *s, IntVec color, IntVec p0, IntVec p1, IntVec p2, IntVec p3, Vec4 t0, Vec4 t1, Vec4 t2, Vec4 t3)
{
    extern u64 lens_flare_texture_register;
    Tag tag = lens_flare_quad_giftag;
    volatile FloatBits q;
    u64 rgba;
    q.f = 1.0f;
    sceVif1PkOpenGifTag(s,tag.quad);
    sceVif1PkAddGsData(s,0x5c);
    sceVif1PkAddGsData(s,lens_flare_texture_register);
    {
        FloatBits u,v;
        float scale = q.f;
        v.f = t0.y * scale;
        u.f = t0.x * scale;
        sceVif1PkAddGsData(s,(u64)u.bits | ((u64)v.bits << 32));
        rgba = (u64)color.x | ((u64)color.y << 8) | ((u64)color.z << 16) | (128ULL << 24);
        sceVif1PkAddGsData(s,((u64)q.bits << 32) | rgba);
        sceVif1PkAddGsData(s,((u64)p0.z << 32) | ((u64)p0.x | ((u64)p0.y << 16)));
    }
    {
        FloatBits u,v;
        float scale = q.f;
        v.f = t1.y * scale;
        u.f = t1.x * scale;
        sceVif1PkAddGsData(s,(u64)u.bits | ((u64)v.bits << 32));
        sceVif1PkAddGsData(s,((u64)q.bits << 32) | rgba);
        sceVif1PkAddGsData(s,((u64)p1.z << 32) | ((u64)p1.x | ((u64)p1.y << 16)));
    }
    {
        FloatBits u,v;
        float scale = q.f;
        v.f = t2.y * scale;
        u.f = t2.x * scale;
        sceVif1PkAddGsData(s,(u64)u.bits | ((u64)v.bits << 32));
        sceVif1PkAddGsData(s,((u64)q.bits << 32) | rgba);
        sceVif1PkAddGsData(s,((u64)p2.z << 32) | ((u64)p2.x | ((u64)p2.y << 16)));
    }
    {
        FloatBits u,v;
        float scale = q.f;
        v.f = t3.y * scale;
        u.f = t3.x * scale;
        sceVif1PkAddGsData(s,(u64)u.bits | ((u64)v.bits << 32));
        sceVif1PkAddGsData(s,((u64)q.bits << 32) | rgba);
        sceVif1PkAddGsData(s,((u64)p3.z << 32) | ((u64)p3.x | ((u64)p3.y << 16)));
    }
    sceVif1PkCloseGifTag(s);
}

void lens_flare_draw_ghost(void *s, Params *p, Vec4 *c, IntVec *rgb, Vec4 uv0, Vec4 uv1, int depth, float size, float mix)
{
    /* 0023aa20 passes this same four-corner layout to 0023a1a0,
       then uses the first two slots for 0023bdd0. Capacity inferred. */
    IntVec color, corners[4];
    float sx = scene_get_screen_scale_x();
    float sy = scene_get_screen_scale_y();
    float radius, light = p->main_shown_brightness;
    color.x = rgb->x * light;
    color.y = rgb->y * light;
    color.z = rgb->z * light;
    if (color.x > 255) color.x = 255;
    if (color.y > 255) color.y = 255;
    if (color.z > 255) color.z = 255;
    radius = size * ((3.0f + p->main_shown_brightness) / 4.0f);
    corners[0].x = 16.0f * (c->x + mix * (p->x - c->x) - radius * sx);
    corners[0].y = 16.0f * (c->y + mix * (p->y - c->y) - radius * sy);
    corners[1].x = 16.0f * (c->x + mix * (p->x - c->x) + radius * sx);
    corners[1].y = 16.0f * (c->y + mix * (p->y - c->y) + radius * sy);
    corners[0].z = corners[1].z = depth & 0xffff;
    lens_flare_draw_sprite(s,color,corners[0],corners[1],uv0,uv1);
}

void lens_flare_load_screen_rect(void)
{
    extern float lens_flare_screen_rect;
    lens_flare_screen_rect = scene_get_screen_center_x();
    lens_flare_screen_center_y = scene_get_screen_center_y();
    lens_flare_screen_width = scene_get_screen_width();
    lens_flare_screen_height = scene_get_screen_height();
}

void *lens_flare_draw_flashlight(void)
{
    extern unsigned char lens_flare_view_states;
    extern unsigned char lens_flare_main_was_updated;
    extern volatile float lens_flare_main_shown_brightness;
    extern unsigned char lens_flare_screen_rect[];
    extern int lens_flare_build_packet(int, void *, void *, int);
    int active;
    int pending;
    float adjustment, delta;

    (void)*(volatile unsigned int *)0x10000000;
    lens_flare_upload_texture();
    lens_flare_update(0, 0, 0, lens_flare_intensity_scale);

    pending = lens_flare_main_was_updated;
    lens_flare_intensity_scale = 1.0f;
    if (pending == 0)
        return 0;
    lens_flare_main_was_updated = 0;
    if (lens_flare_view_states != 0)
        return 0;
    if (!flashlight_is_on() || flashlight_get_color_luminance() <= 0.01f)
        return 0;

    active = lens_flare_is_visible((const Sample *)&lens_flare_view_states);
    if (active != 0)
        delta = lens_flare_main_target_brightness - lens_flare_main_shown_brightness;
    else
        delta = -lens_flare_main_shown_brightness;
    adjustment = 0.3f;
    adjustment *= delta;
    lens_flare_main_shown_brightness += adjustment;
    if (!lens_flare_is_camera_continuous()) {
        active = 0;
        lens_flare_main_shown_brightness = 0.0f;
    }
    return (void *)(lens_flare_build_packet(active, &lens_flare_view_states, lens_flare_screen_rect, 0));
}

/* SH3_RODATA 0x0038a400 */
static const Tag_23a950 initial = { { 0x1000000000008000ULL, 0xeULL } };
void lens_flare_set_draw_registers(Packet_23a950 *packet)
{
    Tag_23a950 tag = initial;
    sceVif1PkOpenGifTag(packet, tag.word);
    sceVif1PkAddGsAD(packet, 0x3f, 0);
    sceVif1PkAddGsAD(packet, 0x42, 0x8000000048ULL);
    sceVif1PkAddGsAD(packet, 0x47, 0x50000);
    sceVif1PkAddGsAD(packet, 0x4e, gs_display_get_zbuf_page() | 0x13a000000ULL);
    sceVif1PkAddGsAD(packet, 0x4c, *gs_display_get_rgb_frame_reg());
    sceVif1PkCloseGifTag(packet);
}

int lens_flare_build_packet(int overlay, Params *l, Vec4 *bounds, int unused4)
{
    int i, drawn;
    float sx = scene_get_screen_scale_x();
    float sy = scene_get_screen_scale_y();
    IntVec c, p[4];
    UV uv = lens_flare_sprite_uv_table;
    Stream s;
    Stream *stream;
    Scales mix = lens_flare_ghost_position_table, size = lens_flare_ghost_size_table;
    Indices index = lens_flare_ghost_sprite_index_table;
    Colors colors = lens_flare_ghost_color_table;

    stream = &s;
    sceVif1PkInit(stream, lens_flare_packet_buffer);
    sceVif1PkCnt(stream, 0);
    sceVif1PkAddCode(stream, 0x11000000);
    sceVif1PkOpenDirectCode(stream, 0);
    lens_flare_load_screen_rect();
    drawn = 0;
    for (i = 0; i < 1; i++, l++) {
        int j1, j3;
        float ax, ay, b1, a1, s1, phase, s2, spread, radius, y0, x0, x1, y1, b2, a2, t2, c1, dx, dy, r, t;

        if (l->x < bounds->x - bounds->z || l->x > bounds->x + bounds->z ||
            l->y < bounds->y - bounds->w || l->y > bounds->y + bounds->w)
            continue;
        drawn = 1;
        radius = 128.0f - sqrtf(1.5f * l->distance);
        if (radius < 0.0f) radius = 0.0f;
        lens_flare_set_draw_registers((Packet_23a950 *)stream);
        ax = sinf(l->theta) * cosf(l->theta);
        ay = sinf(l->phi) * sinf(l->theta);
        if (!(flashlight_get_color_luminance() < lens_flare_glow_min_luminance)) {
            dx = 5.0f * ax;
            dy = 5.0f * ay;
            t = 0.25f * (3.0f + l->main_shown_brightness);
            c.x = 40.0f * t;
            c.y = 40.0f * t;
            c.z = 38.0f * t;
            CAP();
            DIM();
            if (overlay || i) r = radius * (0.25f * (2.0f + l->main_shown_brightness));
            else r = l->z * (3.5f * (radius * (0.25f * (2.0f + l->main_shown_brightness)))) / 65536.0f;
            RECT(dx, dy, r);
            p[0].w = p[1].w = p[2].w = p[3].w = 1;
            if (overlay || i) p[0].z = p[1].z = 0xfffc;
            else if (l->phi > 1.57079637f) p[0].z = p[1].z = l->z + lens_flare_glow_depth_offset;
            else p[0].z = p[1].z = l->z;
            lens_flare_draw_sprite((void *)stream, c, p[0], p[1], uv.pair[0][0], uv.pair[0][1]);
            c.x = c.y = c.z = 32;
            DIM();
            p[0].x = l->sx - (int)(176.0f * sx);
            p[0].y = l->sy - (int)(512.0f * (176.0f * sy) / 448.0f);
            p[1].x = l->sx + (int)(176.0f * sx);
            p[1].y = l->sy + (int)(512.0f * (176.0f * sy) / 448.0f);
            if (overlay || i) p[0].z = p[1].z = 0xfffc;
            else if (l->phi > 1.57079637f) p[0].z = p[1].z = l->z;
            else p[0].z = p[1].z = l->z;
            lens_flare_draw_sprite((void *)stream, c, p[0], p[1], uv.pair[0][0], uv.pair[0][1]);
            dx = 9.0f * ax;
            dy = 9.0f * ay;
            t = 1.0f > 2.0f * l->main_shown_brightness ? 2.0f * l->main_shown_brightness : 1.0f;

            c.z = c.y = c.x = 40.0f * t;
            CAP();
            DIM();
            r = 2.0f * ((0.5f * radius) * ((3.0f + l->main_shown_brightness) / 4.0f));
            RECT(dx, dy, r);
            p[0].z = p[1].z = 0xfffc;
            lens_flare_draw_sprite((void *)stream, c, p[0], p[1], uv.pair[1][0], uv.pair[1][1]);
        }
        if (l->main_shown_brightness <= 0.001f || i) continue;
        dx = 0.061f * radius;
        dy = 0.03f * radius;
        b1 = 1.04719758f + (0.006136f * (l->x + l->y) + 0.5f * -l->phi);
        x0 = -dx;
        y0 = -dy;
        x1 = radius - dx;
        y1 = radius - dy;
        for (j1 = 0; j1 < 4; j1++) {
            a1 = b1 + lens_flare_star_angle_table[j1];
            s1 = sinf(a1);
            c1 = cosf(a1);
            p[0].z = p[1].z = p[2].z = p[3].z = 0xfffa;
            t = l->main_shown_brightness;
            c.z = c.y = c.x = 28.0f * t;
            CAP();
            STAR(s1, c1);
        }
        j1 = 0; /* set before the base angle only for load order */
        b2 = 1.04719758f + (-l->phi / 2.0f + 0.006136f * (l->x + l->y));
        phase = 0.006136f * l->distance + 0.024544f * (l->x + l->y);
        for (; j1 < 12; j1++) {
            a2 = b2 + lens_flare_streak_angle_table[j1];
            spread = 0.85f + cosf(a2 - l->theta);
            t2 = spread * (0.5f * (0.5f + cosf(12.0f * a2 + phase)));
            t2 = 0.75f > t2 ? t2 : 0.75f;
            s2 = sinf(a2);
            c1 = cosf(a2);
            p[0].z = p[1].z = p[2].z = p[3].z = 0xfffc;
            c.z = c.y = c.x = 16.0f * (l->main_shown_brightness * t2);
            CAP();
            STAR(s2, c1);
        }
        for (j3 = 0; j3 < 6; j3++)
            lens_flare_draw_ghost((void *)stream, l, bounds, &colors.v[j3], uv.pair[index.v[j3]][0], uv.pair[index.v[j3]][1],
                         0xfffc, size.v[j3], mix.v[j3]);
        t = l->main_shown_brightness;
        c.z = c.y = c.x = 32.0f * t;
        CAP();
        lens_flare_halo_radius = r = 160.0f - sqrtf(2.0f * l->distance);
        p[0].x = l->sx - XR(r);
        p[0].y = l->sy - YR(r);
        p[1].x = l->sx + XR(r);
        p[1].y = l->sy + YR(r);
        p[0].z = p[1].z = 0xfffc;
        lens_flare_draw_sprite((void *)stream, c, p[0], p[1], uv.pair[0][0], uv.pair[0][1]);
        t = l->main_shown_brightness;
        c.x = 64.0f * t;
        c.y = 24.0f * t;
        c.z = 94.0f * t;
        CAP();
        p[0].x = l->sx - (int)(160.0f * sx);
        p[0].y = l->sy - (int)(512.0f * (160.0f * sy) / 448.0f);
        p[1].x = l->sx + (int)(160.0f * sx);
        p[1].y = l->sy + (int)(512.0f * (160.0f * sy) / 448.0f);
        p[0].z = p[1].z = 0xfffc;
        lens_flare_draw_sprite((void *)stream, c, p[0], p[1], uv.pair[0][0], uv.pair[0][1]);
    }
    if (drawn) {
        EndTag tag = lens_flare_restore_registers_tag;
        sceVif1PkOpenGifTag(stream, tag.tag);
        sceVif1PkAddGsAD(stream, 0x4e, (unsigned long long)gs_display_get_zbuf_page() | 0x3a000000);
        sceVif1PkAddGsAD(stream, 0x4c, *gs_display_get_full_frame_reg());
        sceVif1PkCloseGifTag(stream);
        sceVif1PkCloseDirectCode(stream);
        sceVif1PkEnd(stream, 0);
        sceVif1PkTerminate(stream);
        return stream->result;
    }
    return 0;
}

void lens_flare_draw_sprite(void *s, IntVec color, IntVec p0, IntVec p1, Vec4 t0, Vec4 t1)
{
    extern u64 lens_flare_texture_register;
    Tag tag = lens_flare_sprite_giftag;
    volatile FloatBits q;
    u64 rgba;
    q.f = 1.0f;
    sceVif1PkOpenGifTag(s,tag.quad);
    sceVif1PkAddGsData(s,0xde);
    sceVif1PkAddGsData(s,lens_flare_texture_register);
    {
        FloatBits u,v;
        float scale = q.f;
        v.f = t0.y * scale;
        u.f = t0.x * scale;
        sceVif1PkAddGsData(s,(u64)u.bits | ((u64)v.bits << 32));
        rgba = (u64)color.x | ((u64)color.y << 8) | ((u64)color.z << 16) | (128ULL << 24);
        sceVif1PkAddGsData(s,((u64)q.bits << 32) | rgba);
        sceVif1PkAddGsData(s,((u64)p0.z << 32) | ((u64)p0.x | ((u64)p0.y << 16)));
    }
    {
        FloatBits u,v;
        float scale = q.f;
        v.f = t1.y * scale;
        u.f = t1.x * scale;
        sceVif1PkAddGsData(s,(u64)u.bits | ((u64)v.bits << 32));
        sceVif1PkAddGsData(s,((u64)q.bits << 32) | rgba);
        sceVif1PkAddGsData(s,((u64)p1.z << 32) | ((u64)p1.x | ((u64)p1.y << 16)));
    }
    sceVif1PkCloseGifTag(s);
}

void lens_flare_draw(void) {
    char *s;

    lens_flare_halo_radius_alt = 0;
    if (flashlight_is_on() == 0 || flashlight_get_color_luminance() <= 0.01f) {
        flashlight_get_shown_lamp(lens_flare_main_lamp_position, lens_flare_main_lamp_direction);
        lens_flare_update(0, 0, 0, lens_flare_intensity_scale);
        lens_flare_is_visible((Sample *)lens_flare_view_states_alt);
        lens_flare_main_shown_brightness_alt = 0;
    } else {
        s = lens_flare_draw_flashlight();
        if (s != 0) {
            lens_flare_queue_draw((int)s);
        } else {
            lens_flare_queue_draw((int)lens_flare_empty_dma_packet);
        }
    }
}

void lens_flare_refresh_screen_rect(void)
{
    extern float lens_flare_screen_rect;
    lens_flare_screen_rect = scene_get_screen_center_x();
    lens_flare_screen_center_y = scene_get_screen_center_y();
    lens_flare_screen_width = scene_get_screen_width();
    lens_flare_screen_height = scene_get_screen_height();
}

int lens_flare_is_camera_continuous(void)
{
    int result0;

    result0 = camera_is_last_motion_continuous();
    return (result0 != 0);
}

int lens_flare_is_visible(const Sample *sample)
{
    void *request = (void *)0x70000000;
    void *buffer = (void *)0x70002000;
    unsigned short pixel;
    int threshold;
    int result;

    if (!sample->active)
        return 0;

    lens_flare_build_capture_packet(request, (short)(gs_display_get_zbuf_page() << 5), 8, 0x3a,
                  (short)((sample->x >> 4) - 0x700),
                  (short)((sample->y >> 4) - 0x700), 1, 64);
    lens_flare_read_back_image(request, buffer);
    pixel = *(const volatile unsigned short *)buffer;
    threshold = pixel;
    threshold += lens_flare_occlusion_depth_margin;
    if (threshold > sample->depth)
        goto reset;
    {
        int count = lens_flare_unoccluded_frame_count;
        if (lens_flare_visible_delay_frames < count) {
            lens_flare_light_is_visible = 1;
            return 1;
        }
        lens_flare_light_is_visible = 0;
        lens_flare_unoccluded_frame_count = count + 1;
        return 0;
    }
reset:
    result = 0;
    lens_flare_unoccluded_frame_count = result;
    lens_flare_light_is_visible = result;
    return result;
}

static inline unsigned char checkVisibility(Obj *obj, Vec4 *rect)
{
    int vis = 1;
    if (obj->f10 < rect->x - rect->z / 2.0f)
        vis = 0;
    if (vis) {
        vis = 1;
        if (!(obj->f10 <= rect->x + rect->z / 2.0f))
            vis = 0;
    }
    if (vis) {
        vis = 1;
        if (obj->f14 < rect->y - rect->w / 2.0f)
            vis = 0;
    }
    if (vis) {
        vis = 1;
        if (!(obj->f14 <= rect->y + rect->w / 2.0f))
            vis = 0;
    }
    if (vis)
        vis = obj->projected.words[2] >= 0;
    if (vis) {
        vis = 1;
        if (obj->f24 < 1.36135685f)
            vis = 0;
    }
    return vis;
}
void lens_flare_project_light(Obj *obj, Vec4 *rect, int idx)
{
    Vec4 v;
    float mtx[16];

    scene_get_world_screen_matrix(mtx);
    lens_flare_refresh_screen_rect();
    sceVu0RotTransPers(&v, mtx, lens_flare_lamps_alt[idx].lamp_position, 1);
    obj->projected.point = v;
    obj->f3 = obj->f10 >= rect->x - rect->z / 2.0f
        && obj->f10 <= rect->x + rect->z / 2.0f
        && obj->f14 >= rect->y - rect->w / 2.0f
        && obj->f14 <= rect->y + rect->w / 2.0f
        && obj->projected.words[2] >= 0
        && obj->f24 >= 1.36135685f;
}

/* Interpolates a sampled interval with at least two samples. */
static float lens_flare_sample_curve(const float *samples, int count, float time, float first, float last)
{
    float delta, offset;
    int index;
    if (!(time < last))
        return samples[count - 1];
    if (time < first)
        return samples[0];
    delta = (last - first) / (float)(count - 1);
    offset = time - first;
    index = (int)(offset / delta);
    if (index >= count - 1)
        return samples[count - 1];
    if (index < 0)
        return samples[0];
    while (!(offset < delta))
        offset -= delta;
    return (offset * samples[index + 1] + samples[index] * (delta - offset)) / delta;
}

static inline float interpolateTo(float last, const float *samples, int count, float time, float first)
{
    return lens_flare_sample_curve(samples, count, time, first, last);
}
float lens_flare_get_brightness(const float *fields, float time)
{
    float first = lens_flare_sample_curve(lens_flare_brightness_by_intensity_table, 2, time, 0.0f, 1.0f);
    float farLimit;
    float second = interpolateTo(farLimit = 3328.0f, lens_flare_brightness_by_distance_table, 7, fields[6], 204.8f);
    float third = lens_flare_sample_curve(lens_flare_brightness_by_angle_table, 7, fields[9], 1.36135685f, 2.9147f);
    float result = second * (third * first);
    if (2.0f <= result)
        goto clamp;
    return result;
clamp:
    return 2.0f;
}

void lens_flare_project_position(float *out, Vec4 *pos, Vec4 *end, float height) {
    int scr[4];
    float mat[16];
    Vec4 v;
    register float depth;

    scene_get_screen_matrix(mat);
    v.x = pos->x;
    v.y = pos->y;
    v.z = pos->z;
    v.w = 1.0f;
    sceVu0RotTransPers(scr, mat, &v, 1);
    out[4] = 0.0625f * (float)scr[0];
    out[5] = 0.0625f * (float)scr[1];
    depth = pos->z;
    if (depth > height / 2.0f) {
        out[6] = depth;
        return;
    }
    if (!(depth <= 0.0f)) {
        depth = 1.0f;
        depth += 0.5f * height;
    } else {
        depth = 0.5f * height;
    }
    out[6] = depth;
}

void lens_flare_get_view_angles(unsigned char *arg0, Vec4 *arg1, Vec4 *arg2) {
    Vec4 a;
    Vec4 b;
    Vec4 c;
    Vec4 d;
    float dot;
    sceVu0Normalize(&a, arg1);
    sceVu0Normalize(&b, arg2);
    sceVu0OuterProduct(&c, &a, &b);
    sceVu0Normalize(&c, &c);
    *(float *)(arg0 + 0x20) = atan2f(c.y, c.x);
    dot = sceVu0InnerProduct(&a, &b);
    sceVu0OuterProduct(&d, &c, &a);
    *(float *)(arg0 + 0x24) = atan2f(sceVu0InnerProduct(&b, &d), dot);
}

void lens_flare_set_flashlight_lamp(char *a0, int a1) {
    float v;

    if (flashlight_is_on() != 0) {
        flashlight_get_shown_lamp(a0 + 0x20, a0 + 0x10);
    }
    if (a1 != 0) {
        v = 0.6f;
    } else {
        v = 1.0f;
    }
    *(float *)a0 = v;
}

void lens_flare_update_view_values(void *arg0, unsigned char *arg1) {
    unsigned char a[0x10];
    unsigned char b[0x10];
    unsigned char mat[0x40];
    scene_get_view_matrix(mat);
    sceVu0ApplyMatrix(a, mat, arg1 + 0x20);
    sceVu0ApplyMatrix(b, mat, arg1 + 0x10);
    lens_flare_get_view_angles((unsigned char *)arg0, (Vec4 *)a, (Vec4 *)b);
    lens_flare_project_position((float *)arg0, (Vec4 *)a, (Vec4 *)b, camera_get_screen_distance());
}

void lens_flare_reset(void)
{
    extern signed char lens_flare_view_states;
    extern signed char lens_flare_main_was_updated;
    extern int lens_flare_main_shown_brightness;
    lens_flare_view_states = 0;
    lens_flare_main_was_updated = 0;
    lens_flare_main_shown_brightness = 0;
    lens_flare_second_is_disabled = 0;
    lens_flare_second_was_updated = 0;
    lens_flare_second_shown_brightness = 0;
}

void lens_flare_disable(int i) {
    extern struct S lens_flare_view_states[]; lens_flare_view_states[i].x=1; }

void lens_flare_enable(int i) {
    extern struct S lens_flare_view_states[]; lens_flare_view_states[i].x=0; }

void lens_flare_update(int index, int unused2, int unused3, float time)
{
    extern Obj lens_flare_view_states[];
    extern float lens_flare_screen_rect[];
    Obj *draw;
    float scale, depth;
    (void)*(volatile unsigned int *)0x10000000;

    if (!cutscene_effect_get_scene()) {
        time *= flashlight_get_color_luminance();
        lens_flare_set_flashlight_lamp((char *)(&lens_flare_lamps[index]), index);
    } else {
        time *= lens_flare_update_cutscene_lamp(&lens_flare_lamps[index], index);
    }
    if (game_data_get_costume() >= 3 && !lens_flare_is_lamp_overridden() && ((inventory_owned_items_32 >> 2) & 1))
        return;

    draw = &lens_flare_view_states[index];
    if (draw->inactive)
        return;
    lens_flare_update_view_values((void *)draw, (unsigned char *)(&lens_flare_lamps[index]));
    scale = camera_get_screen_distance();
    depth = lens_flare_view_states[index].depth;
    if (depth <= 0.5f * scale || !(depth < 15.5f * scale))
        return;

    lens_flare_view_states[index].was_updated = 1;
    lens_flare_view_states[index].target_brightness = lens_flare_get_brightness((const float *)draw, time);
    lens_flare_project_light(draw, (Vec4 *)lens_flare_screen_rect, index);
}
