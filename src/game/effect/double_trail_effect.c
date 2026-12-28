/* effect/double_trail_effect: 0x002fbb10 to 0x002fc3a0. The grouping is likely. */

#include "game/effect/double_trail_effect.h"
#include "game/main/frame_time.h"
#include "game/stage/scene_environment.h"

typedef struct Trail Trail;
typedef struct Point Point;
typedef struct List List;
typedef struct View View;

#define MIX(n) (u*src->a[n]+v*src->b[n])

typedef struct Node {
    char fields[0x1c];
    struct Node *next, *previous;
    float scale;
    short state;
    char reserved[6];
} Node;
typedef struct {
    Node entries[12];
    float scale, step;
    int flags[2];
    Node *first, *last;
} State;
/* Inferred double trail emitter. Even and odd points start with opposite
   offsets. Random jitter has zero amplitude but the calls remain. */
/* Doubly linked node removal and append. The input node belongs to the source list. */
/* Linked strip points. The two observed draw passes use modes 0 and 1. */
struct Point {
    float pos[4];
    float fields[3];
    Point *next;
    Point *prev;
    float distance;
    short index;
    short flags;
    float opacity;
};
struct List {
    Point *first;
    Point *last;
};
struct Trail {
    Point pool[12];
    float blend;
    float timer;
    List active;
    List free;
    int fields[2];
};
typedef struct { char data[0x140]; float ground,fields[3]; Trail trails[2]; } Effect;
typedef struct { float *a,*b; float duration; } Source;
typedef struct { float x, y; } Point_2fc180;
typedef struct {
    char pad0[0x250];
    Point *node;
} Obj;
typedef struct {
    unsigned char unknown[0x260];
} Slot;
struct View {
    float fields[12];
    float projection[16];
    char reserved70[0xe0];
    Slot slots[2];
};
typedef struct { char work[0x248]; Point *head; } Trail_2fc3a0;
typedef union {
    unsigned long long tag[2];
    unsigned words[4];
    float stq[4];
    int xyz[4];
} Quad;

extern void sceVu0ApplyMatrix(float *,float *,float *);
extern void sceVu0FTOI4Vector(int *,float *);
extern void sceVu0ScaleVectorXYZ(float *,float *,float);
extern unsigned char **effect_packet_open(int, int, int);
extern float math_random_float(void);
extern void camera_get_position(void *);
extern float *water_get_surface_height(void *);
extern void effect_get_flashlight(void *);
extern void effect_double_trail_init_stream(State *s, int level, float step);
extern void effect_double_trail_update(Effect *e,Source *src);
extern int effect_double_trail_is_below_ground(Trail *s, Point_2fc180 **b, float threshold);
extern void effect_double_trail_spawn_point(Trail *t, Source *unused2);
extern void effect_double_trail_move_point(Point *entry, List *dest, List *src);
extern void effect_double_trail_draw(View *entity);
extern Quad *effect_double_trail_draw_stream(Trail_2fc3a0 *trail, View *view, Quad *out, int mode);

int effect_double_trail_step(unsigned int state, char *args) {
    register unsigned char *a0 = (unsigned char *)state;
    register char *a1 = args + 0x10;
    float *p;

    camera_get_position(a0 + 0x20);
    scene_get_world_screen_matrix(a0 + 0x30);
    scene_get_view_matrix(a0 + 0x70);
    scene_get_screen_matrix(a0 + 0xB0);
    effect_get_flashlight(a0 + 0xF0);
    p = water_get_surface_height(a0 + 0x20);
    if (p == 0) {
        *(float *)(a0 + 0x140) = 0.0f;
    } else {
        *(float *)(a0 + 0x140) = *p;
    }
    switch (a0[0x10]) {
        case 0:
            effect_double_trail_init((int)((char *)a0), (int)a1);
            a0[0x10]++;
            break;
    }
    effect_double_trail_update((Effect *)((char *)a0), (Source *)a1);
    effect_double_trail_draw((View *)((char *)a0));
    return 1;
}

