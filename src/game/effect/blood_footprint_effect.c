/* effect/blood_footprint_effect: 0x002f38d0 to 0x002f4270. The grouping is likely. */

#include "effect_request.h"
#include "basic.h"
#include "game/effect/blood_footprint_effect.h"
#include "game/effect/effect_objects.h"
#include "game/effect/effect_projection.h"
#include "game/effect/effect_system.h"
#include "game/map/room_lookup.h"

typedef union Vec Vec;

#ifndef NULL
#define NULL ((void *)0)
#endif

/* Object fields and helper meaning are provisional. */
typedef struct { char pad[16]; int value; char pad2[2]; unsigned short flag; } State;
/* Draw effect billboard. Color, position and brightness roles inferred. */
/* Effect lifetime and search roles inferred. Requests carry three quadwords. */
union Vec {
    __int128 quad;
    int i[4];
    float f[4];
};
typedef struct { Vec *cursor; } Stream;
typedef struct { char data[22]; unsigned short tile; } Effect;
typedef struct { Vec header, offset, fields; float angle, alpha; int shape; } Params;
typedef struct { Vec *points, *extra, **uv; unsigned count; int mode; } Entry;
typedef struct {
    int f0;
    char pad4[0xC];
    float f10;
    unsigned short f14;
} Obj;
typedef struct {
    char pad0[0x34];
    float f34;
    int pad38;
    int f3C;
} Sub;
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: blood_footprint_trail_init @ 0x002f3d40 (28 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): 67b201861601c7ccf13a0e9fc525359eee1aa3f4bc7f4a7122e355f846d45a6e
 */

typedef unsigned long ulong;

typedef int bool;
typedef struct { unsigned char data[19], state; char rest[5]; signed char count; char other; unsigned char variant; } Effect_2f3d60;
typedef struct { Vec data, a, b; float change; } Params_2f3d60;

typedef struct {
    int f0;
    char pad4[0xC];
    unsigned short f10;
    short pad12;
    float f14;
    char pad18;
    signed char f19;
} Obj_2f4060;
/* Item comparison keys and request fields are provisional. */
typedef union {
    __int128 quadwords[3];
    struct {
        char reserved[0x20];
        float intensity;
        int unknown;
        int first, second;
    } fields;
} Payload;

typedef struct {
    int reserved, opcode, handle, flags;
    Payload data;
} Request_2f4140;
typedef struct { Vec a,b; float scale,extra; int id,key; } Params_2f4270;
typedef struct { int type,event,x,y; Params_2f4270 params; } Request_2f4270;
typedef struct { int active, other[3], state; float age; } Effect_2f4270;

extern int rand(void);
extern void sceVif1PkOpenGifTag(void *, __int128);
extern void sceVif1PkCloseGifTag(void *);
extern void sceVif1PkAddGsAD(int, int, unsigned long long);
extern void sceVu0MulMatrix(Vec *,Vec *,Vec *);
extern float sceVu0InnerProduct(Vec *,Vec *);
extern void sceVu0Normalize(Vec *,Vec *);
extern void sceVu0AddVector(Vec *,Vec *,Vec *);
extern void sceVu0SubVector(Vec *,Vec *,Vec *);
extern void sceVu0ScaleVector(Vec *,Vec *,float);
extern void sceVu0TransMatrix(Vec *,Vec *,Vec *);
extern void sceVu0CopyVector(Vec *,Vec *);
extern void sceVu0FTOI0Vector(Vec *,Vec *);
extern void sceVu0UnitMatrix(Vec *);
extern void sceVu0RotMatrixY(Vec *,Vec *,float);
extern void sceVu0ScaleVectorXYZ(Vec *,Vec *,float);
extern float acosf(float);
extern float fmodf(float,float);
extern Stream *effect_packet_get_current(int);
extern int effect_packet_open(int, int, int);
extern void *effect_objects_get_state(void *,int);
extern void effect_project_textured_point(Vec *,Vec *,Vec *,Vec *,Vec *);
extern int effect_get_world_screen_matrix(Vec *);
extern int effect_create(void *);
extern int blood_puddle_contains_point(void *,void *,Vec *);
extern int blood_footprint_mark_init(State *p);
extern int blood_footprint_draw(Effect *e, Params *p);
static int blood_footprint_trail_apply_change(Effect_2f3d60 *e, Params_2f3d60 *p);
extern int blood_footprint_trail_add_mark(Effect_2f3d60 *e, Params_2f3d60 *p);
extern Vec *blood_get_color(void);
extern float blood_footprint_fog_offset_scale;
extern float blood_footprint_fog_depth_scale;
extern float blood_footprint_brightness_scale;
extern Entry blood_footprint_shape_table[];
extern __int128 blood_footprint_draw_gif_tag;
extern __int128 blood_footprint_begin_gif_tag;
extern Vec blood_footprint_x_axis;
extern Vec blood_footprint_z_axis;
extern EffectRequest blood_footprint_mark_request_template;
extern Request_2f4140 blood_footprint_change_request_template;
extern Request_2f4270 blood_footprint_trail_request_template;

