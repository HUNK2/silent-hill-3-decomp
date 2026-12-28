/* effect/keyframed_sprites_effect: 0x00328e70 to 0x003297e0. The grouping is likely. */

#include "effect_request.h"
#include "game/effect/keyframed_sprites_effect.h"
#include "game/cutscene/cutscene_play.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/main/frame_time.h"
#include "game/stage/scene_environment.h"

typedef struct Render Render;
typedef struct Shape Shape;
typedef struct Slot Slot;

typedef struct { float coords[9]; int flags; } Info;

/* Effect record layout inferred from the 28-byte keyframes and
   32-byte active slots in the load, advance and draw routines. */
struct Shape {
    int frame;
    float duration;
    float position[3];
    float width;
    float height;
};
struct Slot {
    float position[4];
    Shape *shape;
    float elapsed;
    float intensity;
    int field;
};
struct Render {
    char reserved00[0x10];
    unsigned char state;
    unsigned char reserved[15];
    float projection[16];
    int count;
    int extra[3];
    Slot slots[32];
};
typedef struct { float fields[9]; Shape *keys; } Params;
typedef struct { int header[4]; Params params; } Request;
/* --O0 from argument and float spills. GS packet field roles provisional. */
typedef union { unsigned long long halves[2]; unsigned int words[4]; float values[4]; } QuadView;
typedef struct { QuadView *head; } Packet;
typedef struct { unsigned long long low, high; } Quad_3295e0;
typedef struct { Quad_3295e0 *head; } Packet_3295e0;

extern void sceVu0ApplyMatrix(float *, float *, float *);
extern void sceVu0CopyVector(float *, float *);
extern void sceVu0FTOI4Vector(unsigned int *, float *);
extern void sceVu0ScaleVectorXYZ(float *, float *, float);
extern void *effect_packet_open(int, int, int);
extern int effect_create(EffectRequest *);
extern void keyframed_sprites_init(Render *effect, Params *params);
extern void keyframed_sprites_update(Render *effect, Params *params, float frame);
extern void keyframed_sprites_draw_panel(Render *render, float (*points)[3]);
extern void keyframed_sprites_draw(Render *effect, Params *params);
extern QuadView *keyframed_sprites_add_quad(Slot *effect, Render *render, Params *unused, QuadView *out);

#pragma optimization_level 0
void keyframed_sprites_request(float *a, float *b, float *c, char *flags)
{
    EffectRequest msg;
    Info *out=&(*(Info *)&msg.position);
    msg.object_id=0;
    msg.id_output=0;
    msg.effect_class=0x32;
    out->coords[0]=a[0];
    out->coords[1]=a[1];
    out->coords[2]=a[2];
    out->coords[3]=b[0];
    out->coords[4]=b[1];
    out->coords[5]=b[2];
    out->coords[6]=c[0];
    out->coords[7]=c[1];
    out->coords[8]=c[2];
    out->flags=(int)flags;
    effect_create(&msg);
}
#pragma optimization_level reset

#pragma optimization_level 0
int keyframed_sprites_step(Render *state, Request *request)
{
    Render *effect = state;
    Params *params = &request->params;
    int active, result;
    float frame, value, current;
    result = cutscene_get_id();
    active = result;
    if (!active) return 1;
    current = cutscene_get_frame();
    if (0.0f == current) current = cutscene_stream_get_frame();
    value = current;
    frame = value;
    scene_get_world_screen_matrix(effect->projection);
    switch (effect->state) {
    case 0:
        keyframed_sprites_init(effect, params);
        ++effect->state;
    }
    keyframed_sprites_update(effect, params, frame);
    keyframed_sprites_draw_panel(effect, (float (*)[3])params);
    keyframed_sprites_draw(effect, params);
    return 1;
}
#pragma optimization_level reset

#pragma optimization_level 0
void keyframed_sprites_init(Render *effect, Params *params)
{
    Slot *slot;
    Shape *key;
    int i = 0;
    effect->count = 0;
    for (; i < 32; ++i) {
        slot = &effect->slots[i];
        key = &params->keys[i];
        if (key->frame >= 10000000) break;
        ++effect->count;
        slot->position[0] = key->position[0];
        slot->position[1] = key->position[1];
        slot->position[2] = key->position[2];
        slot->position[3] = 1.0f;
        slot->shape = key;
        slot->elapsed = 0.0f;
        slot->intensity = 0.0f;
    }
}
#pragma optimization_level reset

#pragma optimization_level 0
void keyframed_sprites_update(Render *effect, Params *params, float frame)
{
    Slot *slot;
    int i;
    for (i = 0; i < effect->count; ++i) {
        slot = &effect->slots[i];
        if ((int)(0.999f + frame) >= slot->shape->frame) {
            slot->elapsed += frame_get_seconds();
            if (slot->elapsed > slot->shape->duration)
                slot->intensity = 1.0f;
            else
                slot->intensity = slot->elapsed / slot->shape->duration;
        }
    }
}
#pragma optimization_level reset

