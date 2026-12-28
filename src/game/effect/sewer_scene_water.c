/* effect/sewer_scene_water: 0x002cd950 to 0x002d0130. The grouping is likely. */

#include "effect_request.h"
#include "vector.h"
#include "ps2-helpers/vu-geometry-v1.h"
#include "game/effect/sewer_scene_water.h"
#include "game/cutscene/cutscene_play.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/effect/screen_filter_track.h"
#include "game/effect/water_surface_29ac70.h"
#include "game/main/frame_time.h"
#include "game/stage/scene_environment.h"

typedef struct Sprite Sprite;
typedef struct Vertex Vertex;
typedef struct Ring Ring;
typedef struct Effect Effect;
typedef struct Elem Elem;
typedef struct Block Block;

/* The second point has only three initialized coordinates at this call site. */

/* Inferred radial particle groups. Even children of the alternate
 * type retain their previous size, assumed initialized by the owner. */
typedef struct {
    float x,y,z,dx,dy,dz;
    short kind;
    unsigned char alpha,flags;
    int other;
    float size,phase;
} Child;
typedef struct {
    int special;
    float drift,x,y,z,dx,dy,dz;
    short kind;
    unsigned char alpha,flags;
    int other;
    float size,phase;
    Child child[7];
} Group;
/* Fourteen rings of radial particles. Delay and phase roles inferred. */
struct Vertex {
    float pos[4];
    float angle;
    float noise;
    float phase;
    float dx;
    float dz;
    float u;
    float v;
    float reserved;
};
struct Ring {
    Vertex points[32];
    float alpha;
    float alpha_604;
    float x;
    float y;
    float z;
    float w;
    float scale;
    float unused;
};
/* Inferred randomly placed rotating quads. Corner vectors supply
   both position offsets and outward velocities. */
struct Elem {
    float x;
    float z;
    float vx;
    float vz;
    float u;
    float v;
};
struct Block {
    Elem corners[4];
    float y;
    float velocity;
    float opacity;
    float phase;
};
/* Inferred three-channel effect dispatcher and camera height reference. */
struct Effect {
    int active;
    int work[4];
    float time;
    int phase[3];
    int frame;
    char reserved28[0xf0];
    int count;
    Group group[80];
    char reserved679c[0x4];
    Ring rings[14];
    Block items[80];
};
typedef struct { int channel; } Options;
typedef struct { int data[4]; Options options; } Params;
typedef struct { float data[4],x,y,z; } Source;
typedef struct {
    char pad0[0x4];
    float t;
    char pad8[0x28];
    char items[7][0x28];
} Entry;
typedef struct {
    char pad0[0x118];
    int count;
    Entry entries[1];
} Manager;
typedef struct Obj {
    float x;
    float y;
    float z;
    float vx;
    float vy;
    float vz;
    char pad0[0x4];
    float f1c;
    float f20;
} Obj;
/* GS packet for eight particles per group. Phase and helper argument types inferred. */
typedef union { unsigned long long halves[2]; __int128 quad; } QuadView;
typedef struct { QuadView *head; } Packet;
/* Inferred sprite drawing with projected size and 512-unit texture coordinates. */
struct Sprite {
    float pos[3];
    float fields[3];
    short type;
    unsigned char alpha;
    unsigned char flags;
    float intensity;
    float size;
    float phase;
};
typedef struct { int state; float phase; Sprite first, others[7]; } Group_2ce930;
typedef struct { int header[70], count; Group_2ce930 groups[1]; } Effect_2ce930;
typedef union {
    unsigned long long tag[2];
    unsigned words[4];
    float stq[4];
    int xyz[4];
} Quad_2ceb50;
typedef struct { float data[4],pos[4]; } Origin;

typedef struct {
    Vector position;
    char pad10[8]; float phase,xRate,zRate,u,v; int pad2c;
} Particle_2cf320;
typedef struct {
    Particle_2cf320 particles[32];
    float intensity, pointSize, time, height, velocity, stiffness, damping;
    int tail;
} Column;
typedef Vector MatrixView[4];
typedef struct {
    float unknown[4];
    float heading, amplitude, time;
} Motion;
/* Project paired rings with wrapped seams. Structure names inferred. */
typedef union { unsigned u[4]; float f[4]; unsigned long long q[2]; } Packet_2cf770;
typedef struct { float fields[4],pos[4]; } Params_2cfbc0;
typedef struct { char data[0xbd60]; Block items[7]; } Effect_2d0130;

