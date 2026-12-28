/* effect/blood_emitter_attached: 0x00242810 to 0x00242fc0. The grouping is likely. */

#include "effect_request.h"
#include "game/effect/blood_emitter_attached.h"

typedef struct Emitter Emitter;

typedef struct {
    char pad0[0x14];
    int f14;
    float f18;
    float f1C;
    float f20;
    float f24;
    char pad28[0x8];
    float f30;
    float f34;
    int f38;
    int f3C;
    short f40;
    short f42;
} Out;
typedef struct {
    char pad0[0x24];
    float f24;
    char pad28[0x6C];
    float f94;
} Sub;
typedef struct {
    char pad0[0x14];
    float f14;
    char pad18[0x8];
    float v[3];
    char pad2C[0x4];
    float f30;
    float f34;
    Sub *sub;
} In;
/* Inferred effect emission parameters. Valid slots 0 and 1 assumed.
   Original uses guarded integer remainders with break 7. */
/* Effect update, provisional slot limits and actor fields.
   The two remaining-count checks preserve the observed control flow. */
struct Emitter {
    int active;
    int fields[3];
    int state;
    float time;
    float angle;
    float spread;
    float aux;
    float pitch;
    float params[3];
    float scale;
    float elapsed[2];
    unsigned short count[2];
};

typedef struct {
    int fields[4];
    float pos[4],dir[4],height,param;
    float *actor;
    int single;
} Context;

extern unsigned rand(void);
extern void sceVu0ApplyMatrix(float *,float *,float *);
extern float sceVu0InnerProduct(float *, float *);
extern void sceVu0Normalize(float *, float *);
extern void sceVu0AddVector(float *,float *,float *);
extern void sceVu0SubVector(float *,float *,float *);
extern void sceVu0CopyVector(float *, float *);
extern void sceVu0UnitMatrix(float *);
extern void sceVu0RotMatrixX(float *,float *,float);
extern void sceVu0RotMatrixY(float *,float *,float);
extern float sinf(float);
extern float asinf(float);
extern float fmodf(float,float);
extern int effect_create(EffectRequest *);
extern int blood_dark_follow_emitter_init(Out *o, In *in);
extern void blood_dark_follow_emitter_emit_drop(Emitter *e,float *pos,float *dir,int slot);
extern float blood_dark_follow_emitter_x_axis;
extern float blood_dark_follow_emitter_z_axis;
extern float blood_dark_follow_emitter_drop_counts[];
extern float blood_dark_follow_emitter_interval_seconds[];

static inline float angleFromLength(float length, float height)
{
    return asinf(height / length);
}
int blood_dark_follow_emitter_init(Out *o, In *in) {
    float tmp[4];
    float x;
    float d, radius, vertical;
    float *vector = in->v;
    Sub *sub;

    o->f14 = 0;
    o->f38 = 0;
    o->f3C = 0;
    o->f40 = 0;
    o->f42 = 0;
    o->f34 = radius = __sqrt(sceVu0InnerProduct(vector, vector), 0.0f);
    o->f18 = angleFromLength(radius, vertical = vector[1]);
    x = 0.17453292f + 4.0f * o->f18;
    o->f1C = x;
    if (x < 0.0f)
        o->f1C = -x;
    o->f20 = 0.95f * o->f18;
    o->f24 = 0.3926991f;
    sceVu0CopyVector(tmp, vector);
    tmp[1] = 0.0f;
    sceVu0Normalize(tmp, tmp);
    d = sceVu0InnerProduct(tmp, &blood_dark_follow_emitter_z_axis);
    x = sceVu0InnerProduct(tmp, &blood_dark_follow_emitter_x_axis);
    o->f30 = d;
    if (x < 1.5707964f)
        o->f30 = -o->f30;
    sub = in->sub;
    in->f30 = sub->f94;
    in->f34 = sub->f24 - in->f14;
    return 1;
}