#pragma optimization_level 0
void keyframed_sprites_draw_panel(Render *render, float (*points)[3])
{
    float p[4], q[4];
    float u, v, invW;
    Packet *packet;
    QuadView *tag;
    int i;
    QuadView *out;
    packet = effect_packet_open(1, 8, 0);
    out = packet->head;
    out->halves[0] = 0x2000000000000001ULL;
    out->halves[1] = 0xeeeee;
    ++out;
    out->halves[0] = 0x1ff001fffULL;
    out->halves[1] = 8;
    ++out;
    out->halves[0] = 0x48;
    out->halves[1] = 0x42;
    ++out;
    tag = out;
    tag->halves[0] = 0x302e400000008004ULL;
    tag->halves[1] = 0x412;
    ++out;
    for (i = 0; i < 4; ++i) {
        p[3] = 1.0f;
        switch (i) {
        default:
            (void)0; /* fall through; original default handling uncertain */
        case 0:
            u = 0.751953125f;
            v = 0.001953125f;
            p[0] = points[0][0];
            p[1] = points[0][1];
            p[2] = points[0][2];
            break;
        case 1:
            u = 0.873046875f;
            v = 0.001953125f;
            p[0] = points[1][0];
            p[1] = points[1][1];
            p[2] = points[1][2];
            break;
        case 2:
            u = 0.751953125f;
            v = 0.123046875f;
            p[0] = points[2][0];
            p[1] = points[2][1];
            p[2] = points[2][2];
            break;
        case 3:
            u = 0.873046875f;
            v = 0.123046875f;
            p[0] = points[1][0] + points[2][0] - points[0][0];
            p[1] = points[1][1] + points[2][1] - points[0][1];
            p[2] = points[1][2] + points[2][2] - points[0][2];
        }
        sceVu0ApplyMatrix(q, render->projection, p);
        invW = 1.0f / q[3];
        out->values[0] = u * invW;
        out->values[1] = v * invW;
        out->values[2] = invW;
        ++out;
        out->words[0] = 0;
        out->words[1] = 0;
        out->words[2] = 0;
        out->words[3] = 127;
        ++out;
        sceVu0ScaleVectorXYZ(q, q, invW);
        sceVu0FTOI4Vector(out->words, q);
        if (i < 2) out->words[3] = 0x8800;
        else out->words[3] = 0x800;
        ++out;
    }
    packet->head = out;
}
#pragma optimization_level reset

#pragma optimization_level 0
void keyframed_sprites_draw(Render *effect, Params *params)
{
    Quad_3295e0 *q;
    int i;
    Slot *slot;
    Quad_3295e0 *tag;
    Packet_3295e0 *packet;
    packet = effect_packet_open(1, 8, 2);
    q = packet->head;
    q->low = 0x3000000000000001ULL;
    q->high = 0xeee;
    ++q;
    q->low = 0x1ff001fffULL;
    q->high = 8;
    ++q;
    q->low = 0x52;
    q->high = 0x42;
    ++q;
    q->low = 0x53001;
    q->high = 0x47;
    ++q;
    tag = q;
    tag->low = 0x302e400000008000ULL;
    tag->high = 0x412;
    ++q;
    for (i = 0; i < effect->count; ++i) {
        slot = &effect->slots[i];
        if (slot->intensity > 0.0f) q = (Quad_3295e0 *)keyframed_sprites_add_quad(slot, effect, params, (QuadView *)q);
    }
    tag->low |= (q - tag - 1) / 3;
    q->low = 0x1000000000000001ULL;
    q->high = 14;
    ++q;
    q->low = 0x50000;
    q->high = 0x47;
    ++q;
    packet->head = q;
}
#pragma optimization_level reset

#pragma optimization_level 0
QuadView *keyframed_sprites_add_quad(Slot *effect, Render *render, Params *unused, QuadView *out)
{
    float p[4], q[4];
    float u, v, invW;
    int i;
    for (i = 0; i < 4; ++i) {
        sceVu0CopyVector(p, effect->position);
        p[2] += -2.5f;
        p[1] += -100.0f;
        switch (i) {
        default:
        case 0:
            u = 0.939453125f;
            v = 0.251953125f;
            p[0] -= effect->shape->width;
            p[1] -= effect->shape->height;
            break;
        case 1:
            u = 0.998046875f;
            v = 0.251953125f;
            p[0] += effect->shape->width;
            p[1] -= effect->shape->height;
            break;
        case 2:
            u = 0.939453125f;
            v = 0.3671875f;
            p[0] -= effect->shape->width;
            break;
        case 3:
            u = 0.998046875f;
            v = 0.3671875f;
            p[0] += effect->shape->width;
        }
        sceVu0ApplyMatrix(q, render->projection, p);
        invW = 1.0f / q[3];
        sceVu0ScaleVectorXYZ(q, q, invW);
        out->values[0] = u;
        out->values[1] = v;
        out->values[2] = 1.0f;
        ++out;
        out->words[0] = 70.0f * effect->intensity;
        out->words[1] = 60.0f * effect->intensity;
        out->words[2] = 50.0f * effect->intensity;
        out->words[3] = 80;
        ++out;
        sceVu0FTOI4Vector(out->words, q);
        if (i < 2) out->words[3] = 0x8800;
        else out->words[3] = 0x800;
        ++out;
    }
    return out;
}
#pragma optimization_level reset
