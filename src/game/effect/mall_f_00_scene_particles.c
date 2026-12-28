/* effect/mall_f_00_scene_particles: 0x00280430 to 0x00281050. The grouping is likely. */

#include "effect_request.h"
#include "vector.h"
#include "ps2-helpers/ee-packet-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/effect/mall_f_00_scene_particles.h"
#include "game/cutscene/cutscene_play.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/effect/effect_projection.h"
#include "game/main/frame_time.h"

typedef struct Config Config;

typedef struct State State;


typedef struct {
    Vector unknown;
    Vector origin;
    Vector direction;
} Input;
typedef struct {
    signed char inactive;
    float delay;
    char pad08[4];
    unsigned char first_frame, last_frame, variant, pad0f;
    int active;
    Vector position;
    Vector drift;
    float width[4];
    float height[4];
} Particle;
struct State {
    char unknown0[20];
    int current;
    int unknown18;
    unsigned int count;
    signed char ready;
    Vector origin;
    Vector direction;
    Vector endpoint;
    signed char effect;
    int mode;
    float extent;
    Particle particle[1];
};
struct Config {
    signed char spray_count;
    signed char other_count;
    float size_falloff;
    float other_size;
    float spray_size_start;
    float spray_size_end;
    float size_seconds;
    float opacity_start;
    float opacity_end;
    float opacity_seconds;
    float endpoint_distance;
};
/* Inferred textured particle, with two animation curves and four UV orientations. */

typedef float MatrixView[4][4];
typedef union { Quad q; int v[4]; } Position;
typedef struct {
    int state;
    float time,work;
    unsigned char u,v;
    signed char frame;
    char flags;
    float angle,pad[3],pos[4],velocity[4],size[4],opacity[4];
} Particle_280b90;
typedef struct {
    int work[7];
    unsigned count;
    float fields[20];
    Particle_280b90 items[1];
} Scene;
/* One GIF packet template of 3 aligned quadwords. */
typedef struct {
    __int128 rows[3];
} Packet;
typedef struct {
    int f0;
    char pad4[0xC];
    unsigned char f10;
    char pad11[3];
    float f14;
} Obj;

extern void srand(int);
extern int rand(void);
extern void sceVu0MulMatrix(MatrixView,MatrixView,MatrixView);
extern void sceVu0ScaleVector(float *,float *,float);
extern void sceVu0TransMatrix(MatrixView,MatrixView,float *);
extern void sceVu0FTOI0Vector(Quad *,float *);
extern void sceVu0UnitMatrix(MatrixView);
extern void sceVu0RotMatrixY(MatrixView,MatrixView,float);
extern Quad **effect_packet_get_current(int);
extern Packet **effect_packet_open(int, int, int);
extern void effect_ramp_init(float *, float, float, float);
extern float effect_ramp_get_value(float *,int,float);
extern void effect_get_quad_uv_32(Quad *,int,int);
extern void effect_get_flat_quad_corners(Vector *);
extern void effect_project_point_fixed(Position *,Vector *,MatrixView,MatrixView,Vector *,int);
extern int effect_get_world_screen_matrix(void *);
extern int effect_create(EffectRequest *);
extern void blood_spray_start_mall_f_00(void *, void *, void *, int);
extern void mall_f_00_blood_setup(State *state, const Input *input);
extern void mall_f_00_blood_init_particles(State *state);
extern void mall_f_00_blood_draw(Scene *scene, void *unused2);
extern Quad *blood_get_color(void);
extern Vector mall_f_00_blood_gif_tag;
extern const Packet mall_f_00_blood_begin_packet;
extern const Config mall_f_00_blood_settings[];

void mall_f_00_start_blood_spray(char *arg0, char *arg1, int arg2, int arg3, int unused5, int unused6, float unused7)
{
    float fVar1;

    fVar1 = (float)cutscene_get_frame();
    if (fVar1 == 0.0f) {
        fVar1 = (float)cutscene_stream_get_frame();
    }
    if (fVar1 < 1385.0f) {
        *(float *)(int)arg0 = *(float *)(int)arg0 - 80.0f;
    }
    blood_spray_start_mall_f_00((void *)((int)arg0), (void *)((int)arg1), (void *)arg2, arg3);
}

int mall_f_00_blood_request(const Vector *origin, const Vector *direction, int unused3, int unused4)
{
    EffectRequest request;
    Vector normalized;

    request.object_id = 0;
    request.id_output = 0;
    request.effect_class = 0x24;
    normalized.quad = direction->quad;
    sh3_vu_normalize3(&normalized, &normalized);
    request.position.quad = origin->quad;
    request.direction.quad = normalized.quad;
    return effect_create(&request);
}

