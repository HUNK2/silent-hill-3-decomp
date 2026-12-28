/* effect/blood_drop: 0x002105c0 to 0x00210ce0. The grouping is likely. */

#include "vector.h"
#include "game/effect/blood_drop.h"
#include "game/effect/effect_projection.h"

typedef struct ObjB210 ObjB210;
typedef struct Object Object;

typedef struct { unsigned char p0[0x18]; int f18; int f1c; float f20, f24, f28, f2c; } A;

struct ObjB210 {
    char pad0[16];
    Vec4 f10;
    float f20;
    float f24;
    float f28;
    char reserved2c[0xc];
    int f38;
    int f3c;
};
/* Apply the initialized matrix to the object's vector. */
struct Object {
    int f00;
    char pad04[12];
    int f10;
    int shape;
    float time;
    char reserved1c[0x4];
    float vector[4];
    float alpha;
    float size;
    unsigned int step;
};
typedef float MatrixView[4][4];
/* Provisional timing curve and interpolated particle properties. */
typedef struct { float dt, da, db; } Segment;
/* Draw effect billboard. Color, position and brightness roles inferred. */
typedef union { __int128 quad; int i[4]; float f[4]; } Vec;
typedef struct { Vec *cursor; } Stream;
typedef struct { Vec *data; int extra[3]; } Entry;
typedef struct { Vec header, offset; char data[28]; int tile; } Params;
typedef struct Packet Packet;
struct Msg210 {
    int f00;
    int f04;
    int f08;
    int f0c;
    Vec4 v;
    int fields[6];
    int value;
    int index;
};

extern int rand(void);
extern void sceVif1PkOpenGifTag(void *, __int128);
extern void sceVif1PkCloseGifTag(void *);
extern void sceVif1PkAddGsAD(Packet *, int, unsigned long long);
extern void sceVu0ApplyMatrix(float *, MatrixView, const float *);
extern void sceVu0MulMatrix(Vec *,Vec *,Vec *);
extern void sceVu0AddVector(Vec4 *, Vec4 *, Vec4 *);
extern void sceVu0ScaleVector(Vec *,Vec *,float);
extern void sceVu0TransMatrix(Vec *,Vec *,Vec *);
extern void sceVu0CopyVector(Vec *,Vec *);
extern void sceVu0FTOI0Vector(Vec *,Vec *);
extern void sceVu0UnitMatrix(MatrixView);
extern Stream *effect_packet_get_current(int);
extern Packet *effect_packet_open(int, int, int);
extern void effect_project_point_fixed(Vec *,Vec *,Vec *,Vec *,Vec *,int);
extern int effect_get_world_screen_matrix(Vec *);
extern int effect_create(struct Msg210 *);
extern int blood_drop_init(A *a, ObjB210 *b);
extern void blood_drop_calc_position(Object *object, void *unused, float *out, float value);
extern int blood_drop_animate(Object *p, Object *source);
extern int blood_drop_draw(Object *e, Params *p, Vec *pos);
extern Vec *blood_get_color(void);
extern float blood_drop_gravity_scale;
extern float blood_drop_fog_offset_scale;
extern float blood_drop_fog_depth_scale;
extern float blood_drop_brightness_scale;
extern Entry blood_drop_shape_table[];
extern Vec *blood_drop_tile_texture_coords[];
extern float blood_drop_start_alpha_table[];
extern float blood_drop_end_alpha_table[];
extern Vec *blood_drop_base_color_pointer;
extern float blood_drop_start_size_table[];
extern float blood_drop_end_size_table[];
extern Segment *blood_drop_timing_curve_table[];
extern __int128 blood_drop_draw_gif_tag;
extern __int128 blood_drop_begin_gif_tag;
extern int D_01f274d8;

 int blood_drop_init(A *a, ObjB210 *b) { float k1 = 0.5494505f; float k2 = 1.098901f; a->f18 = 0; a->f20 = b->f20 * k1; a->f24 = b->f24 * k2; a->f28 = b->f28 * k1; a->f2c = (2450.0f * blood_drop_gravity_scale) * k2; b->f3c = rand() & 7; return 0; }

void blood_drop_calc_position(Object *object, void *unused, float *out, float value)
{
    MatrixView local;
    sceVu0UnitMatrix(local);
    local[3][3] = 0.0f;
    local[3][1] = value * value;
    local[0][0] = value;
    local[1][1] = value;
    local[2][2] = value;
    sceVu0ApplyMatrix(out, local, object->vector);
}

