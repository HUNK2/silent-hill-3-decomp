/* effect/blood_pool_effect: 0x002f2af0 to 0x002f3840. The grouping is likely. */

#include "effect_request.h"
#include "vector.h"
#include "ps2-helpers/ee-fpu-v1.h"
#include "ps2-helpers/ee-length-v1.h"
#include "ps2-helpers/ee-packet-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-offset-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/effect/blood_pool_effect.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/effect_objects.h"
#include "game/effect/effect_packet_queue.h"
#include "game/effect/effect_projection.h"
#include "game/effect/effect_system.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"
#include "game/map/room_lookup.h"
#include "game/save/game_data.h"
#include "game/stage/scene_environment.h"

typedef struct Active Active;


typedef struct {
    char pad00[0xc];
    unsigned short kind, id;
} Key;
/* The manager registers variable-length lists by request type. */
struct Active {
    int active;
    char reserved[76];
    signed char kind;
    char reserved51[0x23];
    unsigned short first;
    unsigned short second;
};

/* Inferred textured particle, with two animation curves and four UV orientations. */

typedef float MatrixView[4][4];
typedef union { Quad q; int v[4]; } Position;
typedef struct {
    float time, work;
    unsigned char u,v;
    signed char frame;
    char flags;
    float angle,pos[4],size[4],opacity[4];
} Particle;
typedef struct {
    int work[7];
    unsigned count;
    float fields[24];
    Particle items[1];
} Scene;
/* One prepared packet of three aligned quadwords. */
typedef struct {
    __int128 rows[3];
} Packet;
typedef struct Obj {
    int f00;
    char pad0[0xc];
    unsigned char f10;
} Obj;
typedef struct {
    char prefix[0x60];
    Vector position;
    float radius;
} Region;
typedef struct Manager Manager;

extern void sceVu0MulMatrix(MatrixView,MatrixView,MatrixView);
extern void sceVu0ScaleVector(float *,float *,float);
extern void sceVu0TransMatrix(MatrixView,MatrixView,float *);
extern void sceVu0FTOI0Vector(Quad *,float *);
extern void sceVu0UnitMatrix(MatrixView);
extern void sceVu0RotMatrixY(MatrixView,MatrixView,float);
extern Quad *volatile *effect_packet_get_current(int);
extern Packet **effect_packet_open(int, int, int);
extern float effect_ramp_get_value(float *,int,float);
extern void effect_get_quad_uv_32(Quad *,int,int);
extern void effect_get_flat_quad_corners(Vector *);
extern Active *effect_objects_get_state(void *, int);
extern void effect_project_point_fixed(Position *,Vector *,MatrixView,MatrixView,Vector *,int);
extern int effect_get_world_screen_matrix(void *);
extern int effect_create(void *);
extern void blood_puddle_draw(Scene *scene);
extern Quad *blood_get_color(void);
extern Quad blood_puddle_override_color;
extern const Vector blood_puddle_church_02_position;
extern char blood_puddle_fixed_pair_first_position[];
extern char blood_puddle_fixed_pair_second_position[];
extern const Vector blood_puddle_draw_gif_tag;
extern const Packet blood_puddle_register_packet;
extern float blood_puddle_contact_margin;

static inline int getHandle(int manager, int kind, unsigned int index)
{
    return effect_objects_get_class_object_id((void *)manager, kind, index);
}
void effect_request_blood_pool(const Vector *position, Key *key, int token)
{
    extern int D_01f69fc0;
    int i;
    int manager = (int)effect_system_get();
    unsigned int count = effect_objects_count_class((void *)manager, 0x25);
    EffectRequest request;
    FloatBits mode;
    float tag;

    i = 0;
    goto check;
next: {
        int handle = getHandle(manager, 0x25, i);
        const Active *active = effect_objects_get_state((void *)manager, handle);
        if (active->first == key->kind && active->second == key->id)
            return;
        ++i;
    }
check:
    if (count > i)
        goto next;

    request.effect_class = 0x25;
    request.object_id = 0;
    mode.bits = 0;
    tag = mode.f;
    request.id_output = 0;
    D_01f69fc0 = 0;
    request.position.quad = position->quad;
    request.intensity = tag;
    (*(Key **)&request.variant) = key;
    request.index = token;
    effect_create(&request);
}