extern int rand(void);
extern void sceVu0ApplyMatrix(float *,float *,float *);
extern void sceVu0CopyVector(float *, void *);
extern void sceVu0FTOI4Vector(void *, float *);
extern void sceVu0ScaleVectorXYZ(float *,float *,float);
extern void *effect_packet_open(int, int, int);
extern float math_sin(float);
extern float math_cos(float);
extern float math_random_float(void);
extern void camera_get_position(float *);
extern int effect_create(EffectRequest *);
extern float *water_get_surface_height(float *);
extern void water_splash_create_ring(float, float, float, float, float, Vec4 *, Vec3 *, unsigned short);
extern void sewer_scene_water_spawn_splash(unsigned int id, float factor);
extern void sewer_scene_water_kind0_first_empty(Effect *unused1);
extern void sewer_scene_water_kind0_second_empty(Effect *unused1, float *unused2);
extern void sewer_scene_water_init_bubbles(Effect *e,Source *source,float height,int mode);
extern void sewer_scene_water_move_bubbles(Manager *m, float dt);
extern void sewer_scene_water_move_bubble(Obj *a0, float f12, float f13);
extern void sewer_scene_water_draw_bubbles(Effect_2ce930 *effect, void *a, void *b, void *c);
extern Quad_2ceb50 *sewer_scene_water_draw_bubble(Sprite *s,float *projection,float *view,float *scale,Quad_2ceb50 *out,float angle);
extern void sewer_scene_water_init_rings(Effect *e, Origin *o, float unused3, int mode);
extern void sewer_scene_water_move_rings(Effect *effect, char *unused, int small, float height);
extern void sewer_scene_water_get_ring_normal(float *out, const Motion *motion);
extern void sewer_scene_water_draw_rings(Effect *e, float *m);
extern void sewer_scene_water_init_red_sheets(Effect *e,Params_2cfbc0 *cfg,float base);
extern void sewer_scene_water_move_red_sheets(Effect *obj, float base);
extern void sewer_scene_water_draw_red_sheets(Effect_2d0130 *e, float *matrix);
extern void screen_filter_track_apply(float, void *);
extern char sewer_scene_water_screen_filter_keys[];
extern unsigned char sewer_scene_water_burst_position[];
extern unsigned char sewer_scene_water_bubble_column_position[];
extern int sewer_scene_water_end_is_pending;
extern int sewer_scene_water_step;
extern int screen_filter_track_key_index;
extern float sqrtf(float);

void sewer_scene_water_init(void)
{
    sewer_scene_water_step = 0;
    sewer_scene_water_end_is_pending = 1;
    FUN_00326410();
}
void FUN_00326410(void) { screen_filter_track_key_index = 0; }

/* SH3_RODATA 0x003c77a0 */
void sewer_scene_water_update(void)
{
    extern void sewer_scene_water_spawn_splash(unsigned short, float);
    int sequence = cutscene_get_id();
    float position;
    if (sequence == 0)
        return;
    position = cutscene_get_frame();
    if (0.0f == position)
        position = cutscene_stream_get_frame();

    switch (sequence) {
    case 22:
        break;
    case 23:
        return;
    default:
        return;
    }
    screen_filter_track_apply(position, sewer_scene_water_screen_filter_keys);
    switch (sewer_scene_water_step) {
    case 0:
        if ((int)(0.999f + position) >= 134) {
            sewer_scene_water_spawn_splash(0xacae, -300.0f);
            ++sewer_scene_water_step;
        }
        break;
    case 1:
        if ((int)(0.999f + position) >= 140) {
            sewer_scene_water_spawn_splash(0xac32, 150.0f);
            ++sewer_scene_water_step;
        }
        break;
    case 2:
        if ((int)(0.999f + position) >= 146) {
            sewer_scene_water_spawn_splash(0xac0e, 400.0f);
            ++sewer_scene_water_step;
        }
        break;
    case 3:
        if ((int)(0.999f + position) >= 277) {
            sewer_scene_water_start_burst();
            ++sewer_scene_water_step;
        }
        break;
    case 4:
        if ((int)(0.999f + position) >= 612) {
            screen_filter_track_end();
            sewer_scene_water_start_bubble_column();
            ++sewer_scene_water_step;
        }
        break;
    case 5:
        break;
    }
}

