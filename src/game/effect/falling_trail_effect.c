/* effect/falling_trail_effect: 0x00328510 to 0x00328c60. The grouping is likely. */

#include "effect_request.h"
#include "game/effect/falling_trail_effect.h"
#include "game/stage/scene_environment.h"

/* Effect command payload and header names are provisional. */
typedef struct { float pos[4], spare[4], a, b; unsigned char alpha; } Payload;

/* Secondary samples begin at the same coordinates as their trail point. */
typedef float VectorView[4];
typedef struct { VectorView position, history[2]; } Point;
typedef struct { VectorView anchors[2]; Point points[6]; } Trail;
typedef struct { VectorView origin, spare; float length; } Params;
/* --O0 from argument and float spills. GS packet field roles provisional. */
typedef union { unsigned long long halves[2]; unsigned int words[4]; } QuadView;
typedef struct { QuadView *head; } Packet;
typedef struct { float params[10]; unsigned char alpha; } Effect;
typedef struct { VectorView first, second, position; } Point_328c60;
typedef struct { VectorView uv; int xyzw[4]; } Vertex;

extern void sceVu0ApplyMatrix(float *, VectorView *, float *);
extern void sceVu0CopyVector(void *, const void *);
extern void sceVu0FTOI4Vector(int *, float *);
extern void sceVu0ScaleVectorXYZ(float *, float *, float);
extern Packet *effect_packet_open(int, int, int);
extern int effect_create(EffectRequest *);
extern void falling_trail_init(Trail *trail, const Params *params);
extern void falling_trail_move(Trail *trail, Params *params);
extern void falling_trail_draw(void *points, Effect *effect);
extern Vertex *falling_trail_add_vertices(Point_328c60 *points, Point_328c60 *params, Vertex *out);

#pragma optimization_level 0
void falling_trail_start(void **owner, const __int128 *position, float a, float b, unsigned char alpha)
{
    EffectRequest request;
    Payload *payload = &(*(Payload *)&request.position);
    (*(void **)&request.object_id) = *owner;
    (*(void **)&request.id_output) = owner;
    request.effect_class = 49;
    sceVu0CopyVector((__int128 *)payload->pos, position);
    payload->a = a;
    payload->b = b;
    payload->alpha = alpha;
    effect_create(&request);
}
#pragma optimization_level reset

#pragma optimization_level 0
int falling_trail_step(unsigned char *ptr,char *base)
{
    unsigned char *p=ptr;
    char *info=base+16;
    switch(p[16]) {
    case 0:
        falling_trail_init((Trail *)p,(const Params *)info);
        ++p[16];
        break;
    default:
        falling_trail_move((Trail *)p,(Params *)info);
        break;
    }
    falling_trail_draw(p,(Effect *)info);
    return 1;
}
#pragma optimization_level reset

#pragma optimization_level 0
void falling_trail_init(Trail *trail, const Params *params)
{
    int j;
    Point *p;
    int i;
    float step = 0.2f * -params->length;
    for (i = 0; i < 6; ++i) {
        p = &trail->points[i];
        p->position[0] = params->origin[0];
        p->position[1] = 0.15f * params->length + (params->origin[1] + step * i);
        p->position[2] = params->origin[2];
        for (j = 0; j < 2; ++j) sceVu0CopyVector((__int128 *)p->history[j], (const __int128 *)p->position);
    }
}
#pragma optimization_level reset

#pragma optimization_level 0
void falling_trail_move(Trail *trail, Params *params)
{
    int i;
    float *source;
    Point *p;
    int j;
    float step, blend;
    step = 0.2f * -params->length;
    for (i = 5; i >= 0; --i) {
        p = &trail->points[i];
        for (j = 1; j >= 0; --j) {
            if (!j) source = p->position;
            else source = p->history[j - 1];
            sceVu0CopyVector(p->history[j], source);
        }
        switch (i) {
        case 0: blend = 0.0f; break;
        case 1: blend = 0.1f; break;
        default: blend = 0.4f;
        }
        p->position[0] = (1.0f - blend) * params->origin[0];
        p->position[1] = (1.0f - blend) * (0.15f * params->length + (params->origin[1] + step * i));
        p->position[2] = (1.0f - blend) * params->origin[2];
        p->position[3] = 1.0f;
        if (i > 0) {
            p->position[0] += blend * p[-1].history[1][0];
            p->position[1] += blend * (p[-1].history[1][1] + step);
            p->position[2] += blend * p[-1].history[1][2];
        }
    }
}
#pragma optimization_level reset

#pragma optimization_level 0
void falling_trail_draw(void *points, Effect *effect)
{
    Packet *packet;
    QuadView *tag, *q;
    float color;
    packet = effect_packet_open(1, 8, 2);
    q = packet->head;
    q->halves[0] = 0x4000000000000001ULL;
    q->halves[1] = 0x1eee;
    ++q;
    q->halves[0] = 0x1ff001fffULL;
    q->halves[1] = 8;
    ++q;
    q->halves[0] = 0x44;
    q->halves[1] = 0x42;
    ++q;
    q->halves[0] = 0x50002;
    q->halves[1] = 0x47;
    ++q;
    color = 0.8f * effect->alpha;
    if (color > 100.0f) color = 100.0f;
    q->words[0] = 100;
    q->words[1] = color;
    q->words[2] = color;
    q->words[3] = effect->alpha;
    ++q;
    tag = q;
    tag->halves[0] = 0x402e400000008000ULL;
    tag->halves[1] = 0x4242;
    ++q;
    q = (QuadView *)falling_trail_add_vertices((Point_328c60 *)points, (Point_328c60 *)effect, (Vertex *)q);
    tag->halves[0] |= (q - tag - 1) / 4;
    packet->head = q;
}
#pragma optimization_level reset

#pragma optimization_level 0
Vertex *falling_trail_add_vertices(Point_328c60 *points, Point_328c60 *params, Vertex *out)
{
    VectorView view[4], projection[4], p, q;
    float *position;
    int i;
    float v, invW;
    scene_get_view_matrix(view);
    scene_get_screen_matrix(projection);
    for (i = 0; i < 6; ++i) {
        position = points[i].position;
        v = 0.25f + 0.025f * (5 - i);
        out[0].uv[0] = 0.875f;
        out[0].uv[1] = v;
        out[0].uv[2] = 1.0f;
        out[1].uv[0] = 0.9375f;
        out[1].uv[1] = v;
        out[1].uv[2] = 1.0f;
        sceVu0ApplyMatrix(p, view, position);
        p[0] -= 0.5f * params->position[1];
        sceVu0ApplyMatrix(q, projection, p);
        invW = 1.0f / q[3];
        sceVu0ScaleVectorXYZ(q, q, invW);
        sceVu0FTOI4Vector(out[0].xyzw, q);
        out[0].xyzw[3] = 2048;
        p[0] += params->position[1];
        sceVu0ApplyMatrix(q, projection, p);
        sceVu0ScaleVectorXYZ(q, q, invW);
        sceVu0FTOI4Vector(out[1].xyzw, q);
        out[1].xyzw[3] = 2048;
        out += 2;
    }
    return out;
}
#pragma optimization_level reset
