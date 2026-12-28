/* effect/room_dust_particles: 0x00300e10 to 0x00302690. The grouping is likely. */

#include "effect_request.h"
#include "vector.h"
#include "ps2-helpers/ee-fpr-v1.h"
#include "ps2-helpers/ee-packet-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "ps2-helpers/vu-offset-v1.h"
#include "ps2-helpers/vu-vector-v1.h"
#include "game/effect/room_dust_particles.h"
#include "game/cutscene/cutscene_play.h"
#include "game/effect/effect_packet_queue.h"
#include "game/effect/effect_projection.h"
#include "game/lighting/shadow_volume.h"
#include "game/main/frame_time.h"

typedef struct Scene Scene;

/* Project two corners per animated sprite. Scratch ST coordinates are
   transformed in place by 00142a00 and never consumed by this caller.
   The UV output of 0013aed0 supplies the emitted texture coordinates. */

/* Randomized effect placement. Position units and effect type inferred. */

#define RANDOM() ((float)rand() / 2147483648.0f - 0.5f)

typedef union { int word; signed char byte; } Field;
typedef struct {
    unsigned char pad0[0x10];
    __int128 f10;
    __int128 f20;
    unsigned char pad30[0x8];
    Field f38;
    signed char f3c;
} Arg;
typedef struct {
    unsigned char pad0[0x14];
    int f14;
    unsigned char pad18[0x4];
    volatile int f1c;
    __int128 f20;
    volatile signed char f30;
    signed char f31;
    signed char f32;
} Obj;
typedef struct {
    signed char insect_count;
    unsigned char pad1[0x3f];
} Table;

typedef struct {
    signed char insect_count;
    char pad1[3];
    float size, alpha;
    char padC[4];
    Quad start_position;
    float orbit_radius;
    char pad24[8];
    float orbit_height, spread, azimuth_step_degrees, elevation_step_degrees;
    char pad3C[4];
} Setup;
typedef struct {
    Quad direction;
    char pad10[0x10];
    float scale, firstAngle, secondAngle, speed, spread, azimuth, elevation;
    char pad3C[0x14];
    float lifetime, phase;
    int delay;
    char pad5C[4];
} Particle;
typedef struct {
    char pad0[0x1c];
    unsigned int count;
    char pad20[0x10];
    signed char mode;
    char pad31[0xf];
    Particle particles[10];
} Effect;
/* Preset and particle field meanings are provisional. */
typedef struct {
    signed char insect_count;
    char pad01[3];
    float size;
    float alpha;
    char pad0c[0x34];
} Preset;
typedef struct {
    char pad0[0x1C];
    unsigned int count;
    char pad20[0x10];
    signed char type;
    char pad31[0xF];
    char items[];
} Obj_301600;
typedef struct {
    Vector position, direction;
    float radius, azimuth, elevation, height;
    float reserved30, azimuth_rate, elevation_rate;
    char reserved3c[0x24];
} Particle_3017c0;
typedef struct {
    char reserved00[0x1c];
    unsigned int count;
    char reserved20[0x20];
    Particle_3017c0 particles[];
} Emitter;

typedef struct { Vector v[2]; } Pair;
typedef struct { Vector position,other[4]; float size,alpha; int frame,unused; } Sprite;
typedef struct { int data[7]; unsigned count; Vector pos; signed char misc,mode; Sprite items[]; } Effect_301a70;
typedef struct { Vector *current; } Buffer;

typedef float Matrix_301d40[4][4];

typedef struct {
    Vector position;
    Vector orientation;
    char reserved[0x30];
    float scale, alpha;
    volatile int frame;
    int state;
} Particle_301d40;
struct Scene {
    int f00;
    char pad04[12];
    unsigned char f10;
    char reserved11[0xb];
    unsigned int count;
    Vector offset;
    signed char reserved;
    signed char quality;
    signed char f32;
    Particle_301d40 items[1];
};
typedef struct {
    float pos[4], fields[8],angle,other[7],scale,alpha;
    int frame,state;
} Particle_302140;
typedef struct {
    int work[7];
    unsigned count;
    float offset[4],fields[4];
    Particle_302140 items[1];
} Scene_302140;
/* The allocator returns a packet cursor. Fields represent one 48-byte command. */
typedef struct {
    __int128 header[2];
    unsigned long long payload[2];
} Packet;
/* One GIF packet template of 2 aligned quadwords. */
typedef struct {
    __int128 rows[2];
} Packet_302620;

