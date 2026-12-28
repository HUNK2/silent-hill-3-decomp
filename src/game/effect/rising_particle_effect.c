/* effect/rising_particle_effect: 0x00284c80 to 0x00285830. The grouping is likely. */

#include "vector.h"
#include "ps2-helpers/ee-packet-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-cross-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/effect/rising_particle_effect.h"
#include "game/effect/effect_packet_queue.h"
#include "game/effect/effect_projection.h"
#include "game/graphics/gs_display.h"
#include "game/lighting/flashlight.h"
#include "game/main/frame_time.h"

/* Provisional emitter setup and particle initialization. The split
 * contains the setup routine and its tail-called initializer. */

typedef struct {
    float time;
    int unused;
    unsigned char state,kind,frame,variant;
    int flags;
    Vector pos,speed,curve[2];
} Particle;
typedef struct {
    int header[5];
    float time,life;
    volatile signed char mode;
    unsigned count;
    Vector pos,dir;
    short flags;
    Particle particle[150];
} Emitter;
typedef struct { Vector header,pos,dir; } Source;
typedef struct { float lifetime_frames,opacity_start,opacity_end,opacity_frames,size_start,size_end,size_frames; } Params;

typedef struct {
    float elapsed;
    Vector position;
    Vector drift;
    float interval[2][4];
} Particle_284ed0;
typedef struct {
    char unused[0x20];
    unsigned count;
    char other[0x0c];
    Vector position;
    char more[0x10];
    short ticks;
    char padding[0x0e];
    Particle_284ed0 particle[1];
} Effect;
typedef struct {
    float unused;
    float first[3];
    float second[3];
} IntervalConfig;
/* Inferred sprite batch with view-dependent lighting and vertical stretch. */

typedef float MatrixView[4][4];
typedef union { Quad q; int v[4]; } Position;
typedef struct {
    float time,delay;
    unsigned char flags,u,v;
    signed char frame;
    int work;
    float pos[4],velocity[4],size,endSize,unused[2],opacity[4];
} Particle_2851c0;
typedef struct {
    int work[8];
    unsigned count;
    int fields[3];
    float offset[4],data[4];
    short frame,pad[7];
    Particle_2851c0 items[1];
} Scene;

/* GIF status packet. The low word comes from the active display buffer. */
typedef union {
    __int128 quadwords[4];
    unsigned long long words[8];
} Header_2856d0;
typedef struct {
    Header_2856d0 header;
    __int128 end;
} Packet;
/* One GIF packet template of 2 aligned quadwords. */
typedef struct {
    __int128 rows[2];
} Packet_2857c0;
typedef struct {
    int active;
    char pad4[0xC];
    unsigned char state;
    char pad11[0x3];
    float t;
} Obj;

extern int rand(void);
extern void sceVu0ApplyMatrix(float *,MatrixView,float *);
extern void sceVu0MulMatrix(MatrixView,MatrixView,MatrixView);
extern float sceVu0InnerProduct(float *,float *);
extern void sceVu0Normalize(float *,float *);
extern void sceVu0AddVector(Vector *, const Vector *, const Vector *);
extern void sceVu0ScaleVector(void *, const void *, float);
extern void sceVu0TransMatrix(MatrixView,MatrixView,float *);
extern void sceVu0FTOI0Vector(Quad *,float *);
extern void sceVu0UnitMatrix(MatrixView);
extern void sceVu0RotMatrixY(MatrixView,MatrixView,float);
extern void *effect_packet_get_current(int);
extern unsigned char **effect_packet_open(int, int, int);
extern void effect_ramp_init(void *, float, float, float);
extern float effect_ramp_get_value(float *,int,float);
extern void effect_get_quad_uv_32(Quad *,int,int);
extern void effect_project_point_fixed(Position *,Vector *,MatrixView,MatrixView,Vector *,int);
extern int effect_get_world_screen_matrix(void *);
extern void camera_get_position(Vector *);
extern void character_get_position(float *,int,int);
extern void character_get_rotation(float *,int,int);
extern void rising_particle_init(Emitter *e,const Source *source);
extern void FUN_00284d00(Emitter *e);
extern void rising_particle_update(Effect *effect);
extern void rising_particle_draw(Scene *scene, const Source *unused2);
extern Vector rising_particle_gif_tag;
extern Vector rising_particle_lit_color;
extern Vector rising_particle_unlit_color;
extern Matrix rising_particle_quad_corners;
extern Vector rising_particle_forward_axis;
extern float rising_particle_resize_height_third;
extern const Packet rising_particle_begin_packet;
extern const Packet_2857c0 rising_particle_end_packet;
extern const Vector effect_zero_vector;
extern const Vector effect_up_vector;
extern signed char rising_particle_settings_index;
extern Vector rising_particle_zero_vector;
extern signed char rising_particle_side_spawn_accumulator;

