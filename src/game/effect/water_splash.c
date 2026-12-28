/* effect/water_splash: 0x002a0e50 to 0x002a2350. The grouping is likely. */

#include "effect_request.h"
#include "vector.h"
#include "ps2-helpers/ee-length-v1.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "ps2-helpers/vu-xyz-scale-v1.h"
#include "game/effect/water_splash.h"
#include "game/main/frame_time.h"
#include "game/stage/scene_environment.h"

typedef struct Emitter Emitter;

typedef struct {
    signed char f10, f11, f12;
    unsigned char f13;
    Vec3 f14, f20, f2c;
    float f38, f3c;
} Tail;

typedef struct {
    unsigned char pad0;
    unsigned char f1;
    unsigned char pad2[2];
    float x, y, z;
} ArgData;
typedef struct {
    unsigned char padding[0x10];
    ArgData data;
} Arg;

typedef struct {
    Vector position;
    Vector velocity;
    float delay, age;
    unsigned char state;
    char reserved[7];
} Particle;
struct Emitter {
    int f0;
    unsigned char pad4[12];
    unsigned char f10;
    unsigned char pad11[3];
    float f14;
    void *f18;
    unsigned char pad1c[4];
    unsigned char f20[64];
    int f60;
    int f64;
    char reserved68[0x48];
    Vector direction;
    float length;
    float horizontal_speed;
    char padc8[8];
    Particle particle[9];
};
typedef struct {
    unsigned char mode, reserved;
    signed char spread;
    unsigned char delay;
    float start[3], end[3], wind[3];
    float drop;
} Settings;
struct S { char pad[32]; int x; float y; char z; };
/* Provisional impact particles. Floor pointer, bounce scale,
   elapsed time and fading fields inferred from access patterns. */
typedef struct {
    float x,y,z,w,vx,vy,vz,vw,time,fade;
    unsigned char state,flags[7];
} Drop;
typedef struct { int head[6]; float *floor; int settings[45]; Drop drops[9]; } Group;
/* GS packet for one drop group. Callee fills three quadwords per vertex. */
typedef union {
    unsigned long long halves[2];
    unsigned int words[4];
    __int128 quad;
} QuadView;
typedef struct { QuadView *head; } Packet;
/* Inferred animated particle strip. Lighting and layer declarations provisional. */
typedef struct { float pos[4],velocity[4],time,fade; int state,flags; } Drop_2a1d70;
typedef struct { float head[5],time,params[2],matrix[16],light[28]; Drop_2a1d70 drops[9]; } Group_2a1d70;
typedef struct { float x,w,y,h,start,duration,from,to; } Layer;
typedef union { float f[4]; unsigned w[4]; } Packet_2a1d70;

extern int abs(int);
extern void sceVu0ApplyMatrix(float *,float *,float *);
extern void sceVu0FTOI4Vector(int *,float *);
extern void sceVu0ScaleVectorXYZ(float *,float *,float);
extern Packet *effect_packet_open(int, int, int);
extern float math_sin(float);
extern float math_cos(float);
extern float math_random_float(void);
extern int effect_create(EffectRequest *);
extern void *water_get_surface_height(Vec4 *);
extern void water_splash_init(Emitter *emitter, const Settings *settings);
extern void water_splash_reset_drop(struct S *p);
extern int water_splash_move_drops(Group *g,float *params);
extern Packet_2a1d70 *water_splash_draw_layers(Group_2a1d70 *g,int type,Packet_2a1d70 *q);
extern void effect_get_flashlight(void *);
extern int effect_calc_light_at_point(float *, void *, void *);
extern const float water_splash_drop_speed_scale_table[];
extern char water_splash_layers_type_0[];
extern char water_splash_layers_type_1[];
extern char water_splash_layers_type_2[];
extern char water_splash_layers_type_3[];
extern char water_splash_layers_type_4[];
extern char water_splash_layers_type_5[];

