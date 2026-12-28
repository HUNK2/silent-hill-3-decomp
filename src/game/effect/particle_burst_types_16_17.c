/* effect/particle_burst_types_16_17: 0x00333ac0 to 0x00334860. The grouping is likely. */

#include "vector.h"
#include "game/effect/particle_burst_types_16_17.h"
#include "game/effect/effect_projection.h"
#include "game/save/game_data.h"

typedef struct Emitter Emitter;

typedef int q128 __attribute__((mode(TI)));
typedef struct Item {
    char pad0[0x1c];
    int f1c;
    char pad1[0x30];
    float f50;
    char pad2[0x8];
    float f5c;
    char pad3[0x10];
} Item;
typedef struct Obj {
    char pad0[0x14];
    int f14;
    int f18;
    int f1c;
    char f20[0x10];
    Item items[1];
    char pad1[0x995c];
    int f99fc;
} Obj;
typedef struct Cfg {
    char pad0[0x10];
    char f10[0x10];
    char f20[0x10];
    char pad1[0x8];
    int f38;
} Cfg;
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
typedef struct VecQ { q128 q; } VecQ;
typedef struct {
    float origin[4], position[4], unknown20[4], velocity[4], vector[4];
    float age, life, size, weight;
    int phase;
} Particle;
typedef struct {
    char pad0[0x10];
    float v1[3];
    int f1C;
    float v2[3];
    char pad2C[0x20];
    float f4C;
    float f50;
    float f54;
    float f58;
    float f5C;
    int pad60;
    int f64;
} Obj_333e70;
/* Inferred effect simulation and rendering. Collision tests rotate
   through a subset of up to 300 particles in two 30-entry banks. */

typedef union { Quad q; int v[4]; } Vertex;
typedef float MatrixView[4][4];
typedef struct {
    float velocity[4],pos[4],last[4],work[4],color[4];
    float life,size,other[2];
    int frame,pending,index,flags;
} Particle_334030;
typedef struct { int fields[24]; } Trace;
typedef struct {
    float data[7],intensity,state[4];
    Particle_334030 items[300];
    Trace trace[2][30];
    unsigned first,bank;
    int channel,collide;
} Effect;
typedef struct { float data[4],pos[4],dir[4]; int fields[2],type; } Params;
typedef struct {
    int f0;
    unsigned char pad4[0xc];
    unsigned char f10;
    unsigned char pad11[0x3];
    float f14;
    unsigned char pad18[0x8];
    unsigned char f20[0x10];
    unsigned char pad30[0x99c8];
    int f99f8;
} Obj_334760;
typedef struct {
    unsigned char pad0[0x10];
    unsigned char f10[0x10];
    unsigned char f20[0x10];
} Arg;

extern int rand(void);
extern void sceVif1PkOpenGifTag(void *, Quad);
extern void sceVif1PkCloseGifTag(void *);
extern void sceVif1PkAddGsAD(void *,int,unsigned long long);
extern void sceVu0ApplyMatrix(void *,float *,float *);
extern void sceVu0MulMatrix(MatrixView,MatrixView,MatrixView);
extern float sceVu0InnerProduct(const float *, const float *);
extern void sceVu0AddVector(void *, void *, void *);
extern void sceVu0ScaleVector(float *, float *, float);
extern void sceVu0TransMatrix(MatrixView,MatrixView,float *);
extern void sceVu0CopyVector(void *, const void *);
extern void sceVu0FTOI0Vector(Quad *,float *);
extern void sceVu0UnitMatrix(float *);
extern Quad **effect_packet_get_current(int);
extern void *effect_packet_open(int,int,int);
extern void effect_project_point_fixed(int *,float *,MatrixView,MatrixView,float *,int);
extern int effect_count_clipped_points(void *, void *, int);
extern int effect_get_world_screen_matrix(float (*)[4]);
extern int battle_queue_attack_directed(Trace *, float *, float *, unsigned short);
extern void battle_collect_effect_hits(Trace *);
extern int weapon_spray_puff_init(Obj *a0, Cfg *a1);
extern void weapon_spray_puff_init_particle(Particle *p, Emitter *e, const float *origin);
extern void weapon_spray_puff_update_particle(Obj_333e70 *o, Emitter *p, void *a2, void *a3, float *offset, float dt);
extern int weapon_spray_puff_draw(Effect *context,Params *params);
extern float weapon_spray_puff_quad_vertices_and_uvs[][4];
extern Quad *weapon_spray_puff_frame_uv_table[];
extern Quad weapon_spray_puff_gif_tag;
extern float weapon_spray_puff_bounce_factor_x;
extern float weapon_spray_puff_bounce_factor_y;
extern float weapon_spray_puff_bounce_factor_z;
extern float weapon_spray_puff_speed_up_frames;
extern __int128 weapon_spray_puff_setup_gif_tag;
extern __int128 weapon_spray_puff_mirrored_setup_gif_tag;
extern VecQ weapon_spray_puff_initial_offset;
extern Emitter weapon_spray_puff_presets[];