static inline void setPoint(Vec4 *point, float x, float y, float z, float w)
{
    point->x = x;
    point->y = y;
    point->z = z;
    point->w = w;
}
static inline void setVector(Vec3 *vector, float x, float y, float z)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
}
void sewer_scene_water_spawn_splash(unsigned int id, float factor)
{
    unsigned short mask = id;
    Vec4 start;
    Vec3 end;
    setPoint(&start, -101175.0f, 200.0f, 59600.0f, 1.0f);
    setVector(&end, 1000.0f, 1500.0f, 500.0f);
    water_splash_create_ring(125.0f, 5000.0f, factor, 0.3f, 0.0f, &start, &end, mask);
}

void sewer_scene_water_start_burst(void)
{
    sewer_scene_water_create_effect(1, sewer_scene_water_burst_position);
}

void sewer_scene_water_start_bubble_column(void)
{
    sewer_scene_water_create_effect(2, sewer_scene_water_bubble_column_position);
}

void sewer_scene_water_create_effect(int a0, void *a1) {
    EffectRequest m;
    int *p = ((int *)&m.position);
    m.effect_class = 0x2d;
    m.object_id = 0;
    m.id_output = 0;
    p[0] = a0;
    if (a1 != 0) {
        sceVu0CopyVector((float *)(p + 4), a1);
        ((float *)(p + 4))[3] = 1.0f;
    }
    effect_create(&m);
}

int sewer_scene_water_update_effect(void *arg,Params *p)
{
    extern void sewer_scene_water_init_rings(Effect *,Options *,float,int);
    extern void sewer_scene_water_move_rings(Effect *effect, char *unused, int small, float height);
    Effect *e=arg;
    Options *o=&p->options;
    float a[16],b[16],c[16],eye[4];
    float *ref,height;
    int i;
    if(sewer_scene_water_end_is_pending && !cutscene_get_id()){
        sewer_scene_water_end_is_pending=0;
        e->active=0;
        return 1;
    }
    scene_get_world_screen_matrix(a);
    scene_get_view_matrix(b);
    scene_get_screen_matrix(c);
    camera_get_position(eye);
    ref=water_get_surface_height(eye);
    height=ref==0?0.0f:*ref;
    for(i=0;i<3;i++){
        int *phase=&e->phase[i];
        if(!*phase){
            if(o->channel!=i) continue;
            *phase=1;
        }
        switch(i){
        case 0:
            switch(*phase){
            case 0: case 1: break;
            case 2:
                sewer_scene_water_kind0_first_empty(e);
                sewer_scene_water_kind0_second_empty(e,a);
                break;
            }
            break;
        case 1:
            switch(*phase){
            case 0: break;
            case 1:
                e->frame=0;
                e->time=0;
                ++*phase;
                sewer_scene_water_init_rings(e,o,height,0);
                sewer_scene_water_init_bubbles(e,(Source *)o,height,0);
            case 2:
                if(eye[1]>-350.0f+height){
                    sewer_scene_water_move_bubbles((Manager *)e,height);
                    sewer_scene_water_draw_bubbles((Effect_2ce930 *)e,a,b,c);
                }
                sewer_scene_water_move_rings(e, (void *)eye, 0, height);
                sewer_scene_water_draw_rings(e,a);
                break;
            }
            break;
        case 2:
            switch(*phase){
            case 0: break;
            case 1:
                e->time=0;
                ++*phase;
                sewer_scene_water_init_rings(e,o,height,1);
                sewer_scene_water_init_bubbles(e,(Source *)o,height,1);
                sewer_scene_water_init_red_sheets(e,(Params_2cfbc0 *)o,height);
            case 2:
                sewer_scene_water_move_rings(e, (void *)eye, 1, height);
                sewer_scene_water_draw_rings(e,a);
                sewer_scene_water_move_bubbles((Manager *)e,height);
                sewer_scene_water_draw_bubbles((Effect_2ce930 *)e,a,b,c);
                sewer_scene_water_move_red_sheets(e,height);
                sewer_scene_water_draw_red_sheets((Effect_2d0130 *)e,a);
                break;
            }
            break;
        }
    }
    e->frame++;
    e->time+=frame_get_seconds();
    return 1;
}