extern int rand(void);
extern void sceVu0MulMatrix(void *, void *, void *);
extern void sceVu0ScaleVector(void *, const void *, float);
extern void sceVu0TransMatrix(void *, void *, const void *);
extern void sceVu0FTOI0Vector(void *, void *);
extern void sceVu0UnitMatrix(Matrix_301d40);
extern void sceVu0RotMatrixY(Matrix_301d40,Matrix_301d40,float);
extern double float_to_double(float);
extern float double_to_float(double);
extern float cosf(float);
extern float sinf(float);
extern double fmod(double, double);
extern void *effect_packet_get_current(int);
extern void *effect_packet_open(int, int, int);
extern void effect_make_facing_matrix(float (*)[4], const Vector *, const Vector *, const Vector *);
extern void effect_get_sprite_uv_32(Vector *,int,int);
extern void effect_get_quad_uv_32(Quad *, int, int);
extern void effect_get_flat_quad_corners(Vector *);
extern void effect_project_point_fixed(void *, Vector *, void *, void *, const Vector *, int);
extern int effect_get_world_screen_matrix(void *);
extern void camera_get_position(Vector *);
extern int effect_create(EffectRequest *);
extern void room_insect_init(Obj *obj, Arg *arg, int a2, int a3);
extern void room_insect_init_flying(Effect *effect);
extern void room_insect_init_dead(Obj_301600 *o);
extern void room_insect_move(Emitter *emitter, int mode, int unused3);
extern int room_insect_draw_sprites(Effect_301a70 *e,void *unused2,int mode,int arg);
extern unsigned room_insect_draw_facing(Scene *scene, void *unused2, int mode, int variant);
extern unsigned room_insect_draw_flat(Scene_302140 *scene, void *unused2, int unused3, int unused4);
extern Vector room_insect_dead_group_position;
extern Vec4 room_insect_flying_group_position;
extern Vector room_insect_sprite_gif_tag;
extern Pair room_insect_sprite_corners;
extern const Vector room_insect_facing_gif_tag;
extern const Matrix room_insect_facing_quad_corners;
extern Vector room_insect_flat_gif_tag;
extern const Packet room_insect_begin_packet;
extern const Packet_302620 room_insect_end_packet;
extern Field room_insect_preset_index;
extern int room_insect_blend_is_additive;

void room_insect_request(const Vector *pos, int value)
{
    /* This request type initializes only the fields it uses. */
    EffectRequest req;
    int a, b;
    shadow_get_stage_and_room(&a, &b);
    req.effect_class = 40;
    req.object_id = 0;
    req.id_output = 0;
    req.position.quad = pos->quad;
    req.variant = value;
    effect_create(&req);
}

void room_insect_place_dead(void)
{
    int i, j;
    Vector origin = room_insect_dead_group_position;
    float p[4];
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            p[0] = origin.v[0] + 200.0f*j + 100.0f*RANDOM();
            p[1] = origin.v[1];
            p[2] = origin.v[2] + 200.0f*i + 100.0f*RANDOM();
            p[3] = origin.v[3];
            room_insect_request((const Vector *)p, 1);
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            p[0] = 900.0f + (origin.v[0] + j + 400.0f*RANDOM());
            p[1] = origin.v[1];
            p[2] = 500.0f + (origin.v[2] - 400.0f*i + 300.0f*RANDOM());
            p[3] = origin.v[3];
            room_insect_request((const Vector *)p, 1);
        }
    }
}

void room_insect_place_flying(void) {
    Vec4 base = room_insect_flying_group_position;
    Vec4 p;
    int i;
    int j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            p.x = 200.0f + base.x;
            p.y = base.y - 200.0f * (float)j;
            p.z = base.z + 250.0f * (float)i;
            p.w = base.w;
            room_insect_request((const Vector *)&p, 0);
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            p.x = 400.0f + base.x;
            p.y = base.y - 200.0f * (float)j;
            p.z = (base.z + 250.0f * (float)i) - 200.0f;
            p.w = base.w;
            room_insect_request((const Vector *)&p, 0);
        }
    }
}

