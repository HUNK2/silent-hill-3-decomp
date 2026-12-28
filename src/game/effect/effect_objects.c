/* effect/effect_objects: 0x001410c0 to 0x00142190. The grouping is well supported. */

#include "basic.h"
#include "game/effect/effect_objects.h"

typedef struct Manager Manager;
typedef struct Item Item;
typedef struct Outer Outer;
typedef struct Pool Pool;
typedef struct Queue22 Queue22;
typedef struct EntryPool EntryPool;
typedef struct N N;
typedef struct Entry Entry;
typedef struct List2 List2;
typedef struct Destination Destination;

#ifndef NULL
#define NULL ((void *)0)
#endif

/* Field meanings are provisional. The two tables hold 16-byte records. */
typedef struct {
    int unknown0[3];
    int flags;
} Record;
typedef struct {
    int unknown0;
    int record;
    int group;
} Node;
typedef struct {
    Node *node;
} Slot;
typedef struct {
    int unknown0[4];
} List;
struct Manager {
    Record *class_handlers;
    Record *class_work_buffers;
    int unknown8[2];
    List active;
    List pending;
    char reserved30[0x10];
    int active_40;
    int phase;
};
/* Field names are inferred from use. The list, pool and node layouts agree
 * with the matched routine at 0x00141a20. */
typedef struct {
    int (*start)(void *, int);
    int (*step)(void *, int);
    int (*finish)(void *, int);
    unsigned int flags;
} Type;
typedef struct {
    int f0;
    int argument;
    void *object;
    int fc;
} Record_141240;
typedef struct Node_141240 {
    int argument;
    int f4, f8;
    int *active;
    float time;
    struct Node_141240 *previous, *next;
} Node_141240;
typedef struct {
    unsigned int f0, f4;
    Node_141240 **buckets;
    unsigned int fc;
} List_141240;
struct Pool {
    unsigned int f0;
    unsigned int max;
    unsigned int count;
    unsigned int f0c;
    void *head;
};
typedef struct {
    Type *class_handlers;
    Record_141240 *class_work_buffers;
    int *class_step_order;
    unsigned int class_count;
    List_141240 list;
    Pool pool;
} State;
struct S { int a,b,c; unsigned int d; };
/* Silent Hill 3 (SLUS_206.22) — 100% RAW BYTE-FOR-BYTE MATCH
 * Function: effect_objects_clear_class_flags @ 0x001413f0 (32 bytes)
 * Compiler: mwcps2-3.0.3-020716 (-O4,p)
 * Matched by: Agent + Serpentine-27B v2.1 Hybrid
 * SHA256(.text): 4ea80ef59e008c097f34cd2477a8abcc019d6e0b6ffb72aca6c1aef5ff3fc713
 */

typedef unsigned long ulong;

typedef int bool;
struct Item {
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned int flags;
};
struct Outer {
    Item *class_handlers;
    unsigned int unused[2];
    unsigned int class_count;
};
/* Pool and node layouts are inferred from field offsets and stride. */
typedef struct Node_141460 Node_141460;
struct Node_141460 {
    Node_141460 *next;
    unsigned char unknown[60];
};
typedef struct {
    int state;
    unsigned capacity;
    unsigned unused;
    Node_141460 *nodes;
    Node_141460 *free;
    int unknown[2];
} Pool_141460;
typedef struct {
    unsigned tag, index, unknown;
    int *active;
} Info;
struct Entry {
    Info *info;
    int enabled;
    unsigned int f8;
    void *record;
    unsigned int f10;
    Entry *previous;
    Entry *next;
    int unknown;
};
struct List2 {
    unsigned int f0;
    unsigned int f4;
    Entry **buckets;
    Entry *head;
};
typedef struct Node22 {
    struct Node22 *next;
} Node22;
typedef union Node_141550 {
    union Node_141550 *next;
    __int128 blocks[4];
} Node_141550;
struct Queue22 {
    unsigned int count;
    unsigned int capacity;
    int count_8;
    unsigned int unknown;
    Node22 *head;
    Node_141550 *tail;
    Node_141550 *head_18;
};
struct EntryPool {
    Entry *entries;
    unsigned int count;
    Entry **buckets;
};
typedef struct Node_141ae0 { int size; struct Node_141ae0 *next; } Node_141ae0;
struct Destination {
    int entrySize;
    int reserved[2];
    Node_141ae0 *head;
};
typedef struct {
    unsigned class_handlers;
    Destination *class_work_buffers;
    unsigned pad[2];
    EntryPool list;
    int reserved;
    Pool infoPool;
} Manager_141670;
typedef struct Node_1416f0 { int a,b; void *value; char pad[12]; struct Node_1416f0 *next; } Node_1416f0;
typedef struct { int a,b; Node_1416f0 **heads; } Pool_1416f0;
typedef struct {
    int unknown, index;
    void *resource;
    void **resourceOutput;
} Request;
struct N {
    Request *request;
    int active;
    void *resource;
    int *status;
    char reserved10[0x4];
    N *prev;
    N *next;
};
typedef struct {
    int class_handlers;
    char *class_work_buffers;
    char reserved[8];
    int pool;
} State_141730;
 struct L { int a,b,c; N *head; };
