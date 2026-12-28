/* effect/falling_drops: 0x002a4870 to 0x002a5e70. The grouping is likely. */

#include "game/effect/falling_drops.h"
#include "game/effect/effect_system.h"
#include "game/main/frame_time.h"
#include "game/stage/scene_environment.h"

typedef struct Particle Particle;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    unsigned char pad10[0x28];
    int unk38;
} S;
typedef struct {
    unsigned char pad0[0x10];
    unsigned char unk10;
    unsigned char pad11[0x1F];
    unsigned char unk30[0x10];
    unsigned char unk40[0x40];
    unsigned char unk80[0x10];
} Obj;
typedef struct {
    unsigned char pad0[0x38];
    int unk38;
} Arg1;
typedef struct {
    char pad0[0x1C];
    unsigned char *flags;
    char pad20[0xB0];
    int count;
    char padD4[0xC];
    char items[60][0x30];
} Obj_2a4960;
/* Select a preset by mode. Parameter meanings remain provisional. */
typedef struct {
    char pad00[0x18];
    int enabled;
    const void *preset;
    float extent;
} State;
/* Inferred falling particle fields and height query. The explicit
   rate assignment preserves a redundant reload/store in the image. */
/* Provisional particle fields. The inferred records use the observed
   48-byte stride. Source and particle buffers use separate layouts. */
struct Particle {
    float x;
    float y;
    float z;
    float w;
    unsigned char active;
    unsigned char restart;
    unsigned char drift;
    unsigned char kind;
    float rate;
    float floor;
    float velocity;
    float time;
    float attributes[3];
};
typedef struct {
    float attributes[6];
    int flag;
    float (*src)[12];
    float params[44];
    int count;
    int control[3];
    Particle particles[1];
} Emitter;
typedef union { unsigned long long d[2]; unsigned w[4]; } Packet;
typedef union { float f[4]; unsigned w[4]; } Packet_2a52b0;

extern unsigned rand(void);
extern void sceVu0ApplyMatrix(float *,float *,float *);
extern void sceVu0ScaleVector(float *,Particle *,float);
extern void sceVu0CopyVector(Particle *,float *);
extern void sceVu0FTOI4Vector(int *,float *);
extern void sceVu0ScaleVectorXYZ(float *,float *,float);
extern Packet **effect_packet_open(int,int,int);
extern void effect_objects_unblock_class(void *, int, int);
extern float math_random_float(void);
extern void effect_create(S *);
extern void character_get_position(unsigned char *, int, int);
extern float effect_get_ground_height(signed char *,float,float);
extern void effect_get_flashlight(unsigned char *);
extern int effect_calc_light_at_point(float *, void *, void *);
extern void falling_drops_init(Obj_2a4960 *o, int mode);
extern void falling_drops_set_mode(State *state, int mode);
extern void falling_drops_reset_drop(Particle *p,float *view,float *src,int reset);
extern void falling_drops_move(Emitter *e);
extern void falling_drops_draw(Emitter *e);
extern Packet_2a52b0 *falling_drops_draw_streak(Particle *p,Emitter *e,Packet_2a52b0 *q);
extern Packet_2a52b0 *falling_drops_draw_ripple(Particle *p,Emitter *e,Packet_2a52b0 *q);
extern Packet_2a52b0 *falling_drops_draw_splash(Particle *src,Emitter *e,Packet_2a52b0 *out);
extern const char falling_drops_mode_1_drip_points[];
extern const char falling_drops_mode_2_drip_points[];
extern const char falling_drops_mode_3_drip_points[];

void falling_drops_start(int arg0, int arg1) {
    S s;
    s.unk8 = 0;
    s.unkC = 0;
    if (arg1 != 0) {
        effect_class_delete_all(0x2B);
        effect_objects_unblock_class((void *)(effect_system_get()), 0x2B, 1);
    }
    s.unk4 = 0x2B;
    s.unk38 = arg0;
    effect_create(&s);
}

int falling_drops_step(unsigned int objectAddress, Arg1 *arg1) {
    register Arg1 *p1 = arg1;
    register Obj *p0 = (Obj *)objectAddress;
    character_get_position(p0->unk30, 0x100, 0);
    scene_get_world_screen_matrix(p0->unk40);
    effect_get_flashlight(p0->unk80);
    switch (p0->unk10) {
        case 0:
            falling_drops_init((Obj_2a4960 *)p0, p1->unk38);
            p0->unk10++;
            break;
    }
    falling_drops_move((Emitter *)p0);
    falling_drops_draw((Emitter *)p0);
    return 1;
}