void room_insect_init(Obj *obj, Arg *arg, int a2, int a3) {
    extern Table room_insect_presets[];
    obj->f14 = 0;
    obj->f31 = arg->f38.byte;
    obj->f20 = arg->f10;
    obj->f32 = 0;
    switch (a2) {
    case 0x11:
        room_insect_preset_index.word = 0;
        switch (a3) {
        case 0xf1:

            if (rand() % 0x3fffffff != 0) {
                obj->f20 = arg->f20;
                obj->f31 = arg->f3c;
            }
            break;
        }
        break;
    case 2:
        if (a3 == 0x22) {
            if (arg->f38.word == 0) {
                if (rand() % 0x3fffffff != 0) {
                    room_insect_preset_index.word = 1;
                } else {
                    room_insect_preset_index.word = 2;
                }
            } else {
                room_insect_preset_index.word = 3;
                obj->f32 = 1;
            }
        }
        break;
    }
    obj->f30 = room_insect_preset_index.byte;
    obj->f1c = room_insect_presets[obj->f30].insect_count;
    if ((unsigned int)obj->f1c > 10u) {
        obj->f1c = 10;
    }
    if (arg->f38.word == 0) {
        room_insect_init_flying((Effect *)obj);
    } else {
        room_insect_init_dead((Obj_301600 *)obj);
    }
}

static inline float randomAngle(void)
{
    extern unsigned int rand(void);
    float half, tau, fraction, centered, turn;
    double widened, wrapped;
    fraction = (float)(int)rand() / 2147483648.0f;
    half = 0.5f;
    tau = 6.2831855f;
    centered = fraction - half;
    turn = tau * centered;
    widened = float_to_double(turn);
    wrapped = fmod(widened, 3.1415927410125732421875);
    return double_to_float(wrapped);
}
void room_insect_init_flying(Effect *effect)
{
    extern Setup room_insect_presets[];
    extern unsigned int rand(void);
    unsigned int i;
    Setup *setup;
    Particle *particle;
    int sample;
    unsigned int offset;
    int stage, room;

    shadow_get_stage_and_room(&stage, &room);
    setup = &room_insect_presets[effect->mode];
    if (setup->insect_count > 10)
        setup->insect_count = 10;
    i = 0;
    offset = 0;
    goto check;
    do {
        particle = (Particle *)((char *)effect + offset + 0x40);
        particle->phase = setup->alpha;
        particle->direction = setup->start_position;
        particle->scale = setup->orbit_radius;
        particle->firstAngle = randomAngle();
        particle->secondAngle = randomAngle();
        particle->speed = setup->orbit_height;
        particle->spread = setup->spread;
        particle->azimuth = 3.1415927f * setup->azimuth_step_degrees / 180.0f;
        particle->elevation = 3.1415927f * setup->elevation_step_degrees / 180.0f;
        particle->lifetime = setup->size;
        sample = (int)rand();
        offset += sizeof(*particle);
        ++i;
        particle->delay = sample / 0x3fffffff;
check:;
    } while (i < effect->count);
}

void room_insect_init_dead(Obj_301600 *o) {
    extern Preset room_insect_presets[];
    int a;
    int b;
    int i;
    Preset *preset;
    char *p;

    shadow_get_stage_and_room(&a, &b);
    preset = &room_insect_presets[o->type];
    if (preset->insect_count > 10)
        preset->insect_count = 10;
    for (i = 0; i < o->count; i++) {
        p = o->items + i * 0x60;
        *(float *)(p + 0x54) = preset->alpha;
        *(float *)(p + 0x00) = 450.0f * (((float)rand() / 2147483648.0f) - 0.5f);
        *(float *)(p + 0x04) = 0.0f;
        *(float *)(p + 0x08) = 350.0f * (((float)rand() / 2147483648.0f) - 0.5f);
        *(float *)(p + 0x0C) = 1.0f;
        *(float *)(p + 0x30) = (3.1415927f * (float)i) / (float)(o->count >> 1);
        *(float *)(p + 0x50) = preset->size;
        *(int *)(p + 0x58) = rand() / 0x1fffffff;
    }
}