/* Signature provisional. */ void sewer_scene_water_kind0_first_empty(Effect *unused1) {  }

/* Signature provisional. */ void sewer_scene_water_kind0_second_empty(Effect *unused1, float *unused2) {  }

void sewer_scene_water_init_bubbles(Effect *e,Source *source,float height,int mode)
{
    int i;
    if(mode==0)e->count=80;
    else e->count=4;
    for(i=0;i<e->count;i++) {
        Group *p=&e->group[i];
        float distance,angle;
        int j;
        if(mode==0) {
            if((rand()&7)==7) {
                p->special=1;
                p->size=50.0f+25.0f*math_random_float();
            } else {
                p->special=0;
                p->size=500.0f*(0.04f+0.05f*math_random_float());
            }
        } else {
            p->special=0;
            p->size=500.0f*(0.03f+0.04f*math_random_float());
        }
        if(mode==0) {
            distance=150.0f+250.0f*math_random_float();
            angle=-0.34906584f+1.7453293f*math_random_float();
            p->drift=-0.1f+-3.5f*math_random_float();
            p->y=-250.0f+height+1500.0f*(400.0f-distance)/400.0f;
            if(p->y<5.0f+height)p->y=5.0f+height+75.0f*math_random_float();
            p->alpha=100;
        } else {
            distance=150.0f*math_random_float();
            angle=6.2831855f*math_random_float();
            p->drift=0.01f*math_random_float();
            p->y=25.0f+height+1250.0f*i/e->count;
            p->alpha=64;
        }
        p->x=source->x+distance*math_sin(angle);
        p->z=source->z+distance*math_cos(angle);
        p->kind=((rand()&255)*3)>>8;
        p->dx=250.0f*(2.0f*(math_random_float()-0.5f));
        p->dy=0;
        p->dz=250.0f*(2.0f*(math_random_float()-0.5f));
        if(mode!=0) {
            p->dx*=0.35f;
            p->dz*=0.35f;
        }
        p->phase=math_random_float();
        for(j=0;j<7;j++) {
            Child *q=&p->child[j];
            float wide,tall,ratio;
            if(p->special) {
                if(j&1) {
                    q->kind=3;
                    q->size=500.0f*(0.01f+0.06f*math_random_float());
                } else q->kind=((rand()&255)*3)>>8;
                wide=0.5f;
                tall=1.2f;
            } else {
                q->kind=((rand()&255)*3)>>8;
                q->size=500.0f*(0.02f+0.04f*math_random_float());
                wide=2.5f;
                tall=18.0f;
            }
            q->x=p->x+p->size*(wide*math_random_float());
            q->z=p->z+p->size*(wide*math_random_float());
            q->y=p->y+p->size*(tall*math_random_float());
            if(mode==0)q->alpha=100;
            else q->alpha=64;
            ratio=q->size/p->size;
            if(q->kind==3)ratio*=0.3f;
            q->dx=ratio*(p->dx*(1.0f+0.4f*(math_random_float()-0.5f)));
            q->dy=p->dy;
            q->dz=ratio*(p->dz*(1.0f+0.4f*(math_random_float()-0.5f)));
            q->phase=math_random_float();
        }
    }
}

void sewer_scene_water_move_bubbles(Manager *m, float dt) {
    int i;
    Entry *e;
    int j;

    for (i = 0; i < m->count; i++) {
        e = &m->entries[i];
        e->t += frame_get_seconds();
        sewer_scene_water_move_bubble((Obj *)&e->pad8, e->t, dt);
        for (j = 0; j < 7; j++) {
            sewer_scene_water_move_bubble((Obj *)e->items[j], e->t, dt);
        }
    }
}

