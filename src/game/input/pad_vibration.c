/* input/pad_vibration: 0x0013b520 to 0x0013cd20. The grouping is likely. */

#include "game/input/pad_vibration.h"
#include "game/main/frame_time.h"

typedef struct Obj0 Obj0;
typedef struct Node Node;
typedef struct Pool Pool;
typedef struct Context Context;
typedef struct Set Set;
typedef struct List List;
typedef struct Pair Pair;
typedef struct SubObj SubObj;
typedef struct State2 State2;

/* Inferred animation slot pool and two keyframe encodings.
   Several earlier helpers preserve registers used by the caller. */
typedef struct Key_13bb50 { float time; int fields[2]; struct Key_13bb50 *next; } Key_13bb50;
typedef struct { float time, value; } Sample;
typedef struct {
    union { int offset; Key_13bb50 *head; } data;
    unsigned count;
    unsigned short kind,a,b,mode;
} Entry_13bb50;
/* Linked pool, tentative field types and template address. */
/* The ring contains indexed animation commands. */
struct Node {
    Node *prev;
    Node *next;
    int active;
    int work[3];
    float end;
    float rate;
    Entry_13bb50 *entry;
    union { Key_13bb50 *head; Sample *samples; } data;
};
struct Obj0 {
    char reserved0[8];
    Node *head;
    char reservedc[808];
    char events;
    char reserved335[0x4cf];
    float f804;
};
struct Pair {
    float key;
    unsigned char f4;
    unsigned char f5;
    unsigned char pad6[2];
};
typedef struct { int type; unsigned count; } Header;
struct SubObj {
    Header *head;
    Pair *entries;
};
typedef struct {
    unsigned char pad0[0x14];
    float f14;
    unsigned char pad18[0x4];
    float f1c;
    SubObj sub;
} Obj1;
typedef struct {
    unsigned char pad0[0x5];
    unsigned char f5;
    unsigned char pad6[2];
} Key;
typedef struct {
    int f0;
    Key *keys;
} Track;
typedef struct {
    float f0;
    unsigned char f4;
    unsigned char f5;
    unsigned char pad6[0x6];
    int fc;
} Res;
typedef struct {
    unsigned char pad0[0x14];
    float f14;
    unsigned char pad18[0x4];
    float f1c;
    unsigned char f20[1];
} Obj1_13b900;
struct Pool {
    Node *active;
    Node *free;
    unsigned int count;
    Node nodes[20];
};
typedef union {
    struct { int id, action; float time; } event;
    float values[3];
} Command;
typedef struct {
    unsigned write, read, used, capacity;
    Command records[1];
} CommandQueue_13cba0;
struct Context {
    char reserved00[0x8];
    Pool pool;
    CommandQueue_13cba0 commands;
};
struct Set {
    unsigned char data[20];
    unsigned int count;
    int fields[2];
    Entry_13bb50 entries[1];
};
struct List {
    Node *tail;
    Node *node;
    int count;
};
typedef struct { char pad[12]; int data[2]; int enabled; char rest[16]; } S;
/* Check the animation set's entry offsets, encodings and sample counts. */
typedef struct {
    int offset;
    unsigned samples;
    unsigned short kind, a, b, mode;
} Entry_13c5f0;
typedef struct { int header[5]; unsigned count; int reserved[2]; Entry_13c5f0 entries[1]; } Set_13c5f0;
typedef struct {
    float time;
    unsigned char value;
    char reserved[3];
} Key_13c6f0;
/* Interpolate the byte values of adjacent keys with distinct times. */
typedef struct Key_13c790 {
    float time;
    unsigned char value;
    char reserved[7];
    const struct Key_13c790 *next;
} Key_13c790;
typedef struct Node_13c8c0 { float t; int x; void *value; struct Node_13c8c0 *next; } Node_13c8c0;
typedef struct { int x; Node_13c8c0 *head; } List_13c8c0;
typedef struct CommandQueue CommandQueue;
typedef struct {
    int active;
    float time;
    List pool;
    unsigned char data[0x320];
} Header_13c900;
/* Per-frame animation update clears the four queued status words. */
struct State2 {
    Header_13c900 header;
    unsigned char commands[1216];
    char reserved7f4[0x10];
    int pending[4];
};
typedef struct {
    unsigned write, read, used, capacity;
    Command records[];
} CommandQueue_13ca30;
/* State offsets align with the four per-channel rates and pending words. */
typedef struct {
    int active;
    float time;
    unsigned char context[0x32c], commands[0x4c0];
    float rate[4];
    int pending[4];
} State_13cc40;

