/* effect/water_splash_effect: 0x002de230 to 0x002df890. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-unary-v1.h"
#include "game/effect/water_splash_effect.h"
#include "game/effect/water_surface_29ac70.h"
#include "game/main/frame_time.h"
#include "game/stage/scene_environment.h"

typedef struct Options Options;
typedef struct State State;
typedef struct Particle Particle;
typedef struct Settings Settings;
typedef struct Floor Floor;
typedef struct Force Force;
typedef struct Edge Edge;

typedef struct {
    Vec3 a;
    Vec3 b;
    float rad;
    short f2c;
    short f2e;
    float p1;
    float p2;
} Sub;
typedef struct {
    int f0;
    int f4;
    int f8;
    int *fc;
    Sub sub;
} Param;

typedef struct { float scale, bias; } Params;
struct Options {
    float f00;
    float f04;
    float f08;
    float f0c;
    float f10;
    float z;
    float f18;
    short mode;
    short extra;
    union { Params params; struct { float f20; float f24; } fields; } tail;
};
/* Array stride follows the called routines. Structure and field names are provisional. */
/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register preservation through direct calls is inferred from Ghidra. */
/* Register-based calling conventions are inferred and need review. */
typedef struct { int status; float height; char data[16]; } Entry;
struct State {
    char pad00[16];
    unsigned char f10;
    char pad11[15];
    char f20[80];
    char f70[64];
    char fb0[64];
    char ff0[64];
    char f130[16];
    float f140;
    int f144;
    float f148;
    float f14c;
    float heading;
    float distance;
    int primary;
    Entry first[6];
    int secondary;
    int tertiary;
    Entry second[4];
    Entry third[4];
    Vec4 f2b4;
    Vec4 f2c4;
    Params tail;
};
typedef struct {
    float f[10];
} Block;
typedef struct {
    char reserved[16];
    short first, second;
    char tail[28];
} Tile;
typedef struct {
    int flags;
    float opacity;
    int unknown, count;
    Tile *tiles;
    int tail;
} Strip;
/* Update one cycle of the active records. Field labels are provisional. */
struct Settings {
    int state;
    float elapsed;
    float alpha;
    int count;
    Particle *items;
    char reserved14[0x4];
};
typedef struct {
    int state;
    float score;
    int pad8;
    int padC;
    int pad10;
    unsigned int flags;
} Item;
/* Inferred particle emitter and source velocity. */
/* Buoyant particle step. Names and field roles are inferred from the arithmetic. */
struct Particle {
    float x;
    float y;
    float z;
    float w;
    float work;
    float life;
    int f18;
    float driftX;
    float driftZ;
    float velocityX;
    float velocityY;
    float velocityZ;
};
struct Floor {
    float work[80];
    float height;
    char reserved144[0x4];
    float flowX;
    float flowZ;
    float angle;
    float speed;
};
struct Force {
    float x;
    float y;
    float z;
    float vx;
    float vy;
    float vz;
    float radius;
};
/* Inferred two-edge triangle strip, packet fields and clip-history mask. */
typedef struct { float pos[4]; short u,v; float alpha; int hidden,work[5]; } Point;
struct Edge {
    int active;
    char reserved04[0x8];
    int count;
    Point *points;
    int hidden;
};
typedef unsigned long long Word;
typedef struct { float data[28],matrix[16],other[37]; int opacity; } Params_2df890;
typedef struct { unsigned r,g,b,a; float s,t,q,pad; int xyz[3],flags; } Vertex_2df890;

extern void sceVu0ApplyMatrix(float *,float *,float *);
extern void sceVu0FTOI4Vector(int *,float *);
extern void sceVu0ScaleVectorXYZ(float *,float *,float);
extern Word **effect_packet_open(int,int,int);
extern float math_atan2_xy(float, float);
extern float math_sin(float);
extern float math_cos(float);
extern float math_random_float(void);
extern void camera_get_position(char *);
extern void effect_create(Param *);
extern float *water_get_surface_height(char *);
extern void effect_get_flashlight(char *);
extern int effect_calc_light_at_point(Vec4 *, void *, char *);
extern void water_flow_splash_set_relative_flow(State *entity, const Options *position, const float *target);
extern void water_flow_splash_init(unsigned char *arg0, Block *arg1);
extern void water_flow_splash_init_sheet(Strip *strips, int rows, int columns, int orientation,
                  Tile *tiles, float fade);