int blood_drop_animate(Object *p, Object *source)
{
    float bmin = blood_drop_start_alpha_table[source->step];
    float bmax = blood_drop_end_alpha_table[source->step];
    float amin = blood_drop_start_size_table[source->step];
    float amax = blood_drop_end_size_table[source->step];
    Segment *curve = blood_drop_timing_curve_table[source->step];
    float t = 0, a = 0, b = 0;
    float t1, a1, b1, f;
    unsigned step = p->step, i;
    if (step > 1) step = 1;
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
    }
    f = (p->time - t) / (t1 - t);
    if (f > 1.0f) f = 1.0f;
    a1 = a + f * (a1 - a);
    b1 = b + f * (b1 - b);
    p->size = amax * a1 + amin * (1.0f - a1);
    p->alpha = bmax * b1 + bmin * (1.0f - b1);
    return 0;
}

int blood_drop_draw(Object *e, Params *p, Vec *pos)
{
    Vec local[4], screen[4], clip[4], xyz, rgba, depth, color, tint;
    Stream *s = effect_packet_get_current(0);
    Vec *verts = blood_drop_shape_table[e->shape].data;
    Vec *uv = blood_drop_tile_texture_coords[p->tile];
    float brightness;
    sceVu0CopyVector(&color,blood_drop_base_color_pointer);
    color.f[3] = e->alpha;
    effect_get_world_screen_matrix(screen);
    effect_get_billboard_matrix(local);
    sceVu0ScaleVector(local,local,e->size);
    sceVu0ScaleVector(local+1,local+1,e->size);
    sceVu0ScaleVector(local+2,local+2,e->size);
    sceVu0TransMatrix(local,local,&p->offset);
    sceVu0TransMatrix(local,local,pos);
    sceVu0MulMatrix(screen,screen,local);
    effect_get_clip_matrix(clip);
    sceVu0MulMatrix(clip,clip,local);
    sceVif1PkOpenGifTag(s,blood_drop_draw_gif_tag);
    effect_project_point_fixed(&xyz,&depth,screen,clip,verts,63);
    brightness = blood_drop_fog_offset_scale * effect_get_fog_offset() + blood_drop_fog_depth_scale * (depth.f[2] * effect_get_fog_scale());
    brightness *= blood_drop_brightness_scale;
    sceVu0ScaleVector(&color,&color,effect_clamp_float(brightness,0.0f,255.0f) / 255.0f);
    tint.quad = blood_get_color()->quad;
    tint.f[3] = 64.0f;
    sceVu0FTOI0Vector(&rgba,&tint);
    s->cursor[0].quad = rgba.quad;
    s->cursor[1].quad = uv[0].quad;
    xyz.i[2] += 160;
    s->cursor[2].quad = xyz.quad;
    effect_project_point_fixed(&xyz,&depth,screen,clip,verts+3,63);
    s->cursor[3].quad = uv[3].quad;
    xyz.i[2] += 160;
    s->cursor[4].quad = xyz.quad;
    s->cursor += 5;
    sceVif1PkCloseGifTag(s);
    return 0;
}

/* Signature provisional. */ void blood_drop_begin_hook_empty(int unused1) {  }

int blood_drop_begin(void)
{
    Packet *packet = effect_packet_open(0, 4, 0);
    blood_drop_begin_hook_empty(D_01f274d8);
    sceVif1PkOpenGifTag(packet, blood_drop_begin_gif_tag);
    sceVif1PkAddGsAD(packet, 0x42, 0x8000000042ULL);
    sceVif1PkCloseGifTag(packet);
    return 1;
}

int blood_drop_end(void) { return 0x1; }

int blood_drop_step(unsigned int address, ObjB210 *a1) {
    int ret = 1;
    Object *a0 = (Object *)address;
    Vec4 v40;
    Vec4 v50;
    struct Msg210 msg;
    switch (a0->f10) {
    case 0:
        blood_drop_init((A *)a0, a1);
        switch (a1->f38) {
        case 0:
            a0->f10 = ret;
            break;
        case 1:
            a0->f10 = 2;
            break;
        default:
            a0->f10 = 3;
            break;
        }
        goto done;
    case 1:
        blood_drop_calc_position(a0, (void *)a1, (float *)&v40, a0->time);
        blood_drop_animate(a0, (Object *)a1);
        if (a0->alpha <= 0.0f) {
            a0->f10 = 3;
        }
        blood_drop_draw(a0, (Params *)a1, (Vec *)&v40);
        a0->time += 0.016666668f;
        goto done;
    case 2:
        blood_drop_calc_position(a0, (void *)a1, (float *)&v50, a0->time);
        blood_drop_animate(a0, (Object *)a1);
        if (v50.y + a1->f10.y > 0.0f) {
            msg.f08 = 0;
            msg.f0c = 0;
            sceVu0AddVector(&msg.v, &a1->f10, &v50);
            msg.f04 = 7;
            msg.v.y = 0.0f;
            effect_create(&msg);
            a0->f10 = 3;
        }
        blood_drop_draw(a0, (Params *)a1, (Vec *)&v50);
        a0->time += 0.016666668f;
        goto done;
    case 3:
        a0->f00 = 0;
        break;
    default:
        a0->f00 = 0;
        break;
    }
    ret = 0;
done:
    return ret;
}