void blood_puddle_add_church_02(void)
{
    extern int D_01f69fc0;
    EffectRequest request;
    volatile FloatBits mode;

    request.effect_class = 0x25;
    request.object_id = 0;
    mode.bits = 3;
    request.id_output = 0;
    D_01f69fc0 = 0;
    request.position.quad = blood_puddle_church_02_position.quad;
    request.variant = 0;
    if (cutscene_get_id())
        request.index = 0;
    else
        request.index = 1;
    request.intensity = mode.f;
    effect_create(&request);
}

void blood_puddle_add_fixed_pair(void)
{
    extern int D_01f69fc0;
    EffectRequest request;
    Vector first, second;
    volatile FloatBits mode;
    Vector *position;
    int *extra;
    float *modeField;

    first = *(const Vector *)blood_puddle_fixed_pair_first_position;
    second = *(const Vector *)blood_puddle_fixed_pair_second_position;
    request.effect_class = 0x25;
    mode.bits = 4;
    request.object_id = 0;
    request.id_output = 0;
    D_01f69fc0 = 0;

    position = &request.position;
    extra = &request.variant;
    position->quad = first.quad;
    *extra = 0;
    if (cutscene_get_id())
        request.index = 0;
    else
        request.index = 1;
    modeField = &request.intensity;
    *modeField = mode.f;
    effect_create(&request);

    position->quad = second.quad;
    *extra = 0;
    if (cutscene_get_id())
        request.index = 0;
    else
        request.index = 1;
    *modeField = mode.f;
    effect_create(&request);
}

void blood_puddle_add_at(const Vector *position, int token)
{
    extern int D_01f69fc0;
    EffectRequest request;
    volatile FloatBits mode;
    float tag;
    request.effect_class = 0x25;
    request.object_id = 0;
    mode.bits = 5;
    request.id_output = 0;
    tag = mode.f;
    D_01f69fc0 = 0;
    request.position.quad = position->quad;
    request.index = token;
    request.intensity = tag;
    request.variant = 0;
    effect_create(&request);
}

#pragma divbyzerocheck on
/* SH3_TAIL_ENTRY 0x002f2e30 */

typedef union {
    float packed;
    signed char bytes[4];
} Options_2f2db0;

typedef struct {
    char beforeKind[0xc];
    unsigned short kind,variant;
} Key_2f2db0;

typedef struct {
    char beforePosition[0x10];
    Vector position;
    char beforeOptions[0x10];
    Options_2f2db0 options;
    char beforeKey[4];
    const Key_2f2db0 *key;
    signed char textured;
} Request_2f2db0;

typedef struct {
    signed char part_count;
    char beforeSize[3];
    float size_ramp[3];
    float opacity_ramp[3];
    char tail[4];
} Preset_2f2db0;

typedef struct {
    float delay;
    char beforeUv[4];
    unsigned char u,v;
    signed char frame;
    char beforeFlags;
    int flags;
    Vector position,size,color;
} Particle_2f2db0;

typedef struct {
    char beforeTime[0x14];
    int time;
    char beforeCount[4];
    volatile unsigned count;
    signed char bank;
    char beforeOrigin[0xf];
    Vector origin,center;
    Options_2f2db0 options;
    char beforeFirst[0xc];
    Vector first;
    float radius;
    unsigned short kind,variant;
    unsigned char state;
    char beforeParticles[7];
    Particle_2f2db0 particles[1];
} Scene_2f2db0;

extern Preset_2f2db0 blood_puddle_type_table[];
extern void effect_ramp_init(Vector *,float,float,float);
extern int rand(void);

void blood_puddle_init(Scene_2f2db0 *scene,const Request_2f2db0 *request)
{
    extern signed char D_01f69fc0;
    extern void FUN_002f2e30(Scene_2f2db0 *);
    const Key_2f2db0 *key=request->key;
    __int128 position;

    if (key) {
        scene->kind=key->kind;
        scene->variant=key->variant;
        scene->state=0;
    }
    scene->options.packed=request->options.packed;
    scene->bank=D_01f69fc0;
    scene->options.bytes[1]=request->textured;
    scene->time=0;
    scene->count=blood_puddle_type_table[scene->options.bytes[0]].part_count;
    if (3<scene->count)
        scene->count=3;
    position=request->position.quad;
    scene->origin.quad=position;
    scene->center.quad=position;
    FUN_002f2e30(scene);
}

