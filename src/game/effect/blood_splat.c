/* effect/blood_splat: 0x00211b80 to 0x00212250. The grouping is likely. */

#include "game/effect/blood_splat.h"
#include "game/effect/effect_projection.h"
#include "game/graphics/vram_setup.h"

typedef struct {
    char pad0[0x12];
    char f12;
    char f13;
    char pad14;
    char f15;
    short pad16;
    int f18;
    float f1C;
} Obj;
/* Provisional timing curve and vector channels. */
typedef struct { float dt, da, db; } Segment;
typedef struct {
    unsigned char data[19], index, state, step;
    float time, life;
    float a[4], b[4];
} Particle;
/* Quadword writes build three GS register records per vertex. */
typedef union { __int128 quad; int i[4]; float f[4]; } Vec;
typedef struct { Vec *cursor; } Stream;
typedef struct { char before[0x12]; unsigned char shape; char rest[13]; Vec color; float xSize,unknown,zSize; } Effect;
typedef struct { Vec header, offset; } Params;
/* Packet field names and callback types are inferred. */
typedef struct Packet Packet;
typedef struct {
    int f0;
    unsigned char pad4[0xc];
    unsigned short f10;
    unsigned char pad12[0x6];
    float f18;
    unsigned char pad1c[0x10];
    float f2c;
} Obj_212250;

extern unsigned int rand(void);
extern void sceVif1PkOpenGifTag(void *, __int128);
extern void sceVif1PkCloseGifTag(void *);
extern void sceVif1PkAddGsAD(Packet *, int, unsigned long long);
extern void sceVu0MulMatrix(Vec *,Vec *,Vec *);
extern void sceVu0ScaleVector(Vec *,Vec *,float);
extern void sceVu0TransMatrix(Vec *,Vec *,Vec *);
extern void sceVu0CopyVector(Vec *,Vec *);
extern void sceVu0FTOI0Vector(Vec *,Vec *);
extern void sceVu0UnitMatrix(Vec *);
extern void sceVu0InterVectorXYZ(float *, float *, float *, float);
extern float fmodf(float, float);
extern void *effect_packet_get_current(int);
extern void effect_project_textured_point(Vec *,Vec *,Vec *,Vec *,Vec *);
extern int effect_get_world_screen_matrix(Vec *);
extern int blood_splat_init(Obj *o);
extern int blood_splat_animate(Particle *p);
extern int blood_splat_draw(Effect *e,Params *p);
extern float blood_splat_fog_offset_scale;
extern float blood_splat_fog_depth_scale;
extern float blood_splat_brightness_scale;
extern Vec *blood_splat_shape_vertex_table[];
extern Vec blood_splat_corner_uv_table[];
extern float *blood_splat_start_color_pointer;
extern float *blood_splat_end_color_pointer;
extern float blood_splat_start_size_table[][4];
extern float blood_splat_end_size_table[][4];
extern Segment blood_splat_timing_curve_table[];
extern __int128 blood_splat_draw_gif_tag;
extern __int128 blood_splat_register_gif_tag;
extern int D_01f27570;

int blood_splat_init(Obj *o) {
    float a;

    o->f12 = (char)(rand() % 5u);
    o->f13 = (char)(rand() % 5u);
    o->f18 = 0;
    o->f15 = 0;
    a = 0.017453292f * (float)((int)rand() % 360);
    if (a > 0.0f) {
        a = fmodf(a, 6.2831855f);
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        }
    } else {
        a = fmodf(a, -6.2831855f);
        if (a < -3.1415927f) {
            a += 6.2831855f;
        }
    }
    o->f1C = a;
    return 1;
}

