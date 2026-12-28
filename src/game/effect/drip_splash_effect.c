/* effect/drip_splash_effect: 0x002fe380 to 0x002ffe00. The grouping is likely. */

#include "effect_request.h"
#include "vector.h"
#include "game/effect/drip_splash_effect.h"
#include "game/cutscene/cutscene_play.h"
#include "game/cutscene/cutscene_stream.h"
#include "game/effect/effect_system.h"
#include "game/main/frame_time.h"
#include "game/stage/scene_environment.h"

typedef struct Obj Obj;
typedef struct Tbl Tbl;
typedef struct Limit Limit;
typedef union QuadView QuadView;

typedef struct {
    float x;
    float y;
    float z;
    int period;
    int pad10;
    float f14;
} Entry;
typedef struct {
    float m0[4];
    float m1[4];
    float m2[4];
    float pos[4];
} Mat;
typedef struct {
    char pad00[0x10];
    Mat mats[3];
} Block;
/* Timed effect records. Field names and frame units are inferred. */
typedef struct { float v[4]; } Vec;
typedef struct { Vec col[4]; } MatrixView;
typedef struct {
    int frame;
    float value;
    unsigned char a,b;
    float scale;
    int kind;
} Cue;
typedef struct { MatrixView *matrix; Vec *position; float f0, f1; unsigned char c0, c1, c2, c3; float f2; } Payload;

/* Four-stage effect. Draw-pass and callback names inferred. */
union QuadView {
    unsigned long long tag[2];
    unsigned int words[4];
    float stq[4];
    int xyz[4];
};

typedef struct {
    char pad0[0x10];
    Vec3 pos;
    float f14;
} Item;
struct Obj {
    char header[16];
    unsigned char step;
    float value;
    float f18;
    float f1C;
    Item items[10];
    char work[2624];
    float matrix[3][16];
};
struct Limit {
    void *f0;
    Vec3 *f4;
    float value;
    float height;
    unsigned char flags;
    unsigned char second;
    unsigned char hidden;
};
typedef struct { int data[4]; Limit params; } Event;
typedef struct { char pad[0x164]; float value; } S;
struct Tbl {
    float x;
    float y;
    float z;
    float c;
    float d;
    float f14;
    float f18;
};

typedef struct {
    Vec4 v;
    unsigned char pad10[0x10];
} Elem;
typedef struct {
    unsigned char pad0[0x30];
    Elem f30[10];
    unsigned char pad170[0xa30];
    Vec4 fba0;
} Obj_2ff040;

typedef struct {
    Vec4 point;
    int flags[4];
    float offset, speed, height;
    int unused;
} Marker;
typedef struct {
    int header[4];
    Vec4 position;
} Joint;
typedef struct {
    char fields[0x120];
    Joint joints[2];
    Marker markers[2];
} State_2ff1f0;
typedef struct { char fields[20]; float step; } Params_2ff1f0;
typedef struct Item_2ff2d0 {
    float f00;
    float f04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    int f24;
    int pad0;
    int pad1;
} Item_2ff2d0;
typedef struct Obj_2ff2d0 {
    char pad0[0x160];
    Item_2ff2d0 items[2];
} Obj_2ff2d0;
/* Projected sprite corner pairs. Packed GIF tag and layout inferred. */
typedef struct {
    float pos[4], fields[5];
    int kind;
    float radius, unknown;
} Sprite;
typedef struct {
    char work[0x160];
    Sprite sprites[2];
    char data[0xa20];
    float view[16], projection[16];
} Scene;
/* Radial effect with twelve spokes. Timing and texture parameter names inferred. */
typedef struct { float pos[4], u,v,amplitude,alpha, radius,phase, extra[2]; } Point;
typedef struct { Point points[4]; float angle, extra[3]; } Spoke;
typedef struct {
    char header[0x1c0]; float origin[4], age, velocity, reserved[2];
    Spoke spokes[12];
} State_2ff7e0;
typedef struct { float data[3], level, flags, strength; } Params_2ff7e0;
/* Inferred twelve-section triangle strip. Reject a triangle when
   any of its three most recent projected vertices was clipped. */
typedef struct { float pos[4], s,t,q,opacity, extra[4]; } Vertex;
typedef struct { Vertex point[4]; float fields[4]; } Section;
typedef struct {
    char work[0x1c0];
    float center[4], params[4];
    Section section[12];
    float projection[16];
} Mesh;