#pragma divbyzerocheck on
static inline float wrap(float a)
{
    if(a>0){
        a=fmodf(a,6.2831855f);
        if(a>3.1415927f) a-=6.2831855f;
    }else{
        a=fmodf(a,-6.2831855f);
        if(a< -3.1415927f) a+=6.2831855f;
    }
    return a;
}
void blood_dark_follow_emitter_emit_drop(Emitter *e,float *pos,float *dir,int slot)
{
    EffectRequest fx;
    float m[16];
    unsigned yawRange=57.295776f*e->spread;
    unsigned pitchRange=57.295776f*(2*e->pitch);
    float *d,*p;
    float radius,pitch,yaw,x,z,dx,dz;
    rand();
    radius=e->scale*sinf(e->angle);
    p=fx.position.v; d=fx.direction.v;
    yaw=0; pitch=0;
    if(yawRange) yaw=0.017453292f*(rand()%yawRange)-0.5f*e->spread;
    if(pitchRange) pitch=0.017453292f*(rand()%pitchRange)-e->pitch;
    if(radius<0) radius*=-1;
    sceVu0CopyVector(p,pos);
    sceVu0UnitMatrix(m);
    pitch=wrap(pitch);
    yaw=wrap(yaw);
    sceVu0RotMatrixX(m,m,pitch);
    sceVu0RotMatrixY(m,m,yaw);
    sceVu0CopyVector(d,dir);
    d[0]+=radius;
    d[2]+=radius;
    x=d[0]; z=d[2];
    dx=0; dz=0;
    if(x<0) x=-x;
    if(x>=1) dx=(rand()%(unsigned)x)-0.5f*x;
    if(d[2]<0) z=-z;
    if(z>=1) dz=(rand()%(unsigned)z)-0.5f*z;
    d[0]+=dx; d[2]+=dz;
    sceVu0ApplyMatrix(d,m,d);
    fx.effect_class=6;
    fx.variant=slot;
    fx.object_id=0; fx.id_output=0;
    effect_create(&fx);
    e->count[slot]++;
    e->elapsed[slot]+=blood_dark_follow_emitter_interval_seconds[slot];
}
#pragma divbyzerocheck reset

int blood_dark_follow_emitter_step(void *arg,Context *ctx)
{
    Emitter *e=arg;
    int result=1;
    unsigned i;
    float delta[4],pos[4],dir[4];
    switch(e->state){
    case 0:
        blood_dark_follow_emitter_init((Out *)e,(In *)ctx);
        e->state++;
        break;
    case 1:{
        float height,ratio=0;
        float *actor=ctx->actor;
        height=actor[9]-actor[37];
        if(ctx->height!=0){
            ratio=height/ctx->height;
            if(ratio<0) ratio*=-1;
        }
        sceVu0SubVector(delta,actor+8,actor+52);
        sceVu0AddVector(ctx->pos,ctx->pos,delta);
        ctx->param*=ratio;
        ctx->pos[1]=actor[9]-ctx->param;
        ctx->height=height;
        for(i=0;i<2;i++){
            if(e->time>e->elapsed[i]){
                unsigned steps=(e->time-e->elapsed[i])/blood_dark_follow_emitter_interval_seconds[i];
                unsigned n=1;
                unsigned remaining=(unsigned)blood_dark_follow_emitter_drop_counts[i]-e->count[i];
                sceVu0CopyVector(pos,ctx->pos);
                sceVu0CopyVector(dir,ctx->dir);
                if(i==1){
                    dir[0]=0; dir[1]=-500; dir[2]=0;
                }
                if(remaining){
                    unsigned j;
                    if(remaining<n) n=remaining;
                    else if(steps>1) n*=steps;
                    for(j=0;j<n;j++) blood_dark_follow_emitter_emit_drop(e,pos,dir,i);
                }
            }
        }
        if(e->time>0.5f) e->state=2;
        break;
    }
    case 2: default:
        e->active=0;
        result=0;
        break;
    }
    e->time+=0.033333335f;
    return result;
}