void falling_drops_init(Obj_2a4960 *o, int mode) {
    int i;

    falling_drops_set_mode((State *)o, mode);
    o->count = 0;
    for (i = 0; i < 60; i++) {
        char *item = o->items[i];
        if (o->flags == 0) {
            falling_drops_reset_drop((Particle *)item, (float *)o, (float *)0, 1);
            o->count++;
        } else {
            if (o->flags[i * 0x30] != 0) {
                break;
            }
            o->count++;
            falling_drops_reset_drop((Particle *)item, (float *)o, (float *)(&o->flags[i * 0x30]), 1);
        }
    }
}

void falling_drops_set_mode(State *state, int mode)
{
    switch (mode) {
    default:
        state->enabled = 0;
        state->preset = 0;
        state->extent = 250.0f;
        break;
    case 1:
        state->enabled = 1;
        state->preset = falling_drops_mode_1_drip_points;
        state->extent = 65.0f;
        break;
    case 2:
        state->enabled = 1;
        state->preset = falling_drops_mode_2_drip_points;
        state->extent = 65.0f;
        break;
    case 3:
        state->enabled = 1;
        state->preset = falling_drops_mode_3_drip_points;
        state->extent = 75.0f;
        break;
    }
}

void falling_drops_reset_drop(Particle *p,float *view,float *src,int reset)
{
    signed char kind[4];
    int i;
    if(!src){
        p->active=0;
        if(reset){
            p->restart=1;
            p->drift=(rand()&3)!=0;
            if(p->drift) p->rate=2*math_random_float();
            else p->rate=0;
            p->time=2*math_random_float();
            p->velocity=4900*p->time;
            p->y=-1100+2450*p->time*p->time;
            p->w=1;
        }else{
            p->time=-p->rate-0.2f*math_random_float();
            p->y=-1100;
        }
        if(reset || !p->drift || p->x<view[12]-5000 || p->x>view[12]+5000 ||
            p->z<view[14]-5000 || p->z>view[14]+5000){
            i=0;
            do{
                if(i>=7) break;
                p->x=view[12]+5000*(2*math_random_float()-1);
                p->z=view[14]+5000*(2*math_random_float()-1);
                i++;
            }while(effect_get_ground_height(0,p->x,p->z)==25000);
        }
    }else{
        p->active=0;
        p->drift=0;
        sceVu0CopyVector(p,src+4);
        p->w=1;
        p->velocity=0;
        if(reset){
            if(src[2]<0){
                p->restart=0;
                p->rate=0;
            }else{
                p->restart=1;
                p->rate=p->rate;
            }
        }
        if(reset) p->time=-src[1];
        else p->time=-src[2];
    }
    p->floor=effect_get_ground_height(kind,p->x,p->z);
    p->kind=kind[0];
    if(src && p->floor>src[8]){
        p->kind=1;
        p->floor=src[8];
    }
    if(p->y>p->floor){
        p->y=-1100;
        p->velocity=0;
        p->time=-p->time;
    }
}

void falling_drops_move(Emitter *e)
{
    int i;
    for(i=0;i<e->count;i++){
        Particle *p=&e->particles[i];
        switch(p->active){
        case 0:
        default:
            if(p->time>=0){
                p->y+=p->velocity*frame_get_seconds();
                p->velocity+=(4900-0.4f*p->velocity)*frame_get_seconds();
                if(p->y>p->floor){
                    if(p->kind && !e->flag) p->velocity=-750;
                    else p->velocity=-425;
                    p->y=p->floor;
                    p->time=0;
                    p->active=1;
                }
            }
            break;
        case 1:
            p->y+=p->velocity*frame_get_seconds();
            p->velocity+=(4900-0.4f*p->velocity)*frame_get_seconds();
            if(p->time>0.8f){
                if(p->restart){
                    if(!e->src) falling_drops_reset_drop(p,(float *)e,0,0);
                    else falling_drops_reset_drop(p,(float *)e,e->src[i],0);
                }else{
                    p->active=2;
                    p->time=-1;
                }
            }
            break;
        case 2: p->time=-1; break;
        }
        p->time+=frame_get_seconds();
    }
}

