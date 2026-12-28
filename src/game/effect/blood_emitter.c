/* effect/blood_emitter: 0x002415a0 to 0x00241d30. The grouping is likely. */

#include "effect_request.h"
#include "vector.h"
#include "game/effect/blood_emitter.h"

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
    float f38;
    float f3C;
    int f40;
    short f44;
} Out;
typedef struct {
    char pad0[0x20];
    float v[3];
    char pad2C[0x4];
    float f30;
    int pad34;
    int f38;
} In;
/* Inferred effect emission parameters.
   Original uses guarded integer remainders with break 7. */
struct Emitter {
    int f00;
    char pad04[12];
    int f10;
    float f14;
    float angle;
    float spread;
    float aux;
    float pitch;
    float params[3];
    float scale;
    float interval;
    float extra;
    float elapsed;
    unsigned short count;
};

struct ObjB24 {
    char pad0[0x10];
    Vec4 f10;
    Vec4 f20;
    float f30;
    char pad34[0x4];
    unsigned int f38;
    int f3c;
};

extern unsigned rand(void);
extern void sceVu0ApplyMatrix(float *,float *,float *);
extern float sceVu0InnerProduct(float *, float *);
extern void sceVu0Normalize(float *, float *);
extern void sceVu0CopyVector(void *, void *);
extern void sceVu0UnitMatrix(float *);
extern void sceVu0RotMatrixX(float *,float *,float);
extern void sceVu0RotMatrixY(float *,float *,float);
extern float sinf(float);
extern float asinf(float);
extern float fmodf(float,float);
extern int effect_create(EffectRequest *);
extern int blood_emitter_init(unsigned int arg0, In *in);
extern void blood_emitter_emit_drop(Emitter *e,float *pos,float *dir,int slot);
extern float blood_emitter_x_axis;
extern float blood_emitter_z_axis;

static inline float angleFromLength(float length, float height)
{
    return asinf(height / length);
}
int blood_emitter_init(unsigned int arg0, In *in)
{
    register Out *o = (Out *)arg0;
    register float *vec = in->v;
    float count = (float)in->f38;
    float tmp[4];
    float x, d, mag, vertical;

    o->f38 = in->f30 / count;
    o->f3C = count / ((1.0f / 30.0f) * in->f30);
    o->f14 = 0;
    o->f40 = 0;
    o->f44 = 0;
    o->f34 = mag = __sqrt(sceVu0InnerProduct(vec, vec), 0.0f);
    o->f18 = angleFromLength(mag, vertical = vec[1]);
    x = 0.17453292f + 4.0f * o->f18;
    o->f1C = x;
    if (x < 0.0f)
        o->f1C = -x;
    o->f20 = 0.95f * o->f18;
    o->f24 = 0.3926991f;
    sceVu0CopyVector(tmp, vec);
    tmp[1] = 0.0f;
    sceVu0Normalize(tmp, tmp);
    d = sceVu0InnerProduct(tmp, &blood_emitter_z_axis);
    x = sceVu0InnerProduct(tmp, &blood_emitter_x_axis);
    o->f30 = d;
    if (x < 1.5707964f)
        o->f30 = -o->f30;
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
void blood_emitter_emit_drop(Emitter *e,float *pos,float *dir,int slot)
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
    fx.effect_class=5;
    fx.variant=slot;
    fx.object_id=0; fx.id_output=0;
    effect_create(&fx);
    e->count++;
    e->elapsed+=e->interval;
}
#pragma divbyzerocheck reset

int blood_emitter_step(unsigned int address, struct ObjB24 *a1) {
    int ret = 1;
    Emitter *a0 = (Emitter *)address;
    switch (a0->f10) {
    case 0:
        blood_emitter_init((unsigned int)a0, (In *)a1);
        a0->f10++;
        goto advance;
    case 1:
        if (a0->f14 > a0->elapsed) {
            unsigned int count = (unsigned int)((a0->f14 - a0->elapsed) / a0->interval);
            unsigned int n = 1;
            unsigned int rem = a1->f38 - a0->count;
            Vec4 v1;
            Vec4 v2;
            sceVu0CopyVector(&v1, &a1->f10);
            sceVu0CopyVector(&v2, &a1->f20);
            if (a1->f3c == 1) {
                v2.x = 0.0f;
                v2.y = -500.0f;
                v2.z = 0.0f;
            }
            if (rem == 0)
                goto advance;
            if (rem == 0) {
                n = rem;
            } else if (1 < count) {
                n *= count;
            }
            for (count = 0; count < n; ++count)
                blood_emitter_emit_drop(a0, (float *)&v1, (float *)&v2, a1->f3c);
        }
        if (a0->f14 > a1->f30) {
            a0->f10 = 2;
        }
        goto advance;
    case 2:
        a0->f00 = 0;
        break;
    default:
        a0->f00 = 0;
        break;
    }
    ret = 0;
advance:
    a0->f14 += 0.033333335f;
    return ret;
}