void room_insect_move(Emitter *emitter, int mode, int unused3)
{
    unsigned int i;
    Particle_3017c0 *particle;
    float strength, rate, random, delta;
    float azimuth_sample, elevation_sample;

    if (!(frame_get_seconds() <= 0.016666668f)) {

    if (mode == 0x11)
        strength = 2.0f;
    else {
        float spread = 2.0f;
        float half;
        random = (float)rand();
        random /= 2147483648.0f;
        half = sh3_fpr_bits(0x3f000000u);
        half = random - half;
        random = spread * half;
        strength = spread * (1.0f + random);
    }

    i = 0;
    goto particle_test;
update_particle:
    {
        unsigned int base = (unsigned int)emitter;
        unsigned int displacement = i * sizeof(Particle_3017c0);
        unsigned int location = base + displacement;
        particle = (Particle_3017c0 *)(location + 0x40);
    }
    rate = particle->azimuth_rate;
    azimuth_sample = (float)rand() / 2147483648.0f;
    delta = rate + strength * (rate * (azimuth_sample - 0.5f));
    particle->azimuth += delta;
    rate = particle->elevation_rate;
    elevation_sample = (float)rand() / 2147483648.0f;
    delta = rate + strength * (rate * (elevation_sample - 0.5f));
    particle->elevation += delta;

    if (!(particle->azimuth <= 6.2831855f))
        particle->azimuth -= 6.2831855f;
    else if (particle->azimuth < -6.2831855f)
        particle->azimuth += 6.2831855f;

    if (!(particle->elevation <= 6.2831855f))
        particle->elevation -= 6.2831855f;
    else if (particle->elevation < -6.2831855f)
        particle->elevation += 6.2831855f;

    particle->direction.quad = particle->position.quad;
    particle->position.v[0] = particle->radius * cosf(particle->azimuth);
    particle->position.v[1] = particle->height * cosf(particle->elevation);
    particle->position.v[2] = particle->radius * sinf(particle->azimuth);
    sh3_vec_direction(&particle->position, &particle->direction, &particle->direction);
    sh3_vu_normalize3(&particle->direction, &particle->direction);
    ++i;
particle_test:
    if (i < emitter->count) goto update_particle;
    }
}

int room_insect_draw_sprites(Effect_301a70 *e,void *unused2,int mode,int arg)
{
    extern Vector room_insect_additive_color;
    extern Vector room_insect_blended_color;
    extern void room_insect_move(Effect_301a70 *,int,int);
    Vector tag=room_insect_sprite_gif_tag;
    Vector projected[2],rgba,color,scratch;
    Matrix camera,local,screen,clip,combined;
    Vector uv[2];
    Buffer *out=effect_packet_get_current(1);
    Pair corners=room_insect_sprite_corners;
    unsigned i;
    Sprite *s;
    int state=cutscene_get_id();
    Vector *b;
    room_insect_move(e,mode,arg);
    effect_get_world_screen_matrix(&camera);
    effect_get_clip_matrix(&clip);
    for(i=0;i<e->count;i++) {
        float size;
        s=&e->items[i];
        effect_get_billboard_matrix(&local);
        size=s->size;
        if (state==1) {
            if(e->mode==1) size=30.0f;
            else if(e->mode==2) size=20.0f;
        }
        sceVu0ScaleVector(&local.row[0],&local.row[0],size);
        sceVu0ScaleVector(&local.row[1],&local.row[1],size);
        sceVu0ScaleVector(&local.row[2],&local.row[2],size);
        sceVu0TransMatrix(&local,&local,&e->pos);
        sceVu0TransMatrix(&local,&local,&s->position);
        sceVu0MulMatrix(&screen,&camera,&local);
        sceVu0MulMatrix(&combined,&clip,&local);
        if(room_insect_blend_is_additive==1) color.quad=room_insect_additive_color.quad;
        else color.quad=room_insect_blended_color.quad;
        if ((color.v[3]=s->alpha)<=0.0f) color.v[3]=0.0f;
        sceVu0FTOI0Vector(&rgba,&color);
        effect_project_point_fixed(&projected[0],&scratch,&screen,&combined,&corners.v[0],63);
        b = &projected[1];
        effect_project_point_fixed(b,&scratch,&screen,&combined,&corners.v[1],63);
        effect_get_sprite_uv_32(uv,7,1);
        s->frame++;
        if(s->frame>=2) s->frame=0;
        out->current[0].quad=tag.quad;
        out->current[1].quad=rgba.quad;
        out->current[2].quad=uv[0].quad;
        out->current[3].quad=projected[0].quad;
        out->current[4].quad=uv[1].quad;
        out->current[5].quad=b->quad;
        out->current+=6;
    }
    return 0;
}