void sewer_scene_water_move_bubble(Obj *a0, float f12, float f13) {
    float spd;
    float lim;
    if (f12 > 0.0f) {
        a0->vy += -1250.0f * frame_get_seconds();
        lim = -350.0f * (125.0f + a0->f20) / 125.0f;
        if (a0->vy < lim) {
            a0->vy = lim;
        }
    } else {
        a0->vy = 300.0f;
    }
    spd = (1.0f / 35.0f) * sqrtf(a0->vx * a0->vx + a0->vz * a0->vz);
    a0->vx += -spd * a0->vz * frame_get_seconds();
    a0->vz += spd * a0->vx * frame_get_seconds();
    a0->x += a0->vx * frame_get_seconds();
    a0->y += a0->vy * frame_get_seconds();
    a0->z += a0->vz * frame_get_seconds();
    if (a0->y <= f13) {
        a0->y = f13;
        a0->vx = 0.0f;
        a0->vy = 0.0f;
        a0->vz = 0.0f;
        a0->f1c -= 0.2f;
        if (a0->f1c < 0.0f) {
            a0->f1c = 0.0f;
        }
    } else {
        a0->f1c = 200.0f / (200.0f + (a0->y - f13));
    }
}

void sewer_scene_water_draw_bubbles(Effect_2ce930 *effect, void *a, void *b, void *c)
{
    int i, j;
    Group_2ce930 *g;
    Packet *packet = effect_packet_open(1, 8, 2);
    QuadView *out = packet->head;
    QuadView *tag;
    out->halves[0] = 0x2000000000000001ULL;
    out->halves[1] = 0xeeeeee;
    ++out;
    out->halves[0] = 0x1ff001fffULL;
    out->halves[1] = 8;
    ++out;
    out->halves[0] = 0x4000000044ULL;
    out->halves[1] = 0x42;
    ++out;
    tag = out;
    out->halves[0] = 0x502f400000008000ULL;
    out->halves[1] = 0x42421;
    ++out;
    for (i = 0; i < effect->count; ++i) {
        g = &effect->groups[i];
        out = (QuadView *)sewer_scene_water_draw_bubble(&g->first, a, b, c, (Quad_2ceb50 *)out, 12.566371f * (g->first.phase + g->phase));
        for (j = 0; j < 7; ++j)
            out = (QuadView *)sewer_scene_water_draw_bubble(&g->others[j], a, b, c, (Quad_2ceb50 *)out, 12.566371f * (g->others[j].phase + g->phase));
    }
    tag->halves[0] |= (out - tag - 1) / 5;
    packet->head = out;
}

Quad_2ceb50 *sewer_scene_water_draw_bubble(Sprite *s,float *projection,float *view,float *scale,Quad_2ceb50 *out,float angle)
{
    float pos[4],screen[4],offset[4],size[4];
    float inv,u,v,width;
    if(s->intensity<=0.0f) return out;
    pos[3]=1.0f;
    pos[0]=s->pos[0];
    pos[1]=s->pos[1];
    pos[2]=s->pos[2];
    sceVu0ApplyMatrix(screen,projection,pos);
    if(screen[3]<200.0f || screen[2]<=0.0f) return out;
    inv=1.0f/screen[3];
    sceVu0ScaleVectorXYZ(screen,screen,inv);
    if(screen[0]<500.0f || screen[0]>3596.0f ||
       screen[1]<500.0f || screen[1]>3596.0f) return out;

    if(s->type==3){
        size[0]=s->size*(0.75f+0.25f*math_sin(angle));
        size[1]=s->size*(0.9f+0.1f*math_cos(angle));
    }else{
        size[0]=s->size*(0.85f+0.3f*math_sin(angle));
        size[1]=s->size*(0.75f+0.25f*math_cos(angle));
    }
    size[2]=screen[3];
    size[3]=1.0f;
    sceVu0ApplyMatrix(offset,scale,size);
    sceVu0ScaleVectorXYZ(offset,offset,inv);
    offset[0]-=2048.0f;
    offset[1]-=2048.0f;
    out[0].words[0]=64.0f*s->intensity;
    out[0].words[1]=68.0f*s->intensity;
    out[0].words[2]=64.0f*s->intensity;
    out[0].words[3]=s->alpha;
    switch(s->type){
    case 3: default: u=321.0f/512; v=129.0f/512; break;
    case 0: u=353.0f/512; v=129.0f/512; break;
    case 1: u=321.0f/512; v=161.0f/512; break;
    case 2: u=353.0f/512; v=161.0f/512; break;
    }
    width=30.0f/512;
    out[1].stq[0]=u;
    out[1].stq[1]=v;
    out[1].stq[2]=1.0f;
    out[3].stq[0]=u+width;
    out[3].stq[1]=v+width;
    out[3].stq[2]=1.0f;
    sceVu0FTOI4Vector(out[2].xyz,screen);
    out[2].xyz[0]=16.0f*(screen[0]-offset[0]);
    out[2].xyz[1]=16.0f*(screen[1]-offset[1]);
    out[2].xyz[2]=16.0f*screen[2];
    out[2].xyz[3]=0x8800;
    out[4].xyz[0]=16.0f*(screen[0]+offset[0]);
    out[4].xyz[1]=16.0f*(screen[1]+offset[1]);
    out[4].xyz[2]=16.0f*screen[2];
    out[4].xyz[3]=0x800;
    return out+5;
}