void FUN_002f2e30(Scene_2f2db0 *scene)
{
    int room,area;
    Vector displacement;
    unsigned i;
    Preset_2f2db0 *preset;
    Particle_2f2db0 *particle;
    unsigned offset;
    float delay,step;

    shadow_get_stage_and_room(&room,&area);
    preset=&blood_puddle_type_table[scene->options.bytes[0]];
    i=0;
    if (3<preset->part_count)
        preset->part_count=3;

    for (offset=0; i<scene->count; offset+=sizeof(Particle_2f2db0),++i) {
        particle=(Particle_2f2db0 *)((char *)scene+offset+0x80);
        particle->flags=0;
        effect_ramp_init(&particle->color,preset->opacity_ramp[0],preset->opacity_ramp[1],preset->opacity_ramp[2]);
        delay=(float)(int)i;
        particle->delay=(step=-0.033333335f)*delay;
        if (!scene->options.bytes[1])
            effect_ramp_init(&particle->size,preset->size_ramp[0],preset->size_ramp[1],preset->size_ramp[2]);
        else
            effect_ramp_init(&particle->size,preset->size_ramp[0],preset->size_ramp[1],-1.0f);

        switch (rand()/0x1fffffff) {
        case 0:
            particle->u=13;
            particle->v=12;
            break;
        case 1:
            particle->u=13;
            particle->v=13;
            break;
        case 2:
            particle->u=13;
            particle->v=14;
            break;
        case 3:
            particle->u=13;
            particle->v=15;
            break;
        }

        /* The original reads the stack vector below the room and area outputs.
           Its contents have no visible initialization in this entry. */
        sh3_offset4(&scene->center,&displacement,&particle->position);
        if (i==0) {
            scene->first.quad=particle->position.quad;
            scene->radius=preset->size_ramp[1];
        }
        particle->frame=rand()/0x1fffffff;
    }
}
#pragma divbyzerocheck reset

void blood_puddle_advance_time(int arg0)
{
    int iVar1;
    unsigned uVar2;
    int iVar3;
    float fVar4;

    iVar3 = 0;
    for (uVar2 = 0; uVar2 < *(unsigned *)(arg0 + 0x1c); uVar2 = uVar2 + 1) {
        fVar4 = (float)frame_get_seconds();
        iVar1 = arg0 + iVar3;
        iVar3 = iVar3 + 0x40;
        *(float *)(iVar1 + 0x80) = *(float *)(iVar1 + 0x80) + fVar4;
    }
}