void rising_particle_init(Emitter *e,const Source *source)
{
    extern unsigned char rising_particle_settings[];
    Params *settings;
    e->mode=0;
    switch(e->mode) {
    case 0: rising_particle_settings_index=0; break;
    }
    settings=(Params *)rising_particle_settings+rising_particle_settings_index;
    e->time=0;
    e->life=0.033333335f*settings->lifetime_frames;
    e->count=150;
    e->pos=source->pos;
    e->dir=source->dir;
    e->flags=0;
    FUN_00284d00(e);
}
void FUN_00284d00(Emitter *e)
{
    extern unsigned char rising_particle_settings[];
    int i;
    Params *settings=(Params *)rising_particle_settings;
    Vector zero=rising_particle_zero_vector;
    for(i=0;i<e->count;i++) {
        Particle *p=&e->particle[i];
        p->time=0.033333335f*i;
        p->pos.quad=zero.quad;
        p->pos.v[1]+=-3.0f*i;
        p->pos.v[2]+=300.0f;
        p->speed.quad=zero.quad;
        p->speed.v[1]=-3.0f;
        switch(rand()/0x3fffffff) {
        case 0: p->kind=5; p->frame=0; break;
        case 1: p->kind=6; p->frame=0; break;
        }
        p->variant=rand()/0x1fffffff;
        effect_ramp_init(&p->curve[1],settings->opacity_start,settings->opacity_end,0.033333335f*settings->opacity_frames);
        effect_ramp_init(&p->curve[0],settings->size_start,settings->size_end,0.033333335f*settings->size_frames);
    }
}

void rising_particle_update(Effect *effect)
{
    extern const IntervalConfig rising_particle_settings;
    unsigned i;
    int side = 0;
    float delta = frame_get_seconds();
    Vector view;
    Vector offset;

    camera_get_position(&view);
    sh3_vec_direction(&view, &effect->position, &offset);
    offset.v[1] = 0.0f;
    sh3_vu_normalize3(&offset, &offset);
    sh3_cross3(&offset, &effect_up_vector, &offset);
    sh3_vu_scale4(&offset, &offset, 3.5f);

    if (effect->ticks % 2 != 0) {
    for (i = 0; i < effect->count; ++i) {
        Particle_284ed0 *p = &effect->particle[i];

        if (!(p->elapsed < 0.0f))
            sceVu0AddVector(&p->position, &p->position, &p->drift);

        p->elapsed += delta;
        if (!(p->elapsed <= 5.000000476837158f)) {
            const IntervalConfig *config = &rising_particle_settings;
            p->elapsed = 0.0f;
            p->position.quad = effect_zero_vector.quad;
            p->position.v[2] += 300.0f;
            rising_particle_side_spawn_accumulator += (signed char)(rand() / 71582788);
            if (!(rising_particle_side_spawn_accumulator <= 50)) {
                side = 1;
                if (rand() / 2 != 0)
                    sceVu0ScaleVector(&offset, &offset, -1.0f);
            }

            if (side == 1 || side == 3) {
                sh3_vec_add(&p->position, &offset, &p->position);
                ++side;
            } else if (rising_particle_side_spawn_accumulator == 2) {
                sh3_vec_add(&p->position, &offset, &p->position);
                sh3_vec_add(&p->position, &offset, &p->position);
                ++side;
            }

            effect_ramp_init(p->interval[1], config->first[0],
                         config->first[1], (1.0f / 30.0f) * config->first[2]);
            effect_ramp_init(p->interval[0], config->second[0],
                         config->second[1], (1.0f / 30.0f) * config->second[2]);
        }
    }
    }
}