extern void pad_vibration_update_nodes(Obj0 *state);
extern void pad_vibration_apply_switch_keys(Obj0 *o0, Obj1 *o1);
extern void pad_vibration_apply_switch_list(Obj0 *o0, Obj1_13b900 *o1);
static void pad_vibration_set_scale(float *p, int i, float x);
static float pad_vibration_get_time_step(float *p);
static void pad_vibration_set_time_step(float *p, float x);
extern unsigned short pad_vibration_node_get_kind(unsigned char * object0);
static Node *pad_vibration_find_tag_a(Pool *pool,int x);
static Node *pad_vibration_find_tag_b(Pool *pool,int x);
extern void pad_vibration_reset_pool(Pool *pool);
static Node *pad_vibration_alloc_node(Pool *pool);
extern void pad_vibration_free_node(List *list, Node *node);
static void pad_vibration_add_active_node(Pool *pool,Node *node);
static void pad_vibration_unlink_node(List *list, Node *node);
static int pad_vibration_node_get_index(Pool *pool,Node *node);
extern int *pad_vibration_get_node(S *p,int i);
static unsigned pad_vibration_count_free_nodes(Pool *pool);
extern int pad_vibration_load_set(Context *ctx,int *ids,Set *set,float rate);
extern int pad_vibration_validate_set(Set_13c5f0 *set);
extern float pad_vibration_lerp_array_level(const Key_13c6f0 *key, float time);
extern float pad_vibration_lerp_list_level(const Key_13c790 *key, float time);
static int pad_vibration_find_next_key(SubObj *d,float t);
static int pad_vibration_find_next_key(SubObj *d,float t);
extern int pad_vibration_find_current_key(SubObj *p,float t);
extern void *pad_vibration_find_list_key(List_13c8c0 *list,float t);
extern void pad_vibration_run_commands(State2 *state);
extern int pad_vibration_queue_command(CommandQueue_13ca30 *queue, int id, int action, float time);
extern int pad_vibration_queue_push(CommandQueue_13ca30 *queue, const volatile Command *command);
extern int pad_vibration_queue_pop(CommandQueue_13ca30 *queue, Command *command);
extern Command pad_vibration_empty_command;
extern const Node pad_vibration_empty_node;

static Node *pad_vibration_find_tag_a(Pool *pool,int x)
{
    Node *p=pool->active;
    if(p) do {
        if(p->entry->a==x) break;
        p=p->next;
    }while(p);
    return p;
}

static Node *pad_vibration_find_tag_b(Pool *pool,int x)
{
    Node *p=pool->active;
    if(p) do {
        if(p->entry->b==x) break;
        p=p->next;
    }while(p);
    return p;
}

static Node *pad_vibration_alloc_node(Pool *pool)
{
    Node *node=pool->free,*result=0;
    if(node){
        pool->free=node->next;
        pool->free->prev=0;
        *node=pad_vibration_empty_node;
        result=node;
    }
    return result;
}

static void pad_vibration_add_active_node(Pool *pool,Node *node)
{
    if(pool->active){
        node->next=pool->active;
        node->next->prev=node;
        pool->active=node;
    }else pool->active=node;
    pool->count++;
}

static int pad_vibration_node_get_index(Pool *pool,Node *node)
{
    int index=node-pool->nodes;
    if(index<0){
        unsigned inRange=(unsigned)index<20;
        if(!inRange) index=-1;
    }
    return index;
}

static unsigned pad_vibration_count_free_nodes(Pool *pool)
{
    return 20-pool->count;
}

