/* effect/water_surface: 0x001e5f00 to 0x001e6770. The grouping is well supported. */

#include "effect_request.h"
#include "vector.h"
#include "ps2-helpers/ee-packet-v1.h"
#include "ps2-helpers/vu-components-v1.h"
#include "game/effect/water_surface.h"
#include "game/effect/effect_draw_helpers.h"
#include "game/effect/effect_packet_queue.h"
#include "game/effect/effect_projection.h"
#include "game/main/frame_time.h"

typedef struct Scene Scene;

/* Request fields inferred from the 64-byte layout passed to 001c20c0. */

typedef struct {
    int phase;
    float factor;
    unsigned char kind, variant, seed;
    char reserved[5];
    Vector position, velocity;
    float unknown, distance;
    char tail[8];
} Entry;
typedef struct {
    char before_count[0x1c];
    unsigned int count;
    char before_origin[0x10];
    Vector origin;
    char gap[0x40];
    Entry entries[1];
} State;
typedef struct {
    float phase;
    char gap[12];
    Vector position, velocity, unknown;
} Entry_1e6280;
typedef struct {
    char header[0x1c];
    unsigned count;
    char reserved[0x60];
    Entry_1e6280 entries[1];
} State_1e6280;
/* Inferred two-corner renderer. The UV writes explicitly index the next packet
   after advancing the cursor, as in the original. */

typedef float MatrixView[4][4];
typedef union { Quad q; int v[4]; } Position;
typedef struct {
    float time,delay;
    unsigned char u,v;
    signed char frame;
    char flags[5];
    float pos[4],velocity[4],size,data[3];
} Particle;
struct Scene {
    int f0;
    char pad4[12];
    unsigned char f10;
    char pad11[3];
    float f14;
    float f18;
    unsigned int count;
    float fields[16];
    float initial;
    float final;
    float limit;
    float rate;
    float alpha;
    float unused[2];
    float fade;
    Particle items[1];
};

/* One GIF packet template of 3 aligned quadwords. */
typedef struct {
    __int128 rows[3];
} Packet;

extern int rand(void);
extern void sceVu0MulMatrix(MatrixView,MatrixView,MatrixView);
extern void sceVu0SubVector(Vector *, const Vector *, const Vector *);
extern void sceVu0ScaleVector(float *,float *,float);
extern void sceVu0TransMatrix(MatrixView,MatrixView,float *);
extern void sceVu0FTOI0Vector(Quad *,float *);
extern double float_to_double(float);
extern double softfloat_subtract_double(double, double);
extern double softfloat_multiply_double(double, double);
extern float double_to_float(double);
extern double fabs(double);
extern Quad **effect_packet_get_current(int);
extern Packet **effect_packet_open(int, int, int);
extern void effect_get_quad_uv_64(Quad *,int,int);
extern void effect_get_upright_quad_corners(Vector *);
extern void effect_project_point_fixed(Position *,Vector *,MatrixView,MatrixView,Vector *,int);
extern int effect_get_world_screen_matrix(void *);
extern void camera_get_position(void *);
extern int effect_create(EffectRequest *);
extern void water_mist_init_particles(State *state);
extern void water_mist_move(State_1e6280 *state);
extern unsigned water_mist_draw(Scene *scene);
extern float water_mist_start_size;
extern float water_mist_end_size;
extern float water_mist_growth_seconds;
extern float water_mist_start_alpha;
extern float water_mist_end_alpha;
extern float water_mist_fade_seconds;
extern Vector water_mist_draw_gif_tag;
extern Vector water_mist_color;
extern const Packet water_mist_begin_packet;
extern float sqrtf(float);

void water_mist_init(unsigned char *arg0, unsigned char *arg1) {
    Vec4 *src = (Vec4 *)(arg1 + 0x10);
    Vec4 *dst40 = (Vec4 *)(arg0 + 0x40);
    Vec4 *dst50 = (Vec4 *)(arg0 + 0x50);
    *(int *)(arg0 + 0x14) = 0;
    *(float *)(arg0 + 0x18) = 0.33333334f + water_mist_fade_seconds;
    *(__int128 *)(arg0 + 0x30) = *(__int128 *)(arg1 + 0x10);
    dst40->x = src->x + 2400.0f;
    dst40->y = src->y;
    dst40->z = src->z + 2400.0f;
    dst50->x = src->x - 2400.0f;
    dst50->y = src->y;
    dst50->z = src->z - 2400.0f;
    *(int *)(arg0 + 0x1C) = 0x190;
    effect_ramp_init(arg0 + 0x70, water_mist_start_alpha, water_mist_end_alpha, water_mist_fade_seconds);
    effect_ramp_init(arg0 + 0x60, water_mist_start_size, water_mist_end_size, water_mist_growth_seconds);
    water_mist_init_particles((State *)arg0);
}

