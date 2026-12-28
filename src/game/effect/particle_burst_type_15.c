/* effect/particle_burst_type_15: 0x00331960 to 0x00332610. The grouping is likely. */

#include "vector.h"
#include "game/effect/particle_burst_type_15.h"
#include "game/effect/effect_projection.h"
#include "game/input/pad_manager.h"

typedef struct Param Param;
typedef struct Emitter Emitter;
typedef struct Particle Particle;

typedef struct { int w[4]; } __attribute__((aligned(16))) Qw;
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
    int fields[4];
    float pos[4];
    float dir[4];
    float delay;
    float duration;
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
typedef struct { char pad0[0x14]; int f14, f18, pad1C; float f20; char pad24[0xC]; Qw pos; Particle items[1]; } Obj;
typedef struct {
    char pad0[0x2C];
    float f2C;
    float f30;
    float f34;
    float f38;
    float f3C;
} Obj_331d20;
/* Draw effect billboard. Color, position and brightness roles inferred. */
typedef union { __int128 quad; int i[4]; float f[4]; } Vec;
typedef struct { Vec *cursor; } Stream;
typedef struct { Vec pos, fields, color; float phase, size; unsigned data[2], tile, extra[3]; } Particle_332050;
typedef struct { char header[28]; float dt; Vec data, shift; Particle_332050 items[1]; } Group;
typedef struct { Vec header, offset; char data[24]; int shape; float angle; } Params;
typedef struct Packet Packet;
/* Inferred effect callback and projection test. Both outcomes in the
   original call the same update and finish routines. */
typedef struct {
    int active,data[3];
    unsigned char step,pad[3];
    float time,work,ratio,radius,fields[3],offset[4];
} Effect;

extern int rand(void);
extern void sceVif1PkOpenGifTag(void *, __int128);
extern void sceVif1PkCloseGifTag(void *);
extern void sceVif1PkAddGsAD(Packet *,int,unsigned long long);
extern void sceVu0ApplyMatrix(void *, void *, void *);
extern void sceVu0MulMatrix(Vec *,Vec *,Vec *);
extern float sceVu0InnerProduct(const float *, const float *);
extern void sceVu0AddVector(void *, void *, void *);
extern void sceVu0SubVector(float *,float *,float *);
extern void sceVu0ScaleVector(void *, const void *, float);
extern void sceVu0TransMatrix(Vec *,Vec *,Vec *);
extern void sceVu0CopyVector(void *, const void *);
extern void sceVu0FTOI0Vector(Vec *,Vec *);
extern void sceVu0UnitMatrix(void *);
extern void sceVu0RotMatrixY(Vec *,Vec *,float);
extern Stream *effect_packet_get_current(int);
extern Packet *effect_packet_open(int,int,int);
extern void effect_project_point_fixed(Vec *,Vec *,Vec *,Vec *,Vec *,int);
extern int effect_count_clipped_points(float *,float *,int);
extern int effect_get_world_screen_matrix(Vec *);
extern int battle_queue_attack_directed(void *, float *, float *, int);
extern int enemy_214_puff_init(Obj *o, Param *p);
extern void enemy_214_puff_init_particle(Particle *p, Emitter *e);
extern void enemy_214_puff_update_particle(Obj_331d20 *o, Emitter *p, void *a2, float scale);
extern int enemy_214_puff_update_dying(Obj_331d20 *o, Emitter *p, void *a2, float dt);
extern int enemy_214_puff_draw(Group *e, Params *p);
extern int enemy_214_puff_draw_dying(Group *e, Params *p);
extern Vec enemy_214_puff_quad_vertices_and_uvs[];
extern Vec *enemy_214_puff_frame_uv_table[];
extern Emitter enemy_214_puff_presets[];
extern __int128 enemy_214_puff_gif_tag;
extern __int128 enemy_214_puff_dying_gif_tag;
extern __int128 enemy_214_puff_setup_gif_tag;
extern float enemy_214_puff_attack_start_ratio;
extern float enemy_214_puff_debug_offset_x_step[4];
extern float enemy_214_puff_debug_offset_y_step[4];
extern float enemy_214_puff_debug_offset_z_step[4];
extern Qw enemy_214_puff_initial_offset;
extern Vector enemy_214_puff_debug_offset_reset;
extern Emitter enemy_214_puff_presets[];