int blood_splat_animate(Particle *p)
{
    float *low = blood_splat_start_color_pointer;
    float *high = blood_splat_end_color_pointer;
    float *start = blood_splat_start_size_table[p->index];
    float *end = blood_splat_end_size_table[p->index];
    float t = 0, a = 0, b = 0;
    float t1, a1, b1, f;
    Segment *curve = blood_splat_timing_curve_table;
    unsigned step = p->step, i;
    if (step > 2) step = 2;
    for (i = 0; i < step + 1; ++i) {
        t += curve[i].dt;
        a += curve[i].da;
        b += curve[i].db;
    }
    t1 = t + curve[i].dt;
    a1 = a + curve[i].da;
    b1 = b + curve[i].db;
    switch (p->step) {
    case 0: if (p->time > t1) ++p->step; break;
    case 1: if (p->time > t1) ++p->step; break;
    case 2: if (p->time > t1) ++p->step; break;
    }
    f = (p->time - t) / (t1 - t);
    if (f > 1.0f) f = 1.0f;
    sceVu0InterVectorXYZ(p->b, end, start, a + f * (a1 - a));
    sceVu0InterVectorXYZ(p->a, high, low, b + f * (b1 - b));
    return 0;
}

int blood_splat_draw(Effect *e,Params *p)
{
    Vec local[4],screen[4],clip[4],color,rgba,uv,xyz;
    Stream *s=effect_packet_get_current(0);
    Vec *verts=blood_splat_shape_vertex_table[e->shape];
    Vec *coords=blood_splat_corner_uv_table;
    unsigned i,off;
    effect_get_world_screen_matrix(screen);
    sceVu0UnitMatrix(local);
    local[0].f[0]*=e->xSize;
    local[2].f[2]*=e->zSize;
    sceVu0TransMatrix(local,local,&p->offset);
    sceVu0MulMatrix(screen,screen,local);
    effect_get_clip_matrix(clip);
    sceVu0MulMatrix(clip,clip,local);
    sceVif1PkOpenGifTag(s,blood_splat_draw_gif_tag);
    i=0;
    off=0;
    do {
        sceVu0CopyVector(&uv,(Vec *)((char *)coords+off));
        effect_project_textured_point(&xyz,&uv,screen,clip,(Vec *)((char *)verts+off));
        if (i==0) {
            float brightness=blood_splat_fog_offset_scale*effect_get_fog_offset()+blood_splat_fog_depth_scale*(uv.f[2]*effect_get_fog_scale());
            brightness *= blood_splat_brightness_scale;
            sceVu0ScaleVector(&color,&e->color,effect_clamp_float(brightness,0.0f,255.0f)/255.0f);
            sceVu0FTOI0Vector(&rgba,&color);
        }
        xyz.i[2]+=160;
        s->cursor[0].quad=uv.quad;
        s->cursor[1].quad=rgba.quad;
        s->cursor[2].quad=xyz.quad;
        s->cursor+=3;
        ++i;
        off+=sizeof(Vec);
    } while (i<4);
    sceVif1PkCloseGifTag(s);
    return 0;
}

/* Signature provisional. */ void blood_splat_begin_hook_empty(int unused1) {  }

int blood_splat_begin(void)
{
    Packet *packet = effect_packet_get_current(0);
    blood_splat_begin_hook_empty(D_01f27570);
    sceVif1PkOpenGifTag(packet, blood_splat_register_gif_tag);
    sceVif1PkAddGsAD(packet, 6, highlight_texture_get_tex0());
    sceVif1PkAddGsAD(packet, 0x42, 0x8000000042ULL);
    sceVif1PkCloseGifTag(packet);
    return 1;
}

int blood_splat_end(void) { return 0x1; }

int blood_splat_step(Obj_212250 *obj, void *arg) {
    int ret = 1;
    switch (obj->f10) {
    case 0:
        blood_splat_init((Obj *)obj);
        obj->f10 = 1;
        break;
    case 1:
        blood_splat_animate((Particle *)obj);
        blood_splat_draw((Effect *)obj, arg);
        obj->f18 += 0.033333335f;
        if (obj->f18 > 30.0f) {
            obj->f10 = 2;
        }
        break;
    case 2:
        blood_splat_draw((Effect *)obj, arg);
        obj->f2c -= 1.0f;
        if (obj->f2c <= 0.0f) {
            obj->f2c = 0.0f;
            obj->f10 = 3;
        }
        break;
    case 3:
    default:
        obj->f0 = 0;
        ret = 0;
        break;
    }
    return ret;
}