void falling_drops_draw(Emitter *e)
{
    int i,count;
    Packet **out=effect_packet_open(1,8,1);
    Packet *q=*out,*header,*next;
    q->d[0]=0x2000000000000001ULL;
    q->d[1]=0xeeeeeeeeULL;
    q++;
    q->d[0]=0x1ff001fffULL;
    q->d[1]=8;
    q++;
    q->d[0]=0x8000000044ULL;
    q->d[1]=0x42;
    q++;
    header=q;
    q->d[0]=0x902e400000008000ULL;
    q->d[1]=0x424242421ULL;
    q++;
    i=0;
    count=0;
    for(;i<e->count;i++){
        Particle *p=&e->particles[i];
        if(p->time<0) continue;
        switch(p->active){
        case 0:
        default: next=(Packet *)falling_drops_draw_streak(p,e,(Packet_2a52b0 *)q); break;
        case 1:
            if(p->kind){
                next=(Packet *)falling_drops_draw_streak(p,e,(Packet_2a52b0 *)q);
                next=(Packet *)falling_drops_draw_ripple(p,e,(Packet_2a52b0 *)next);
            }else next=(Packet *)falling_drops_draw_splash(p,e,(Packet_2a52b0 *)q);
            break;
        }
        if(next!=q) count+=(next-q)/9;
        q=next;
    }
    header->w[0]|=count;
    *out=q;
}

Packet_2a52b0 *falling_drops_draw_streak(Particle *p,Emitter *e,Packet_2a52b0 *q)
{
    float point[4],transformed[4];
    int a[4],b[4];
    int width;
    float u0,v0,u1,v1,dy,inv,light,alpha;
    if(e->flag!=1){
        u0=251.0f/256; v0=39.5f/256; u1=253.0f/256; v1=32.5f/256;
    }else{
        u0=249.5f/256; v0=47.5f/256; u1=254.5f/256; v1=40.5f/256;
    }
    switch(p->active){
    case 2:
    case 0:
    default:
        dy=-2*p->velocity*frame_get_seconds();
        width=24;
        break;
    case 1:
        if(p->y>p->floor) return q;
        dy=-2*p->velocity*frame_get_seconds();
        width=32;
        break;
    }
    sceVu0ApplyMatrix(transformed,e->params+8,&p->x);
    if(transformed[3]<200 || transformed[2]<=0) return q;
    sceVu0ScaleVectorXYZ(transformed,transformed,1.0f/transformed[3]);
    if(transformed[0]<500 || transformed[0]>3596 || transformed[1]<500 || transformed[1]>3596) return q;
    sceVu0FTOI4Vector(a,transformed);
    point[0]=p->x; point[1]=p->y+dy; point[2]=p->z; point[3]=1;
    sceVu0ApplyMatrix(transformed,e->params+8,point);
    if(transformed[3]<200 || transformed[2]<=0) return q;
    inv=1.0f/transformed[3];
    sceVu0ScaleVectorXYZ(transformed,transformed,inv);
    if(transformed[0]<500 || transformed[0]>3596 || transformed[1]<500 || transformed[1]>3596) return q;
    sceVu0FTOI4Vector(b,transformed);
    light=0.4f*effect_calc_light_at_point(&p->x, 0, e->params+24);
    if(transformed[3]>750) light=750*inv*light;
    if(light>50) light=50;
    if(light<8) light=8;
    if(e->flag==1){
        q->w[0]=110+0.3f*light;
        q->w[1]=18+0.15f*light;
        q->w[2]=12+0.15f*light;
        alpha=20+0.9f*light;
        if(alpha>100) q->w[3]=100;
        else q->w[3]=alpha;
    }else{
        q->w[0]=134; q->w[1]=120; q->w[2]=101;
        if(*(int *)(e->params+24)) q->w[3]=light;
        else q->w[3]=0.7f*light;
    }
    q++;
    q->f[0]=u0; q->f[1]=v0; q->f[2]=1;
    q++;
    q->w[0]=a[0]; q->w[1]=a[1]; q->w[2]=a[2]; q->w[3]=0x8800;
    q++;
    q->f[0]=u1; q->f[1]=v0; q->f[2]=1;
    q++;
    q->w[0]=a[0]+width; q->w[1]=a[1]; q->w[2]=a[2]; q->w[3]=0x8800;
    q++;
    q->f[0]=u0; q->f[1]=v1; q->f[2]=1;
    q++;
    q->w[0]=b[0]; q->w[1]=b[1]; q->w[2]=b[2]; q->w[3]=0x800;
    q++;
    q->f[0]=u1; q->f[1]=v1; q->f[2]=1;
    q++;
    q->w[0]=b[0]+width; q->w[1]=b[1]; q->w[2]=b[2]; q->w[3]=0x800;
    q++;
    return q;
}