int weapon_spray_puff_init(Obj *a0, Cfg *a1) {
    VecQ tmp;
    unsigned int i;
    Item *it;
    Emitter *tbl;
    a0->f14 = 0;
    a0->f1c = 0;
    tmp = weapon_spray_puff_initial_offset;
    sceVu0CopyVector(a0->f20, &tmp);
    a1->f38 = a1->f38 % 9;
    tbl = &weapon_spray_puff_presets[a1->f38];
    for (i = 0; i < tbl->count; i++) {
        it = &a0->items[i];
        weapon_spray_puff_init_particle((Particle *)it, tbl, (const float *)a1->f20);
        sceVu0AddVector((char *)it + 0x10, (char *)it + 0x10, a1->f10);
        it->f1c = 0;
        it->f50 = it->f5c * (0.01f * (float)(rand() % 100));
    }
    a0->f99fc = 0;
    return 1;
}

#pragma divbyzerocheck on
void weapon_spray_puff_init_particle(Particle *p, Emitter *e, const float *origin)
{
    float radius = 0.5f * (e->width[0] + e->width[2]);
    float ratio;
    if (e->axis[0]) radius = e->width[0];
    if (e->axis[1]) radius = e->width[1];
    if (e->axis[2]) radius = e->width[2];
    radius *= radius;
    sceVu0CopyVector(p->origin, origin);
    p->origin[3] = 0;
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

void weapon_spray_puff_update_particle(Obj_333e70 *o, Emitter *p, void *a2, void *a3, float *offset, float dt) {
    float t;
    float inv;

    if (o->f50 > o->f5C) {
        weapon_spray_puff_init_particle((Particle *)o, p, (const float *)a3);
        o->f5C *= dt;
        sceVu0ScaleVector(o->v1, o->v1, dt);
        sceVu0AddVector(o->v1, o->v1, a2);
        sceVu0CopyVector(o->v2, a2);
        o->f1C = 0;
        o->f64 = 0;
    }
    t = o->f50 * (1.0f / o->f5C);
    inv = 1.0f - t;
    weapon_spray_puff_calc_offset((volatile float *)o, offset);
    if (o->f58 > 0.0f) {
        o->f58 += p->f14;
    }
    o->f50 += 1.0f / 30.0f;
    o->f4C = dt * (p->f1C * inv);
    o->f54 = dt * (p->life * t);
}

void weapon_spray_puff_calc_offset(volatile float *p,void *dest)
{
    float matrix[16];
    float dimension;
    sceVu0UnitMatrix(matrix);
    matrix[0]=matrix[10]=p[20]*p[22];
    matrix[5]=p[20];
    dimension=p[20];
    matrix[13]=dimension*dimension;
    matrix[15]=0;
    sceVu0ApplyMatrix(dest,matrix,(float *)(p+12));
}

#pragma divbyzerocheck on
int weapon_spray_puff_draw(Effect *context,Params *params)
{
    extern void weapon_spray_puff_update_particle(Particle_334030 *,Emitter *,float *,float *,float *,float);
    Quad **out;
    Particle_334030 *p;
    unsigned i;
    unsigned count;
    Quad *uv;
    Emitter *config;
    Effect *effect;
    float (*corners)[4];
    int type;
    float force;
    unsigned value;
    MatrixView model,mv,camera,mvp,projection;
    Vertex point;
    Quad color;
    float offset[4],tmp[4],delta[4],from[4],to[4];
    config=&weapon_spray_puff_presets[params->type];
    effect=context;
    out=effect_packet_get_current(effect->channel);
    count=0;
    corners=weapon_spray_puff_quad_vertices_and_uvs;
    type=48;
    value=game_data_get_last_rank();
    if(value==100){force=350;type=49;}
    else if(value>=85) force=250;
    else if(value>=70) force=200;
    else force=100;
    effect_get_world_screen_matrix(camera);
    effect_get_clip_matrix(projection);
    effect->bank^=1;
    for(i=0;i<config->count;i++){
        p=&effect->items[i];
        sceVu0CopyVector(delta,p->velocity);
        weapon_spray_puff_update_particle(p,config,params->pos,params->dir,offset,effect->intensity);
        if(p->life<=weapon_spray_puff_speed_up_frames*(1.0f/30))
            sceVu0ScaleVector(delta,delta,p->life/(weapon_spray_puff_speed_up_frames*(1.0f/30)));
        if(effect->collide){
            if(effect->first<=i && count<20){
                float ratio=0;
                sceVu0CopyVector(from,p->last);
                sceVu0AddVector(p->pos,p->pos,delta);
                sceVu0CopyVector(to,p->pos);
                if(0.0f!=p->life){
                    ratio=p->life/config->base;
                    if(ratio>1.0f) ratio=1.0f;
                }
                to[3]=10.0f+ratio*(force*effect->intensity);
                battle_queue_attack_directed(&effect->trace[effect->bank^1][count], from, to, type);
                p->index=count;
                p->pending=1;
                count++;
            }else{
                if(p->pending){
                    battle_collect_effect_hits(&effect->trace[effect->bank][p->index]);
                    if(effect->trace[effect->bank][p->index].fields[1]==2){
                        sceVu0CopyVector(p->last,p->pos);
                        p->velocity[0]*=weapon_spray_puff_bounce_factor_x;
                        p->velocity[1]*=weapon_spray_puff_bounce_factor_y;
                        p->velocity[2]*=weapon_spray_puff_bounce_factor_z;
                        delta[0]*=weapon_spray_puff_bounce_factor_x;
                        delta[1]*=weapon_spray_puff_bounce_factor_y;
                        delta[2]*=weapon_spray_puff_bounce_factor_z;
                    }
                    p->pending=0;
                }
                sceVu0AddVector(p->pos,p->pos,delta);
            }
        }
        effect_get_billboard_matrix(model);
        sceVu0ScaleVector(model[0],model[0],p->size);
        sceVu0ScaleVector(model[1],model[1],p->size);
        sceVu0ScaleVector(model[2],model[2],p->size);
        sceVu0TransMatrix(model,model,p->pos);
        sceVu0TransMatrix(model,model,offset);
        sceVu0MulMatrix(mv,camera,model);
        sceVu0MulMatrix(mvp,projection,model);
        uv=weapon_spray_puff_frame_uv_table[p->frame];
        sceVu0FTOI0Vector(&color,p->color);
        sceVif1PkOpenGifTag(out,weapon_spray_puff_gif_tag);
        (*out)[0]=color;
        effect_project_point_fixed(point.v,tmp,mv,mvp,corners[0],63);
        (*out)[1]=uv[0];
        point.v[2]+=800;
        (*out)[2]=point.q;
        effect_project_point_fixed(point.v,tmp,mv,mvp,corners[3],63);
        (*out)[3]=uv[3];
        point.v[2]+=800;
        (*out)[4]=point.q;
        *out+=5;
        sceVif1PkCloseGifTag(out);
    }
    effect->first+=20;
    effect->first%=config->count;
    return 0;
}
#pragma divbyzerocheck reset

int weapon_spray_puff_begin(void)
{
    void *p=effect_packet_open(0x2,0x3,0);
    sceVif1PkOpenGifTag(p,weapon_spray_puff_setup_gif_tag);
    sceVif1PkAddGsAD(p,8,0x1ff001fffULL);
    sceVif1PkAddGsAD(p,0x42,0x8000000044ULL);
    sceVif1PkCloseGifTag(p);
    return 1;
}

int weapon_spray_puff_end(void) { return 0x1; }

int weapon_spray_puff_begin_mirrored(void)
{
    void *p=effect_packet_open(0x1,0x3,0);
    sceVif1PkOpenGifTag(p,weapon_spray_puff_mirrored_setup_gif_tag);
    sceVif1PkAddGsAD(p,8,0x1ff001fffULL);
    sceVif1PkAddGsAD(p,0x42,0x8000000044ULL);
    sceVif1PkCloseGifTag(p);
    return 1;
}

int weapon_spray_puff_end_mirrored(void) { return 0x1; }

int weapon_spray_puff_step(Obj_334760 *obj, Arg *arg) {
    unsigned char mtx[0x40];
    int ret = 1;
    sceVu0CopyVector(obj->f20, arg->f20);
    switch (obj->f10) {
    case 0:
        weapon_spray_puff_init((Obj *)obj, (Cfg *)arg);
        obj->f10 = 1;
        obj->f99f8 = 2;
        break;
    case 1:
        effect_get_clip_matrix(mtx);
        if (effect_count_clipped_points(mtx, arg->f10, 1) == 0) {
            weapon_spray_puff_draw((Effect *)obj, (Params *)arg);
        } else {
            weapon_spray_puff_draw((Effect *)obj, (Params *)arg);
        }
        obj->f14 += 0.033333335f;
        break;
    case 2:
    default:
        obj->f0 = 0;
        ret = 0;
        break;
    }
    return ret;
}

int weapon_spray_puff_step_mirrored(Obj_334760 *obj, Arg *arg) {
    unsigned char mtx[0x40];
    int ret = 1;
    sceVu0CopyVector(obj->f20, arg->f20);
    switch (obj->f10) {
    case 0:
        weapon_spray_puff_init((Obj *)obj, (Cfg *)arg);
        obj->f10 = 1;
        obj->f99f8 = 1;
        break;
    case 1:
        effect_get_clip_matrix(mtx);
        if (effect_count_clipped_points(mtx, arg->f10, 1) == 0) {
            weapon_spray_puff_draw((Effect *)obj, (Params *)arg);
        } else {
            weapon_spray_puff_draw((Effect *)obj, (Params *)arg);
        }
        obj->f14 += 0.033333335f;
        break;
    case 2:
    default:
        obj->f0 = 0;
        ret = 0;
        break;
    }
    return ret;
}