typedef struct Link { int *kind; int reserved[4]; struct Link *prev,*next; } Link;
struct N_141ab0 { int a; struct N_141ab0 *next; };
 struct S_141ab0 { int a,b,c; struct N_141ab0 *p; };
typedef struct { int a, b, c; unsigned flags; } Slot_141c80;
typedef struct Node_141c80 {
    int *p0;
    int pad4;
    int pad8;
    int fC;
    int pad10;
    int pad14;
    struct Node_141c80 *next;
} Node_141c80;
typedef struct {
    Slot_141c80 *class_handlers;
    char *class_work_buffers;
    int class_step_order;
    int class_count;
    int f10;
    int pad14;
    Node_141c80 **lists;
    int pad1C;
    int f20;
} Obj;
typedef struct {
    int reserved[3];
    unsigned class_count;
    Entry *nodes;
    unsigned nodeCount;
    Entry **buckets;
    Entry *free;
} Pool_141db0;
typedef struct {
    unsigned reserved[3];
    unsigned flags;
} Entry_141e50;
typedef struct {
    Entry_141e50 *class_handlers;
    unsigned reserved[2];
    unsigned class_count;
    char pad[16];
    Queue22 context;
} Table;
typedef struct {
    unsigned reserved;
    unsigned index;
} Request_141e50;
typedef struct { int pad; int index; } Inner;
typedef struct { Inner *value; int enabled; char work[24]; } Entry_1420d0;
typedef struct { Entry_1420d0 *entries; unsigned count; } Pool_1420d0;
typedef struct {
    int class_handlers;
    char *class_work_buffers;
    char padding[8];
    Pool_1420d0 pool;
    char poolPadding[8];
    char state[4];
} Context;

extern void debug_printf(const char *, ...);
extern void *memset(void *, int, int);
extern int effect_objects_process_requests(Manager *manager);
extern int effect_objects_step_classes(State *state);
static void effect_objects_set_class_flags(struct S **p,int i,unsigned int x);
static void effect_objects_clear_class_flags(Outer *a0, s32 a1, u32 a2);
extern void effect_objects_clear_all_class_flags(Outer *outer, unsigned mask);
extern void effect_request_queue_reset(Pool_141460 *pool);
static int effect_pool_return_node(Pool *pool, void **entry);
static Node22 *effect_request_queue_take_free(Queue22 *q);
static int effect_request_queue_push(Queue22 *q, const Node_141550 *source);
static Entry *effect_objects_get_entry(EntryPool *pool, unsigned index);
extern void *effect_entry_list_get_id(Pool_1416f0 *p,int bucket,int index);
extern int effect_objects_create(State_141730 *state, Request *request);
static int effect_objects_find_oldest(int arg0,int arg1,unsigned arg2);
extern N *effect_entry_list_take_free(struct L *l);
extern int effect_entry_list_put_free(List2 *list, Entry *node);
extern int effect_entry_list_link(void **p,Link *node);
static int effect_entry_list_unlink(List2 *list, Entry *node);
extern int effect_objects_delete_entry(List2 *list, Pool *pool, void *destination, Entry *node);
extern struct N_141ab0 *effect_class_pool_take(struct S_141ab0 *s);
extern int effect_class_pool_put(Destination *pool,Node_141ae0 *node);
extern int effect_objects_delete_oldest(Manager_141670 *manager, int single, unsigned index);
extern int effect_objects_delete_class(Obj *o, int idx);
extern int effect_entry_list_reset(Pool_141db0 *pool);
extern const char effect_objects_class_overflow_text[];

static int effect_pool_return_node(Pool *pool, void **entry)
{
    int result = 0;
    if (pool->count < pool->max) {
        *entry = pool->head;
        pool->head = entry;
        ++pool->count;
        result = 1;
    }
    return result;
}