void sewer_scene_water_init_rings(Effect *e, Origin *o, float unused3, int mode)
{
    int i,j;
    Ring *r;
    Vertex *p;
    float radius,speed;
    for(i=0;i<14;i++) {
        r=&e->rings[i];
        r->x=0.0f;
        r->y=0.0f;
        r->z=0.0f;
        r->scale=1.0f;
        r->w=0.0f;
        if(mode) radius=75.0f+75.0f*i;
        else radius=75.0f+75.0f*i;
        r->alpha_604=128.0f;
        switch(i) {
        case 0:
            speed=0.5f;
            r->alpha=0.0f;
            break;
        case 1:
            speed=0.8f;
            r->alpha=0.0f;
            break;
        default:
            r->alpha=(1.0f/12.0f)*(110.0f*(13-i));
            speed=1.0f;
            break;
        }
        if (!mode) speed=0.3f;
        for(j=0;j<32;j++) {
            p=&r->points[j];
            p->angle=0.19634955f*j;
            p->noise=math_random_float();
            p->phase=1.7951958f*i;
            p->pos[0]=o->pos[0]+radius*math_sin(p->angle);
            p->pos[1]=0.0f;
            p->pos[2]=o->pos[2]+radius*math_cos(p->angle);
            p->pos[3]=1.0f;
            p->dx=125.0f*speed*math_sin(p->angle);
            p->dz=125.0f*speed*math_cos(p->angle);
        }
    }
}

void sewer_scene_water_move_rings(Effect *effect, char *unused, int small, float height)
{
    MatrixView basis;
    Vector point;
    float gustX,gustZ;
    int i,j;
    Column *column;
    Particle_2cf320 *particle;
    int particleOffset,offset;
    float response;
    float *gustZPtr;

    scene_get_view_matrix(basis);
    for (i=0,offset=0;i<14;++i,offset+=sizeof(Column)) {
        column=(Column *)((char *)effect+offset+0x67a0);
        column->time+=frame_get_seconds();
        response=column->height;
        column->height+=column->velocity*frame_get_seconds();
        response=column->stiffness*column->velocity+column->damping*response;
        column->velocity-=response*frame_get_seconds();
        column->intensity*=1.0f-0.15f*frame_get_seconds();
        if (!small)
            column->pointSize=64.0f;
        else
            column->pointSize=32.0f;
        for (j=0,particleOffset=0;j<32;++j,particleOffset+=sizeof(Particle_2cf320)) {
            particle=(Particle_2cf320 *)((char *)column+particleOffset);
            water_get_flow_at(&gustX, gustZPtr=&gustZ, particle->position.v[0], particle->position.v[2]);
            {
                float phase=particle->phase+(-2.0943952f*frame_get_seconds());
                particle->phase=phase;
                if (!(phase<=6.2831855f))
                    particle->phase=phase-6.2831855f;
            }
            if (particle->phase<-6.2831855f)
                particle->phase+=6.2831855f;
            response=particle->xRate+0.2f*gustX;
            particle->position.v[0]+=response*frame_get_seconds();
            particle->position.v[1]=height+column->height;
            response=particle->zRate+0.2f**gustZPtr;
            particle->position.v[2]+=response*frame_get_seconds();
            sewer_scene_water_get_ring_normal((float *)&point,(Motion *)particle);
            sh3_geo_transform_basis(&point,basis,&point);
            particle->u=(288.0f+32.0f*point.v[0])*0.001953125f;
            particle->v=(160.0f+32.0f*point.v[1])*0.001953125f;
        }
    }
}