extern void sceVu0ApplyMatrix(void *, void *, void *);
extern void sceVu0CopyVector(void *, void *);
extern void sceVu0FTOI4Vector(void *, void *);
extern void sceVu0ScaleVectorXYZ(void *, void *, float);
extern void character_get_joint_matrix(MatrixView *, short, short, int);
extern void player_get_drip_point(Vec *);
extern QuadView **effect_packet_open(int,int,int);
extern float math_sin(float);
extern float math_cos(float);
extern float math_random_float(void);
extern int effect_create(EffectRequest *);
extern void blood_puddle_add_at(Vec *,int);
extern void effect_request_drip(MatrixView *matrix, Vec *position, float f12, float f13, unsigned char a2, unsigned char a3, unsigned char t0, float f14);
extern int effect_drip_is_ready_to_fall(Obj *a,Limit *b);
extern int effect_drip_has_landed(float x,S *p);
extern void effect_drip_init(Obj *object, Limit *unused2);
extern void effect_drip_update_strand(Obj *o, Limit *a);
extern Vec4 *effect_drip_draw_strand(Obj_2ff040 *obj, Vec4 *out);
extern void effect_drip_init_drops(State_2ff1f0 *s, const Params_2ff1f0 *params);
extern void effect_drip_update_drops(Obj_2ff2d0 *a0, Limit *a1);
extern QuadView *effect_drip_draw_drops(Scene *scene,Limit *limit,QuadView *out);
extern void effect_drip_init_splash(State_2ff7e0 *s, Params_2ff7e0 *p, float *origin);
extern void effect_drip_update_splash(State_2ff7e0 *s, Params_2ff7e0 *p);
extern QuadView *effect_drip_draw_splash(int mode,Mesh *mesh,Limit *limit,QuadView *out);
extern float math_identity_matrix_row_1[];
extern float math_identity_matrix_row_2[];
extern Entry effect_drip_hospital_b_00_source_table[];
extern Cue effect_drip_amusement_02_cues[];
extern Cue effect_drip_church_02_cues[];
extern float effect_drip_strand_damping;
extern float effect_drip_strand_stiffness;
extern int effect_drip_hospital_b_00_elapsed_milliseconds;
extern MatrixView effect_drip_source_matrices;
extern Vec effect_drip_amusement_02_offset;

#pragma divbyzerocheck on
void effect_drip_add_hospital_b_00(void) {
    extern Block effect_drip_cutscene_work;
    extern float math_identity_matrix[];
    extern float math_origin_position[];
    int i;
    if (effect_drip_hospital_b_00_elapsed_milliseconds <= 0 || effect_drip_hospital_b_00_elapsed_milliseconds > 10000000) {
        effect_drip_hospital_b_00_elapsed_milliseconds = (int)(1.0f + 1000.0f * (100.0f * math_random_float()));
    }
    effect_drip_hospital_b_00_elapsed_milliseconds = (int)((float)effect_drip_hospital_b_00_elapsed_milliseconds + 1000.0f * frame_get_seconds());
    for (i = 0; i < 3; i++) {
        Entry *e = &effect_drip_hospital_b_00_source_table[i];
        if ((float)(effect_drip_hospital_b_00_elapsed_milliseconds % e->period) < 1000.0f * frame_get_seconds()) {
            float *m = effect_drip_cutscene_work.mats[i].m0;
            sceVu0CopyVector(m, math_identity_matrix_row_1);
            sceVu0CopyVector(m + 4, math_identity_matrix);
            sceVu0CopyVector(m + 8, math_identity_matrix_row_2);
            m[12] = e->x;
            m[13] = e->y;
            m[14] = e->z;
            m[15] = 1.0f;
            effect_request_drip((MatrixView *)m, (Vec *)math_origin_position, 0.5f, -0.5f, 0x5a, 0, 0, e->f14);
        }
    }
}
#pragma divbyzerocheck reset

