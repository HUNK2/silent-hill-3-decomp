/* effect/water_ripple: 0x002c2250 to 0x002c2e80. The grouping is likely. */

#include "effect_request.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "game/effect/water_ripple.h"
#include "game/effect/effect_ground_and_light.h"
#include "game/effect/water_surface_29ac70.h"
#include "game/main/frame_time.h"
#include "game/stage/scene_environment.h"

typedef struct Vertex Vertex;
typedef struct Effect Effect;

/* Provisional request layout. The payload holds a position and two direction components. */
typedef struct {
    float x, y, z;
    float directionX, directionZ;
    float a, d, b, c, e, f;
} Payload;

typedef struct {
    int f0;
    int f4;
    char pad8[0x48];
} Info;
/* Inferred initialization for the nine particles updated at 002c27c0. */
struct Vertex {
    float pos[4];
    float velocity[3];
    float u;
    float v;
    float angle;
    float height;
    float alpha;
    float radius;
    float factor;
    float fields[2];
};
struct Effect {
    int f0;
    char pad4[12];
    unsigned char f10;
    char reserved11[0x7];
    float ground;
    float age;
    float alpha;
    float opacity;
    float driftX;
    float driftZ;
    float direction;
    float other[3];
    Vertex particles[9];
};
typedef struct {
    char pad0[0x10];
    char pad10[0x24];
    float f24;
} Sub;
typedef struct {
    float pos[4],field,speed,radius,angle,spread,lifetime,maxHeight;
} Params;
/* Names inferred from integration of the nine individual particles. */
typedef struct {
    float pos[4], velocity[4];
    float unknown[5], factor, tail[2];
} Particle_2c27c0;
typedef struct {
    float fields[7], age, scale, opacity, driftX, driftZ, other[4];
    Particle_2c27c0 particles[9];
} Effect_2c27c0;
typedef struct { float fields[9], lifetime; } Params_2c27c0;
/* Strip projection. Texture and vertex fields inferred. */
typedef union { unsigned int u[4]; float f[4]; unsigned long long q[2]; } Packet;
typedef struct {
    int fields, power;
    float radius, gain;
    char reserved[16];
    float position[3];
} State;

extern void sceVu0ApplyMatrix(float *,float *,float *);
extern void sceVu0FTOI4Vector(Packet *,float *);
extern void sceVu0ScaleVectorXYZ(float *,float *,float);
extern Packet **effect_packet_open(int,int,int);
extern float math_atan2_xy(float,float);
extern float math_sin(float);
extern float math_cos(float);
extern float math_random_float(void);
extern int effect_create(EffectRequest *);
extern void effect_get_flashlight(Info *);
extern int effect_calc_light_at_point(float *, void *, void *);
extern void water_ripple_init(Effect *e,Params *cfg,void *scene);
extern void water_ripple_move(Effect_2c27c0 *e, Params_2c27c0 *params);
extern void water_ripple_draw(Effect *e, void *a, void *b);
extern float water_ripple_get_flashlight_gain(const float p[3], const State *state);

void water_ripple_create(const float *origin, const float *direction, float a, float b,
                  float c, float d, float e, float f)
{
    EffectRequest request;
    Payload *payload;
    float scaled;
    request.effect_class = 0x2c;
    payload = &(*(Payload *)&request.position);
    request.object_id = 0;
    request.id_output = 0;
    scaled = 0.5f * d;
    payload->x = origin[0];
    payload->y = origin[1];
    payload->z = origin[2];
    payload->directionX = direction[0];
    payload->directionZ = direction[2];
    payload->a = a;
    payload->b = b;
    payload->c = c;
    payload->d = scaled;
    payload->e = e;
    payload->f = f;
    effect_create(&request);
}

int water_ripple_step(unsigned int object, char *a1) {
    register Effect *o = (Effect *)object;
    register char *s = a1 + 0x10;
    Info info;

    effect_get_flashlight(&info);
    switch (o->f10) {
        case 0:
            water_ripple_init(o, (Params *)s, (void *)&info);
            o->f10++;
            break;
    }
    water_ripple_move((Effect_2c27c0 *)o, (Params_2c27c0 *)s);
    if (!(o->age <= *(float *)(s + 0x24))) {
        o->f0 = 0;
        return 1;
    }
    if (info.f0 != 0 || info.f4 != 0) {
        water_ripple_draw(o, (void *)s, (void *)&info);
    }
    return 1;
}