/* Small accessor for the debug display mode. */
static inline int debugMode(void)
{
    return cutscene_get_id();
}
unsigned room_insect_draw_facing(Scene *scene, void *unused2, int mode, int variant)
{
    extern Quad room_insect_additive_color;
    extern Quad room_insect_blended_color;
    extern void room_insect_move(Scene *, int, int);
    Vector header = room_insect_facing_gif_tag;
    Quad xyz[4], rgba;
    Vector color, tmp;
    Matrix_301d40 camera, model, mv, projection, mvp;
    Quad uv[4];
    Vector eye, center;
    Matrix corners = room_insect_facing_quad_corners;
    Quad *volatile *out;
    unsigned i, space;
    Particle_301d40 *p;
    int debug;

    if (cutscene_get_id())
        return 0;
    space = effect_packet_get_free_bytes(1);
    if (space >= scene->count * 160 + 10) {
        out = effect_packet_get_current(1);
        debug = debugMode();
        room_insect_move(scene, mode, variant);
        effect_get_world_screen_matrix(camera);
        effect_get_clip_matrix(projection);
        camera_get_position(&eye);
        for (i = 0; i < scene->count; ++i) {
            float scale;

            p = &scene->items[i];
            sh3_offset4(&p->position, &scene->offset, &center);
            effect_make_facing_matrix(model, &center, &eye, &p->orientation);
            scale = p->scale;
            if (debug == 1) {
                if (scene->quality == 1)
                    scale = 30.0f;
                else if (scene->quality == 2)
                    scale = 20.0f;
            }
            sceVu0ScaleVector(model[0], model[0], scale);
            sceVu0ScaleVector(model[1], model[1], scale);
            sceVu0ScaleVector(model[2], model[2], scale);
            sceVu0TransMatrix(model, model, &scene->offset);
            sceVu0TransMatrix(model, model, &p->position);
            sceVu0MulMatrix(mv, camera, model);
            sceVu0MulMatrix(mvp, projection, model);
            if (room_insect_blend_is_additive == 1)
                color.quad = room_insect_additive_color;
            else
                color.quad = room_insect_blended_color;
            color.v[3] = p->alpha;
            if (color.v[3] <= 0.0f)
                color.v[3] = 0.0f;
            sceVu0FTOI0Vector(&rgba, color.v);
            effect_project_point_fixed(&xyz[0], &tmp, mv, mvp, &corners.row[0], 63);
            effect_project_point_fixed(&xyz[1], &tmp, mv, mvp, &corners.row[1], 63);
            effect_project_point_fixed(&xyz[2], &tmp, mv, mvp, &corners.row[2], 63);
            effect_project_point_fixed(&xyz[3], &tmp, mv, mvp, &corners.row[3], 63);
            switch (p->frame) {
            case 0: effect_get_quad_uv_32(uv, 14, 1); break;
            case 1: effect_get_quad_uv_32(uv, 15, 1); break;
            }
            ++p->frame;
            if (p->frame >= 2)
                p->frame = 0;

            (*out)[0] = header.quad;
            (*out)[1] = rgba;
            (*out)[2] = uv[0];
            (*out)[3] = xyz[0];
            (*out)[4] = uv[1];
            (*out)[5] = xyz[1];
            (*out)[6] = uv[2];
            (*out)[7] = xyz[2];
            (*out)[8] = uv[3];
            (*out)[9] = xyz[3];
            *out += 10;
        }
        space = 0;
    }
    return space;
}