extern void water_flow_splash_update_sheets(State *state,const Options *options);
extern void water_flow_splash_update_rows(Settings *records, int count, int start, void *first, void *second, int mode);
extern int water_flow_splash_pick_row(Item *items, int n, int mask, float thresh);
extern void water_flow_splash_move_main_row(Settings *e,Floor *a,Force *s);
extern void water_flow_splash_move_side_row(Settings *e,Floor *a,Force *s,float dir,float angle);
extern float water_flow_splash_get_point_opacity(Particle *o, Settings *a, Floor *s);
extern void water_flow_splash_move_point(Particle *particle, const Settings *settings, const Floor *floor, const Force *force);
extern void water_flow_splash_draw_sheet(Edge *entries,int count,int first,Params_2df890 *params,void *unused5);
extern Vertex_2df890 *water_flow_splash_draw_band(Edge *a,Edge *b,Params_2df890 *p,Vertex_2df890 *out);
extern float sqrtf(float);

void water_flow_splash_create(int *arg0, Vec3 *arg1, Vec3 *arg2, short arg3, float arg4, float arg5, float arg6) {
    Param p;
    Sub *data = &p.sub;
    p.f8 = *arg0;
    p.fc = arg0;
    p.f4 = 0x2E;
    data->f2c = 0;
    if (arg1 != 0) {
        data->a.x = arg1->x;
        data->a.y = arg1->y;
        data->a.z = arg1->z;
    }
    if (arg2 != 0) {
        data->b.x = arg2->x;
        data->b.y = arg2->y;
        data->b.z = arg2->z;
    }
    data->rad = 0.5f * arg4;
    data->f2e = arg3;
    data->p1 = arg5;
    data->p2 = arg6;
    effect_create(&p);
}

int water_flow_splash_step(unsigned int object, unsigned int a1) {
    State *a0;
    Options *s1;
    Vec4 sp30;
    float *p;

    s1 = (Options *)(a1 + 0x10);
    a0 = (State *)object;
    effect_get_flashlight(a0->f20);
    sp30.x = s1->f00;
    sp30.y = s1->f04;
    sp30.z = s1->f08;
    sp30.w = 1.0f;
    a0->f144 = effect_calc_light_at_point(&sp30, 0, a0->f20);
    if (a0->f144 < 0x10) {
        a0->f144 = 0x10;
    }
    scene_get_world_screen_matrix(a0->f70);
    scene_get_view_matrix(a0->fb0);
    scene_get_screen_matrix(a0->ff0);
    camera_get_position(a0->f130);
    p = water_get_surface_height(a0->f130);
    if (p == 0) {
        a0->f140 = 0.0f;
    } else {
        a0->f140 = *p;
    }
    water_get_flow_at(&a0->f148, &a0->f14c, s1->f00, s1->f08);
    a0->f148 *= s1->tail.fields.f20;
    a0->f14c *= s1->tail.fields.f20;
    water_flow_splash_set_relative_flow(a0, s1, &a0->f148);
    if (s1->mode != 0) {
        water_flow_splash_move_source(&s1->f00, &a0->f148);
    }
    switch (a0->f10) {
    case 0:
        water_flow_splash_init((unsigned char *)a0, (Block *)s1);
        a0->f10++;
        break;
    default:
        if (!(water_flow_splash_get_distance((const float *)&a0->f2b4, (const float *)s1) < 750.0f)) {
            water_flow_splash_init((unsigned char *)a0, (Block *)s1);
        }
        break;
    }
    water_flow_splash_limit_slowdown(&s1->f0c, &a0->f2b4.w);
    water_flow_splash_update_sheets(a0, s1);
    water_flow_splash_draw((int)a0, (int)s1);
    if (s1->mode == 0) {
        s1->mode = 1;
    }
    a0->f2b4 = *(Vec4 *)&s1->f00;
    a0->f2c4 = *(Vec4 *)&s1->f10;
    a0->tail = s1->tail.params;
    return 1;
}

void water_flow_splash_set_relative_flow(State *entity, const Options *position, const float *target)
{
    float x = position->f0c - target[0];
    float z = position->z - target[1];
    entity->heading = math_atan2_xy(z, x);
    entity->distance = sqrtf(x * x + z * z);
}

void water_flow_splash_move_source(float *p, const float *unused2)
{
    float dt;
    p[3]=0.8f*p[3];
    p[4]=0.0f;
    p[5]=0.8f*p[5];
    dt=frame_get_seconds();
    p[0]+=p[3]*dt;
    dt=frame_get_seconds();
    p[2]+=p[5]*dt;
}