void effect_drip_run_amusement_02(void)
{
    extern Vec math_identity_matrix[4];
    extern int effect_drip_cutscene_work;
    float time;
    int frame;
    Cue *cue;
    if (!cutscene_get_id()) return;
    time=cutscene_get_frame();
    if (time==0.0f) time=cutscene_stream_get_frame();
    frame=(int)(0.999f+time);
    if(frame<240) {
        if(time<=6.0f) effect_drip_cutscene_work=0;
        effect_drip_source_matrices=*(MatrixView *)math_identity_matrix;
        effect_drip_amusement_02_offset.v[0]=-104660.0f;
        effect_drip_amusement_02_offset.v[1]=-1050.0f;
        effect_drip_amusement_02_offset.v[2]=-65555.0f;
        effect_drip_amusement_02_offset.v[3]=1.0f;
    } else if(frame<417) {
        effect_drip_source_matrices=*(MatrixView *)math_identity_matrix;
        effect_drip_amusement_02_offset.v[0]=-105415.0f;
        effect_drip_amusement_02_offset.v[1]=-650.0f;
        effect_drip_amusement_02_offset.v[2]=-58390.0f;
        effect_drip_amusement_02_offset.v[3]=1.0f;
    } else if(frame<800) {
        character_get_joint_matrix(&effect_drip_source_matrices, 0x100, -1, 41);
        effect_drip_amusement_02_offset.v[0]=52.0f;
        effect_drip_amusement_02_offset.v[1]=100.0f;
        effect_drip_amusement_02_offset.v[2]=-25.0f;
        effect_drip_amusement_02_offset.v[3]=1.0f;
    } else {
        effect_class_delete_all(41);
    }
    cue=&effect_drip_amusement_02_cues[effect_drip_cutscene_work];
    if(frame>=cue->frame) {
        effect_request_drip(&effect_drip_source_matrices,&effect_drip_amusement_02_offset,4.0f/3.0f,cue->value,cue->a,cue->b,0,cue->scale);
        effect_drip_cutscene_work++;
    }
}

static inline float currentTime(void)
{
    float time = cutscene_get_frame();
    if (time == 0.0f)
        time = cutscene_stream_get_frame();
    return time;
}
void effect_drip_run_church_02(void)
{
    extern MatrixView math_identity_matrix;
    extern struct { int next,other[3]; MatrixView matrices[]; } effect_drip_cutscene_work;
    extern Vec math_origin_position;
    float time;
    Cue *cue;
    if(!cutscene_get_id()) return;
    time = currentTime();
    if ((int)(0.999f + time) < effect_drip_church_02_cues[0].frame) effect_drip_cutscene_work.next=0;
    while ((int)(0.999f + time) >= (cue = &effect_drip_church_02_cues[effect_drip_cutscene_work.next])->frame) {
        switch(cue->kind) {
        case 0: {
            MatrixView *m=&effect_drip_cutscene_work.matrices[effect_drip_cutscene_work.next];
            sceVu0CopyVector(&m->col[0],&math_identity_matrix.col[0]);
            sceVu0CopyVector(&m->col[1],&math_identity_matrix.col[1]);
            sceVu0CopyVector(&m->col[2],&math_identity_matrix.col[2]);
            player_get_drip_point(&m->col[3]);
            m->col[3].v[0]+=25.0f;
            effect_request_drip(m,&math_origin_position,4.0f/3.0f,cue->value,cue->a,cue->b,1,cue->scale);
            break;
        }
        case 1: {
            Vec p;
            p.v[0]=19905.0f;
            p.v[1]=cue->value;
            p.v[2]=-21750.0f;
            p.v[3]=1.0f;
            blood_puddle_add_at(&p,0);
            break;
        }
        case 2: {
            Vec p;
            p.v[0]=19950.0f;
            p.v[1]=cue->value;
            p.v[2]=-21860.0f;
            p.v[3]=1.0f;
            blood_puddle_add_at(&p,0);
            break;
        }
        case 3: {
            Vec p;
            p.v[0]=19940.0f;
            p.v[1]=cue->value;
            p.v[2]=-21900.0f;
            p.v[3]=1.0f;
            blood_puddle_add_at(&p,0);
            break;
        }
        }
        effect_drip_cutscene_work.next++;
    }
}