void blood_puddle_draw(Scene *scene)
{
    Vector header=blood_puddle_draw_gif_tag;
    Position xyz[4];
    Quad rgba;
    Vector color,tmp;
    MatrixView camera,model,mv,projection,mvp;
    Quad uv[4];
    Vector corner[4];
    Quad *volatile *out;
    unsigned i;
    Particle *p;
    unsigned offset;
    int room, area;
    if (map_get_area() == 12) {
        if (effect_packet_get_free_bytes(2) < scene->count * 160 + 10)
            return;
        out = effect_packet_get_current(2);
    } else {
        if (effect_packet_get_free_bytes(1) < scene->count * 160 + 10)
            return;
        out = effect_packet_get_current(1);
    }
    effect_get_flat_quad_corners(corner);
    shadow_get_stage_and_room(&room, &area);
    blood_puddle_advance_time((int)scene);
    effect_get_world_screen_matrix(camera);
    effect_get_clip_matrix(projection);
    for (i = 0, offset = 0; i < scene->count; offset += sizeof(Particle), ++i) {
        float scale, brightness, modulation;
        float zero;
        float *alpha;
        Position *second, *third, *fourth;
        p = (Particle *)((char *)scene + offset + 0x80);
        sceVu0UnitMatrix(model);
        zero = 0.0f;
        if(zero != p->angle) sceVu0RotMatrixY(model,model,p->angle);
        scale=effect_ramp_get_value(p->size,1,p->time);
        switch (option_get_blood_volume()) {
        case 0: scale *= 0.5f; break;
        case 1: scale *= 0.8f; break;
        }
        sceVu0ScaleVector(model[0],model[0],scale);
        sceVu0ScaleVector(model[1],model[1],scale);
        sceVu0ScaleVector(model[2],model[2],scale);
        sceVu0TransMatrix(model,model,p->pos);
        sceVu0MulMatrix(mv,camera,model);
        sceVu0MulMatrix(mvp,projection,model);
        if ((room == 19 && area == 31) || cutscene_get_id() == 74)
            color.quad = blood_puddle_override_color;
        else
            color.quad = *blood_get_color();
        if (!(p->time < 0.0f))
            color.v[3] = effect_ramp_get_value(p->opacity, 1, p->time);
        else
            color.v[3] = 0.0f;
        if (!(p->time < p->opacity[2]))
            color.v[3] = p->opacity[1];
        if (*(alpha = &color.v[3]) <= 0.0f)
            *alpha = 0.0f;

        effect_project_point_fixed(&xyz[0], &tmp, mv, mvp, &corner[0], 0);
        xyz[0].v[2] += 800;
        effect_project_point_fixed(second = &xyz[1], &tmp, mv, mvp, &corner[1], 0);
        xyz[1].v[2] += 800;
        effect_project_point_fixed(third = &xyz[2], &tmp, mv, mvp, &corner[2], 0x3ffff);
        xyz[2].v[2] += 800;
        effect_project_point_fixed(fourth = &xyz[3], &tmp, mv, mvp, &corner[3], 0x3ffff);
        xyz[3].v[2] += 800;

        brightness = scene_get_fog_offset();
        modulation = scene_get_fog_scale();
        brightness += tmp.v[2] * modulation;
        brightness = sh3_fpu_clamp(brightness, zero, 255.0f);
        brightness /= 255.0f;
        if (map_get_area() == 12)
            brightness *= 0.3f;
        sh3_vu_scale4(&color, &color, brightness);
        sceVu0FTOI0Vector(&rgba, color.v);
        effect_get_quad_uv_32(uv, p->u, p->v);
        (*out)[0]=header.quad;
        (*out)[1]=rgba;
        (*out)[3]=xyz[0].q;
        (*out)[5]=second->q;
        (*out)[7]=third->q;
        (*out)[9]=fourth->q;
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

int blood_puddle_begin(void)
{
    int result;
    int channel;
    Packet **write;
    Packet packet = blood_puddle_register_packet;

    result = channel = 1;
    if (map_get_area() == 12)
        write = effect_packet_open(2, 4, 0);
    else
        write = effect_packet_open(channel, 4, 0);
    sh3_packet_copy3(*write, &packet);
    ++*write;
    return result;
}

int blood_puddle_end(void) { return 0x1; }

int blood_puddle_step(Obj *a0, const Request_2f2db0 *request) {
    int ret = 1;
    switch (a0->f10) {
    case 0:
        blood_puddle_init((Scene_2f2db0 *)a0, request);
        a0->f10 = 1;
        break;
    case 1:
        blood_puddle_draw((Scene *)a0);
        return 1;
    case 2:
    default:
        a0->f00 = 0;
        ret = 0;
        break;
    }
    return ret;
}

int blood_puddle_contains_point(const Region *region, char *unused, const Vector *point)
{
    Vector center, delta;
    center.quad = region->position.quad;
    sh3_vec_direction(&center, point, &delta);
    return sh3_length_xyz(delta.v) < (region->radius + blood_puddle_contact_margin);
}

static inline int getHandle_2f3840(Manager *manager, int kind, unsigned int index)
{
    return effect_objects_get_class_object_id((void *)manager, kind, index);
}
void blood_puddle_remove_fixed_pair(void)
{
    extern Active *effect_objects_get_state(void *, int);
    int i;
    Manager *manager = effect_system_get();
    unsigned int count = effect_objects_count_class((void *)manager, 0x25);
    for (i = 0; i < count; i++) {
        int handle = getHandle_2f3840(manager, 0x25, i);
        Active *entry = effect_objects_get_state((void *)manager, handle);
        if (entry->kind == 4)
            entry->active = 0;
    }
}