void effect_double_trail_init(int arg0,int arg1)
{
    int iVar1;
    int iVar2;

    iVar2 = 0;
    iVar1 = 0;
    do {
        effect_double_trail_init_stream((State *)(arg0 + iVar2 + 0x150),iVar1,*(float *)(arg1 + 8));
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + 0x260;
    } while (iVar1 < 2);
}

void effect_double_trail_init_stream(State *s, int level, float step)
{
    int i;
    s->scale = 0.35f + 0.3f * (float)level;
    s->step = 0.001f + step;
    s->flags[0] = 0;
    s->flags[1] = 0;
    s->first = &s->entries[0];
    s->last = &s->entries[11];
    for (i = 0; i < 12; ++i) {
        Node *node = &s->entries[i];
        node->scale = 1.301f;
        node->state = 0;
        switch (i) {
        case 0:
            node->next = node + 1;
            node->previous = 0;
            break;
        case 11:
            node->next = 0;
            node->previous = node - 1;
            break;
        default:
            node->next = node + 1;
            node->previous = node - 1;
            break;
        }
    }
}

void effect_double_trail_update(Effect *e,Source *src)
{
    int i;
    for(i=0;i<2;i++){
        Trail *t=&e->trails[i];
        Point *p;
        t->timer+=frame_get_seconds();
        if(effect_double_trail_is_below_ground(t,(Point_2fc180 **)src,e->ground)) t->timer=0;
        p=t->active.first;
        while(p){
            if(p->distance>1.3f){
                Point *next=p->next;
                effect_double_trail_move_point(p,&t->free,&t->active);
                p=next;
            }else p=p->next;
        }
        if(t->timer<src->duration && t->timer!=0 && t->free.first &&
           (!t->active.last || t->active.last->distance> -0.13f))
            effect_double_trail_spawn_point(t,src);
        for(p=t->active.first;p;p=p->next){
            float u,v;
            if(p->index&1) u=0.35f+t->blend+0.0f*math_random_float();
            else u=t->blend-0.35f+0.0f*math_random_float();
            v=1.0f-u;
            if(p->distance<=0){
                p->pos[0]=MIX(0);
                p->pos[1]=MIX(1);
                p->pos[2]=MIX(2);
                p->pos[3]=1;
                p->fields[0]=MIX(3);
                p->fields[1]=MIX(4);
                p->fields[2]=MIX(5);
                if((p->index^i)&1) p->opacity=0.3f;
                else p->opacity=1;
            }else{
                p->pos[0]+=p->fields[0]*frame_get_seconds();
                p->pos[1]+=p->fields[1]*frame_get_seconds();
                p->pos[2]+=p->fields[2]*frame_get_seconds();
                p->fields[0]+=(-0.7f*p->fields[0])*frame_get_seconds();
                p->fields[1]+=(4900.0f+(-0.7f)*p->fields[1])*frame_get_seconds();
                p->fields[2]+=(-0.7f*p->fields[2])*frame_get_seconds();
                if(p->pos[1]>e->ground){
                    p->pos[1]=0.5f+e->ground;
                    p->fields[1]=0;
                    p->fields[0]*=0.7f;
                    p->fields[2]*=0.7f;
                    p->opacity-=0.2f;
                    if(p->opacity<0) p->opacity=0;
                }
            }
            p->distance+=frame_get_seconds();
        }
    }
}

int effect_double_trail_is_below_ground(Trail *s, Point_2fc180 **b, float threshold)
{
    float t = s->blend;
    float y = t * b[0]->y + (1.0f - t) * b[1]->y;
    if (y > threshold) return 1;
    return 0;
}

void effect_double_trail_spawn_point(Trail *t, Source *unused2) {
    Point *n;
    float v;
    n = t->free.first;
    effect_double_trail_move_point(n, &t->active, &t->free);
    if (n->prev != 0) {
        n->index = (n->prev->index + 1) & 0xF;
    } else {
        n->index = 0;
    }
    if (n->prev == 0) {
        n->distance = 0.0f;
    } else {
        v = n->prev->distance - 0.13f;
        n->distance = v;
        if (v > 0.0f) {
            n->distance = -0.001f;
        }
    }
    n->flags = 0;
    n->opacity = 1.0f;
}