void sewer_scene_water_get_ring_normal(float *out, const Motion *motion)
{
    float x, z, square;
    x = (0.9f * math_sin(motion->heading)) * math_sin(motion->time + 0.62831855f * motion->amplitude)
        + 0.1f * math_sin(5.0f * motion->time);
    out[0] = x;
    z = (0.9f * math_cos(motion->heading)) * math_sin(motion->time + 0.62831855f * motion->amplitude)
        + 0.1f * math_cos(5.0f * motion->time);
    out[2] = z;
    square = 1.0f - (x * x + z * z);
    if (square < 0.0f)
        square = 0.0f;
    out[1] = sqrtf(square);
    out[3] = 1.0f;
}

void sewer_scene_water_draw_rings(Effect *e, float *m)
{
    int flags;
    Packet_2cf770 *out;
    Ring *row;
    int k, j, i;
    Packet_2cf770 **cursor = effect_packet_open(1,8,2);
    Packet_2cf770 *tag;
    float v[4];
    out = *cursor;
    out[0].q[0] = 0x2000000000000001ULL;
    out[0].q[1] = 0xeeeeee;
    out[1].q[0] = 0x1ff001fffULL;
    out[1].q[1] = 8;
    out[2].q[0] = 0x4000000044ULL;
    out[2].q[1] = 0x42;
    tag = out + 3;
    out[3].q[0] = 0x302e400000008000ULL;
    out[3].q[1] = 0x421ULL;
    out += 4;
    for (i = 0; i < 13; ++i) {
        row = &e->rings[i];
        j = 0;
        flags = 6;
        for (; j <= 32; ++j) {
            for (k = 0; k < 2; ++k, flags <<= 1) {
                Vertex *pt = j == 32 ? row[k].points : row[k].points + j;
                out[0].u[0] = row[k].alpha_604;
                out[0].u[1] = row[k].alpha_604;
                out[0].u[2] = row[k].alpha_604;
                out[0].u[3] = row[k].alpha;
                out[1].f[0] = pt->u;
                out[1].f[1] = pt->v;
                out[1].f[2] = 1.0f;
                sceVu0ApplyMatrix(v,m,pt->pos);
                if (v[3] < 200.0f || v[2] <= 0.0f) flags |= 1;
                sceVu0ScaleVectorXYZ(v,v,1.0f/v[3]);
                if (v[0] < 500.0f || v[0] > 3596.0f || v[1] < 500.0f || v[1] > 3596.0f) flags |= 1;
                sceVu0FTOI4Vector(out+2,v);
                if (flags & 7) out[2].u[3] = 0x8800;
                else out[2].u[3] = 0x800;
                out += 3;
            }
        }
    }
    tag->q[0] |= ((char *)out - (char *)tag) / 16 / 3;
    *cursor = out;
}