void water_splash_create_ring(float *origin, float *vel, unsigned short mask, float size, float speed, float spread, float intensity, float rotation)
{
    int i;
    float a[4], b[4], v[4];
    float radius = 0.5f * size;
    for (i=0; i<16; i++) {
        float angle, left, right, extent, distance, fade, jitter, base;
        if (!(mask & (1<<i))) continue;
        jitter = 0.34906584f * (math_random_float() - 0.5f);
        base = (3.1415927f + rotation) - 0.19634955f - 0.3926991f * i;
        angle = jitter + base;
        left = angle - 0.98174775f;
        right = 0.98174775f + angle;
        extent = radius * (1.3f - 0.6f * math_random_float());
        a[0] = origin[0] + extent * math_sin(left);
        b[0] = origin[0] + extent * math_sin(right);
        a[1] = origin[1];
        b[1] = origin[1];
        a[2] = origin[2] + extent * math_cos(left);
        b[2] = origin[2] + extent * math_cos(right);
        v[0] = vel[0] + spread * math_sin(angle);
        v[1] = vel[1];
        v[2] = vel[2] + spread * math_cos(angle);
        distance = sh3_length_xyz(vel);
        if (distance < 600.0f) fade = 0.0f;
        else fade = 0.0006f * (distance-600.0f);
        if (fade > 0.65f) fade = 0.65f;
        water_splash_create(1,(const Vec3 *)a,(const Vec3 *)b,(const Vec3 *)v,1,speed,0.12f,intensity,fade);
    }
}

void water_splash_create(signed char kind, const Vec3 *from, const Vec3 *to,
                  const Vec3 *direction, signed char mode, float f12,
                  float strength, float scale, float f15)
{
    EffectRequest p;
    Tail *tail;
    int v;
    float scaledStrength;

    if (from->x == to->x && from->y == to->y && from->z == to->z)
        return;

    p.object_id = 0;
    p.effect_class = 0x2a;
    p.id_output = 0;
    tail = &(*(Tail *)&p.position);
    tail->f10 = kind;
    scaledStrength = 64.0f * strength;
    tail->f14.x = from->x;
    tail->f14.y = from->y;
    tail->f14.z = from->z;
    tail->f20.x = to->x;
    tail->f20.y = to->y;
    tail->f20.z = to->z;
    tail->f2c.x = direction->x;
    tail->f2c.y = direction->y;
    tail->f2c.z = direction->z;
    tail->f11 = mode;
    tail->f38 = f12;

    if (127 < (v = (int)scaledStrength))
        v = 127;
    else if (v < -127)
        v = -127;
    tail->f12 = v;
    tail->f13 = (unsigned int)(128.0f * scale);
    tail->f3c = f15;
    effect_create(&p);
}

int water_splash_step(unsigned int address, Arg *arg) {
    register Emitter *obj = (Emitter *)address;
    ArgData *p = &arg->data;
    Vec4 v;
    v.x = arg->data.x;
    v.y = arg->data.y;
    v.z = arg->data.z;
    v.w = 1.0f;
    obj->f18 = water_get_surface_height(&v);
    if (obj->f18 == 0) {
        return 1;
    }
    scene_get_world_screen_matrix(obj->f20);
    effect_get_flashlight(&obj->f60);
    switch (obj->f10) {
    case 0:
        obj->f10++;
        water_splash_init(obj, (const Settings *)p);
        break;
    }
    obj->f14 += frame_get_seconds();
    if (water_splash_move_drops((Group *)obj, (float *)p)) {
        obj->f0 = 0;
    } else if (obj->f60 != 0 || obj->f64 != 0) {
        water_splash_draw((int)obj, p->f1);
    }
    return 1;
}