int blood_footprint_mark_init(State *p)
{
    int x;
    p->value = 0;
    x = (unsigned short)rand();
    p->flag = x & 1;
    return 1;
}

int blood_footprint_draw(Effect *e, Params *p)
{
    Vec local[4], screen[4], clip[4], color, tex, xyz, rgba;
    Stream *s;
    int index;
    Vec *points, *uv;
    unsigned count, i;
    Entry *shape = blood_footprint_shape_table + p->shape;
    points = shape->points;
    uv = shape->uv[e->tile];
    count = shape->count;
    index = 0;
    if (map_get_area() == 12) index = 2;
    s = effect_packet_get_current(index);
    color.quad = blood_get_color()->quad;
    color.f[3] = 128.0f * p->alpha;
    effect_get_world_screen_matrix(screen);
    sceVu0UnitMatrix(local);
    sceVu0RotMatrixY(local,local,p->angle);
    sceVu0TransMatrix(local,local,&p->offset);
    sceVu0MulMatrix(screen,screen,local);
    effect_get_clip_matrix(clip);
    sceVu0MulMatrix(clip,clip,local);
    sceVif1PkOpenGifTag(s,blood_footprint_draw_gif_tag);
    for (i = 0; i < count; ++i) {
        sceVu0CopyVector(&tex,uv+i);
        effect_project_textured_point(&xyz,&tex,screen,clip,points+i);
        if (i == 0) {
            float light = blood_footprint_fog_offset_scale * effect_get_fog_offset() + blood_footprint_fog_depth_scale * (tex.f[2] * effect_get_fog_scale());
            light *= blood_footprint_brightness_scale;
            light = effect_clamp_float(light,0.0f,255.0f)/255.0f;
            if (map_get_area() == 12) light *= 0.3f;
            sceVu0ScaleVector(&color,&color,light);
            sceVu0FTOI0Vector(&rgba,&color);
        }
        xyz.i[2] += 160;
        s->cursor[0].quad = tex.quad;
        s->cursor[1].quad = rgba.quad;
        s->cursor[2].quad = xyz.quad;
        s->cursor += 3;
    }
    sceVif1PkCloseGifTag(s);
    return 0;
}

int blood_footprint_mark_begin(void) {
    int type = 0;
    int buf;
    if (map_get_area() == 0xC) {
        type = 2;
    }
    buf = effect_packet_open(type, 4, 0);
    sceVif1PkOpenGifTag((void *)buf, blood_footprint_begin_gif_tag);
    sceVif1PkAddGsAD(buf, 0x42, 0x8000000042ULL);
    sceVif1PkCloseGifTag((void *)buf);
    return 1;
}

int blood_footprint_mark_end(void) { return 0x1; }

int blood_footprint_mark_step(unsigned int o, Sub *s) {
    int ret = 1;
    register Sub *p1 = s;
    register Obj *p0 = (Obj *)o;

    switch (p0->f14) {
        case 0:
            blood_footprint_mark_init((State *)p0);
            p0->f14 = 1;
            break;
        case 1:
            blood_footprint_draw((Effect *)p0, (Params *)p1);
            p0->f10 += 1.0f / 30.0f;
            if (p1->f3C != 0 && p0->f10 > 10.0f) {
                p1->f34 -= 0.01f;
                if (p1->f34 <= 0.0f) {
                    p1->f34 = 0.0f;
                    p0->f14 = 2;
                }
            }
            break;
        case 2:
        default:
            p0->f0 = 0;
            ret = 0;
            break;
    }
    return ret;
}

#define true 1
#define false 0
s32 blood_footprint_trail_init(u8 *a0, s8 *a1) {
    *(s32 *)(a0 + 0x14) = 0;
    *(s8 *)(a0 + 0x1b) = a1[0x38];
    *(s8 *)(a0 + 0x1a) = a1[0x3c];
    return 1;
}
#undef true
#undef false

static int blood_footprint_trail_apply_change(Effect_2f3d60 *e, Params_2f3d60 *p)
{
    int result = 0;
    if (p->change != 0.0f) {
        if (p->change > 0.0f && e->count < 10) {
            e->count += (signed char)(unsigned char)p->change;
        }
        if (p->change < 0.0f && e->count > 0) {
            --e->count;
            result = 1;
        }
        p->change = 0.0f;
    }
    return result;
}