static int effect_entry_list_unlink(List2 *list, Entry *node)
{
    Entry **bucket = &list->buckets[node->info->index];
    if (node->previous) node->previous->next = node->next;
    else *bucket = node->next;
    if (node->next != 0) {
        node->next->previous = node->previous;
    }
    return 1;
}

int effect_objects_delete_entry(List2 *list, Pool *pool, void *destination, Entry *node)
{
    if (node->info->active) *node->info->active = 0;
    effect_pool_return_node(pool, (void **)node->info);
    effect_class_pool_put((Destination *)destination, (Node_141ae0 *)node->record);
    effect_entry_list_unlink(list, node);
    effect_entry_list_put_free(list, node);
    return 1;
}

static Entry *effect_objects_get_entry(EntryPool *pool, unsigned index)
{
    Entry *result = 0;
    if (index && index <= pool->count) {
        unsigned i = index - 1;
        if (pool->entries[i].enabled) result = pool->entries + i;
    }
    return result;
}

static int effect_objects_find_oldest(int arg0,int arg1,unsigned arg2)
{
    int iVar1;
    int uVar2;
    int iVar3;
    unsigned uVar4;
    unsigned uVar5;
    float fVar6;

    uVar5 = *(unsigned *)(arg0 + 0xc);
    fVar6 = 0.0f;
    uVar2 = 0;
    uVar4 = 0;
    if (arg1 != 0) {
        uVar4 = arg2;
        uVar5 = uVar4 + 1;
    }
    iVar3 = uVar4 << 2;
    if (uVar4 < uVar5) {
        do {
            for (iVar1 = *(int *)(*(int *)(arg0 + 0x18) + iVar3); iVar1 != 0;
                    iVar1 = *(int *)(iVar1 + 0x18)) {
                if (*(float *)(iVar1 + 0x10) >= fVar6) {
                    uVar2 = *(int *)(iVar1 + 8);
                    fVar6 = *(float *)(iVar1 + 0x10);
                }
            }
            uVar4 = uVar4 + 1;
            iVar3 = iVar3 + 4;
        } while (uVar4 < uVar5);
    }
    return uVar2;
}

int effect_objects_delete_oldest(Manager_141670 *manager, int single, unsigned index)
{
    int result = 0;
    unsigned selected = effect_objects_find_oldest((int)manager, single, index);
    if (selected) {
        Entry *node = effect_objects_get_entry(&manager->list, selected);
        Destination *destination = &manager->class_work_buffers[index];
        { int *active = node->info->active; if (active) *active = 0; }
        effect_pool_return_node(&manager->infoPool, (void **)node->info);
        effect_class_pool_put(destination, (Node_141ae0 *)node->record);
        effect_entry_list_unlink((List2 *)&manager->list, node);
        effect_entry_list_put_free((List2 *)&manager->list, node);
        result = 1;
    }
    return result;
}

/* Drain the pending list. Returns 1 if any node became active. */
int effect_objects_process_requests(Manager *manager)
{
    extern int effect_pool_return_node(List *, Node *);
    Node *node = 0;
    int changed = 0;
    List *active = &manager->active;

    while (effect_request_queue_pop((int *)&manager->pending, (int *)&node)) {
        if (manager->class_handlers[node->record].flags & 3) {
            effect_pool_return_node(&manager->pending, node);
        } else if (node->group) {
            Slot *slot = (Slot *)effect_objects_get_entry((EntryPool *)active, node->group);
            if (slot) {
                effect_pool_return_node(&manager->pending, slot->node);
                slot->node = node;
                changed = 1;
            } else {
                effect_pool_return_node(&manager->pending, node);
            }
        } else {
            int available = effect_entry_list_has_free((int *)active);
            int ready = effect_class_pool_has_free((int *)(&manager->class_work_buffers[node->record]));
            if (!available || !ready)
                effect_objects_delete_oldest((Manager_141670 *)manager, 1, node->record);
            if (effect_objects_create((State_141730 *)manager, (Request *)node))
                changed = 1;
            else
                effect_pool_return_node(&manager->pending, node);
        }
    }
    return changed;
}

