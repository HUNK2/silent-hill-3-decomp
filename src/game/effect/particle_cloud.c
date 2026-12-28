/* effect/particle_cloud: 0x00212e20 to 0x00213620. The grouping is likely. */

#include "game/effect/particle_cloud.h"
#include "game/effect/effect_projection.h"

typedef struct Param Param;
typedef struct Emitter Emitter;
typedef struct Particle Particle;
typedef struct Group Group;

/* Tentative particle and emitter field meanings. Range widths assumed positive. */
struct Emitter {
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
struct Param {
    unsigned char pad0[16];
    unsigned char f10[32];
    float f30;
    unsigned char pad34[4];
    int idx;
};
struct Particle {
    float position[4];
    float velocity[4];
    float vector[4];
    float age;
    float life;
    float size;
    float weight;
    int phase;
    char reserved44[0xc];
};
typedef struct {
    char pad0[0x14];
    int f14;
    int f18;
    char pad1C[0x14];
    Particle items[1];
} Obj;
typedef struct {
    char pad0[0x2C];
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
} Obj_213180;
/* Draw effect billboard. Color, position and brightness roles inferred. */
typedef union { __int128 quad; int i[4]; float f[4]; } Vec;
typedef struct { Vec *cursor; } Stream;
typedef struct { Vec pos, fields, color; float phase, size; unsigned data[2], tile, extra[3]; } Particle_213330;
struct Group {
    int f0;
    unsigned char pad4[12];
    unsigned char f10;
    unsigned char pad11[3];
    float f14;
    char reserved18[0x18];
    Particle_213330 items[1];
};
typedef struct { Vec header, offset; char data[24]; int shape; } Params;

extern int rand(void);
extern void sceVif1PkOpenGifTag(void *, __int128);
extern void sceVif1PkCloseGifTag(void *);
extern void sceVif1PkAddGsAD(void *,int,unsigned long long);
extern void sceVu0ApplyMatrix(void *,float *,float *);
extern void sceVu0MulMatrix(Vec *,Vec *,Vec *);
extern float sceVu0InnerProduct(const float *, const float *);
extern void sceVu0ScaleVector(Vec *,Vec *,float);
extern void sceVu0TransMatrix(Vec *,Vec *,Vec *);
extern void sceVu0CopyVector(float *, const float *);
extern void sceVu0FTOI0Vector(Vec *,Vec *);
extern void sceVu0UnitMatrix(float *);
extern Stream *effect_packet_get_current(int);
extern void *effect_packet_open(int,int,int);
extern void effect_project_point_fixed(Vec *,Vec *,Vec *,Vec *,Vec *,int);
extern int effect_count_clipped_points(void *, void *, int);
extern int effect_get_world_screen_matrix(Vec *);
extern int particle_cloud_init(Obj *o, Param *p);
extern void particle_cloud_init_particle(Particle *p, Emitter *e);
extern void particle_cloud_update_particle(Obj_213180 *o, Emitter *p, void *a2);
extern int particle_cloud_draw(Group *e, Params *p);
extern Vec particle_cloud_quad_vertices_and_uvs[];
extern Vec *particle_cloud_frame_uv_table[];
extern __int128 particle_cloud_gif_tag;
extern __int128 particle_cloud_setup_gif_tag;
extern Emitter particle_cloud_presets[];

int particle_cloud_init(Obj *o, Param *p) {
    unsigned int i;
    Particle *it;
    Emitter *t;

    o->f14 = 0;
    p->idx = p->idx % 8;
    t = &particle_cloud_presets[p->idx];
    for (i = 0; i < t->count; i++) {
        it = &o->items[i];
        particle_cloud_init_particle(it, t);
        it->age = it->weight * (0.01f * (float)(rand() % 100));
    }
    o->f18 = 100;
    return 1;
}

#pragma divbyzerocheck on
void particle_cloud_init_particle(Particle *p, Emitter *e)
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

void particle_cloud_update_particle(Obj_213180 *o, Emitter *p, void *a2) {
    float q;
    float inv;
    float t;
    float w;

    if (o->f30 > o->f3C) {
        particle_cloud_init_particle((Particle *)o, p);
    }
    q = 0.25f * o->f3C;
    inv = 1.0f / o->f3C;
    t = 1.0f - (o->f30 * inv);
    if (o->f30 < q) {
        w = o->f30 / q;
    } else {
        w = 1.0f - (4.0f / 3.0f) * (inv * (o->f30 - q));
    }
    particle_cloud_calc_offset((volatile float *)o, a2);
    if (o->f38 > 0.0f) {
        o->f38 += p->f14;
    }
    o->f30 += 1.0f / 30.0f;
    o->f2C = p->f1C * w;
    o->f34 = p->life * t;
}

void particle_cloud_calc_offset(volatile float *p,void *dest)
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

int particle_cloud_draw(Group *e, Params *p)
{
    Vec local[4],screen[4],view[4],clip[4],projection[4],xyz,rgba,offset,depth;
    Stream *s;
    Vec *verts;
    Vec *uv;
    Particle_213330 *part;
    unsigned i;
    Emitter *shape = particle_cloud_presets + p->shape;
    s = effect_packet_get_current(1);
    verts = particle_cloud_quad_vertices_and_uvs;
    effect_get_world_screen_matrix(view);
    effect_get_clip_matrix(projection);
    for (i = 0; i < shape->count; ++i) {
        part = &e->items[i];
        particle_cloud_update_particle((Obj_213180 *)part,shape,(void *)&offset);
        effect_get_billboard_matrix(local);
        sceVu0ScaleVector(local,local,part->size);
        sceVu0ScaleVector(local+1,local+1,part->size);
        sceVu0ScaleVector(local+2,local+2,part->size);
        sceVu0TransMatrix(local,local,&p->offset);
        sceVu0TransMatrix(local,local,&part->pos);
        sceVu0TransMatrix(local,local,&offset);
        sceVu0MulMatrix(screen,view,local);
        sceVu0MulMatrix(clip,projection,local);
        uv = particle_cloud_frame_uv_table[part->tile];
        sceVu0FTOI0Vector(&rgba,&part->color);
        sceVif1PkOpenGifTag(s,particle_cloud_gif_tag);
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

int particle_cloud_begin(void)
{
    void *p=effect_packet_open(0x1,0x2,0);
    sceVif1PkOpenGifTag(p,particle_cloud_setup_gif_tag);
    sceVif1PkAddGsAD(p,8,0x1ff001fffULL);
    sceVif1PkAddGsAD(p,0x42,0x8000000044ULL);
    sceVif1PkCloseGifTag(p);
    return 1;
}

int particle_cloud_end(void) { return 0x1; }

int particle_cloud_step(Group *obj, Param *arg) {
    unsigned char mtx[0x40];
    int ret = 1;
    switch (obj->f10) {
    case 0:
        particle_cloud_init((Obj *)obj, arg);
        if (arg->f30 == 0.0f) {
            obj->f10 = 2;
        } else {
            obj->f10 = 1;
        }
        break;
    case 1:
        if (obj->f14 > arg->f30) {
            obj->f10 = 3;
        }
        /* fallthrough */
    case 2:
        effect_get_clip_matrix(mtx);
        if (!effect_count_clipped_points(mtx, arg->f10, 1)) {
            particle_cloud_draw(obj, (Params *)arg);
        }
        obj->f14 += 0.033333335f;
        break;
    case 3:
    default:
        obj->f0 = 0;
        ret = 0;
        break;
    }
    return ret;
}