void sewer_scene_water_init_red_sheets(Effect *e,Params_2cfbc0 *cfg,float base)
{
    int i;
    for(i=0;i<80;i++){
        Block *q=&e->items[i];
        int j;
        float u,v,x,z,size,angle,y;
        angle=6.2831855f*math_random_float();
        y=base+(150.0f+750.0f*math_random_float());
        q->y=y;
        size=125.0f+0.1f*(y-base);
        q->velocity=-200.0f;
        x=cfg->pos[0]+500.0f*(math_random_float()-0.5f);
        z=cfg->pos[2]+500.0f*(math_random_float()-0.5f);
        q->phase=math_random_float();
        switch(rand()&3){
        case 0: u=384; v=128; break;
        case 1: u=416; v=128; break;
        case 2: u=384; v=160; break;
        case 3: u=416; v=160; break;
        }
        for(j=0;j<4;j++){
            Elem *p=&q->corners[j];
            float dx,vz,s,dz,vx,t,r,c;
            switch(j){
            default: dx=-size; dz=size; vx=-50; vz=50; r=1; t=1; break;
            case 1: dx=size; dz=size; vx=50; vz=50; r=30; t=1; break;
            case 2: dx=-size; dz=-size; vx=-50; vz=-50; r=1; t=30; break;
            case 3: dx=size; dz=-size; vx=50; vz=-50; r=30; t=30; break;
            }
            s=math_sin(angle);
            c=math_cos(angle);
            p->x=x+(dx*c+dz*s);
            p->z=z+(-dx*s+dz*c);
            p->vx=vx*c+vz*s;
            p->vz=-vx*s+vz*c;
            p->u=(1.0f/512)*(u+r);
            p->v=(1.0f/512)*(v+t);
        }
    }
}

void sewer_scene_water_move_red_sheets(Effect *obj, float base)
{
    int i;
    Block *b;
    int j;
    Elem *e;
    float scale,change,relative,limit;
    float dx,dy;
    for (i=0;i<0x50;++i) {
        b=&obj->items[i];
        relative=b->y-base;
        scale=100.0f/(100.0f+relative);
        b->opacity=500.0f/(500.0f+relative);
        if (b->y<150.0f+base) {
            change=(1.0f/150.0f)*(b->velocity*(150.0f+base-b->y));
            b->y+=change*frame_get_seconds();
        } else {
            b->y+=b->velocity*frame_get_seconds();
        }
        if (b->y<base)
            b->y=base;
        for (j=0;j<4;++j) {
            e=&b->corners[j];
            water_get_flow_at(&dx, &dy, e->x, e->z);
            change=scale*(dx+e->vx);
            e->x+=change*frame_get_seconds();
            change=scale*(dy+e->vz);
            e->z+=change*frame_get_seconds();
        }
    }
}

void sewer_scene_water_draw_red_sheets(Effect_2d0130 *e, float *matrix)
{
    Packet_2cf770 *out;
    int i, j;
    Packet_2cf770 *before;
    Packet_2cf770 **cursor = effect_packet_open(1,8,2);
    float (*m)[4] = (float (*)[4])matrix;
    Packet_2cf770 *tag;
    union { __int128 q; float f[4]; } p,v;
    out = *cursor;
    p.f[3] = 1.0f;
    out[0].q[0] = 0x2000000000000001ULL;
    out[0].q[1] = 0xeeeeee;
    out[1].q[0] = 0x1ff001fffULL;
    out[1].q[1] = 8;
    out[2].q[0] = 0x4000000044ULL;
    out[2].q[1] = 0x42;
    tag = out + 3;
    out[3].q[0] = 0x902e400000008000ULL;
    out[3].q[1] = 0x424242421ULL;
    out += 4;
    for (i = 0; i < 7; ++i) {
        Block *q = &e->items[i];
        before = out;
        out->u[0] = 45;
        out->u[1] = 12;
        out->u[2] = 8;
        out->u[3] = 58.0f * q->opacity;
        ++out;
        for (j = 0; j < 4; ++j) {
            Elem *pt = &q->corners[j];
            p.f[0] = pt->x;
            p.f[1] = q->y;
            p.f[2] = pt->z;
            sceVu0ApplyMatrix(v.f,m[0],p.f);
            if (v.f[3] < 200.0f || v.f[2] <= 0.0f) {
                out = before;
                break;
            }
            sceVu0ScaleVectorXYZ(v.f,v.f,1.0f/v.f[3]);
            if (v.f[0] < 500.0f || v.f[0] > 3596.0f || v.f[1] < 500.0f || v.f[1] > 3596.0f) {
                out = before;
                break;
            }
            out->f[0] = pt->u;
            out->f[1] = pt->v;
            out->f[2] = 1.0f;
            sceVu0FTOI4Vector(out+1,v.f);
            if (j < 2) out[1].u[3] = 0x8800;
            else out[1].u[3] = 0x800;
            out += 2;
        }
    }
    tag->q[0] |= (((char *)out - (char *)tag) / 16 - 1) / 9;
    *cursor = out;
}