/* Steps every node of each enabled type and releases the nodes that ended. */
int effect_objects_step_classes(State *state)
{
    unsigned int i;
    int result = 0;
    List_141240 *list = &state->list;

    for (i = 0; i < state->class_count; i++) {
        int index = state->class_step_order[i];
        Type *type = &state->class_handlers[index];
        Node_141240 *node = list->buckets[index];
        Record_141240 *record = &state->class_work_buffers[index];
        void *object = record->object;
        int argument = record->argument;

        if (object != 0 && node != 0 && (type->flags & 0xc) == 0) {
            if (type->start != 0)
                type->start(object, argument);
            while (node != 0) {
                Node_141240 *current = node;

                node = node->next;
                type->step(current->active, current->argument);
                current->time += 0.033333335f;
                if (*current->active == 0)
                    effect_objects_delete_entry((List2 *)list, &state->pool, (void *)record, (Entry *)current);
            }
            if (type->finish != 0)
                type->finish(object, argument);
            result = 1;
        }
    }
    return result;
}

 static void effect_objects_set_class_flags(struct S **p,int i,unsigned int x) { (*p)[i].d |= x; }

#define true 1
#define false 0
static void effect_objects_clear_class_flags(Outer *a0, s32 a1, u32 a2) {
    a0->class_handlers[a1].flags &= ~a2;
}
#undef true
#undef false

/* The verified helper leaves the loop registers live in this unit. */
void effect_objects_clear_all_class_flags(Outer *outer, unsigned mask)
{
    unsigned index = 1;

    while (index < outer->class_count) {
        effect_objects_clear_class_flags(outer, index, mask);
        ++index;
    }
}

void effect_request_queue_reset(Pool_141460 *pool)
{
    unsigned i;
    int offset;

    pool->state = 0;
    i = 0;
    offset = 0;
    pool->unused = pool->capacity;
    pool->free = pool->nodes;
    pool->unknown[0] = 0;
    pool->unknown[1] = 0;
    for (; i < pool->capacity; ++i) {
        Node_141460 *entry = (Node_141460 *)((char *)pool->nodes + offset);
        entry->next = &pool->nodes[i + 1];
        offset += sizeof(Node_141460);
    }
    pool->nodes[i - 1].next = 0;
}

#define true 1
#define false 0
static Node22 *effect_request_queue_take_free(Queue22 *q) {
    Node22 *ret = NULL;
    if (q->count_8 != 0) {
        Node22 *n = q->head;
        if (n != NULL) {
            q->head = n->next;
            n->next = NULL;
            q->count_8--;
            ret = n;
        }
    }
    return ret;
}
#undef true
#undef false

static int effect_request_queue_push(Queue22 *q, const Node_141550 *source)
{
    int result = 0;
    if (q->count < q->capacity) {
        Node_141550 *node = (Node_141550 *)effect_request_queue_take_free(q);
        if (node) {
            *node = *source;
            node->next = 0;
            if (q->tail)
                q->tail->next = node;
            q->tail = node;
            if (!q->head_18)
                q->head_18 = node;
            ++q->count;
            result = 1;
        }
    }
    return result;
}

/* Ghidra draft. Types, field offsets and prototypes are provisional. */

int effect_request_queue_pop(int *arg0,int *arg1)
{
    int uVar1;

    uVar1 = 0;
    if ((*arg0 != 0) && (arg0[6] != 0)) {
        *arg1 = arg0[6];
        if (arg0[6] == arg0[5]) {
            arg0[5] = 0;
        }
        uVar1 = 1;
        arg0[6] = *(int *)arg0[6];
        *arg0 = *arg0 + -1;
        *(int *)*arg1 = 0;
    }
    return uVar1;
}

int effect_objects_get_entry_id(int *p,int x) { return (x-p[0])/32 + 1; }

/* Ghidra draft. Types, field offsets and prototypes are provisional. */

int effect_entry_list_count(int arg0,int arg1)
{
    int iVar1;
    int iVar2;

    iVar2 = 0;
    for (iVar1 = *(int *)(*(int *)(arg0 + 8) + arg1 * 4); iVar1 != 0;
            iVar1 = *(int *)(iVar1 + 0x18)) {
        iVar2 = iVar2 + 1;
    }
    return iVar2;
}

void *effect_entry_list_get_id(Pool_1416f0 *p,int bucket,int index) { Node_1416f0 *n=p->heads[bucket]; void *r=0; int i=0; while (n) { if (index==i) { r=n->value; break; } n=n->next; i++; } return r; }

