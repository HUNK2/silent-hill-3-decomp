/* effect/water_drops: 0x001f0400 to 0x001f1300. The grouping is well supported. */

#include "effect_request.h"
#include "vector.h"
#include "ps2-helpers/ee-packet-v1.h"
#include "game/effect/water_drops.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/effect_packet_queue.h"
#include "game/effect/effect_projection.h"
#include "game/main/frame_time.h"
#include "game/stage/scene_environment.h"


/* Inferred particle fields. First particle initialized directly. */

typedef struct {
    float age,scale;
    char index,kind,other[6];
    Vector pos,vel,accel,color;
    float size;
    char active,more[19];
    float curve[4];
} Particle;
typedef struct {
    char other[20];
    int state;
    float duration;
    unsigned count;
    Vector origin;
    Particle parts[20];
} Effect;
typedef struct { Vector other,origin; } Input;
#define RANDOM ((float)rand()/2147483648.f-0.5f)
#define DT (1.f/30.f)
/* Particle initialization. Channel and control meanings inferred. */
typedef struct {
    float age, lifetime;
    unsigned char tileX, tileY, variant;
    unsigned flags;
    float pos[4], velocity[4], other[4];
    __int128 color;
    int state;
    char active;
    float control[2][4];
} Particle_1f0a60;

#define RANDOM_1f0a60() ((float)rand() / 2147483648.0f - 0.5f)
#define STEP (1.0f / 30.0f)
#define SET(v,x,y,z) ((v)[0]=(x),(v)[1]=(y),(v)[2]=(z),(v)[3]=0.0f)

typedef struct {
    float f0;
    float f4;
    char pad8[0x8];
    Vector f10;
    Vector f20;
    Vector f30;
    char pad40[0x14];
    unsigned char f54;
    char pad55[0x2B];
} Item;
typedef struct {
    char pad0[0x1C];
    unsigned int f1C;
    char pad20[0x10];
    Item items[1];
} Obj;
/* Inferred sprite batch. Inactive particles copy the first position.
   The header receives the number of rendered sprites. */

typedef union { Quad word; unsigned long long fields[2]; } Header;
typedef float Matrix_1f0ef0[4][4];
typedef union { Quad q; int v[4]; } Position;
typedef struct {
    float time,delay;
    unsigned char u,v;
    signed char frame;
    char flags[5];
    Vector pos;
    float work[8],color[4],size;
    unsigned char animate,pad[3];
    float initial,final,limit,rate,alpha,lastAlpha,stop,fade,extra[2];
} Particle_1f0ef0;
typedef struct {
    int work[7];
    unsigned count;
    float fields[4];
    Particle_1f0ef0 items[1];
} Scene;
/* One GIF packet template of 3 aligned quadwords. */
typedef struct {
    __int128 rows[3];
} Packet;
typedef struct {
    int f0;
    unsigned char pad4[0xc];
    unsigned char f10;
    unsigned char pad11[0x3];
    float f14;
    float f18;
    unsigned char pad1c[0x4];
    unsigned char f20[0x10];
} Obj_1f1300;

extern void srand(int);
extern int rand(void);
extern void sceVu0MulMatrix(Matrix_1f0ef0,Matrix_1f0ef0,Matrix_1f0ef0);
extern void sceVu0AddVector(void *, const void *, const void *);
extern void sceVu0ScaleVector(void *, const void *, float);
extern void sceVu0TransMatrix(Matrix_1f0ef0,Matrix_1f0ef0,float *);
extern void sceVu0FTOI0Vector(Quad *,float *);
extern long long float_to_double(float);
extern long long softfloat_add_double(long long,long long);
extern float double_to_float(long long);
extern long long fabs(long long);
extern void character_get_joint_matrix(Matrix *, int, int, int);
extern Quad **effect_packet_get_current(int);
extern Packet **effect_packet_open(int, int, int);
extern void effect_ramp_init(float *,float,float,float);
extern void effect_get_quad_uv_64(Quad *,int,int);
extern void effect_get_upright_quad_corners(Vector *);
extern void effect_project_point_fixed(Position *,Vector *,Matrix_1f0ef0,Matrix_1f0ef0,Vector *,int);
extern int effect_count_clipped_points(void *, void *, int);
extern int effect_get_world_screen_matrix(void *);
extern int effect_create(EffectRequest *);
extern void water_drops_init(Effect *e,Input *p);
extern void FUN_001f05e0(Effect *e);
extern void water_drops_init_trail(float *origin, Particle_1f0a60 *p);
extern void water_drops_move(Obj *o);
extern void water_drops_draw(Scene *scene, void *unused2);
extern float water_drops_head_alpha_ramp[];
extern float water_drops_trail_ramp_table[];
extern float water_drops_trail_lifetime_frames;
extern Vector water_drops_head_color;
extern float water_drops_head_fall_speed;
extern float water_drops_head_gravity_scale;
extern Vector water_drops_trail_color;
extern Header water_drops_draw_gif_tag;
extern const Packet water_drops_begin_packet;