int pad_vibration_load_set(Context *ctx,int *ids,Set *set,float rate)
{
    int result=0;
    Pool *pool=&ctx->pool;
    if(!pad_vibration_validate_set((Set_13c5f0 *)set) && pad_vibration_count_free_nodes(pool)>=set->count){
        int allowed=1;
        Entry_13bb50 *e=set->entries;
        unsigned i;
        switch(e->mode){
        case 1:
            if(pad_vibration_find_tag_b(pool,e->b)) allowed=0;
            break;
        case 2:
            if(pad_vibration_find_tag_a(pool,e->a)) allowed=0;
            break;
        case 3:
            if(pad_vibration_find_tag_b(pool,e->b) || pad_vibration_find_tag_a(pool,e->a)) allowed=0;
            break;
        case 4:
            if(pad_vibration_find_tag_b(pool,e->b) && pad_vibration_find_tag_a(pool,e->a)) allowed=0;
            break;
        case 0: break;
        }
        if(allowed){
            switch(e->kind){
            case 0: case 1:
                for(i=0;i<set->count;i++,e++){
                    Node *n=pad_vibration_alloc_node(pool);
                    n->active=1;
                    n->rate=rate;
                    n->entry=e;
                    n->data.samples=(Sample *)((char *)set+e->data.offset);
                    n->end=n->data.samples[n->entry->count-1].time;
                    if(ids) ids[i]=pad_vibration_node_get_index(pool,n);
                    pad_vibration_add_active_node(pool,n);
                }
                break;
            case 2: case 3:
                for(i=0;i<set->count;i++,e++){
                    Key_13bb50 *k;
                    Node *n=pad_vibration_alloc_node(pool);
                    n->active=1;
                    n->rate=rate;
                    n->entry=e;
                    n->data.head=e->data.head;
                    k=n->data.head;
                    while(k->next) k=k->next;
                    n->end=k->time;
                    if(ids) ids[i]=pad_vibration_node_get_index(pool,n);
                    pad_vibration_add_active_node(pool,n);
                }
                break;
            }
            result=1;
        }
    }
    return result;
}

void pad_vibration_update_nodes(Obj0 *state)
{
    extern int pad_vibration_node_get_kind(Node *);
    char *events;
    Node **head;
    Node *node;
    int index;

    head = &state->head;
    node = state->head;
    events = &state->events;
    if (node) {
        do {
            index = pad_vibration_node_get_index((Pool *)head, node);
            switch (pad_vibration_node_get_state((int *)node)) {
            case 2:
                switch (pad_vibration_node_get_kind(node)) {
                case 0:
                    pad_vibration_apply_switch_keys(state, (Obj1 *)node);
                    break;
                case 1:
                    pad_vibration_apply_level_keys((unsigned char *)state, (unsigned char *)node);
                    break;
                case 2:
                    pad_vibration_apply_switch_list(state, (Obj1_13b900 *)node);
                    break;
                case 3:
                    pad_vibration_apply_level_list((int)state, (int)node);
                    break;
                }
                pad_vibration_queue_command((CommandQueue_13ca30 *)events, index, 2, 0.0f);
                if (pad_vibration_node_is_finished((float *)node)) {
                    switch (pad_vibration_node_get_kind(node)) {
                    case 0:
                    case 1:
                        pad_vibration_queue_command((CommandQueue_13ca30 *)events, index, 1, 0.0f);
                        break;
                    case 2:
                    case 3:
                        pad_vibration_queue_command((CommandQueue_13ca30 *)events, index, 6, 0.0f);
                        pad_vibration_queue_command((CommandQueue_13ca30 *)events, index, 3, 0.0f);
                        break;
                    }
                }
                break;
            case 1:
            case 3:
            case 0:
            default:
                break;
            }
            node = node->next;
        } while (node);
    }
}