int effect_objects_create(State_141730 *state, Request *request)
{
    int result = 0;
    N *node;
    char *slot = state->class_work_buffers + request->index * 16;
    if (effect_class_pool_has_free((int *)slot)) {
        if ((node = effect_entry_list_take_free((struct L *)&state->pool)) != 0) {
            node->active = 1;
            node->resource = (void *)effect_objects_get_entry_id(&state->pool, (int)node);
            node->request = request;
            node->request->resource = node->resource;
            if (node->request->resourceOutput)
                *node->request->resourceOutput = node->resource;
            node->status = (int *)effect_class_pool_take((struct S_141ab0 *)slot);
            *node->status = 1;
            effect_entry_list_link((void **)&state->pool, (Link *)node);
            result = 1;
        }
    }
    return result;
}

int effect_entry_list_has_free(int *p) { int result=0; if (p[3]) result=1; return result; }

 N *effect_entry_list_take_free(struct L *l) { N *r=0,*p=l->head; if(p) { l->head=p->next; r=p; if(l->head) l->head->prev=0; p->prev=0; p->next=0; } return r; }

int effect_entry_list_put_free(List2 *list, Entry *node)
{
    memset(node, 0, sizeof(*node));
    if (list->head != 0) {
        node->next = list->head;
        list->head->previous = node;
        list->head = node;
    } else {
        list->head = node;
    }
    return 1;
}

int effect_entry_list_link(void **p,Link *node)
{
    Link **head=&((Link **)p[2])[node->kind[1]];
    if(*head){
        node->prev=0;
        node->next=*head;
        (*head)->prev=node;
        *head=node;
    } else {
        *head=node;
        node->prev=0;
        node->next=0;
    }
    return 1;
}

int effect_class_pool_has_free(int *p) { int r=0; if(p[3]) r=1; return r; }

struct N_141ab0 *effect_class_pool_take(struct S_141ab0 *s) { struct N_141ab0 *r=0; struct N_141ab0 *p=s->p; if(p) { r=p; s->p=p->next; p->next=0; } return r; }

int effect_class_pool_put(Destination *pool,Node_141ae0 *node)
{
    memset(node,0,pool->entrySize);
    if(pool->head) {
        node->next=pool->head;
        pool->head=node;
    } else pool->head=node;
    return 1;
}

int effect_class_pool_reset(int arg0,int arg1)
{
    int uVar1;
    unsigned uVar2;
    int iVar3;
    int *piVar4;

    uVar1 = 0;
    if (arg0 != 0) {
        piVar4 = (int *)(*(int *)((int)arg0 + 4) + arg1 * 0x10);
        if (piVar4[2] != 0) {
            (int)memset((void *)piVar4[2],0,*piVar4 * piVar4[1]);
            iVar3 = piVar4[2];
            for (uVar2 = 0; uVar2 < piVar4[1] - 1U; uVar2 = uVar2 + 1) {
                *(int *)(iVar3 + 4) = iVar3 + *piVar4;
                iVar3 = *(int *)(iVar3 + 4);
            }
            *(int *)(iVar3 + 4) = 0;
            uVar1 = 1;
            piVar4[3] = piVar4[2];
        }
    }
    return uVar1;
}

int effect_objects_delete_class(Obj *o, int idx) {
    int ret;
    Node_141c80 *next;
    char *slot;
    Node_141c80 *cur;

    ret = 0;
    next = o->lists[idx];
    slot = o->class_work_buffers + idx * 0x10;
    while (next != 0) {
        cur = next;
        next = next->next;
        if (cur->p0[3] != 0) {
            *(int *)cur->p0[3] = 0;
        }
        effect_pool_return_node((Pool *)&o->f20, (void **)cur->p0);
        effect_class_pool_put((Destination *)slot, (Node_141ae0 *)cur->fC);
        effect_entry_list_unlink((List2 *)&o->f10, (Entry *)cur);
        effect_entry_list_put_free((List2 *)&o->f10, (Entry *)cur);
        ret = 1;
    }
    effect_objects_set_class_flags((struct S **)o, idx, 1);
    return ret;
}

int effect_class_pool_reset_all(int arg0)
{
    int uVar1;
    unsigned uVar2;

    uVar1 = 0;
    if (arg0 != 0) {
        for (uVar2 = 0; uVar2 < *(unsigned *)((int)arg0 + 0xc); uVar2 = uVar2 + 1) {
            effect_class_pool_reset(arg0,uVar2);
        }
        uVar1 = 1;
    }
    return uVar1;
}