static inline float centered(float base, int random, float spread)
{
    return base + spread * ((float)random / 2147483648.0f - 0.5f);
}
static inline int prepare_height(float bias, int mode, volatile float *height)
{
    *height = bias;
    if (mode != 0xc)
        return 0;
    *height = bias;
    srand(0x3039);
    return 0;
}
void water_drops_create(void)
{
    EffectRequest particle;
    Vector direction;
    Vector center;
    Matrix transform;
    int mode, i;

    mode = cutscene_get_id();
    particle.effect_class = 0x17;
    particle.object_id = 0;
    particle.id_output = 0;
    character_get_joint_matrix(&transform, 0x100, 0, 0);
    center.quad = transform.row[3].quad;
    i = prepare_height(-1200.0f, mode, &center.v[1]);
    do {
        Vector *position;
        float z, y;
        z = centered(center.v[2], rand(), 2500.0f);
        y = centered(-2000.0f, rand(), 1000.0f);
        particle.position.v[0] = centered(center.v[0], rand(), 2500.0f);
        particle.position.v[1] = y;
        particle.position.v[3] = 0.0f;
        particle.position.v[2] = z;
        scene_get_view_direction(&direction);
        sceVu0ScaleVector(&direction, &direction, 500.0f);
        position = &particle.position;
        sceVu0AddVector(position, position, &direction);
        effect_create(&particle);
    } while (++i < 10);
}

void water_drops_init(Effect *e,Input *p)
{
    e->state=0;
    e->origin.quad=p->origin.quad;
    e->count=20;
    FUN_001f05e0(e);
}
void FUN_001f05e0(Effect *e)
{
    Vector color=water_drops_head_color;
    float x,y,z,vx,vy,vz;
    int i;
    Particle *p;
    float *curve=water_drops_head_alpha_ramp;
    float gravity;
    z=DT*(30.f*RANDOM);
    y=DT*(30.f*water_drops_head_fall_speed);
    x=DT*(30.f*RANDOM);
    for(i=0;i<1;i++){
        p=&e->parts[i];
        p->active=0;
        p->age=0;
        p->scale=0.5f;
        if(i%2){p->index=3;p->kind=6;}
        else {p->index=3;p->kind=7;}
        p->pos.quad=e->origin.quad;
        vz=z+DT*(30.f*(10.f*RANDOM));
        vy=y+DT*(30.f*(3.f*RANDOM));
        vx=x+DT*(30.f*(10.f*RANDOM));
        p->vel.v[0]=vx;
        p->vel.v[1]=vy;
        p->vel.v[2]=vz;
        p->vel.v[3]=0;
        if(cutscene_get_id()==10) p->vel.v[1]=y+DT*(10.f*(3.f*RANDOM));
        gravity=DT*(DT*(500.f*water_drops_head_gravity_scale));
        p->accel.v[0]=0;
        p->accel.v[1]=gravity;
        p->accel.v[2]=0;
        p->accel.v[3]=0;
        if(i==0) e->duration=DT*((100.f+100.f*RANDOM-e->origin.v[1])/p->vel.v[1]);
        p->color.quad=color.quad;
        p->size=20.f;
        effect_ramp_init(p->curve,curve[0],curve[1],DT*(15.f+curve[2]));
    }
    for(i=1;i<e->count;i++){
        p=&e->parts[i];
        water_drops_init_trail((float *)e,(Particle_1f0a60 *)p);
        p->age-=2.f*(DT*(i-1));
    }
}

void water_drops_init_trail(float *origin, Particle_1f0a60 *p)
{
    float *cfg = water_drops_trail_ramp_table;
    Vector color = water_drops_trail_color;
    float x, y, z;
    long long r;
    p->active = 1;
    p->age = 0.0f;
    p->lifetime = STEP * (water_drops_trail_lifetime_frames + 2.0f*RANDOM_1f0a60());
    if (rand() / (2147483647 / 2)) {
        p->tileX = 3;
        p->tileY = 6;
    } else {
        p->tileX = 3;
        p->tileY = 7;
    }
    p->variant = rand() / (2147483647 / 4);
    z = origin[18] + 10.0f * RANDOM_1f0a60();
    y = origin[17];
    x = origin[16] + 10.0f * RANDOM_1f0a60();
    SET(p->pos,x,y,z);
    z = 5.0f * RANDOM_1f0a60();
    y = STEP * (150.0f + 20.0f*RANDOM_1f0a60());
    x = 5.0f * RANDOM_1f0a60();
    SET(p->velocity,x,y,z);
    p->color = color.quad;
    r = fabs(float_to_double(20.0f*RANDOM_1f0a60()));
    effect_ramp_init(p->control[0],cfg[0],double_to_float(softfloat_add_double(float_to_double(cfg[1]),r)),STEP*cfg[2]);
    effect_ramp_init(p->control[1],cfg[3],cfg[4],STEP*cfg[5]);
}