void water_flow_splash_init(unsigned char *arg0, Block *arg1) {
    *(Block *)(arg0 + 0x2B4) = *arg1;
    water_flow_splash_init_sheet((Strip *)(arg0 + 0x15C), 6, 12, 0, (Tile *)(arg0 + 0x2E0), arg1->f[9]);
    water_flow_splash_init_sheet((Strip *)(arg0 + 0x1F4), 4, 6, 1, (Tile *)(arg0 + 0x1060), arg1->f[9]);
    water_flow_splash_init_sheet((Strip *)(arg0 + 0x254), 4, 6, 2, (Tile *)(arg0 + 0x14E0), arg1->f[9]);
}

#pragma divbyzerocheck on
void water_flow_splash_init_sheet(Strip *strips, int rows, int columns, int orientation,
                  Tile *tiles, float fade)
{
    int row, column;
    float step = 0.75f / (float)(rows - 2);

    for (row = 0; row < rows; row++) {
        Strip *strip = &strips[row];

        strip->flags = 0;
        strip->opacity = step * (float)(row + 1) + 0.8f * (1.0f - fade);
        strip->count = columns;
        strip->tiles = &tiles[row * columns];
        for (column = 0; column < columns; column++) {
            Tile *tile = &strip->tiles[column];
            switch (orientation) {
            default:
                tile->first = column * 256 / (columns - 1);
                tile->second = row * 96 / (rows - 1);
                break;
            case 1:
            case 2:
                tile->first = row * 96 / (rows - 1);
                tile->second = (short)(96.0f * (float)column / (float)(columns - 1));
                break;
            }
        }
    }
}
#pragma divbyzerocheck reset

void water_flow_splash_limit_slowdown(float current[4], const float reference[4])
{
    float z, x, rz, rx;
    float currentRadius, referenceRadius;
    x = current[0];
    z = current[2];
    rx = reference[0];
    rz = reference[2];
    currentRadius = x * x + z * z;
    referenceRadius = rx * rx + rz * rz;
    currentRadius = sh3_unary_sqrt(currentRadius);
    referenceRadius = sh3_unary_sqrt(referenceRadius);
    if (currentRadius < referenceRadius && !(referenceRadius < 250.0f)) {
        if (currentRadius / referenceRadius <= 0.93f) {
            current[0] = 0.93f * rx;
            current[2] = 0.93f * reference[2];
        }
    }
}

float water_flow_splash_get_distance(const float *a, const float *b)
{
    float x = a[0] - b[0];
    float y = a[1] - b[1];
    float z = a[2] - b[2];
    return sqrtf(x*x + y*y + z*z);
}

void water_flow_splash_update_sheets(State *state,const Options *options)
{
    int iVar1;

    iVar1 = water_flow_splash_pick_row((Item *)state->first,6,options->mode,0.8f);
    state->primary = iVar1;
    water_flow_splash_update_rows((Settings *)state->first,6,state->primary,(void *)state,(void *)options,0);
    if (options->extra != 0) {
        iVar1 = water_flow_splash_pick_row((Item *)state->second,4,options->mode,0.8f);
        state->secondary = iVar1;
        iVar1 = water_flow_splash_pick_row((Item *)state->third,4,options->mode,0.8f);
        state->tertiary = iVar1;
        water_flow_splash_update_rows((Settings *)state->second,4,state->secondary,(void *)state,(void *)options,1);
        water_flow_splash_update_rows((Settings *)state->third,4,state->tertiary,(void *)state,(void *)options,2);
    }
}

static inline void stepTowards(float last, float initial, Settings *entry, void *first, void *second)
{
    water_flow_splash_move_side_row(entry, (Floor *)first, (Force *)second, initial, last);
}
void water_flow_splash_update_rows(Settings *records, int count, int start, void *first, void *second, int mode)
{
    int i, index;
    const float toRadians = 3.1415927f / 180.0f;
    for (i = 0, index = start; i < count; ++i, ++index) {
        Settings *entry;
        if (index == count)
            index = 0;
        entry = &records[index];

        switch (mode) {
        default:
            return;
        case 0:
            water_flow_splash_move_main_row(entry, (Floor *)first, (Force *)second);
            break;
        case 1: {
            float last;
            float initial = 50.0f * toRadians;
            stepTowards(last = 150.0f * toRadians, initial, entry, first, second);
            break;
        }
        case 2: {
            float last;
            float initial = -50.0f * toRadians;
            stepTowards(last = -150.0f * toRadians, initial, entry, first, second);
            break;
        }
        }
        entry->elapsed += frame_get_seconds();
    }
}

