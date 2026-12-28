/* effect/blood_pool_group: 0x00211690 to 0x002116e0. The grouping is likely. */

#include "vector.h"
#include "game/effect/blood_pool_group.h"

/* Inferred effect requesting up to three randomly rotated child effects. */
typedef struct { int active,work[3],phase; float time; unsigned short row,index; } Effect;
typedef struct { int data[4]; float pos[4],work[6]; int level,burst; } Params;
typedef union {
    __int128 raw[4];
    struct { int type,id,flags; int *handle; float pos[4],dir[4]; int data[2],level,other; } v;
} Request;

extern unsigned rand(void);
extern void sceVu0ApplyMatrix(float *,float *,float *);
extern void sceVu0TransMatrix(float *,float *,float *);
extern void sceVu0UnitMatrix(float *);
extern void sceVu0RotMatrixY(float *,float *,float);
extern float fmodf(float,float);
extern int effect_create(Request *);
extern float blood_pool_group_delay_seconds_table[][3];
extern Vector blood_pool_group_timed_offset_template;
extern Vector blood_pool_group_burst_offset_template;
extern Request blood_pool_group_timed_request_template;
extern Request blood_pool_group_burst_request_template;

int blood_pool_group_init(char *arg0, void *unused2)
{
    unsigned iVar1;

    *(int *)(arg0 + 0x14) = 0;
    iVar1 = rand();
    *(short *)(arg0 + 0x18) = (short)(iVar1 % 5);
    *(unsigned short *)(arg0 + 0x1a) = 0;
    return 1;
}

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
int blood_pool_group_step(void *arg,Params *p)
{
    extern int rand(void);
    int keep=1;
    Effect *e=arg;
    switch(e->phase){
    case 0:
        blood_pool_group_init((void *)e, p);
        if(p->burst) e->phase=2;
        else e->phase=1;
        break;
    case 1:
        if(e->time>blood_pool_group_delay_seconds_table[e->row][e->index]){
            float angle=wrap(0.017453292f*(rand()%360));
            float radius=50.0f+(rand()%150);
            Vector local=blood_pool_group_timed_offset_template;
            float m[16];
            Request req=blood_pool_group_timed_request_template;
            local.v[0]=radius;
            sceVu0UnitMatrix(m);
            sceVu0RotMatrixY(m,m,angle);
            sceVu0TransMatrix(m,m,p->pos);
            sceVu0ApplyMatrix(req.v.pos,m,local.v);
            req.v.id=9;
            req.v.flags=0;
            req.v.handle=0;
            req.v.level=p->level;
            req.v.other=0;
            effect_create(&req);
            e->index++;
            if(e->index>=3) e->phase=3;
        }
        break;
    case 2:
        while(e->index<3){
            float angle=wrap(0.017453292f*(rand()%360));
            float radius=50.0f+(rand()%150);
            Vector local=blood_pool_group_burst_offset_template;
            float m[16];
            Request req=blood_pool_group_burst_request_template;
            local.v[0]=radius;
            sceVu0UnitMatrix(m);
            sceVu0RotMatrixY(m,m,angle);
            sceVu0TransMatrix(m,m,p->pos);
            sceVu0ApplyMatrix(req.v.pos,m,local.v);
            req.v.id=9;
            req.v.flags=0;
            req.v.handle=0;
            req.v.level=p->level;
            req.v.other=1;
            effect_create(&req);
            e->index++;
        }
        e->phase=3;
        break;
    case 3:
    default:
        e->active=0;
        keep=0;
    }
    e->time+=1.0f/30.0f;
    return keep;
}