void effect_double_trail_move_point(Point *entry, List *dest, List *src)
{
    if (entry->prev) {
        entry->prev->next = entry->next;
    } else {
        src->first = entry->next;
    }
    if (entry->next) {
        entry->next->prev = entry->prev;
    } else {
        src->last = entry->prev;
    }
    entry->next = 0;
    entry->prev = dest->last;
    if (dest->last) {
        dest->last->next = entry;
    } else {
        dest->first = entry;
    }
    dest->last = entry;
}

void effect_double_trail_draw(View *entity)
{
    int index;
    unsigned char **buffer;
    Slot *slot;
    int offset;
    unsigned char *cursor;

    buffer = effect_packet_open(1, 8, 0);
    cursor = *buffer;
    index = 0;
    offset = 0;
    do {
        slot = (Slot *)((unsigned char *)entity + offset + 0x150);
        cursor = (unsigned char *)effect_double_trail_draw_stream((Trail_2fc3a0 *)slot, entity, (Quad *)cursor, 0);
        cursor = (unsigned char *)effect_double_trail_draw_stream((Trail_2fc3a0 *)slot, entity, (Quad *)cursor, 1);
        ++index;
        offset += sizeof(Slot);
    } while (index < 2);
    *buffer = cursor;
}

Quad *effect_double_trail_draw_stream(Trail_2fc3a0 *trail, View *view, Quad *out, int mode)
{
    Point *p;
    int clip;
    Quad *tag,*start=out;
    int visible=0;
    float alpha,color;
    float screen[4];
    out->tag[0]=0x2000000000000001ULL;
    out->tag[1]=0xeeeeeeeeULL;
    out++;
    switch(mode){
    case 0:
        out[0].tag[0]=0x3f3003ff;
        out[0].tag[1]=8;
        out[1].tag[0]=0x8000000048ULL;
        out[1].tag[1]=0x42;
        out+=2;
        break;
    case 1:
        out[0].tag[0]=0x1f6003ff;
        out[0].tag[1]=8;
        out[1].tag[0]=0x8000000058ULL;
        out[1].tag[1]=0x42;
        out+=2;
        break;
    }
    tag=out;
    out->tag[0]=0x302e400000008000ULL;
    out->tag[1]=0x421;
    out++;
    clip=6;
    for(p=trail->head;p;p=p->next){
        sceVu0ApplyMatrix(screen,view->projection,p->pos);
        if(screen[3]<200.0f || screen[2]<=0.0f) clip|=1;
        sceVu0ScaleVectorXYZ(screen,screen,1.0f/screen[3]);
        if(screen[0]<500.0f || screen[0]>3596.0f ||
           screen[1]<500.0f || screen[1]>3596.0f) clip|=1;
        switch(mode){
        case 0: alpha=80.0f; color=0.0f; break;
        case 1: color=80.0f; alpha=128.0f; break;
        }
        out[0].words[0]=color;
        out[0].words[1]=0.94f*color;
        out[0].words[2]=0.87f*color;
        out[0].words[3]=alpha*p->opacity;
        switch(mode){
        case 0:
            if(p->index&1) out[1].stq[0]=(1.0f/512)*(62.0f-8.0f*math_random_float());
            else out[1].stq[0]=(1.0f/512)*(2.0f+8.0f*math_random_float());
            out[1].stq[1]=0.13972357f*p->distance;
            break;
        case 1:
            if(p->index&1) out[1].stq[0]=92.0f/512;
            else out[1].stq[0]=2.0f/512;
            out[1].stq[1]=0.03125f+50.0f*p->index/4.0f/512.0f;
            break;
        }
        out[1].stq[2]=1.0f;
        sceVu0FTOI4Vector(out[2].xyz,screen);
        if(clip&7) out[2].xyz[3]=0x8800;
        else{
            visible=1;
            out[2].xyz[3]=0x800;
        }
        out+=3;
        clip<<=1;
    }
    tag->words[0]|=((int)((char *)out-(char *)tag)/16-1)/3;
    out=visible?out:start;
    return out;
}