void effect_request_drip(MatrixView *matrix, Vec *position, float f12, float f13, unsigned char a2, unsigned char a3, unsigned char t0, float f14) {
    EffectRequest m;
    Payload *p = &(*(Payload *)&m.position);
    ((int *)&m.unk00)[1] = 0x30;
    ((int *)&m.unk00)[2] = 0;
    ((int *)&m.unk00)[3] = 0;
    p->matrix = matrix;
    p->position = position;
    p->f0 = f12;
    p->f1 = f13;
    p->c0 = a2;
    p->c1 = a3;
    p->c2 = t0;
    p->f2 = f14;
    effect_create(&m);
}

int effect_drip_step(void *state, Event *event)
{
    Obj *s = state;
    Limit *p = &event->params;
    int base = 0, layer = 0, detail = 0;
    QuadView **cursor, *out;
    scene_get_world_screen_matrix(s->matrix[0]);
    scene_get_view_matrix(s->matrix[1]);
    scene_get_screen_matrix(s->matrix[2]);
    switch (s->step) {
    case 0:
        effect_drip_init(s,p);
        ++s->step;
    case 1:
        effect_drip_update_strand(s,p);
        base = 1;
        if (effect_drip_is_ready_to_fall(s,p)) {
            effect_drip_init_drops((State_2ff1f0 *)s,(Params_2ff1f0 *)p);
            ++s->step;
        }
        break;
    case 2:
        effect_drip_update_strand(s,p);
        effect_drip_update_drops((Obj_2ff2d0 *)s,p);
        switch (p->hidden) { case 0: base = 1; break; }
        layer = 1;
        if (effect_drip_has_landed(p->height,(S *)s)) {
            effect_drip_init_splash((State_2ff7e0 *)s,(Params_2ff7e0 *)p,(float *)s->work);
            effect_drip_bounce_drop((unsigned char *)s,(unsigned char *)p);
            ++s->step;
        }
        break;
    case 3:
        effect_drip_update_strand(s,p);
        effect_drip_update_drops((Obj_2ff2d0 *)s,p);
        effect_drip_update_splash((State_2ff7e0 *)s,(Params_2ff7e0 *)p);
        switch (p->hidden) { case 0: base = 1; break; }
        layer = 1;
        detail = layer;
        break;
    }
    cursor = effect_packet_open(1,8,0);
    out = *cursor;
    out[0].tag[0] = 0x3000000000000001ULL;
    out[0].tag[1] = 0x1ee;
    out[1].tag[0] = 0x1ff001fffULL;
    out[1].tag[1] = 8;
    out[2].tag[0] = 0x8000000044ULL;
    out[2].tag[1] = 0x42;
    out[3].words[0] = p->flags;
    out[3].words[1] = p->flags;
    out[3].words[2] = p->flags;
    out[3].words[3] = 110;
    out += 4;
    if (base) out = (QuadView *)effect_drip_draw_strand((Obj_2ff040 *)s,(Vec4 *)out);
    if (layer) out = effect_drip_draw_drops((Scene *)s,p,out);
    *cursor = out;
    if (detail) {
        cursor = effect_packet_open(1,8,1);
        out = effect_drip_draw_splash(0,(Mesh *)s,p,*cursor);
        out = effect_drip_draw_splash(1,(Mesh *)s,p,out);
        *cursor = out;
    }
    return 1;
}

int effect_drip_is_ready_to_fall(Obj *a,Limit *b) { return a->value<=b->value ? 0 : 1; }

int effect_drip_has_landed(float x,S *p) { return p->value >= x-0.049999997f; }

/* Ghidra draft. Types, field offsets and prototypes are provisional. */

void effect_drip_init(Obj *object, Limit *unused2)
{
    int i;

    object->value = 0.0f;
    object->f1C = 0.0f;
    object->f18 = 0.0f;
    for (i = 0; i < 10; i++) {
        *(float *)object->items[i].pad0 = 1.0f;
        object->items[i].f14 = 1.0f;
    }
}