void pad_vibration_apply_switch_keys(Obj0 *o0, Obj1 *o1)
{
    float t = o1->f14;
    SubObj *sub = &o1->sub;
    int i0 = pad_vibration_find_current_key(sub, t);
    int i1 = pad_vibration_find_next_key(sub, t);
    if (i0 != -1 && i1 != -1) {
        Pair *e = &sub->entries[i0];
        unsigned val = 0;
        unsigned active;
        if (e->f5) {
            val = e->f4 ? 1u : 0u;
        } else {
            float start = e->key;
            float end = start + pad_vibration_get_time_step((float *)o0);
            if (start <= t && t < end)
                val = e->f4 ? 1u : 0u;
        }
        active = 0;
        if (!(o1->f1c <= 0.0f))
            active = 1;
        val *= active;
        o0->f804 += (float)val;
    }
}

void pad_vibration_apply_level_keys(unsigned char *arg0, unsigned char *arg1) {
    float t = *(float *)(arg1 + 0x14);
    Track *tr = (Track *)(arg1 + 0x20);
    int i0 = pad_vibration_find_current_key((SubObj *)tr, t);
    int i1 = pad_vibration_find_next_key((SubObj *)tr, t);
    if (i0 != -1 && i1 != -1) {
        float val = 0.0f;
        Key *k = &tr->keys[i0];
        if (k->f5 != 0) {
            val = pad_vibration_lerp_array_level((const Key_13c6f0 *)k, t);
        }
        *(float *)(arg0 + 0x808) += val * *(float *)(arg1 + 0x1C);
    }
}

void pad_vibration_apply_switch_list(Obj0 *o0, Obj1_13b900 *o1)
{
    float t = o1->f14;
    Res *r;
    unsigned val;
    r = (Res *)pad_vibration_find_list_key((List_13c8c0 *)o1->f20, t);
    if (r != 0 && r->fc != 0) {
        unsigned active;
        val = 0;
        if (r->f5) {
            val = r->f4 ? 1u : 0u;
        } else {
            float start = r->f0;
            float end = start + pad_vibration_get_time_step((float *)o0);
            if (start <= t && t < end)
                val = r->f4 ? 1u : 0u;
        }
        active = 0;
        if (!(o1->f1c <= 0.0f))
            active = 1;
        val *= active;
        o0->f804 += (float)val;
    }
}

void pad_vibration_apply_level_list(int arg0,int arg1)
{
    int lVar1;
    float fVar2;
    float fVar3;

    fVar3 = *(float *)((int)arg1 + 0x14);
    lVar1 = (int)pad_vibration_find_list_key((List_13c8c0 *)((int)((int)arg1 + 0x20)),fVar3);
    if ((lVar1 != 0) && (*(int *)((int)lVar1 + 0xc) != 0)) {
        fVar2 = 0.0f;
        if (*(unsigned char *)((int)lVar1 + 5) != '\0') {
            fVar2 = pad_vibration_lerp_list_level((const Key_13c790 *)lVar1,fVar3);
        }
        *(float *)((int)arg0 + 0x808) =
                  *(float *)((int)arg0 + 0x808) + fVar2 * *(float *)((int)arg1 + 0x1c);
    }
}

static void pad_vibration_set_scale(float *p, int i, float x) { p[509 + i] = x; }

static float pad_vibration_get_time_step(float *p) { return p[1]; }

/* Signature provisional. */ static void pad_vibration_set_time_step(float *p, float x) { p[1] = x; }

int pad_vibration_node_is_finished(float *p) { int r=0; if (!(p[5] <= p[6])) r=1; return r; }

/* Field types and callback signatures are inferred from register use. */

unsigned short pad_vibration_node_get_kind(unsigned char * object0)
{
    unsigned char * value0;
    unsigned short value1;

    value0 = *(unsigned char * *)(object0 + 0x20);
    value1 = *(unsigned short *)(value0 + 8);
    return value1;
}

/* Signature provisional. */ int pad_vibration_node_get_state(int *p) { return p[4]; }

/* Signature provisional. */ void pad_vibration_node_set_state(int *p, int x) { p[4] = x; }

void pad_vibration_node_add_time(float *p, float x) { p[5] += x; }

/* Signature provisional. */ void pad_vibration_node_set_time(float *p, float x) { p[5] = x; }