int water_flow_splash_pick_row(Item *items, int n, int mask, float thresh) {
    int i;
    int best2;
    float s1;
    int best1;
    float s2;
    Item *item;
    int offset;
    int nonempty = 0 < n;

    s1 = -10000000.0f;
    s2 = s1;
    best1 = 0; best2 = 0;
    i = 0;
    if (nonempty) {
        offset = 0;
        do {
            item = (Item *)((char *)items + offset);
            if (item->score < 0.0f) {
                item->state = 1;
            } else if (item->score < thresh) {
                item->state = 2;
            } else {
                item->state = 0;
            }
            if (item->state == 1 && item->score > s1) {
                s1 = item->score;
                best1 = i;
            }
            if (item->score > s2) {
                s2 = item->score;
                best2 = i;
            }
            ++i;
            offset += sizeof(Item);
        } while (i < n);
    }
    if (s1 != -10000000.0f) {
        items[best1].flags |= mask;
        return best1;
    }
    items[best2].state = 1;
    items[best2].score = -(0.75f / (float)(n - 2));
    items[best2].flags = mask;
    return best2;
}

void water_flow_splash_move_main_row(Settings *e,Floor *a,Force *s)
{
    int i;
    switch(e->state){
    case 0:
    default: return;
    case 1:
        e->alpha=1;
        break;
    case 2:
        if(e->elapsed<0.16000001f) e->alpha=0.9f;
        else e->alpha=0.9f-1.5625f*(0.8f*(e->elapsed-0.16000001f));
        break;

    }
    for(i=0;i<e->count;i++){
        Particle *p=&e->items[i];
        float rate,dx,dz;
        float angle=6.2831855f*i/(e->count-1);
        p->life=water_flow_splash_get_point_opacity(p,e,a);
        switch(e->state){
        case 0: break;
        case 1:
            dx=math_sin(angle);
            dz=math_cos(angle);
            rate=0.5555556f*(0.8f+(dx*math_sin(a->angle)+dz*math_cos(a->angle)));
            if(rate<0) rate=0;
            rate*=0.8f;
            p->x=s->x+dx*(s->radius*(0.8f+0.4f*math_random_float()));
            p->y=a->height;
            p->z=s->z+dz*(s->radius*(0.8f+0.4f*math_random_float()));
            p->w=1;
            p->driftX=dx*(a->speed*(rate*(0.1f+0.4f*math_random_float())));
            p->driftZ=dz*(a->speed*(rate*(0.1f+0.4f*math_random_float())));
            p->velocityX=p->driftX+s->vx;
            p->velocityZ=p->driftZ+s->vz;
            p->velocityY=-500.0f*sqrtf(0.002f*(a->speed*rate));
            break;
        case 2:
            water_flow_splash_move_point(p,e,a,s);
            break;

        }
    }
}

void water_flow_splash_move_side_row(Settings *e,Floor *a,Force *s,float dir,float angle)
{
    int i;
    switch(e->state){
    case 0:
    default: return;
    case 1:
        e->alpha=1;
        break;
    case 2:
        if(e->elapsed>0.48000002f) e->alpha=0;
        else e->alpha=2.0833333f*(0.48000002f-e->elapsed);
        break;

    }
    for(i=0;i<e->count;i++){
        Particle *p=&e->items[i];
        float rate;
        p->life=water_flow_splash_get_point_opacity(p,e,a);
        switch(e->state){
        default: return;
        case 1:
            rate=0.2f+0.5f*((float)i/e->count);
            p->x=s->x+s->radius*(0.8f+0.4f*math_random_float())*math_sin(a->angle+dir);
            p->y=a->height;
            p->z=s->z+s->radius*(0.8f+0.4f*math_random_float())*math_cos(a->angle+dir);
            p->w=1;
            p->driftX=a->speed*(rate-0.1f*math_random_float())*math_sin(a->angle+angle);
            p->driftZ=a->speed*(rate-0.1f*math_random_float())*math_cos(a->angle+angle);
            p->velocityX=p->driftX+s->vx;
            p->velocityZ=p->driftZ+s->vz;
            p->velocityY=-a->speed*rate;
            break;
        case 2:
            water_flow_splash_move_point(p,e,a,s);
            break;

        }
    }
}

float water_flow_splash_get_point_opacity(Particle *o, Settings *a, Floor *s) {
    float maxv;
    float v;
    if (a->state == 1) {
        if (o->velocityY > -350.0f) o->f18 = 1;
        else o->f18 = 0;
        return 1.0f;
    }
    if (a->elapsed > 0.56f) maxv = (0.8f - a->elapsed) * 4.1666665f;
    else maxv = 1.0f;
    if (o->y >= s->height) {
        v = o->life - 5.0f * frame_get_seconds();
        if (v < 0.0f) v = 0.0f;
    } else {
        v = 1.0f;
    }
    if (v < maxv) return v;
    return maxv;
}