static inline float adjust_drop(float drop, float ratio)
{
    int index = (int)ratio;
    const float *rates;
    float fraction;
    if (index >= 5)
        return drop;
    rates = &water_splash_drop_speed_scale_table[index];
    fraction = ratio - (float)index;
    return drop * ((1.0f - fraction) * rates[0] + fraction * rates[1]);
}
void water_splash_init(Emitter *emitter, const Settings *settings)
{
    int i;
    Particle *particle;
    int offset, odd;
    float length, z, x;
    math_random_float();
    x = settings->wind[0];
    z = settings->wind[2];
    emitter->horizontal_speed = sh3_unary_sqrt(x * x + z * z);
    emitter->direction.v[0] = settings->end[0] - settings->start[0];
    emitter->direction.v[1] = settings->end[1] - settings->start[1];
    emitter->direction.v[2] = settings->end[2] - settings->start[2];
    emitter->direction.v[3] = 1.0f;
    length = sh3_length_xyz(emitter->direction.v);
    emitter->length = length;
    sh3_xyzscale_reciprocal(&emitter->direction, &emitter->direction, length);

    for (i = 0, offset = 0; i < 9; ++i, offset += sizeof(Particle)) {
        float weight, complement, delay, spread, drop, ratio, vertical_speed, correction;
        unsigned int base = (unsigned int)emitter;
        unsigned int displacement = (unsigned int)offset;
        unsigned int address = base + displacement;
        particle = (Particle *)(address + 0xd0);
        water_splash_reset_drop((struct S *)particle);
        weight = water_splash_get_drop_weight(i);
        complement = 1.0f - weight;
        particle->position.v[0] = settings->end[0] * complement + settings->start[0] * weight;
        particle->position.v[1] = settings->start[1] * weight + settings->end[1] * complement;
        particle->position.v[2] = settings->start[2] * weight + settings->end[2] * complement;
        particle->position.v[3] = 1.0f;
        delay = 0.0078125f * (float)(unsigned int)settings->delay;
        odd = i & 1;
        if (odd) {
            if (i < 2 || i > 6)
                particle->delay = delay * (-0.3f * math_random_float() - 0.2f);
            else
                particle->delay = (-0.3f * delay) * math_random_float();
        } else {
            particle->delay = delay * (-1.0f + 0.3f * math_random_float());
        }
        spread = emitter->horizontal_speed * (0.015625f * ((1.0f + -2.0f * weight) * (float)settings->spread));
        particle->velocity.v[0] = 0.5f * settings->wind[0] + spread * emitter->direction.v[0];
        particle->velocity.v[2] = 0.5f * settings->wind[2] + spread * emitter->direction.v[2];
        particle->velocity.v[0] *= 1.0f - 0.3f * math_random_float();
        particle->velocity.v[2] *= 1.0f - 0.3f * math_random_float();
        if (i < 2 || !(i <= 6)) {
            particle->velocity.v[0] *= 0.9f;
            particle->velocity.v[2] *= 0.9f;
        }

        vertical_speed = (float)abs((int)settings->wind[1]);
        drop = settings->drop;
        correction = 2.0f * vertical_speed;
        ratio = correction / drop;
        particle->velocity.v[1] = -adjust_drop(drop, ratio);
        switch (settings->mode) {
        case 0:
            break;
        case 1:
            if (!odd)
                particle->velocity.v[1] *= 0.7f;
            break;
        }
    }
}

 void water_splash_reset_drop(struct S *p) { p->x=0; p->y=1.0f; p->z=0; }

/* SH3_RODATA 0x003c6790 */
/* Map the menu fade step to its scale. */
float water_splash_get_drop_weight(unsigned step)
{
    float scale;
    switch (step) {
    case 0:
    default: scale = 1.0f; break;
    case 1: scale = 0.928571403f; break;
    case 2: scale = 0.785714269f; break;
    case 3: scale = 0.642857134f; break;
    case 4: scale = 0.5f; break;
    case 5: scale = 0.357142866f; break;
    case 6: scale = 0.214285716f; break;
    case 7: scale = 0.0714285746f; break;
    case 8: scale = 0.0f; break;

    }
    return scale;
}

int water_splash_move_drops(Group *g,float *params)
{
    int done,i;
    float floor;
    math_random_float();
    floor=*g->floor;
    done=0;
    for(i=0;i<9;i++){
        Drop *p=&g->drops[i];
        if((p->time+=frame_get_seconds())>=0){
            p->x+=p->vx*frame_get_seconds();
            p->y+=p->vy*frame_get_seconds();
            p->z+=p->vz*frame_get_seconds();
            p->vx+=-0.3f*p->vx*frame_get_seconds();
            p->vy+=(4900+-0.3f*p->vy)*frame_get_seconds();
            p->vz+=-0.3f*p->vz*frame_get_seconds();
        }
        if(p->y>floor && (p->state || params[11]==0)){
            if((p->fade-=3.3333333f*frame_get_seconds())<0){
                p->fade=0;
                done++;
            }
        }
        if(p->y>floor){
            p->y=0.049999997f+floor;
            if(params[11]!=0 && !p->state){
                p->state=1;
                if(!(i&1)){
                    p->y=-0.049999997f+floor;
                    p->vy*=-params[11]*(0.85f+0.3f*math_random_float());
                    p->vx*=params[11];
                    p->vz*=params[11];
                }else{
                    p->vy=0;
                    p->vx=0;
                    p->vz=0;
                }
            }else{
                p->vy=0;
                if(!(i&1)){
                    if(p->state==1){
                        p->state=2;
                        p->vx*=0.6f;
                        p->vz*=0.6f;
                    }
                }else{
                    p->vx=0;
                    p->vz=0;
                }
            }
        }
    }
    return done==9;
}