int enemy_214_puff_init(Obj *o, Param *p) {
    unsigned int i;
    Particle *it;
    Emitter *t;
    Qw q;
    o->f14 = 0;
    q = enemy_214_puff_initial_offset;
    sceVu0CopyVector(&o->pos, &q);
    p->idx = p->idx % 11;
    t = &enemy_214_puff_presets[p->idx];
    for (i = 0; i < t->count; i++) {
        it = &o->items[i];
        enemy_214_puff_init_particle(it, t);
        it->age = it->weight * (0.01f * (float)(rand() % 100));
    }
    o->f18 = 100;
    switch (p->idx) {
    case 2: case 3: o->f20 = 300.0f; break;
    default: o->f20 = 150.0f; break;
    }
    return 1;
}

#pragma divbyzerocheck on
void enemy_214_puff_init_particle(Particle *p, Emitter *e)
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

void enemy_214_puff_update_particle(Obj_331d20 *o, Emitter *p, void *a2, float scale) {
    float q;
    float inv;
    float t;
    float w;

    if (o->f30 > o->f3C) {
        enemy_214_puff_init_particle((Particle *)o, p);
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
    enemy_214_puff_calc_offset((volatile float *)o, a2);
    if (o->f38 > 0.0f) {
        o->f38 += p->f14;
    }
    o->f30 += 1.0f / 30.0f;
    o->f2C = scale * (p->f1C * w);
    o->f34 = scale * (p->life * t);
}

int enemy_214_puff_update_dying(Obj_331d20 *o, Emitter *p, void *a2, float dt) {
    int done;
    float q;
    float inv;
    float t;
    float w;

    done = 0;
    if (o->f30 > o->f3C) {
        done = 1;
    }
    q = 0.25f * o->f3C;
    inv = 1.0f / o->f3C;
    t = 1.0f - (o->f30 * inv);
    if (o->f30 < q) {
        w = o->f30 / q;
    } else {
        w = 1.0f - (4.0f / 3.0f) * (inv * (o->f30 - q));
    }
    enemy_214_puff_calc_offset((volatile float *)o, a2);
    if (o->f38 > 0.0f) {
        o->f38 += p->f14;
    }
    o->f30 += 1.0f / 30.0f;
    o->f2C = dt * (p->f1C * w);
    o->f34 = dt * (p->life * t);
    return done;
}

void enemy_214_puff_calc_offset(volatile float *p,void *dest)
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

int enemy_214_puff_draw(Group *e, Params *p)
{
    Vec local[4],screen[4],view[4],rotation[4],clip[4],projection[4],xyz,rgba,offset,depth;
    Vec *verts;
    Stream *s;
    Vec *uv;
    unsigned i;
    Particle_332050 *part;
    Emitter *shape;
    shape = enemy_214_puff_presets + p->shape;
    s = effect_packet_get_current(2);
    verts = enemy_214_puff_quad_vertices_and_uvs;
    sceVu0UnitMatrix(rotation);
    sceVu0RotMatrixY(rotation,rotation,p->angle);
    effect_get_world_screen_matrix(view);
    effect_get_clip_matrix(projection);
    for (i = 0; i < shape->count; ++i) {
        part = &e->items[i];
        enemy_214_puff_update_particle((Obj_331d20 *)part,shape,(void *)&offset,e->dt);
        sceVu0AddVector(&part->pos,&part->pos,&e->shift);
        effect_get_billboard_matrix(local);
        sceVu0ScaleVector(local,local,part->size);
        sceVu0ScaleVector(local+1,local+1,part->size);
        sceVu0ScaleVector(local+2,local+2,part->size);
        sceVu0TransMatrix(local,local,&part->pos);
        sceVu0TransMatrix(local,local,&offset);
        sceVu0ApplyMatrix(local+3,rotation,local+3);
        sceVu0TransMatrix(local,local,&p->offset);
        sceVu0MulMatrix(screen,view,local);
        sceVu0MulMatrix(clip,projection,local);
        uv = enemy_214_puff_frame_uv_table[part->tile];
        sceVu0FTOI0Vector(&rgba,&part->color);
        sceVif1PkOpenGifTag(s,enemy_214_puff_gif_tag);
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

int enemy_214_puff_draw_dying(Group *e, Params *p)
{
    Vec local[4],screen[4],view[4],rotation[4],clip[4],projection[4],xyz,rgba,offset,depth;
    Vec *verts;
    Stream *s;
    Vec *uv;
    unsigned i;
    Particle_332050 *part;
    Emitter *shape;
    int total = 0;
    shape = enemy_214_puff_presets + p->shape;
    s = effect_packet_get_current(2);
    verts = enemy_214_puff_quad_vertices_and_uvs;
    sceVu0UnitMatrix(rotation);
    sceVu0RotMatrixY(rotation,rotation,p->angle);
    effect_get_world_screen_matrix(view);
    effect_get_clip_matrix(projection);
    for (i = 0; i < shape->count; ++i) {
        part = &e->items[i];
        total += enemy_214_puff_update_dying((Obj_331d20 *)part,shape,(void *)&offset,e->dt);
        sceVu0AddVector(&part->pos,&part->pos,&e->shift);
        effect_get_billboard_matrix(local);
        sceVu0ScaleVector(local,local,part->size);
        sceVu0ScaleVector(local+1,local+1,part->size);
        sceVu0ScaleVector(local+2,local+2,part->size);
        sceVu0TransMatrix(local,local,&part->pos);
        sceVu0TransMatrix(local,local,&offset);
        sceVu0ApplyMatrix(local+3,rotation,local+3);
        sceVu0TransMatrix(local,local,&p->offset);
        sceVu0MulMatrix(screen,view,local);
        sceVu0MulMatrix(clip,projection,local);
        uv = enemy_214_puff_frame_uv_table[part->tile];
        sceVu0FTOI0Vector(&rgba,&part->color);
        sceVif1PkOpenGifTag(s,enemy_214_puff_dying_gif_tag);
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
    return total;
}

int enemy_214_puff_begin(void)
{
    Packet *packet = effect_packet_open(0x2,0x2,0);
    sceVif1PkOpenGifTag(packet, enemy_214_puff_setup_gif_tag);
    sceVif1PkAddGsAD(packet, 8,0x1ff001fffULL);
    sceVif1PkAddGsAD(packet, 0x42,0x8000000044ULL);
    sceVif1PkCloseGifTag(packet);
    return 1;
}

int enemy_214_puff_end(void) { return 0x1; }

int enemy_214_puff_step(void *arg,Param *p)
{
    int keep=1;
    Effect *e=arg;
    unsigned count=0;
    float m[16],a[4],b[4],c[4],d2[4];
    switch(e->step){
    case 0:
        enemy_214_puff_init((Obj *)e,p);
        if(p->delay==0) e->step=2;
        else e->step=1;
        break;
    case 1:
        if(e->time>p->delay) e->step=3;
    case 2:
        if(e->time>p->duration){
            e->ratio=1;
            count=1;
        }else{
            e->ratio=e->time/p->duration;
            if(e->ratio>enemy_214_puff_attack_start_ratio) count=1;
        }
        effect_get_clip_matrix(m);
        if(!effect_count_clipped_points(m,p->pos,1)) enemy_214_puff_draw((Group *)e,(Params *)p);
        else enemy_214_puff_draw((Group *)e,(Params *)p);
        if(count) {
            sceVu0CopyVector(a,p->pos);
            sceVu0CopyVector(b,p->pos);
            a[1]-=100;
            b[1]-=100;
            b[3]=e->radius;
            battle_queue_attack_directed(0, a, b, 201);
        }
        if(pad_is_button_on(1,0,0x100)){
            Vector reset=enemy_214_puff_debug_offset_reset;
            sceVu0CopyVector(e->offset,reset.v);
        }
        if(pad_is_button_on(1,0,0x1000)) sceVu0AddVector(e->offset,e->offset,enemy_214_puff_debug_offset_z_step);
        if(pad_is_button_on(1,0,0x2000)) sceVu0SubVector(e->offset,e->offset,enemy_214_puff_debug_offset_z_step);
        if(pad_is_button_on(1,0,0x4000)) sceVu0AddVector(e->offset,e->offset,enemy_214_puff_debug_offset_x_step);
        if(pad_is_button_on(1,0,0x8000)) sceVu0SubVector(e->offset,e->offset,enemy_214_puff_debug_offset_x_step);
        if(pad_is_button_on(1,0,0x20)) sceVu0AddVector(e->offset,e->offset,enemy_214_puff_debug_offset_y_step);
        if(pad_is_button_on(1,0,0x80)) sceVu0SubVector(e->offset,e->offset,enemy_214_puff_debug_offset_y_step);
        e->time+=1.0f/30.0f;
        break;
    case 3: {
        Emitter *d=&enemy_214_puff_presets[p->idx];
        effect_get_clip_matrix(m);
        if(!effect_count_clipped_points(m,p->pos,1)) count+=enemy_214_puff_draw_dying((Group *)e,(Params *)p);
        else count+=enemy_214_puff_draw_dying((Group *)e,(Params *)p);
        if(count<(d->count>>2)) {
            sceVu0CopyVector(c,p->pos);
            sceVu0CopyVector(d2,p->pos);
            c[1]-=100;
            d2[1]-=100;
            d2[3]=e->radius;
            battle_queue_attack_directed(0, c, d2, 201);
        }
        if(d->count<=count) e->step=4;
        break;
    }
    case 4:
    default:
        e->active=0;
        keep=0;
    }
    return keep;
}
