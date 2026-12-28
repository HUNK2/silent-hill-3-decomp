/* effect/particle_burst_type_14: 0x00325930 to 0x00326190. The grouping is likely. */

#include "vector.h"
#include "game/effect/particle_burst_type_14.h"
#include "game/effect/effect_projection.h"
#include "game/input/pad_manager.h"

typedef struct Arg1 Arg1;
typedef struct Entry Entry;

typedef struct {
    int w[4];
} __attribute__((aligned(16))) Qw;
typedef struct {
    unsigned char pad0[0x30];
    float unk30;
    unsigned char pad34[0x8];
    float unk3C;
    unsigned char pad40[0x10];
} Elem;
typedef struct {
    unsigned char pad0[0x14];
    int unk14;
    int unk18;
    int unk1C;
    Qw unk20;
    Elem elems[1];
} Obj;
/* Apparent timed effect with controller adjustments. Phase names and
   transform semantics provisional. Assumes finite elapsed time, and
   nonzero duration while normalizing time. The input uses EE quadwords. */

struct Arg1 {
    Vector data[3];
    float end;
    float duration;
    int idx;
};
/* Tentative particle and emitter field meanings. Range widths assumed positive. */
struct Entry {
    unsigned int count;
    int axis[3];
    float size;
    float f14;
    float gravity;
    float f1C;
    float life;
    float base;
    float falloff;
    float unknown2c;
    int speed[4];
    int width[4];
    float vector[4];
};
typedef struct {
    float position[4], velocity[4], vector[4];
    float age, life, size, weight;
    int phase;
} Particle;
typedef struct {
    char pad0[0x2C];
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
} Obj_325cb0;
/* Draw effect billboard. Color, position and brightness roles inferred. */
typedef union { __int128 quad; int i[4]; float f[4]; } Vec;
typedef struct { Vec *cursor; } Stream;
typedef struct { Vec pos, fields, color; float phase, size; unsigned data[2], tile, extra[3]; } Particle_325e90;
typedef struct { char header[28]; float dt; Vec shift; Particle_325e90 items[1]; } Group;
typedef struct { Vec header, offset; char data[24]; int shape; } Params;
typedef struct { int active; int work[3]; unsigned char phase; float time,start,ratio; Vector offset; } Effect;

extern int rand(void);
extern void sceVif1PkOpenGifTag(void *, __int128);
extern void sceVif1PkCloseGifTag(void *);
extern void sceVif1PkAddGsAD(void *,int,unsigned long long);
extern void sceVu0ApplyMatrix(void *,float *,float *);
extern void sceVu0MulMatrix(Vec *,Vec *,Vec *);
extern float sceVu0InnerProduct(const float *, const float *);
extern void sceVu0AddVector(void *, void *, void *);
extern void sceVu0SubVector(Vector *,Vector *,Vector *);
extern void sceVu0ScaleVector(void *, const void *, float);
extern void sceVu0TransMatrix(Vec *,Vec *,Vec *);
extern void sceVu0CopyVector(void *, const void *);
extern void sceVu0FTOI0Vector(Vec *,Vec *);
extern void sceVu0UnitMatrix(float *);
extern Stream *effect_packet_get_current(int);
extern void *effect_packet_open(int,int,int);
extern void effect_project_point_fixed(Vec *,Vec *,Vec *,Vec *,Vec *,int);
extern int effect_count_clipped_points(Matrix *,Vector *,int);
extern int effect_get_world_screen_matrix(Vec *);
extern int particle_burst_init(Obj *arg0, Arg1 *arg1);
extern void particle_burst_init_particle(Particle *p, Entry *e);
extern void particle_burst_update_particle(Obj_325cb0 *o, Entry *p, void *a2, float scale);
extern int particle_burst_draw(Group *e, Params *p);
extern Vec particle_burst_quad_vertices_and_uvs[];
extern Vec *particle_burst_frame_uv_table[];
extern Entry particle_burst_presets[];
extern Entry particle_burst_presets[];
extern __int128 particle_burst_gif_tag;
extern __int128 particle_burst_setup_gif_tag;
extern Vector particle_burst_debug_offset_x_step;
extern Vector particle_burst_debug_offset_y_step;
extern Vector particle_burst_debug_offset_z_step;
extern Qw particle_burst_initial_offset;
extern Vector particle_burst_debug_offset_reset;