int blood_footprint_trail_add_mark(Effect_2f3d60 *e, Params_2f3d60 *p)
{
    int result=1;
    Vec mid,dir,*a,*b;
    float dot,sign,angle;
    switch(e->state) {
    case 0:
        if (!blood_footprint_trail_apply_change(e,p)) break;
        e->state=1;
    case 1:
        b=&p->b;
        a=&p->a;
        sceVu0AddVector(&mid,a,b);
        sceVu0ScaleVectorXYZ(&mid,&mid,0.5f);
        mid.f[3]=1.0f;
        sceVu0SubVector(&dir,a,b);
        sceVu0Normalize(&dir,&dir);
        dot=sceVu0InnerProduct(&dir,&blood_footprint_z_axis);
        sign=sceVu0InnerProduct(&dir,&blood_footprint_x_axis);
        angle=acosf(dot);
        if (sign<0.0f) angle=-angle;
        {
            EffectRequest r=blood_footprint_mark_request_template;
            r.effect_class=11;
            r.object_id=0;
            r.id_output=0;
            sceVu0CopyVector(&(*(Vec *)&r.position),&mid);
            if (angle > 0.0f) {
                angle=fmodf(angle,6.2831855f);
                if (angle>3.1415927f) angle-=6.2831855f;
            } else {
                angle=fmodf(angle,-6.2831855f);
                if (angle< -3.1415927f) angle+=6.2831855f;
            }
            r.scale=1.0f;
            r.intensity=angle;
            r.variant=e->variant;
            r.index=1;
            effect_create(&r);
        }
        e->state=0;
        break;
    default:
        result=0;
    }
    return result;
}

int blood_footprint_trail_step(Obj_2f4060 *o, Params_2f3d60 *params) {
    int ret;

    ret = 1;
    switch (o->f10) {
        case 0:
            blood_footprint_trail_init((u8 *)o, (s8 *)params);
            o->f10 = 1;
            break;
        case 1:
            blood_footprint_trail_add_mark((Effect_2f3d60 *)o, params);
            o->f14 += 1.0f / 30.0f;
            if (o->f19 <= 0) {
                o->f10 = 2;
            }
            if (o->f14 > 120.0f) {
                o->f10 = 2;
            }
            break;
        case 2:
        default:
            o->f0 = 0;
            ret = 0;
            break;
    }
    return ret;
}

/* Field types and callback signatures are inferred from register use. */

int blood_footprint_check_init(unsigned char * object0)
{
    *(int *)(object0 + 20) = 0;
    return 1;
}

int blood_footprint_trail_send_change(const EffectRequest *entry, unsigned int count, float intensity)
{
    int found = 0;
    unsigned int i;
    void *manager = effect_system_get();
    for (i = 0; i < count; i++) {
        int handle = effect_objects_get_class_object_id(manager, 0xa, i);
        const EffectRequest *other = effect_objects_get_request(manager, handle);
        if ((*(Payload *)&entry->position).fields.first == (*(Payload *)&other->position).fields.first &&
            (*(Payload *)&entry->position).fields.second == (*(Payload *)&other->position).fields.second) {
            Request_2f4140 request = blood_footprint_change_request_template;
            Payload *data = &request.data;
            request.handle = handle;
            request.opcode = 0xa;
            request.flags = 0;
            *data = (*(Payload *)&entry->position);
            request.data.fields.intensity = intensity;
            effect_create(&request);
            found = 1;
            break;
        }
    }
    return found;
}

int blood_footprint_check_step(Effect_2f4270 *e,Request_2f4270 *req)
{
    int result=1;
    Vec mid;
    switch(e->state) {
    case 0:
        blood_footprint_check_init((unsigned char *)e);
        e->state=1;
        break;
    case 1:
        {
            void *scene;
            unsigned count,i,others;
            int found;
            sceVu0AddVector(&mid,&req->params.a,&req->params.b);
            sceVu0ScaleVectorXYZ(&mid,&mid,0.5f);
            scene=effect_system_get();
            others=effect_objects_count_class(scene,10);
            count=effect_objects_count_class(scene,37);
            found=0;
            for (i=0; i<count; i++) {
                int key=effect_objects_get_class_object_id(scene,37,i);
                void *data=effect_objects_get_request(scene,key);
                void *actor=effect_objects_get_state(scene,key);
                if (blood_puddle_contains_point(actor,data,&mid)) {
                    found=1;
                    break;
                }
            }
            if (found) {
                Request_2f4270 r=blood_footprint_trail_request_template;
                r.event=10;
                r.x=0;
                r.y=0;
                r.params=req->params;
                r.params.scale=5.0f;
                effect_create(&r);
            } else {
                blood_footprint_trail_send_change((const EffectRequest *)req,others,-1.0f);
            }
            e->state=2;
        }
        break;
    case 2:
    default:
        e->active=0;
        result=0;
        break;
    }
    e->age+=1.0f/30.0f;
    return result;
}