int effect_entry_list_reset(Pool_141db0 *pool)
{
    int result = 0;

    if (pool) {
        unsigned i;
        Entry *node, *previous;

        memset(pool->nodes, 0, pool->nodeCount * sizeof(Entry));
        pool->free = pool->nodes;
        memset(pool->buckets, 0, pool->class_count * sizeof(Entry *));

        previous = 0;
        for (node = pool->nodes, i = 0; i < pool->nodeCount; ++i, ++node) {
            node->previous = previous;
            node->next = node + 1;
            previous = node;
        }
        node[-1].next = 0;
        result = 1;
    }
    return result;
}

/* SH3_TARGET 0x00141e50 */
int effect_objects_submit_request(Table *table, const Request_141e50 *request)
{
    int found = 0;
    unsigned index = request->index;
    if (index >= table->class_count) {
        debug_printf(effect_objects_class_overflow_text);
        for (;;) {
        }
    }
    if ((table->class_handlers[index].flags & 3) == 0) {
        if (effect_request_queue_push(&table->context, (const Node_141550 *)request))
            found = 1;
    }
    return found;
}

int effect_objects_update(Manager *state)
{
    int result = 0;
    if (state) {
        switch (state->phase) {
        case 0:
            state->phase = 1;
            result = 1;
            break;
        case 1:
            if (state->active_40) {
                effect_objects_process_requests(state);
                effect_objects_clear_all_class_flags((Outer *)state, 1);
                effect_objects_step_classes((State *)state);
                effect_objects_clear_all_class_flags((Outer *)state, 4);
            }
            result = 1;
            break;
        }
    }
    return result;
}

#define true 1
#define false 0
int effect_objects_init_state(s32 *a0) {
    int ret = 0;
    if (a0 != NULL) {
        a0[0x40 / 4] = 1;
        a0[0x44 / 4] = 0;
        ret = 1;
    }
    return ret;
}
#undef true
#undef false

int effect_objects_set_request_memory(char *p,int a,int b){int result=0; int *q=(int*)(p+32); if(p&&a&&b){q[3]=a;q[1]=b;effect_request_queue_reset((Pool_141460 *)q);result=1;}return result;}

int effect_objects_set_class_tables(void **out, void *first, void *second, void *third, void *fourth)
{
    int result = 0;
    if (out && first && second && third && fourth) {
        out[0] = first;
        out[1] = second;
        out[2] = third;
        out[3] = fourth;
        result = 1;
    }
    return result;
}

#define true 1
#define false 0
s32 effect_objects_set_entry_memory(s32 *a0, s32 a1, s32 a2, s32 a3) {
    s32 ret = 0;
    if (a0 != NULL && a1 != 0 && a2 != 0 && a3 != 0) {
        a0[5] = a3;
        a0[4] = a1;
        a0[6] = a2;
        a0[7] = a1;
        ret = 1;
    }
    return ret;
}
#undef true
#undef false

int effect_objects_reset(char *p)
{
    if (p) {
        effect_class_pool_reset_all((int)p);
        effect_objects_clear_all_class_flags((Outer *)p, -1);
        effect_entry_list_reset((Pool_141db0 *)p);
        effect_request_queue_reset((Pool_141460 *)(p + 32));
        return 1;
    }
    return 0;
}

 int effect_objects_delete_all_of_class(Obj *o, int idx) { return effect_objects_delete_class(o, idx); }

int effect_objects_delete_by_id(Context *context, unsigned id)
{
    int result = 0;
    if (id) {
        Entry_1420d0 *entry = (Entry_1420d0 *)effect_objects_get_entry((EntryPool *)&context->pool, id);
        result = effect_objects_delete_entry((List2 *)&context->pool, (Pool *)context->state,
                            (void *)(context->class_work_buffers + entry->value->index * 16), (Entry *)entry);
    }
    return result;
}

 void effect_objects_unblock_class(Outer *outer, int index, unsigned mask) { effect_objects_clear_class_flags(outer, index, mask); }

int effect_objects_count_class(char *arg0, int arg1)
{
    return effect_entry_list_count(((int)arg0 + 16), arg1);
}

int effect_objects_get_class_object_id(char *arg0, int arg1, int arg2)
{
    return (int)effect_entry_list_get_id((Pool_1416f0 *)((arg0 + 16)), arg1, arg2);
}

void *effect_objects_get_request(char *p, unsigned i) { int result=0; Entry *ret=effect_objects_get_entry(((EntryPool *)(p+16)),i); if(ret) result=*(int *)ret; return (void *)result; }

void *effect_objects_get_state(char *p, unsigned i) { int result=0; Entry *ret=effect_objects_get_entry(((EntryPool *)(p+16)),i); if(ret) result=((int *)ret)[3]; return (void *)result; }