void rising_particle_draw(Scene *scene, const Source *unused2)
{
    Vector header=rising_particle_gif_tag;
    Position xyz[4];
    Quad rgba;
    Vector tmp;
    MatrixView camera,model,mv,projection,mvp;
    Vector eye;
    Quad uv[4];
    Vector color,lit=rising_particle_lit_color,dim=rising_particle_unlit_color;
    Matrix corners=rising_particle_quad_corners;
    float dir[4],look[4];
    Vector forward=rising_particle_forward_axis;
    Quad **out;
    unsigned i,space=effect_packet_get_free_bytes(1);
    if(space>=scene->count*96+10){
        out=effect_packet_get_current(1);
        character_get_position(dir,256,0);
        character_get_rotation(look,256,0);
        dir[0]=20041.5f-dir[0];
        dir[1]=0;
        dir[2]=-20523.0f-dir[2];
        sceVu0Normalize(dir,dir);
        sceVu0UnitMatrix(model);
        sceVu0RotMatrixY(model,model,look[1]);
        sceVu0ApplyMatrix(look,model,forward.v);
        look[1]=sceVu0InnerProduct(dir,look);
        rising_particle_update((Effect *)scene);
        effect_get_world_screen_matrix(camera);
        effect_get_clip_matrix(projection);
        camera_get_position(&eye);
        for(i=0;i<scene->count;i++){
            int j;
            Particle_2851c0 *p=&scene->items[i];
            float size;
            effect_get_billboard_matrix(model);
            if(p->pos[1]<-3.0f*rising_particle_resize_height_third)
                size=p->size+(1.0f/30.0f)*(-p->pos[1]+-3.0f*rising_particle_resize_height_third)*(p->endSize-p->size);
            else size=p->size;
            sceVu0ScaleVector(model[0],model[0],0.25f*size);
            sceVu0ScaleVector(model[1],model[1],size);
            sceVu0ScaleVector(model[2],model[2],0.25f*size);
            sceVu0TransMatrix(model,model,scene->offset);
            sceVu0TransMatrix(model,model,p->pos);
            sceVu0MulMatrix(mv,camera,model);
            sceVu0MulMatrix(mvp,projection,model);
            if(flashlight_is_on()){
                if(look[1]>0) sceVu0ScaleVector(color.v,lit.v,0.25f+0.75f*look[1]);
                else color.quad=dim.quad;
            } else color.quad=dim.quad;
            if(p->time>=0) color.v[3]=effect_ramp_get_value(p->opacity,1,p->time);
            else color.v[3]=0;
            if(color.v[3]<=0.0f) color.v[3]=0.0f;
            sceVu0FTOI0Vector(&rgba,color.v);
            for(j=0;j<4;j++)
                effect_project_point_fixed(&xyz[j],&tmp,mv,mvp,&corners.row[j],63);
            effect_get_quad_uv_32(uv,p->u,p->v);
            (*out)[0]=header.quad;
            (*out)[1]=rgba;
            (*out)[3]=xyz[0].q;
            (*out)[5]=xyz[3].q;
            switch(p->frame){
            case 0:
                (*out)[2]=uv[0];
                (*out)[4]=uv[3];
                break;
            case 1:
                (*out)[2]=uv[2];
                (*out)[4]=uv[1];
                break;
            case 2:
                (*out)[2]=uv[3];
                (*out)[4]=uv[0];
                break;
            case 3:
                (*out)[2]=uv[1];
                (*out)[4]=uv[2];
                break;
            }
            *out+=6;
        }
        scene->frame++;
    }
}

int rising_particle_begin(void)
{
    int channel;
    int result;
    unsigned char **cursor;
    Packet packet;

    /* The channel is a packet count, a command field and the result. */
    result = channel = 1;
    cursor = effect_packet_open(channel, 4, 0);
    packet = rising_particle_begin_packet;
    packet.header.words[6] = (unsigned long long)(long long)gs_display_get_zbuf_page() |
                             ((unsigned long long)channel << 32) | 0x0a000000;
    sh3_packet_copy4(*cursor, &packet.header);
    *cursor += sizeof(Header_2856d0);
    sh3_packet_copy1(*cursor, &packet.end);
    *cursor += sizeof(packet.end);
    return result;
}

int rising_particle_end(void)
{
    int result;
    int channel;
    Packet_2857c0 **cursor;
    Packet_2857c0 packet;

    /* The channel requested from the packet buffer is also the result. */
    result = channel = 1;
    cursor = effect_packet_get_current(channel);
    packet = rising_particle_end_packet;
    sh3_packet_copy2(*cursor, &packet);
    ++*cursor;
    return result;
}

int rising_particle_step(Obj *o, const Source *a1) {
    extern void rising_particle_draw(Obj *, const Source *);
    int ret;

    ret = 1;
    switch (o->state) {
    case 0:
        rising_particle_init((Emitter *)o, a1);
        rising_particle_draw(o, a1);
        o->t += 1.0f / 30.0f;
        o->state = 1;
        break;
    case 1:
        rising_particle_draw(o, a1);
        o->t += 1.0f / 30.0f;
        break;
    case 2:
    default:
        o->active = 0;
        ret = 0;
        break;
    }
    return ret;
}