/* Signature provisional. */ void pad_vibration_node_set_strength(float *p, float x) { p[7] = x; }

void pad_vibration_reset_pool(Pool *pool)
{
    unsigned i;
    pool->nodes[0] = pad_vibration_empty_node;
    pool->nodes[0].prev = 0;
    pool->nodes[0].next = &pool->nodes[1];
    for (i = 1; i < 20; ++i) {
        pool->nodes[i] = pad_vibration_empty_node;
        pool->nodes[i].prev = &pool->nodes[i-1];
        pool->nodes[i].next = &pool->nodes[i+1];
    }
    pool->nodes[i-1].next = 0;
    pool->active = 0;
    pool->free = pool->nodes;
    pool->count = 0;
}

void pad_vibration_free_node(List *list, Node *node)
{
    *node = pad_vibration_empty_node;
    node->next = list->node;
    if (list->node)
        list->node->prev = node;
    list->node = node;
}

static void pad_vibration_unlink_node(List *list, Node *node)
{
    if (node->prev != 0)
        node->prev->next = node->next;
    else
        list->tail = node->next;
    if (node->next != 0)
        node->next->prev = node->prev;
    --list->count;
}

int *pad_vibration_get_node(S *p,int i) { int *r=0; if (0<=i && (unsigned)i<20 && p[i].enabled) r=p[i].data; return r; }

int pad_vibration_validate_set(Set_13c5f0 *set)
{
    int failures = pad_vibration_validate_header((int *)set);
    if (failures == 0) {
        unsigned index;
        Entry_13c5f0 *entry = set->entries;
        for (index = 0; index < set->count; ++index, ++entry) {
            unsigned short kind;
            if (entry->offset == 0)
                ++failures;
            kind = entry->kind;
            switch (kind) {
            default:
                ++failures;
                break;
            case 0:
            case 1:
            case 2:
            case 3:
                break;
            }
            if (entry->samples < 2)
                ++failures;
        }
    }
    return failures;
}

int pad_vibration_validate_header(int *p) { int n=0; if (!p) n++; if (p[4]!=1) n++; if (!p[5]) n++; return n; }

float pad_vibration_lerp_array_level(const Key_13c6f0 *key, float time)
{
    float start = key[0].time;
    unsigned endValue = key[1].value;
    float weight = (time - start) / (key[1].time - start);
    float end = (float)endValue * weight;
    return end + (float)(unsigned)key[0].value * (1.0f - weight);
}

float pad_vibration_lerp_list_level(const Key_13c790 *key, float time)
{
    float start = key->time;
    unsigned endValue = key->next->value;
    float weight = (time - start) / (key->next->time - start);
    float end = (float)endValue * weight;
    return end + (float)(unsigned)key->value * (1.0f - weight);
}

static int pad_vibration_find_next_key(SubObj *d,float t)
{
    int result=-1;
    unsigned count=d->head->count;
    Pair *p=d->entries;
    unsigned i=0;
    if (i<count) {
        do {
            if (t<p->key) {
                result=i;
                break;
            }
            ++i;
            ++p;
        } while (i<count);
    }
    return result;
}

int pad_vibration_find_current_key(SubObj *p,float t) { int result=-1; int v=pad_vibration_find_next_key(p,t); if(v>0) result=v-1; return result; }

void *pad_vibration_find_list_key(List_13c8c0 *list,float t) { Node_13c8c0 *p=list->head; void *r=0; while (p) { if (t<p->t) {r=p->value; break;} p=p->next; } return r; }