/* SH3_RODATA 0x003c75c0 */
void water_ripple_init(Effect *e,Params *cfg,void *scene)
{
    int i;
    Vertex *p;
    float step=cfg->spread/8.0f,angle;
    if(cfg->lifetime==0.0f || cfg->spread==0.0f) return;
    e->ground=effect_get_ground_height(0, cfg->pos[0], cfg->pos[2]);
    e->age=0;
    e->alpha=1;
    e->opacity=1;
    water_get_flow_at(&e->driftX, &e->driftZ, cfg->pos[0], cfg->pos[2]);
    e->direction=math_atan2_xy(e->driftZ,e->driftX);
    angle=cfg->angle-4.5f*step;
    for(i=0,p=e->particles;i<9;i++,p++,angle+=step){
        float x=math_sin(angle);
        float z=math_cos(angle);
        float dot;
        p->angle=angle;
        p->radius=cfg->radius;
        dot=x*math_sin(e->direction)+z*math_cos(e->direction);
        if(dot<0.7f){
            float t=(0.7f-dot)/1.7f;
            t=-0.5f+t;
            t=1.0f-4.0f*t*t;
            p->factor=1.0f+0.4f*t;
        }else{
            p->factor=1.0f-1.3f*(dot-0.7f)/0.3f;
        }
        switch(i){
        case 0: case 1: case 7: case 8: p->alpha=0; break;
        case 3: case 5: p->alpha=96; break;
        default: p->alpha=128;
        }
        p->u=0.810546875f+0.0302734375f*(!(i&1));
        p->v=0.15625f+0.01123046875f*i;
        p->pos[0]=cfg->pos[0]+x*cfg->radius;
        p->pos[1]=e->ground;
        p->pos[2]=cfg->pos[2]+z*cfg->radius;
        p->pos[3]=1;
        if(i&1){
            p->velocity[0]=cfg->speed*(x*(0.5f+0.1f*math_random_float()));
            p->velocity[1]=0;
            p->velocity[2]=cfg->speed*(z*(0.5f+0.1f*math_random_float()));
        }else{
            p->velocity[0]=x*cfg->speed;
            p->velocity[1]=0;
            p->velocity[2]=z*cfg->speed;
        }
        if(i&1){
            p->height=effect_calc_light_at_point(p->pos, 0, scene);
            if(p->height<80) p->height=80;
        }else p->height=120;
        if(p->height>cfg->maxHeight) p->height=cfg->maxHeight;
    }
}

void water_ripple_move(Effect_2c27c0 *e, Params_2c27c0 *params)
{
    int i;
    Particle_2c27c0 *p;
    float ramp, fraction;

    fraction = e->age / params->lifetime;
    if (e->age < 0.15f)
        ramp = e->age / 0.15f;
    else
        ramp = 1.0f;

    for (i = 0, p = e->particles; i < 9; i++, p++) {
        float drift;
        if ((i & 1) || p->factor > 1.0f)
            drift = ramp * p->factor;
        else
            drift = ramp;
        p->pos[0] += (p->velocity[0] + drift * e->driftX) * frame_get_seconds();
        p->pos[1] += p->velocity[1] * frame_get_seconds();
        p->pos[2] += (p->velocity[2] + drift * e->driftZ) * frame_get_seconds();
        p->velocity[0] *= 0.94f + 0.12f * math_random_float();
        p->velocity[2] *= 0.94f + 0.12f * math_random_float();
        p->velocity[3] += 0.0302734375f * frame_get_seconds() / params->lifetime;
    }
    e->age += frame_get_seconds();
    if (fraction > 0.3f)
        e->scale = 1.4285715f * (1.0f - fraction);
    if (fraction < 0.2f)
        e->opacity = 1.0f;
    else if (fraction > 0.9f)
        e->opacity = 0.0f;
    else
        e->opacity = 1.4285715f * (0.9f - fraction);
}

void water_ripple_draw(Effect *e, void *a, void *b)
{
    int i;
    Vertex *pt;
    int visible = 0;
    int flags;
    Packet *out,**cursor,*start;
    float m[16],v[4],scale;
    cursor = effect_packet_open(1,8,1);
    out = *cursor;
    start = out;
    scale = water_ripple_get_flashlight_gain(a,b);
    if (scale == 0.0f) return;
    scene_get_world_screen_matrix(m);
    out[0].q[0] = 0x2000000000000001ULL;
    out[0].q[1] = 0xeeeeeeeeULL;
    out[1].q[0] = 0x1ff001fffULL;
    out[1].q[1] = 8;
    out[2].q[0] = 0x8000000044ULL;
    out[2].q[1] = 0x42;
    out[3].q[0] = 0x302e400000008009ULL;
    out[3].q[1] = 0x421;
    out += 4;
    scene_get_world_screen_matrix(m);
    flags = 6;
    i = 0;
    pt = e->particles;
    for (; i < 9; ++i, ++pt, flags <<= 1) {
        float c;
        c = pt->height * (scale * e->opacity);
        out[0].u[0] = c;
        out[0].u[1] = 0.94f * c;
        out[0].u[2] = 0.87f * c;
        out[0].u[3] = e->alpha * pt->alpha;
        out[1].f[0] = pt->u;
        out[1].f[1] = pt->v;
        out[1].f[2] = 1.0f;
        sceVu0ApplyMatrix(v,m,pt->pos);
        if (v[3] < 200.0f || v[2] <= 0.0f) flags |= 1;
        sceVu0ScaleVectorXYZ(v,v,1.0f/v[3]);
        if (v[0] < 500.0f || v[0] > 3596.0f || v[1] < 500.0f || v[1] > 3596.0f) flags |= 1;
        sceVu0FTOI4Vector(out+2,v);
        if (flags & 7) out[2].u[3] = 0x8800;
        else { out[2].u[3] = 0x800; visible = 1; }
        out += 3;
    }
    if (!visible) out = start;
    *cursor = out;
}

float water_ripple_get_flashlight_gain(const float p[3], const State *state)
{
    float dx = p[0] - state->position[0];
    float dy = p[1] - state->position[1];
    float dz = p[2] - state->position[2];
    float distance = sh3_unary_sqrt((dx * dx + dy * dy) + dz * dz);

    float gain = (0.8f * state->gain) + (0.0078125f * (float)state->power);
    float half = 0.5f * state->radius;
    if (distance < half) {
        return gain;
    } else if (!(distance <= state->radius)) {
        gain = 0.0f;
    } else {
        gain *= state->radius - distance;
        gain /= half;
    }
    return gain;
}