int particle_burst_init(Obj *arg0, Arg1 *arg1) {
    unsigned int i;
    Qw tmp;
    Elem *el;
    Entry *e;
    arg0->unk14 = 0;
    tmp = particle_burst_initial_offset;
    sceVu0CopyVector(&arg0->unk20, &tmp);
    arg1->idx %= 11;
    e = &particle_burst_presets[arg1->idx];
    for (i = 0; i < e->count; i++) {
        el = &arg0->elems[i];
        particle_burst_init_particle((Particle *)el, e);
        el->unk30 = el->unk3C * (0.01f * (float)(rand() % 100));
    }
    arg0->unk18 = 100;
    return 1;
}

#pragma divbyzerocheck on
void particle_burst_init_particle(Particle *p, Entry *e)
{
    float radius = 0.5f * (e->width[0] + e->width[2]);
    float ratio;
    if (e->axis[0]) radius = e->width[0];
    if (e->axis[1]) radius = e->width[1];
    if (e->axis[2]) radius = e->width[2];
    radius *= radius;
    p->position[0] = rand() % e->width[0] - (e->width[0] >> 1);
    p->position[1] = rand() % e->width[1] - (e->width[1] >> 1);
    p->position[2] = rand() % e->width[2] - (e->width[2] >> 1);
    p->velocity[0] = rand() % e->speed[0] - (e->speed[0] >> 1);
    p->velocity[1] = rand() % e->speed[1] - (e->speed[1] >> 1);
    p->velocity[2] = rand() % e->speed[2] - (e->speed[2] >> 1);
    p->velocity[3] = -2450.0f * e->gravity;
    sceVu0CopyVector(p->vector, e->vector);
    p->age = 0;
    p->life = e->life;
    p->size = e->size;
    p->phase = rand() & 63;
    ratio = sceVu0InnerProduct(p->position, p->position) / radius;
    if (ratio > 1.0f) ratio = 1.0f;
    p->weight = e->base + e->falloff * (1.0f - ratio);
}
#pragma divbyzerocheck reset

void particle_burst_update_particle(Obj_325cb0 *o, Entry *p, void *a2, float scale) {
    float q;
    float inv;
    float t;
    float w;

    if (o->f30 > o->f3C) {
        particle_burst_init_particle((Particle *)o, p);
        o->f3C *= scale;
        sceVu0ScaleVector(o, o, scale);
    }
    q = 0.25f * o->f3C;
    inv = 1.0f / o->f3C;
    t = 1.0f - (o->f30 * inv);
    if (o->f30 < q) {
        w = o->f30 / q;
    } else {
        w = 1.0f - (4.0f / 3.0f) * (inv * (o->f30 - q));
    }
    particle_burst_calc_offset((volatile float *)o, a2);
    if (o->f38 > 0.0f) {
        o->f38 += p->f14;
    }
    o->f30 += 1.0f / 30.0f;
    o->f2C = scale * (p->f1C * w);
    o->f34 = scale * (p->life * t);
}

void particle_burst_calc_offset(volatile float *p,void *dest)
{
    float matrix[16];
    float dimension;
    sceVu0UnitMatrix(matrix);
    matrix[0]=matrix[10]=p[12]*p[14];
    matrix[5]=p[12];
    dimension=p[12];
    matrix[13]=dimension*dimension;
    matrix[15]=0;
    sceVu0ApplyMatrix(dest,matrix,(float *)(p+4));
}