unsigned room_insect_draw_flat(Scene_302140 *scene, void *unused2, int unused3, int unused4)
{
    extern Quad room_insect_additive_color;
    extern Quad room_insect_blended_color;
    Vector header=room_insect_flat_gif_tag;
    Quad xyz[4],rgba;
    Vector color,tmp;
    Matrix_301d40 camera,model,mv,projection,mvp;
    Quad uv[4];
    Vector eye,corner[4];
    Quad **out;
    unsigned i,space;
    if(cutscene_get_id()) return 0;
    space=effect_packet_get_free_bytes(1);
    if(space>=scene->count*160+10){
    out=effect_packet_get_current(1);
    cutscene_get_id();
    effect_get_flat_quad_corners(corner);
    effect_get_world_screen_matrix(camera);
    effect_get_clip_matrix(projection);
    camera_get_position(&eye);
    for(i=0;i<scene->count;i++){
        Particle_302140 *p=&scene->items[i];
        float scale=p->scale;
        sceVu0UnitMatrix(model);
        sceVu0RotMatrixY(model,model,p->angle);
        sceVu0ScaleVector(model[0],model[0],scale);
        sceVu0ScaleVector(model[1],model[1],scale);
        sceVu0ScaleVector(model[2],model[2],scale);
        sceVu0TransMatrix(model,model,scene->offset);
        sceVu0TransMatrix(model,model,p->pos);
        sceVu0MulMatrix(mv,camera,model);
        sceVu0MulMatrix(mvp,projection,model);
        if(room_insect_blend_is_additive==1) color.quad=room_insect_additive_color;
        else color.quad=room_insect_blended_color;
        color.v[3]=p->alpha;
        if(color.v[3]<=0.0f) color.v[3]=0.0f;
        sceVu0FTOI0Vector(&rgba,color.v);
        effect_project_point_fixed(&xyz[0],&tmp,mv,mvp,&corner[0],63);
        effect_project_point_fixed(&xyz[1],&tmp,mv,mvp,&corner[1],63);
        effect_project_point_fixed(&xyz[2],&tmp,mv,mvp,&corner[2],63);
        effect_project_point_fixed(&xyz[3],&tmp,mv,mvp,&corner[3],63);
        switch(p->frame){
        case 0: effect_get_quad_uv_32(uv,14,1); break;
        case 1: effect_get_quad_uv_32(uv,15,1); break;
        case 2: effect_get_quad_uv_32(uv,14,2); break;
        case 3: effect_get_quad_uv_32(uv,15,2); break;
        }
        (*out)[0]=header.quad;
        (*out)[1]=rgba;
        (*out)[2]=uv[0];
        (*out)[3]=xyz[0];
        (*out)[4]=uv[1];
        (*out)[5]=xyz[1];
        (*out)[6]=uv[2];
        (*out)[7]=xyz[2];
        (*out)[8]=uv[3];
        (*out)[9]=xyz[3];
        *out+=10;
    }
    space=0;
    }
    return space;
}

int room_insect_begin(void)
{
    int success, state;
    Packet **cursor;
    Packet packet;
    int type, code;

    success = state = 1;
    cursor = effect_packet_open(state, 4, 0);
    packet = room_insect_begin_packet;
    shadow_get_stage_and_room(&type, &code);
    switch (type) {
    case 0x11:
        if (code == 0xf1)
            room_insect_blend_is_additive = 1;
        break;
    case 2:
        if (code == 0x22)
            room_insect_blend_is_additive = 0;
        break;
    }
    state = room_insect_blend_is_additive;
    if (state == 1) {
        packet.payload[0] = 0x8000000048ULL;
        packet.payload[1] = 0x42;
    } else {
        packet.payload[0] = 0x8000000042ULL;
        packet.payload[1] = 0x42;
    }
    sh3_packet_copy3(*cursor, &packet);
    ++*cursor;
    return success;
}

int room_insect_end(void)
{
    int result;
    int channel;
    Packet_302620 **cursor;
    Packet_302620 packet;

    /* The channel requested from the packet buffer is also the result. */
    result = channel = 1;
    cursor = effect_packet_open(channel, 4, 0);
    packet = room_insect_end_packet;
    sh3_packet_copy2(*cursor, &packet);
    ++*cursor;
    return result;
}

int room_insect_step(unsigned int obj, unsigned int context) {
    int ret = 1;
    Scene *a0 = (Scene *)obj;
    int s2;
    void *a1 = (void *)context;
    int v1;
    int v2;
    shadow_get_stage_and_room(&v1, &v2);
    switch (v1) {
    case 0x11:
        if (v2 == 0xf1) {
            s2 = 0;
        }
        break;
    case 0x2:
        if (v2 == 0x22) {
            s2 = 1;
        }
        break;
    }
    switch (a0->f10) {
    case 0:
        room_insect_init((Obj *)a0, (Arg *)a1, v1, v2);
        a0->f10 = 1;
        break;
    case 1:
        if (s2 != 0) {
            if (a0->f32 == 0) {
                room_insect_draw_facing(a0, a1, v1, v2);
                break;
            }
            room_insect_draw_flat((Scene_302140 *)a0, a1, v1, v2);
        } else {
            room_insect_draw_sprites((Effect_301a70 *)a0, a1, v1, v2);
        }
        break;
    case 2:
    default:
        a0->f00 = 0;
        ret = 0;
        break;
    }
    return ret;
}