void water_drops_move(Obj *o) {
    unsigned int i;
    Vector tmp;
    Item *it;

    for (i = 0; i < o->f1C; i++) {
        it = &o->items[i];
        if (it->f54 == 0) {
            sceVu0AddVector(&it->f20, &it->f20, &it->f30);
            sceVu0ScaleVector(&tmp, &it->f20, -0.1f);
            sceVu0AddVector(&it->f20, &it->f20, &tmp);
            sceVu0AddVector(&it->f10, &it->f10, &it->f20);
        } else {
            if (it->f0 > it->f4) {
                water_drops_init_trail((float *)o, (Particle_1f0a60 *)it);
            }
            sceVu0AddVector(&it->f10, &it->f10, &it->f20);
            it->f10.f.x += 2.236f;
            it->f10.f.z -= 2.236f;
        }
        it->f0 += frame_get_seconds();
    }
}

void water_drops_draw(Scene *scene, void *unused2)
{
    Header header=water_drops_draw_gif_tag;
    Position first,last;
    Quad rgba;
    Vector tmp;
    Matrix_1f0ef0 camera,model,mv,projection,mvp;
    Quad uv[4];
    Vector corner[4];
    int count=0;
    Quad **out,*tag;
    unsigned i,space=effect_packet_get_free_bytes(1);
    if(space>=scene->count*80+10){
        out=effect_packet_get_current(1);
        effect_get_upright_quad_corners(corner);
        water_drops_move((Obj *)scene);
        effect_get_world_screen_matrix(camera);
        effect_get_clip_matrix(projection);
        tag=(*out)++;
        for(i=0;i<scene->count;i++){
            Particle_1f0ef0 *p=&scene->items[i];
            if(p->time<0){
                p->pos.quad=scene->items[0].pos.quad;
                continue;
            }
            effect_get_billboard_matrix(model);
            if(p->animate==1){
                p->size=p->initial+p->rate*p->time;
                if(p->time>p->limit) p->size=p->final;
            }
            sceVu0ScaleVector(model[0],model[0],p->size);
            sceVu0ScaleVector(model[1],model[1],p->size);
            sceVu0ScaleVector(model[2],model[2],p->size);
            sceVu0TransMatrix(model,model,p->pos.v);
            sceVu0MulMatrix(mv,camera,model);
            sceVu0MulMatrix(mvp,projection,model);
            p->color[3]=p->alpha+p->fade*p->time;
            if(p->time>=p->stop) p->color[3]=p->lastAlpha;
            if(p->color[3]<=0.0f) p->color[3]=0.0f;
            sceVu0FTOI0Vector(&rgba,p->color);
            effect_project_point_fixed(&first,&tmp,mv,mvp,&corner[0],63);
            effect_project_point_fixed(&last,&tmp,mv,mvp,&corner[3],63);
            effect_get_quad_uv_64(uv,p->u,p->v);
            (*out)[0]=rgba;
            (*out)[2]=first.q;
            (*out)[4]=last.q;
            count++;
            switch(p->frame){
            case 0:
                (*out)[1]=uv[0];
                (*out)[3]=uv[3];
                break;
            case 1:
                (*out)[1]=uv[2];
                (*out)[3]=uv[1];
                break;
            case 2:
                (*out)[1]=uv[3];
                (*out)[3]=uv[0];
                break;
            case 3:
                (*out)[1]=uv[1];
                (*out)[3]=uv[2];
                break;
            }
            *out+=5;
        }
        header.fields[0]=0x502b400000000000ULL|count;
        *tag=header.word;
    }
}

int water_drops_begin(void)
{
    int result;
    int channel;
    Packet **cursor;
    Packet packet;

    /* The channel requested from the packet buffer is also the result. */
    result = channel = 1;
    cursor = effect_packet_open(channel, 4, 0);
    packet = water_drops_begin_packet;
    sh3_packet_copy3(*cursor, &packet);
    ++*cursor;
    return result;
}

int water_drops_end(void) { return 0x1; }

int water_drops_step(Obj_1f1300 *obj, void *arg) {
    extern void water_drops_draw(void *, void *);
    unsigned char mtx[0x40];
    int ret = 1;
    switch (obj->f10) {
    case 0:
        water_drops_init((Effect *)obj, arg);
        obj->f10 = 1;
        break;
    case 1:
        if (obj->f14 > obj->f18) {
            obj->f10 = 2;
        }
        if (cutscene_get_id() == 0) {
            effect_get_clip_matrix(mtx);
            if (effect_count_clipped_points(mtx, obj->f20, 1) == 0) {
                water_drops_draw(obj, arg);
            }
        } else {
            water_drops_draw(obj, arg);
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