void mall_f_00_blood_setup(State *state, const Input *input)
{
    const Config *config;
    float extent;

    srand(0);
    state->effect = 0;
    state->ready = 0;
    state->mode = cutscene_get_id();
    extent = cutscene_get_frame();
    if (0.0f == extent)
        extent = cutscene_stream_get_frame();
    state->extent = extent;
    config = &mall_f_00_blood_settings[state->effect];
    state->current = 0;
    state->count = config->spray_count + config->other_count;
    if (!(state->count <= 5))
        state->count = 5;
    state->origin.quad = input->origin.quad;
    state->direction.quad = input->direction.quad;
    if (state->mode == 5) {
        Vector origin;
        Vector direction;

        if (672.0f == state->extent)
            srand(0x12639);
        origin.quad = input->origin.quad;
        direction.quad = input->direction.quad;
        direction.v[1] = 0.0f;
        sh3_vu_normalize3(&direction, &direction);
        sh3_vu_scale4(&direction, &direction, config->endpoint_distance);
        sh3_vec_add(&direction, &origin, &state->endpoint);
        state->endpoint.v[1] = -20.0f;
    }
    mall_f_00_blood_init_particles(state);
}

void mall_f_00_blood_init_particles(State *state)
{
    Vector direction;
    Vector ray[2]; /* unit direction, then this particle's offset along it */
    int i;
    const Config *config = &mall_f_00_blood_settings[state->effect];
    int limit;

    direction.quad = state->direction.quad;
    direction.v[1] = 0.0f;
    sh3_vu_normalize3(&direction, &direction);
    ray[0].quad = direction.quad;
    limit = config->spray_count;
    if (limit > 5)
        limit = 5;
    else if (limit < 0)
        limit = 0;
    if (!(state->extent <= 673.0f))
        limit = 2;

    for (i = 0; (unsigned)i < state->count; ++i) {
        Particle *particle = &state->particle[i];
        Vector *offset, *position;
        const Vector *endpoint;
        if (i < limit)
            particle->inactive = 0;
        else
            particle->inactive = 1;
        particle->active = 0;
        effect_ramp_init(particle->height, config->opacity_start, config->opacity_end, config->opacity_seconds);
        if (particle->inactive == 0) {
            float size;
            particle->delay = -(1.0f / 30.0f) * (float)i;
            size = 1.0f - (float)i * config->size_falloff;
            effect_ramp_init(particle->width, config->spray_size_start * size, config->spray_size_end * size, config->size_seconds);
            switch (rand() / 536870911) {
            case 0:
                particle->first_frame = 13;
                particle->last_frame = 12;
                break;
            case 1:
                particle->first_frame = 13;
                particle->last_frame = 13;
                break;
            case 2:
                particle->first_frame = 13;
                particle->last_frame = 14;
                break;
            case 3:
                particle->first_frame = 13;
                particle->last_frame = 15;
                break;
            }
        } else {
            particle->delay = -(1.0f / 30.0f) * (float)(i + 2);
            effect_ramp_init(particle->width, config->other_size, config->other_size, config->size_seconds);
            switch (rand() / 536870911) {
            case 0:
                particle->first_frame = 0;
                particle->last_frame = 2;
                break;
            case 1:
                particle->first_frame = 1;
                particle->last_frame = 2;
                break;
            case 2:
                particle->first_frame = 2;
                particle->last_frame = 2;
                break;
            case 3:
                if (!(state->extent <= 673.0f)) {
                    particle->first_frame = 3;
                    particle->last_frame = 2;
                } else {
                    particle->first_frame = 5;
                    particle->last_frame = 3;
                }
                break;
            }
        }

        offset = &ray[1];
        sh3_vu_scale4(offset, &ray[0], 65.0f * (float)i);
        endpoint = &state->endpoint;
        position = &particle->position;
        sh3_vec_add(offset, endpoint, position);
        particle->variant = rand() / 536870911;
        if (particle->first_frame != 5)
            continue;
        if (particle->last_frame == 3)
            particle->variant = 0;
    }
}

void mall_f_00_blood_advance(unsigned char *arg0)
{
    unsigned char *iVar1;
    unsigned uVar2;
    int iVar3;
    float fVar4;

    fVar4 = (float)cutscene_get_frame();
    if (0.0f == fVar4) {
        fVar4 = (float)cutscene_stream_get_frame();
    }
    *(float *)(arg0 + 0x68) = fVar4;
    if (!(fVar4 <= 750.0f)) {
        *(arg0 + 0x10) = 2;
    }
    uVar2 = 0;
    for (iVar3 = 0; uVar2 < *(unsigned *)(arg0 + 0x1c); uVar2 = uVar2 + 1) {
        fVar4 = (float)frame_get_seconds();
        iVar1 = arg0 + iVar3;
        iVar3 = iVar3 + 0x60;
        *(float *)(iVar1 + 0x74) = *(float *)(iVar1 + 0x74) + fVar4;
    }
}