void effect_drip_update_strand(Obj *o, Limit *a) {
    extern Tbl effect_drip_strand_vertex_table[10];
    int i;
    Item *item;
    unsigned item_offset, table_offset;
    float t;

    if (o->value < a->value) {
        o->f1C = o->value / a->value;
        if (o->value + frame_get_seconds() > a->value) {
            o->f1C = -o->f1C;
        }
        o->f18 = o->value / a->value;
    } else {
        t = effect_drip_strand_damping * o->f1C + effect_drip_strand_stiffness * o->f18;
        o->f1C -= t * frame_get_seconds();
        o->f18 += o->f1C * frame_get_seconds();
    }

    for (i = 0, item_offset = 0, table_offset = 0; i < 10;
         ++i, item_offset += sizeof(Item), table_offset += sizeof(Tbl)) {
        const Vec3 *base = ((volatile Limit *)a)->f4;
        Obj *item_base = (Obj *)((char *)o + item_offset);
        const Tbl *entry = (const Tbl *)((const char *)effect_drip_strand_vertex_table + table_offset);
        Vec3 *position;
        item = item_base->items;
        position = &item->pos;

        item_base->items[0].pos.x = base->x + entry->x;
        item_base->items[0].pos.y = a->f4->y + entry->y + o->f18 * entry->c;
        item_base->items[0].pos.z = a->f4->z + entry->z;
        sceVu0ApplyMatrix(position, a->f0, position);
        item->pos.y += o->f18 * entry->d;
    }
    o->value += frame_get_seconds();
}

Vec4 *effect_drip_draw_strand(Obj_2ff040 *obj, Vec4 *out) {
    extern Tbl effect_drip_strand_vertex_table[];
    Vec4 *start = out;
    Vec4 tmp;
    int i;
    long long *hdr = (long long *)out;
    hdr[0] = 0x202e40000000800aLL;
    hdr[1] = 0x42LL;
    out++;
    for (i = 0; i < 10; i++) {
        out[0].x = effect_drip_strand_vertex_table[i].f14;
        out[0].y = effect_drip_strand_vertex_table[i].f18;
        out[0].z = 1.0f;
        sceVu0ApplyMatrix(&tmp, &obj->fba0, &obj->f30[i].v);
        if (tmp.w < 50.0f || tmp.z <= 50.0f) {
            return start;
        }
        sceVu0ScaleVectorXYZ(&tmp, &tmp, 1.0f / tmp.w);
        if (tmp.x < 500.0f || tmp.x > 3596.0f || tmp.y < 500.0f || tmp.y > 3596.0f) {
            return start;
        }
        sceVu0FTOI4Vector(&out[1], &tmp);
        *(int *)&out[1].w = 0x800;
        out += 2;
    }
    return out;
}

void effect_drip_init_drops(State_2ff1f0 *s, const Params_2ff1f0 *params)
{
    int i;
    Marker *marker;
    const volatile Joint *left = &s->joints[0], *right = &s->joints[1];
    for (i = 0; i < 2; ++i) {
        marker = &s->markers[i];
        if (i != 1) {
            marker->offset = 0.0f;
            marker->height = 0.5f * params->step;
        } else {
            marker->offset = -0.09f;
            marker->height = 0.3f * params->step;
        }
        marker->speed = 0.0f;
        marker->point.x = 0.5f * (left->position.x + right->position.x);
        marker->point.y = 0.5f * (left->position.y + right->position.y) - marker->height;
        marker->point.z = 0.5f * (left->position.z + right->position.z);
        marker->point.w = 1.0f;
        marker->flags[2] = 0;
        marker->flags[1] = 0;
        marker->flags[0] = 0;
        marker->flags[3] = 0;
    }
}

void effect_drip_update_drops(Obj_2ff2d0 *a0, Limit *a1) {
    int i;
    for (i = 0; i < 2; i++) {
        Item_2ff2d0 *it = &a0->items[i];
        it->f20 += frame_get_seconds();
        if (it->f20 > 0.0f) {
            if (it->f24 == 0) {
                it->f14 += 2940.0f * frame_get_seconds();
            } else {
                it->f14 += 980.0f * frame_get_seconds();
            }
            if (it->f14 > 1600.0f) {
                it->f14 = 1600.0f;
            }
            it->f00 += it->f10 * frame_get_seconds();
            it->f04 += it->f14 * frame_get_seconds();
            it->f08 += it->f18 * frame_get_seconds();
            if (it->f04 > a1->height) {
                it->f04 = a1->height;
                it->f10 = 0.0f;
                it->f14 = 0.0f;
                it->f18 = 0.0f;
            }
        }
    }
}

/* Field types and callback signatures are inferred from register use. */

void effect_drip_bounce_drop(unsigned char * object0, unsigned char * object1)
{
    float value0;

    *(int *)(object0 + 0x184) = 1;
    value0 = *(float *)(object1 + 12);
    *(float *)(object0 + 0x164) = (value0 - 0.049999997f);
    *(int *)(object0 + 0x174) = 0xc3160000;
}