/* SH3_RODATA 0x003bda80 */
void pad_vibration_run_commands(State2 *state)
{
    Command command;
    List *pool = &state->header.pool;
    while (pad_vibration_queue_pop((CommandQueue_13ca30 *)state->commands, &command)) {
        Node *node = (Node *)pad_vibration_get_node((S *)pool, command.event.id);
        if (node != 0) {
            switch (command.event.action) {
            case 1:
                pad_vibration_unlink_node(pool, node);
                pad_vibration_free_node(pool, node);
                break;
            case 2:
                pad_vibration_node_add_time((float *)node, pad_vibration_get_time_step((float *)&state->header));
                break;
            case 3:
                pad_vibration_node_set_time((float *)node, command.event.time);
                break;
            case 4:
                pad_vibration_node_set_strength((float *)node, command.event.time);
                break;
            case 5:
                pad_vibration_node_set_state((int *)node, 2);
                break;
            case 6:
                pad_vibration_node_set_state((int *)node, 3);
                break;
            case 0:
                break;
            }
        }
    }
}

int pad_vibration_queue_command(CommandQueue_13ca30 *queue, int id, int action, float time)
{
    Command command = pad_vibration_empty_command;
    command.event.id = id;
    command.event.time = time;
    command.event.action = action;
    return pad_vibration_queue_push(queue, &command);
}

void FUN_0013ca90(int *p) { p[1]=0; p[0]=0; p[2]=0; }
 void pad_vibration_queue_init(int *p) { p[3]=100; FUN_0013ca90(p); }

#pragma divbyzerocheck on
int pad_vibration_queue_push(CommandQueue_13ca30 *queue, const volatile Command *command)
{
    Command *entry;
    float z, y, x;
    int result = 0;
    if (queue->used < queue->capacity) {
        unsigned offset = queue->write++ * sizeof(Command);
        entry = (Command *)(offset + (unsigned)queue + 16);
        x = command->values[0];
        y = command->values[1];
        z = command->values[2];
        entry->values[0] = x;
        entry->values[1] = y;
        entry->values[2] = z;
        queue->write %= queue->capacity;
        ++queue->used;
        result = 1;
    }
    return result;
}
#pragma divbyzerocheck reset

#pragma divbyzerocheck on
int pad_vibration_queue_pop(CommandQueue_13ca30 *queue, Command *command)
{
    const volatile Command *entry;
    float z, y, x;
    int result = 0;
    if (queue->used != 0) {
        unsigned offset = queue->read++ * sizeof(Command);
        entry = (const volatile Command *)(offset + (unsigned)queue + 16);
        x = entry->values[0];
        y = entry->values[1];
        z = entry->values[2];
        command->values[0] = x;
        command->values[1] = y;
        command->values[2] = z;
        queue->read %= queue->capacity;
        --queue->used;
        result = 1;
    }
    return result;
}
#pragma divbyzerocheck reset

int pad_vibration_start(Context *context, Set *set, float rate)
{
    int ids[64];
    int result;
    unsigned count = set->count;
    result = pad_vibration_load_set(context, ids, set, rate);
    if (result != 0) {
        while (count-- != 0)
            pad_vibration_queue_command((CommandQueue_13ca30 *)&context->commands, ids[count], 5, 0.0f);
    }
    return result;
}

void pad_vibration_stop_all(char *arg0)
{
    pad_vibration_reset_pool((Pool *)((arg0 + 8)));
}

void pad_vibration_init(State_13cc40 *state)
{
    unsigned index;
    state->active = 1;
    for (index = 0; index < 4; ++index)
        pad_vibration_set_scale((float *)state, index, 1.0f);
    pad_vibration_set_time_step((float *)state, frame_get_seconds());
    pad_vibration_queue_init((int *)state->commands);
    pad_vibration_reset_pool((Pool *)state->context);
    state->pending[0] = 0;
    state->pending[1] = 0;
    state->pending[2] = 0;
    state->pending[3] = 0;
}

void pad_vibration_update(State2 *state)
{
    pad_vibration_set_time_step((float *)state, frame_get_seconds());
    state->pending[0] = 0;
    state->pending[1] = 0;
    state->pending[2] = 0;
    state->pending[3] = 0;
    pad_vibration_update_nodes((Obj0 *)state);
    pad_vibration_run_commands(state);
}

void pad_vibration_set_motor_scale(float *p, int i, float x) { pad_vibration_set_scale(p, i, x); }

float pad_vibration_get_level(float *p, int i) { return p[i+513] * p[i+509]; }