Packet_2a52b0 *falling_drops_draw_ripple(Particle *p,Emitter *e,Packet_2a52b0 *q)
{
    int i;
    float point[4];
    int verts[4][4];
    float transformed[4],center[4];
    float alpha,fade;
    float r=p->time*e->params[0];
    point[1]=p->floor;
    point[3]=1;
    for(i=0;i<4;i++){
        switch(i){
        case 0: default: point[0]=p->x-r; point[2]=p->z-r; break;
        case 1: point[0]=p->x+r; point[2]=p->z-r; break;
        case 2: point[0]=p->x-r; point[2]=p->z+r; break;
        case 3: point[0]=p->x+r; point[2]=p->z+r; break;
        }
        sceVu0ApplyMatrix(transformed,e->params+8,point);
        if(transformed[3]<200 || transformed[2]<=0) return q;
        sceVu0ScaleVectorXYZ(transformed,transformed,1.0f/transformed[3]);
        if(transformed[0]<500 || transformed[0]>3596 || transformed[1]<500 || transformed[1]>3596) return q;
        sceVu0FTOI4Vector(verts[i],transformed);
    }
    q->w[0]=200; q->w[1]=188; q->w[2]=174;
    sceVu0ScaleVector(center,p,0.5f);
    alpha=1.4f*effect_calc_light_at_point(center, 0, e->params+24);
    if(alpha<60) alpha=60;
    if(!*(int *)(e->params+24)) alpha*=0.4f;
    if(p->time<0.05f) fade=1;
    else if(p->time<0.05f+0.4f) fade=(0.05f+0.4f-p->time)/0.4f;
    else fade=0;
    q->w[3]=alpha*fade;
    q++;
    for(i=0;i<4;i++){
        float u,v;
        unsigned flags;
        switch(i){
        case 0: default: u=64.5f/256; v=32.5f/256; flags=0x8800; break;
        case 1: u=95.5f/256; v=32.5f/256; flags=0x8800; break;
        case 2: u=64.5f/256; v=63.5f/256; flags=0x800; break;
        case 3: u=95.5f/256; v=63.5f/256; flags=0x800; break;
        }
        q->f[0]=u; q->f[1]=v; q->f[2]=1;
        q++;
        q->w[0]=verts[i][0]; q->w[1]=verts[i][1]; q->w[2]=verts[i][2]; q->w[3]=flags;
        q++;
    }
    return q;
}

Packet_2a52b0 *falling_drops_draw_splash(Particle *src,Emitter *e,Packet_2a52b0 *out)
{
    Packet_2a52b0 *q=out;
    Particle *p=src;
    int i,width;
    float point[4];
    int verts[4][4];
    float transformed[4],matrix[16];
    float alpha;
    float radius=25*p->time;
    scene_get_screen_matrix(matrix);
    if(p->y>p->floor) return q;
    point[3]=1;
    for(i=0;i<4;i++){
        switch(i){
        case 0: default: point[0]=p->x; point[1]=p->y; point[2]=p->z; break;
        case 1: break;
        case 2: point[0]=p->x; point[1]=7.5f+p->floor; point[2]=p->z; break;
        case 3: break;
        }
        if(!(i&1)){
            float inv;
            sceVu0ApplyMatrix(transformed,e->params+8,point);
            if(transformed[3]<200 || transformed[2]<=0) return q;
            inv=1.0f/transformed[3];
            sceVu0ScaleVectorXYZ(transformed,transformed,inv);
            if(transformed[0]<500 || transformed[0]>3596 || transformed[1]<500 || transformed[1]>3596) return q;
            width=(int)(16*(inv*(radius*matrix[0])));
            sceVu0FTOI4Vector(verts[i],transformed);
            verts[i][0]-=width;
        }else{
            sceVu0FTOI4Vector(verts[i],transformed);
            verts[i][0]+=width;
        }
    }
    switch(e->flag){
    case 0: default:
        q->w[0]=192; q->w[1]=180; q->w[2]=167;
        break;
    case 1:
        q->w[0]=64; q->w[1]=8; q->w[2]=0;
    }
    alpha=0.35f*effect_calc_light_at_point(&p->x, 0, e->params+24);
    if(alpha<16) alpha=16;
    if(!*(int *)(e->params+24)) alpha*=0.7f;
    q->w[3]=alpha;
    q++;
    for(i=0;i<4;i++){
        float u,v;
        unsigned flags;
        switch(i){
        case 0: default: u=248.5f/256; v=49.5f/256; flags=0x8800; break;
        case 1: u=255.0f/256; v=49.5f/256; flags=0x8800; break;
        case 2: u=248.5f/256; v=55.75f/256; flags=0x800; break;
        case 3: u=255.0f/256; v=55.75f/256; flags=0x800; break;
        }
        q->f[0]=u; q->f[1]=v; q->f[2]=1;
        q++;
        q->w[0]=verts[i][0]; q->w[1]=verts[i][1]; q->w[2]=verts[i][2]; q->w[3]=flags;
        q++;
    }
    return q;
}