int particle_burst_draw(Group *e, Params *p)
{
    Vec local[4],screen[4],view[4],clip[4],projection[4],xyz,rgba,offset,depth;
    Vec *verts;
    Stream *s;
    Vec *uv;
    unsigned i;
    Particle_325e90 *part;
    Entry *shape;
    shape = particle_burst_presets + p->shape;
    s = effect_packet_get_current(1);
    verts = particle_burst_quad_vertices_and_uvs;
    effect_get_world_screen_matrix(view);
    effect_get_clip_matrix(projection);
    for (i = 0; i < shape->count; ++i) {
        part = &e->items[i];
        particle_burst_update_particle((Obj_325cb0 *)part,shape,(void *)&offset,e->dt);
        sceVu0AddVector(&part->pos,&part->pos,&e->shift);
        effect_get_billboard_matrix(local);
        sceVu0ScaleVector(local,local,part->size);
        sceVu0ScaleVector(local+1,local+1,part->size);
        sceVu0ScaleVector(local+2,local+2,part->size);
        sceVu0TransMatrix(local,local,&p->offset);
        sceVu0TransMatrix(local,local,&part->pos);
        sceVu0TransMatrix(local,local,&offset);
        sceVu0MulMatrix(screen,view,local);
        sceVu0MulMatrix(clip,projection,local);
        uv = particle_burst_frame_uv_table[part->tile];
        sceVu0FTOI0Vector(&rgba,&part->color);
        sceVif1PkOpenGifTag(s,particle_burst_gif_tag);
        s->cursor[0].quad = rgba.quad;
        effect_project_point_fixed(&xyz,&depth,screen,clip,verts,63);
        s->cursor[1].quad = uv[0].quad;
        xyz.i[2] += 800;
        s->cursor[2].quad = xyz.quad;
        effect_project_point_fixed(&xyz,&depth,screen,clip,verts+3,63);
        s->cursor[3].quad = uv[3].quad;
        xyz.i[2] += 800;
        s->cursor[4].quad = xyz.quad;
        s->cursor += 5;
        sceVif1PkCloseGifTag(s);
    }
    return 0;
}

int particle_burst_begin(void)
{
    void *p=effect_packet_open(0x1,0x2,0);
    sceVif1PkOpenGifTag(p,particle_burst_setup_gif_tag);
    sceVif1PkAddGsAD(p,8,0x1ff001fffULL);
    sceVif1PkAddGsAD(p,0x42,0x8000000044ULL);
    sceVif1PkCloseGifTag(p);
    return 1;
}

int particle_burst_end(void) { return 0x1; }

int particle_burst_step(void *obj,Arg1 *p)
{
    int active=1;
    Effect *e=obj;
    Matrix work;
    switch(e->phase){
    case 0:
        particle_burst_init((Obj *)e,p);
        if(0.0f==p->end) e->phase=2;
        else e->phase=1;
        break;
    case 1:
        if(e->time>p->end) e->phase=3;
        /* fall through */
    case 2:
        if(e->time>p->duration) e->ratio=1.0f;
        else e->ratio=e->time/p->duration;
        effect_get_clip_matrix(&work);
        if(!effect_count_clipped_points(&work,&p->data[1],1)) particle_burst_draw((Group *)e,(Params *)p);
        if(pad_is_button_on(1,0,0x100)){
            Vector origin=particle_burst_debug_offset_reset;
            sceVu0CopyVector(&e->offset,&origin);
        }
        if(pad_is_button_on(1,0,0x1000)) sceVu0AddVector(&e->offset,&e->offset,&particle_burst_debug_offset_z_step);
        if(pad_is_button_on(1,0,0x2000)) sceVu0SubVector(&e->offset,&e->offset,&particle_burst_debug_offset_z_step);
        if(pad_is_button_on(1,0,0x4000)) sceVu0AddVector(&e->offset,&e->offset,&particle_burst_debug_offset_x_step);
        if(pad_is_button_on(1,0,0x8000)) sceVu0SubVector(&e->offset,&e->offset,&particle_burst_debug_offset_x_step);
        if(pad_is_button_on(1,0,0x20)) sceVu0AddVector(&e->offset,&e->offset,&particle_burst_debug_offset_y_step);
        if(pad_is_button_on(1,0,0x80)) sceVu0SubVector(&e->offset,&e->offset,&particle_burst_debug_offset_y_step);
        e->time+=1.0f/30.0f;
        break;
    case 3: default:
        e->active=0;
        active=0;
        break;
    }
    return active;
}