void water_flow_splash_move_point(Particle *particle, const Settings *settings,
                  const Floor *floor, const Force *force)
{
    float rest, blend;

    blend = settings->alpha;
    rest = 1.0f - blend;

    particle->x += (blend * (particle->driftX + force->vx) + rest * particle->velocityX) * frame_get_seconds();
    particle->y += particle->velocityY * frame_get_seconds();
    particle->z += (blend * (particle->driftZ + force->vz) + rest * particle->velocityZ) * frame_get_seconds();

    if (particle->y < floor->height) {
        particle->velocityX += -1.0f * particle->velocityX * frame_get_seconds();
        particle->velocityY += (4900.0f - particle->velocityY) * frame_get_seconds();
        particle->velocityZ += -1.0f * particle->velocityZ * frame_get_seconds();
    } else {
        particle->y = floor->height;
        particle->velocityX = 0.5f * floor->flowX;
        particle->velocityY = 0.0f;
        particle->velocityZ = 0.5f * floor->flowZ;
    }
}

void water_flow_splash_draw(int arg0,int arg1)
{
    int iVar1;

    iVar1 = (int)arg0;
    water_flow_splash_draw_sheet((Edge *)(iVar1 + 0x15c),6,*(int *)(iVar1 + 0x158),(Params_2df890 *)arg0,(void *)arg1);
    if (*(short *)((int)arg1 + 0x1e) != 0) {
        water_flow_splash_draw_sheet((Edge *)(iVar1 + 500),4,*(int *)(iVar1 + 0x1ec),(Params_2df890 *)arg0,(void *)arg1);
        water_flow_splash_draw_sheet((Edge *)(iVar1 + 0x254),4,*(int *)(iVar1 + 0x1f0),(Params_2df890 *)arg0,(void *)arg1);
    }
}

void water_flow_splash_draw_sheet(Edge *entries,int count,int first,Params_2df890 *params,void *unused5)
{
    Word **packet;
    Word *cursor;
    int i,second;
    Word *tag;
    int qwc;
    Edge *a,*b;
    packet=effect_packet_open(1,8,0);
    cursor=*packet;
    *cursor++=0x2000000000000001ULL;
    *cursor++=0xeeeeeeeeULL;
    *cursor++=0x3f3003ffULL;
    *cursor++=8;
    *cursor++=0x0000008000000044ULL;
    *cursor++=0x42;
    tag=cursor;
    *cursor++=0x302e400000008000ULL;
    *cursor++=0x421;
    i=0;
    second=first+1;
    while (i<count-2) {
        if (first>=count)
            first-=count;
        if (second>=count)
            second-=count;
        a=&entries[first];
        if (!a->hidden && !(b=&entries[second])->hidden && a->active && b->active)
            cursor=(Word *)water_flow_splash_draw_band(a,b,params,(Vertex_2df890 *)cursor);
        ++i;
        ++first;
        ++second;
    }
    qwc=((char *)cursor-(char *)tag)/16-1;
    *(unsigned int *)tag|=(unsigned)(qwc/3);
    *packet=cursor;
}

Vertex_2df890 *water_flow_splash_draw_band(Edge *a,Edge *b,Params_2df890 *p,Vertex_2df890 *out)
{
    Vertex_2df890 *start=out;
    int i,visible=0;
    unsigned clip;
    int j;
    float v[4];
    clip=6;
    for(i=0;i<a->count;i++){
        for(j=0;j<2;j++){
            Point *pt;
            float r=80.0f,g=75.2f,bval=69.6f;
            if(j==0)pt=&a->points[i];
            else pt=&b->points[i];
            out->r=r;
            out->g=g;
            out->b=bval;
            if(pt->hidden)out->a=0;
            else out->a=p->opacity*pt->alpha;
            out->s=0.001953125f*pt->u;
            out->t=0.001953125f*pt->v;
            out->q=1.0f;
            sceVu0ApplyMatrix(v,p->matrix,pt->pos);
            if(v[3]<200.0f || v[2]<=0.0f)clip|=1;
            sceVu0ScaleVectorXYZ(v,v,1.0f/v[3]);
            if(v[0]<500 || v[0]>3596 || v[1]<500 || v[1]>3596)clip|=1;
            sceVu0FTOI4Vector(out->xyz,v);
            if(clip&7)out->flags=0x8800;
            else {
                out->flags=0x800;
                visible=1;
            }
            out++;
            clip<<=1;
        }
    }
    return visible==0?start:out;
}