QuadView *effect_drip_draw_drops(Scene *scene,Limit *limit,QuadView *out)
{
    int i;
    QuadView *start=out;
    float view[4],screen[4],pos[4];
    out->tag[0]=0x202f400000008000ULL;
    out->tag[1]=0x42;
    out++;
    for(i=0;i<2;i++){
        Sprite *s=&scene->sprites[i];
        if(!limit->second && i==1) continue;
        if(s->pos[1]<limit->height){
            out[0].stq[0]=0.8975f;
            out[0].stq[1]=0.08625f;
            out[0].stq[2]=1.0f;
            out[2].stq[0]=0.915f;
            if(!s->kind) out[2].stq[1]=0.1f;
            else out[2].stq[1]=0.095f;
            out[2].stq[2]=1.0f;
            sceVu0ApplyMatrix(view,scene->view,s->pos);
            view[0]-=s->radius;
            view[1]-=s->radius;
            sceVu0ApplyMatrix(screen,scene->projection,view);
            if(screen[3]<50.0f || screen[2]<=50.0f) continue;
            sceVu0ScaleVectorXYZ(screen,screen,1.0f/screen[3]);
            if(screen[0]<500.0f || screen[0]>3596.0f ||
               screen[1]<500.0f || screen[1]>3596.0f) continue;
            sceVu0FTOI4Vector(out[1].xyz,screen);
            out[1].xyz[3]=0x800;
            if(!s->kind){
                view[0]+=2.0f*s->radius;
                view[1]+=2.0f*s->radius;
            }else{
                sceVu0CopyVector(pos,s->pos);
                pos[1]=limit->height;
                sceVu0ApplyMatrix(view,scene->view,pos);
                view[0]+=1.3f*s->radius;
            }
            sceVu0ApplyMatrix(screen,scene->projection,view);
            sceVu0ScaleVectorXYZ(screen,screen,1.0f/screen[3]);
            sceVu0FTOI4Vector(out[3].xyz,screen);
            out[3].xyz[3]=0x800;
            out+=4;
        }
    }
    start->words[0]|=((int)((char *)out-(char *)start)/16-1)/2;
    return out;
}

void effect_drip_init_splash(State_2ff7e0 *s, Params_2ff7e0 *p, float *origin)
{
    int i;
    Spoke *sp;
    int j;
    Point *pt;
    float size;
    sceVu0CopyVector(s->origin,origin);
    s->age = 0.0f;
    s->velocity = 100.0f * __sqrt((1.0f / 6.0f) * p->strength,0.0f);
    for (i = 0; i < 12; ++i) {
        sp = &s->spokes[i];
        sp->angle = i * (6.2831853f + 0.52359879f * (math_random_float() - 0.5f)) / 12.0f;
        size = (10.0f + 0.5f * p->strength) * (0.3f + 0.1f * math_random_float());
        for (j = 0; j < 4; ++j) {
            pt = &sp->points[j];
            pt->pos[3] = 1.0f;
            pt->phase = 6.2831853f * math_random_float();
            switch (j) {
            case 0: default:
                pt->alpha = 0.0f;
                pt->amplitude = 0.0f;
                pt->pos[1] = p->level - 2.5f;
                pt->radius = 0.05f * size;
                break;
            case 1:
                pt->alpha = 1.0f;
                pt->amplitude = 0.75f + 0.25f * math_random_float();
                pt->pos[1] = p->level - 2.5f;
                pt->radius = 0.2f * size;
                break;
            case 2:
                pt->alpha = 1.0f;
                pt->amplitude = 0.4f + 0.2f * math_random_float();
                pt->pos[1] = p->level;
                pt->radius = 1.2f * size;
                break;
            case 3:
                pt->alpha = 0.0f;
                pt->amplitude = 0.0f;
                pt->pos[1] = p->level;
                pt->radius = 1.5f * size;
                break;
            }
        }
    }
}