void water_splash_draw(int group, int type)
{
    int loops = 0;
    Packet *packet = effect_packet_open(1, 8, 0);
    QuadView *out = packet->head;
    QuadView *tag;
    QuadView *start;

    out->halves[0] = 0x2000000000000001ULL;
    out->halves[1] = 0xeeeeeeeeULL;
    ++out;
    out->halves[0] = 0x1ff001fffULL;
    out->halves[1] = 8;
    ++out;
    out->halves[0] = 0x8000000044ULL;
    out->halves[1] = 0x42;
    ++out;
    tag = out;
    out->halves[0] = 0x302e400000008000ULL;
    out->halves[1] = 0x421;
    ++out;
    start = out;
    out = (QuadView *)water_splash_draw_layers((Group_2a1d70 *)group, type, (Packet_2a1d70 *)out);
    loops += (out - start) / 3;
    tag->words[0] |= loops;
    packet->head = out;
}

/* SH3_RODATA 0x003c67c0 */
Packet_2a1d70 *water_splash_draw_layers(Group_2a1d70 *g,int type,Packet_2a1d70 *q)
{
    int i,j,count;
    int verts[9][4];
    float transformed[4];
    Layer *layers;
    for(i=0;i<9;i++){
        sceVu0ApplyMatrix(transformed,g->matrix,g->drops[i].pos);
        if(transformed[3]<200 || transformed[2]<=0) return q;
        sceVu0ScaleVectorXYZ(transformed,transformed,1.0f/transformed[3]);
        if(transformed[0]<500 || transformed[0]>3596 || transformed[1]<500 || transformed[1]>3596) return q;
        sceVu0FTOI4Vector(verts[i],transformed);
    }
    layers=(Layer *)water_splash_get_layers(&count,type);
    for(j=0;j<count;j++){
        Layer *l=&layers[j];
        float x=l->x,w=l->w,y=l->y,h=l->h;
        int alpha;
        float start,time,duration,from=l->from,to=l->to;
        if(from==to) alpha=from;
        else {
            start=l->start; time=g->time; duration=l->duration;
            if(time<start) alpha=from;
            else if(time>start+duration) alpha=to;
            else{
                float t=(1.0f/duration)*(time-start);
                alpha=(1-t)*from+t*to;
            }
        }
        if(!alpha) continue;
        for(i=0;i<9;i++){
            Drop_2a1d70 *p=&g->drops[i];
            float u,v,a,light;
            switch(i){
            case 0: default: a=alpha; u=x; v=y+h; break;
            case 1: u=x; v=y; a=alpha; break;
            case 2: a=alpha; u=x+1.0f/6*w; v=y+h; break;
            case 3: a=alpha; u=x+2.0f/6*w; v=y; break;
            case 4: a=alpha; u=x+3.0f/6*w; v=y+h; break;
            case 5: a=alpha; u=x+4.0f/6*w; v=y; break;
            case 6: a=alpha; u=x+5.0f/6*w; v=y+h; break;
            case 7: u=x+w; v=y; a=alpha; break;
            case 8: a=alpha; u=x+w; v=y+h; break;
            }
            light=12+0.65f*effect_calc_light_at_point(p->pos, 0, g->light);
            q->w[0]=light; q->w[1]=0.94f*light; q->w[2]=0.87f*light; q->w[3]=a*p->fade;
            q++;
            q->f[0]=u; q->f[1]=v; q->f[2]=1;
            q++;
            q->w[0]=verts[i][0]; q->w[1]=verts[i][1]; q->w[2]=verts[i][2];
            if(i<2) q->w[3]=0x8800;
            else q->w[3]=0x800;
            q++;
        }
    }
    return q;
}

/* SH3_RODATA 0x003c67f0 */
char *water_splash_get_layers(int *count, unsigned mode)
{
    char *record;
    switch (mode) {
    case 0:
    default:
        *count = 1;
        record = water_splash_layers_type_0;
        break;
    case 1:
        *count = 2;
        record = water_splash_layers_type_1;
        break;
    case 2:
        *count = 1;
        record = water_splash_layers_type_2;
        break;
    case 3:
        *count = 1;
        record = water_splash_layers_type_3;
        break;
    case 4:
        *count = 1;
        record = water_splash_layers_type_4;
        break;
    case 5:
        *count = 1;
        record = water_splash_layers_type_5;
        break;
    }
    return record;
}