static inline float random_centered(void)
{
    return (float)rand() / 2147483648.0f - 0.5f;
}
void water_mist_init_particles(State *state)
{
    extern const Vector water_mist_camera_position;
    Vector relative;
    unsigned int i = 0;
    Entry *entry;
    unsigned int offset = 0;
    goto check;
body:
    {
        float z, angle, vertical, centered;
        int parity;
        double wave;
        entry = (Entry *)((char *)state + offset + 0x80);
        entry->phase = 0;
        entry->factor = random_centered();
        z = 6000.0f * (centered = random_centered());
        entry->position.v[0] = 4000.0f * random_centered();
        entry->position.v[1] = 0.0f;
        entry->position.v[2] = z;
        entry->position.v[3] = 0.0f;
        sh3_vec_add(&entry->position, &state->origin, &entry->position);
        entry->position.v[1] = -100.0f;
        angle = 3.0f * random_centered();
        wave = fabs(float_to_double(angle));
        wave = softfloat_subtract_double(-1.0, wave);
        wave = softfloat_multiply_double(30.0, wave);
        wave = softfloat_multiply_double(0.03333333507180214, wave);
        vertical = double_to_float(wave);
        entry->velocity.v[0] = 0.0f;
        parity = (int)i % 2;
        entry->velocity.v[1] = vertical;
        entry->velocity.v[2] = 0.0f;
        entry->velocity.v[3] = 0.0f;
        if (parity) {
            entry->kind = 3;
            entry->variant = 6;
        } else {
            entry->kind = 3;
            entry->variant = 7;
        }
        entry->seed = rand() / 0x1fffffff;
        sceVu0SubVector(&relative, &entry->position, &water_mist_camera_position);
        entry->distance = sqrtf(relative.v[0] * relative.v[0] +
                                relative.v[1] * relative.v[1] +
                                relative.v[2] * relative.v[2]) / 3000.0f;
        offset += sizeof(Entry);
        ++i;
    }
check:
    if (i < state->count)
        goto body;
}

void water_mist_move(State_1e6280 *state)
{
    unsigned i;
    for (i = 0; i < state->count; ++i) {
        Entry_1e6280 *entry = &state->entries[i];
        sh3_vec_add(&entry->position, &entry->velocity, &entry->position);
        entry->position.v[0] += 5.0f;
        entry->position.v[1] -= 2.0f;
        entry->position.v[2] -= 5.0f;
        entry->phase += frame_get_seconds();
    }
}

unsigned water_mist_draw(Scene *scene)
{
    Vector header=water_mist_draw_gif_tag;
    Position first,last;
    Quad rgba;
    Vector tmp;
    MatrixView camera,model,mv,projection,mvp;
    Vector corner[4];
    Quad uv[4];
    Vector color=water_mist_color;
    Quad **out;
    unsigned i,space=effect_packet_get_free_bytes(1);
    if(space>=scene->count*96+10){
        out=effect_packet_get_current(1);
        effect_get_upright_quad_corners(corner);
        water_mist_move((State_1e6280 *)scene);
        effect_get_world_screen_matrix(camera);
        effect_get_clip_matrix(projection);
        for(i=0;i<scene->count;i++){
            Particle *p=&scene->items[i];
            effect_get_billboard_matrix(model);
            p->size=scene->initial+scene->rate*p->time;
            if(p->time>scene->limit) p->size=scene->final;
            sceVu0ScaleVector(model[0],model[0],p->size);
            sceVu0ScaleVector(model[1],model[1],p->size);
            sceVu0ScaleVector(model[2],model[2],p->size);
            sceVu0TransMatrix(model,model,p->pos);
            sceVu0MulMatrix(mv,camera,model);
            sceVu0MulMatrix(mvp,projection,model);
            color.v[3]=scene->alpha+scene->fade*(p->time+p->delay);
            if(color.v[3]<=0.0f) color.v[3]=0.0f;
            sceVu0FTOI0Vector(&rgba,color.v);
            effect_project_point_fixed(&first,&tmp,mv,mvp,&corner[0],63);
            first.v[2]+=800;
            effect_project_point_fixed(&last,&tmp,mv,mvp,&corner[3],63);
            last.v[2]+=800;
            effect_get_quad_uv_64(uv,p->u,p->v);
            (*out)[0]=header.quad;
            (*out)[1]=rgba;
            (*out)[3]=first.q;
            (*out)[5]=last.q;
            *out+=6;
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
        }
        space=0;
    }
    return space;
}

void water_mist_create(void)
{
    extern char water_mist_camera_position[];
    /* This request type initializes only the fields it uses. */
    EffectRequest req;
    Vector pos;
    req.effect_class = 22;
    req.object_id = 0;
    req.id_output = 0;
    pos.v[0] = 97800.0f;
    pos.v[1] = -10.0f;
    pos.v[2] = -20000.0f;
    pos.v[3] = 1.0f;
    camera_get_position(water_mist_camera_position);
    req.position.quad = pos.quad;
    effect_create(&req);
}

int water_mist_begin(void)
{
    int result;
    int channel;
    Packet **cursor;
    Packet packet;

    /* The channel requested from the packet buffer is also the result. */
    result = channel = 1;
    cursor = effect_packet_open(channel, 4, 0);
    packet = water_mist_begin_packet;
    sh3_packet_copy3(*cursor, &packet);
    ++*cursor;
    return result;
}

int water_mist_end(void) { return 0x1; }

int water_mist_step(Scene *o, EffectRequest *request) {
    int ret;

    ret = 1;
    switch (o->f10) {
        case 0:
            water_mist_init((unsigned char *)o, (unsigned char *)request);
            o->f10 = 1;
            break;
        case 1:
            if (o->f14 > o->f18) {
                o->f10 = 2;
            }
            water_mist_draw(o);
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