void effect_drip_update_splash(State_2ff7e0 *s, Params_2ff7e0 *p)
{
    int i;
    Spoke *sp;
    int j;
    Point *pt;
    float x, z;
    for (i = 0; i < 12; ++i) {
        sp = &s->spokes[i];
        x = math_sin(sp->angle);
        z = math_cos(sp->angle);
        for (j = 0; j < 4; ++j) {
            pt = &sp->points[j];
            pt->radius += 0.25f * (3.4f + 0.15f * j) * s->velocity * frame_get_seconds();
            if (pt->radius < 0.0f) pt->radius = 0.0f;
            if (pt->alpha != 0.0f) {
                pt->alpha = 2.5f * (1.6f - s->age);
                if (s->age < 0.5f) pt->alpha = 1.0f;
                else if (s->age < 5.0f) pt->alpha = (5.0f - s->age) / 4.5f;
                else pt->alpha = 0.0f;
            }
            pt->pos[0] = s->origin[0] + pt->radius * x;
            pt->pos[2] = s->origin[2] + pt->radius * z;
            pt->u = 288.0f + 31.0f * (x * pt->amplitude * (0.8f + 0.2f * math_sin(pt->phase)));
            pt->u *= 1.0f/512;
            pt->v = 160.0f + 31.0f * (z * pt->amplitude * (0.8f + 0.2f * math_cos(pt->phase)));
            pt->v *= 1.0f/512;
        }
    }
    s->velocity += -400.0f * frame_get_seconds();
    if (s->velocity < -1.5f) s->velocity = -1.5f;
    s->age += frame_get_seconds();
}

QuadView *effect_drip_draw_splash(int mode,Mesh *mesh,Limit *limit,QuadView *out)
{
    QuadView *start,*tag;
    int visible=0;
    int i;
    float pos[4],screen[4];
    start=out;
    out[0].tag[0]=0x2000000000000001ULL;
    out[0].tag[1]=0xeeeeeeeeULL;
    out[1].tag[0]=0x1ff001fffULL;
    out[1].tag[1]=8;
    if(mode) out[2].tag[0]=0x8000000048ULL;
    else out[2].tag[0]=0x1000000044ULL;
    out[2].tag[1]=0x42;
    tag=out+3;
    tag->tag[0]=0x302e400000008000ULL;
    tag->tag[1]=0x421;
    out+=4;
    for(i=0;i<12;i++){
        Section *a=&mesh->section[i], *b;
        int j,clip;
        if(i!=11) b=&mesh->section[i+1];
        else b=&mesh->section[0];
        for(j=0,clip=6;j<8;j++,clip<<=1){
            Vertex *v;
            int r,g,blue,alpha;
            if(j&1) v=&b->point[j>>1];
            else v=&a->point[j>>1];
            if(mode){
                r=60;
                g=40;
                blue=30;
                alpha=40.0f*(1.2f*v->opacity-0.2f);
                if(alpha<0) alpha=0;
            }else{
                r=0.8f*limit->flags;
                g=10;
                blue=10;
                alpha=50.0f*v->opacity;
            }
            out[0].xyz[0]=r;
            out[0].xyz[1]=g;
            out[0].xyz[2]=blue;
            out[0].xyz[3]=alpha;
            out[1].stq[0]=v->s;
            out[1].stq[1]=v->t;
            out[1].stq[2]=1.0f;
            if(mode) sceVu0CopyVector(pos,v->pos);
            else{
                float scale=1.3f*(3.0f-(j>>1))/3.0f;
                pos[0]=mesh->center[0]+scale*(v->pos[0]-mesh->center[0]);
                pos[1]=v->pos[1];
                pos[2]=mesh->center[2]+scale*(v->pos[2]-mesh->center[2]);
                pos[3]=1.0f;
            }
            sceVu0ApplyMatrix(screen,mesh->projection,pos);
            if(screen[3]<50.0f || screen[2]<=50.0f) clip|=1;
            sceVu0ScaleVectorXYZ(screen,screen,1.0f/screen[3]);
            if(screen[0]<500.0f || screen[0]>3596.0f ||
               screen[1]<500.0f || screen[1]>3596.0f) clip|=1;
            sceVu0FTOI4Vector(out[2].xyz,screen);
            if(clip&7) out[2].xyz[3]=0x8800;
            else{
                out[2].xyz[3]=0x800;
                visible=1;
            }
            out+=3;
        }
    }
    tag->words[0]|=((int)((char *)out-(char *)tag)/16-1)/3;
    if(visible) return out;
    out=start;
    return out;
}
