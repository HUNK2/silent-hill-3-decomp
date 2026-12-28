/* effect/blood_pool: 0x00210ea0 to 0x002115e0. The grouping is likely. */

#include "game/effect/blood_pool.h"
#include "game/effect/effect_projection.h"
#include "game/graphics/vram_setup.h"

typedef struct Obj Obj;

/* State fields are provisional. The expression preserves the byte-wide intermediate. */
/* State and update argument types are provisional. */
struct Obj {
    int active;
    char pad4[12];
    unsigned short state;
    unsigned char f12;
    unsigned char index;
    unsigned char state_14;
    unsigned char step;
    unsigned char pad16[2];
    float time;
    float life;
    float a[4];
    float b[4];
};
typedef struct {
    unsigned char pad0[0x3c];
    int f3c;
} Arg;
/* Provisional timing curve and vector channels. */
typedef struct { float dt, da, db; } Segment;
/* Draw effect billboard. Color, position and brightness roles inferred. */
typedef union { __int128 quad; int i[4]; float f[4]; } Vec;
typedef struct { Vec *cursor; } Stream;
typedef struct { char data[18]; unsigned char type; char header[9]; float angle; Vec color, scale; } Effect;
typedef struct { Vec *points, *uv; unsigned count; int mode; } Entry;
/* Packet field names and callback types are inferred. */
typedef struct Packet Packet;
typedef struct Arg_2115e0 Arg_2115e0;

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
extern void sceVu0RotMatrixY(Vec *,Vec *,float);
extern void sceVu0InterVectorXYZ(float *, float *, float *, float);
extern float fmodf(float, float);
extern void *effect_packet_get_current(int);
extern void effect_project_textured_point(Vec *,Vec *,Vec *,Vec *,Vec *);
extern int effect_get_world_screen_matrix(Vec *);
extern int blood_pool_init(Obj *obj, Arg *arg);
extern int blood_pool_animate(Obj *p);
extern int blood_pool_draw(Effect *e, Vec *position);
extern float blood_pool_fog_offset_scale;
extern float blood_pool_fog_depth_scale;
extern float blood_pool_brightness_scale;
extern Entry blood_pool_shape_table[];
extern float *blood_pool_start_color_pointer;
extern float *blood_pool_end_color_pointer;
extern float blood_pool_start_scale_table[][4];
extern float blood_pool_end_scale_table[][4];
extern Segment blood_pool_timing_curve[];
extern __int128 blood_pool_strip_gif_tag;
extern __int128 blood_pool_fan_gif_tag;
extern float blood_pool_brightness_limit;
extern float blood_pool_brightness_full_scale;
extern __int128 blood_pool_begin_gif_tag;
extern int D_01f274e0;
extern float blood_pool_brightness_minimum;

int blood_pool_init(Obj *obj, Arg *arg) {
    if (arg->f3c) {
        obj->time = 60.0f;
    } else {
        float ang;
        unsigned char roll = rand();
        roll &= 3;
        obj->f12 = roll;
        obj->index = rand() % 5;
        obj->time = 0.0f;
        ang = 0.017453292f * (float)((int)rand() % 360);
        if (ang > 0.0f) {
            ang = fmodf(ang, 6.2831855f);
            if (ang > 3.1415927f) {
                ang -= 6.2831855f;
            }
        } else {
            ang = fmodf(ang, -6.2831855f);
            if (ang < -3.1415927f) {
                ang += 6.2831855f;
            }
        }
        obj->life = ang;
    }
    obj->step = 0;
    return 1;
}

int blood_pool_animate(Obj *p)
{
    float *low = blood_pool_start_color_pointer;
    float *high = blood_pool_end_color_pointer;
    float *start = blood_pool_start_scale_table[p->index];
    float *end = blood_pool_end_scale_table[p->index];
    float t = 0, a = 0, b = 0;
    float t1, a1, b1, f;
    Segment *curve = blood_pool_timing_curve;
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

int blood_pool_draw(Effect *e, Vec *position)
{
    Vec local[4], screen[4], clip[4], color, tex, xyz, rgba;
    Stream *s = effect_packet_get_current(0);
    Vec *points;
    Vec *uv;
    unsigned count;
    Entry *shape = blood_pool_shape_table + e->type;
    unsigned i;
    points = shape->points;
    uv = shape->uv;
    count = shape->count;
    effect_get_world_screen_matrix(screen);
    sceVu0UnitMatrix(local);
    local[0].f[0] *= e->scale.f[0];
    local[2].f[2] *= e->scale.f[2];
    sceVu0RotMatrixY(local,local,e->angle);
    sceVu0TransMatrix(local,local,position+1);
    sceVu0MulMatrix(screen,screen,local);
    effect_get_clip_matrix(clip);
    sceVu0MulMatrix(clip,clip,local);
    switch (shape->mode) {
    case 4: sceVif1PkOpenGifTag(s,blood_pool_strip_gif_tag); break;
    case 5: sceVif1PkOpenGifTag(s,blood_pool_fan_gif_tag); break;
    }
    for (i = 0; i < count; ++i) {
        sceVu0CopyVector(&tex,uv+i);
        effect_project_textured_point(&xyz,&tex,screen,clip,points+i);
        if (i == 0) {
            float light = blood_pool_fog_offset_scale * effect_get_fog_offset() + blood_pool_fog_depth_scale * (tex.f[2] * effect_get_fog_scale());
            float scale = effect_clamp_float(light * blood_pool_brightness_scale,blood_pool_brightness_minimum,blood_pool_brightness_limit);
            sceVu0ScaleVector(&color,&e->color,scale/blood_pool_brightness_full_scale);
            sceVu0FTOI0Vector(&rgba,&color);
        }
        xyz.i[2] += 160;
        s->cursor[0].quad = tex.quad;
        s->cursor[1].quad = rgba.quad;
        s->cursor[2].quad = xyz.quad;
        s->cursor += 3;
    }
    sceVif1PkCloseGifTag(s);
    return 0;
}

/* Signature provisional. */ void blood_pool_begin_hook_empty(int unused1) {  }

int blood_pool_begin(void)
{
    Packet *packet = effect_packet_get_current(0);
    blood_pool_begin_hook_empty(D_01f274e0);
    sceVif1PkOpenGifTag(packet, blood_pool_begin_gif_tag);
    sceVif1PkAddGsAD(packet, 6, highlight_texture_get_tex0());
    sceVif1PkAddGsAD(packet, 0x42, 0x8000000042ULL);
    sceVif1PkCloseGifTag(packet);
    return 1;
}

int blood_pool_end(void) { return 0x1; }

int blood_pool_step(unsigned int address, Arg_2115e0 *a1) {
    int ret;
    Obj *o = (Obj *)address;

    ret = 1;
    switch (o->state) {
    case 0:
        blood_pool_init(o, (Arg *)a1);
        o->state = ret;
        break;
    case 1:
        blood_pool_animate(o);
        blood_pool_draw((Effect *)o, (Vec *)a1);
        o->time += 1.0f / 30.0f;
        break;
    case 2:
    default:
        o->active = 0;
        ret = 0;
        break;
    }
    return ret;
}