void mall_f_00_blood_draw(Scene *scene, void *unused2)
{
    Vector header=mall_f_00_blood_gif_tag;
    Position xyz[4];
    Quad rgba;
    Vector color,tmp;
    MatrixView camera,model,mv,projection,mvp;
    Quad uv[4];
    Vector corner[4];
    Quad **out;
    unsigned i;
    out=effect_packet_get_current(1);
    effect_get_flat_quad_corners(corner);
    mall_f_00_blood_advance((unsigned char *)scene);
    effect_get_world_screen_matrix(camera);
    effect_get_clip_matrix(projection);
    for(i=0;i<scene->count;i++){
        Particle_280b90 *p=&scene->items[i];
        float scale;
        sceVu0UnitMatrix(model);
        if(p->angle!=0.0f) sceVu0RotMatrixY(model,model,p->angle);
        scale=effect_ramp_get_value(p->size,1,p->time);
        sceVu0ScaleVector(model[0],model[0],scale);
        sceVu0ScaleVector(model[1],model[1],scale);
        sceVu0ScaleVector(model[2],model[2],scale);
        sceVu0TransMatrix(model,model,p->pos);
        sceVu0MulMatrix(mv,camera,model);
        sceVu0MulMatrix(mvp,projection,model);
        color.quad=*blood_get_color();
        if(p->time>=0) color.v[3]=effect_ramp_get_value(p->opacity,1,p->time);
        else color.v[3]=0;
        if(p->time>=p->opacity[2]) color.v[3]=p->opacity[1];
        if(color.v[3]<=0.0f) color.v[3]=0.0f;
        sceVu0FTOI0Vector(&rgba,color.v);
        effect_project_point_fixed(&xyz[0],&tmp,mv,mvp,&corner[0],0);
        xyz[0].v[2]+=800;
        effect_project_point_fixed(&xyz[1],&tmp,mv,mvp,&corner[1],0);
        xyz[1].v[2]+=800;
        effect_project_point_fixed(&xyz[2],&tmp,mv,mvp,&corner[2],0x3ffff);
        xyz[2].v[2]+=800;
        effect_project_point_fixed(&xyz[3],&tmp,mv,mvp,&corner[3],0x3ffff);
        xyz[3].v[2]+=800;
        effect_get_quad_uv_32(uv,p->u,p->v);
        (*out)[0]=header.quad;
        (*out)[1]=rgba;
        (*out)[3]=xyz[0].q;
        (*out)[5]=xyz[1].q;
        (*out)[7]=xyz[2].q;
        (*out)[9]=xyz[3].q;
        switch(p->frame){
        case 0:
            (*out)[2]=uv[0];
            (*out)[4]=uv[1];
            (*out)[6]=uv[2];
            (*out)[8]=uv[3];
            break;
        case 1:
            (*out)[2]=uv[2];
            (*out)[4]=uv[0];
            (*out)[6]=uv[3];
            (*out)[8]=uv[1];
            break;
        case 2:
            (*out)[2]=uv[3];
            (*out)[4]=uv[2];
            (*out)[6]=uv[1];
            (*out)[8]=uv[0];
            break;
        case 3:
            (*out)[2]=uv[1];
            (*out)[4]=uv[3];
            (*out)[6]=uv[0];
            (*out)[8]=uv[2];
            break;
        }
        *out+=10;
    }
}

int mall_f_00_blood_begin(void)
{
    int result;
    int channel;
    Packet **cursor;
    Packet packet;

    /* The channel requested from the packet buffer is also the result. */
    result = channel = 1;
    cursor = effect_packet_open(channel, 4, 0);
    packet = mall_f_00_blood_begin_packet;
    sh3_packet_copy3(*cursor, &packet);
    ++*cursor;
    return result;
}

int mall_f_00_blood_end(void) { return 0x1; }

int mall_f_00_blood_step(Obj *o, void *a1) {
    extern void mall_f_00_blood_draw(Obj *, void *);
    int ret;

    ret = 1;
    switch (o->f10) {
        case 0:
            mall_f_00_blood_setup((State *)o, a1);
            o->f10 = 1;
            break;
        case 1:
            if (cutscene_get_id() != 0) {
                mall_f_00_blood_draw(o, a1);
            } else {
                o->f10 = 2;
            }
            o->f14 += 1.0f / 30.0f;
            break;
        case 2:
        default:
            o->f0 = 0;
            ret = 0;
            break;
    }
    return ret;
}
