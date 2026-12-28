/* main/command_queue: 0x00170fc0 to 0x00171960. The grouping is likely. */

#include "game/main/command_queue.h"
#include "game/main/semaphore_thread_wrappers.h"

typedef struct Ring Ring;
typedef struct S S;

typedef unsigned int quad __attribute__((mode(TI)));
typedef struct {
    int f0;
    unsigned int f4;
    int f8;
    unsigned int fc;
    unsigned int f10;
    quad *f14;
} Ring170;
typedef struct {
    int v[4];
} __attribute__((aligned(16))) Vec;
struct Ring {
    int wake;
    int unknown;
    unsigned int head;
    unsigned int count;
    unsigned int cap;
    Vec *buf;
};
struct S {
    int wake;
    unsigned int write;
    int read;
    unsigned int count;
    unsigned int capacity;
    char *p;
};
typedef struct Node {
    struct Node *next;
    int id;
    int a1;
    int a2;
} Node;
typedef struct {
    Node *head;
    Node *tail;
    int count;
    Node nodes[1];
} List;
typedef struct {
    int f0;
    char pad0[8];
    unsigned int fc;
    char pad1[4];
    unsigned int f14;
    char pad2[0x38];
    char f50[4];
} S171b;
typedef struct {
    int unk0;
    unsigned char pad4[0x2C];
    int unk30;
    unsigned char pad34[0x1C];
    int unk50;
} Obj;
typedef struct Node_171320 {
    struct Node_171320 *next;
    int handle;
    int type;
    unsigned threshold;
} Node_171320;
typedef struct {
    Node_171320 *head, *tail;
    int count;
} List_171320;
typedef struct {
    char reserved0[0x14];
    unsigned value;
    char reserved1[0x18];
    char status[0x20];
    List_171320 list;
} Context;
typedef unsigned int Quad __attribute__((mode(TI)));
typedef int (*Callback)();
typedef struct {
    Callback callback;
    unsigned int count;
    int *return_slot;
    unsigned int handle;
} Command;
typedef union {
    Command header;
    Quad argument;
} Word;
typedef struct {
    int semaphore;
    unsigned char unknown[12];
    unsigned int active, completed;
    int result;
    Callback callback;
    Command *running;
    Quad *arguments;
    unsigned char reserved[8];
    Ring ring;
} Queue;
typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    unsigned char pad34[0x1C];
    int unk50;
} Obj_171660;
typedef struct {
    Callback callback;
    unsigned argument_count;
    int *return_slot;
    unsigned serial;
} Entry;
typedef struct {
    int semaphore;
    char reserved04[8];
    unsigned serial;
    char reserved10[24];
    Entry *current;
    char reserved2c[4];
    S ring;
    char reserved48[8];
    char wait;
} Queue_171760;
typedef unsigned int Q __attribute__((mode(TI)));
typedef struct {
    char pad[0xc];
    int fc;
} Inner171;
typedef struct {
    int f0;
    int f4;
    char pad[0x20];
    Inner171 *f28;
    int f2c;
    int f30;
} S171;

static int command_queue_ring_push(Ring170 *a0, quad *a1);
static int command_queue_ring_pop(Ring *r, Vec *out);
extern unsigned int command_queue_ring_get_space(unsigned int *p);
static char *command_queue_ring_get_write_slot(S *s);
extern int command_queue_add_waiting_thread(List *arg0, int arg1, int arg2);
extern void command_queue_wake_waiters(Context *context);
extern int thread_create_and_start(void (*)(unsigned int), Obj_171660 *, int, int, int, unsigned int);
extern const Quad command_queue_blank_entry;
extern int (*command_queue_wait_functions[])(int,int,int);

void FUN_00170fd0(int *p) { p[0]=1; p[1]=0; p[2]=0; p[3]=0; }
 void command_queue_ring_init(int *p, int a, int b) { p[5]=a; p[4]=b; FUN_00170fd0(p); }

#pragma divbyzerocheck on
static int command_queue_ring_push(Ring170 *a0, quad *a1) {
    int ret = 0;
    if (a0->fc < a0->f10) {
        a0->f14[a0->f4++] = *a1;
        a0->f4 %= a0->f10;
        a0->fc++;
        ret = 1;
    }
    return ret;
}
#pragma divbyzerocheck reset

#pragma divbyzerocheck on
static int command_queue_ring_pop(Ring *r, Vec *out) {
    int ret = 0;
    if (r->count != 0) {
        *out = r->buf[r->head++];
        r->head %= r->cap;
        r->count--;
        ret = 1;
    }
    return ret;
}
#pragma divbyzerocheck reset

/* Signature provisional. */ int command_queue_ring_get_count(int *p) { return p[3]; }

unsigned int command_queue_ring_get_space(unsigned int *p) { return p[4] - p[3]; }

 static char *command_queue_ring_get_write_slot(S *s) { return s->p + s->write * 16; }

/* Ghidra draft. Types, field offsets and prototypes are provisional. */

void command_queue_wait_list_init(int *arg0)
{
    unsigned uVar1;
    int *puVar2;

    puVar2 = arg0 + 3;
    uVar1 = 0;
    do {
        *puVar2 = 0;
        uVar1 = uVar1 + 1;
        puVar2[1] = 0xffffffff;
        puVar2[2] = 0;
        puVar2[3] = 0;
        puVar2 = puVar2 + 4;
    } while (uVar1 < 0x40);
    *arg0 = 0;
    arg0[1] = 0;
    arg0[2] = 0;
}

int command_queue_add_waiting_thread(List *arg0, int arg1, int arg2) {
    int idx = thread_get_id();
    Node *n = &arg0->nodes[idx];
    n->next = 0;
    n->id = idx;
    n->a1 = arg1;
    n->a2 = arg2;
    if (arg0->tail != 0) {
        arg0->tail->next = n;
    }
    arg0->tail = n;
    if (arg0->head == 0) {
        arg0->head = n;
    }
    arg0->count++;
    return 1;
}

int command_queue_wait_request(S171b *s3, unsigned int s2) {
    char *s0 = s3->f50;
    int s1 = 0;
    semaphore_lock(s3->f0);
    while (s3->f14 < s2 && s2 < s3->fc) {
        command_queue_add_waiting_thread((List *)s0, 0, s2);
        semaphore_unlock(s3->f0);
        thread_sleep();
        semaphore_lock(s3->f0);
    }
    if (s2 <= s3->f14) {
        s1 = 1;
    }
    semaphore_unlock(s3->f0);
    return s1;
}

int command_queue_wait_idle(Obj *arg0) {
    int *p30 = &arg0->unk30;
    int *p50 = &arg0->unk50;
    semaphore_lock(arg0->unk0);
    while (*p30 == 0) {
        command_queue_add_waiting_thread((List *)p50, 1, 0);
        semaphore_unlock(arg0->unk0);
        thread_sleep();
        semaphore_lock(arg0->unk0);
    }
    semaphore_unlock(arg0->unk0);
    return 1;
}

void command_queue_wake_waiters(Context *context)
{
    extern unsigned command_queue_ring_get_space(void);
    List_171320 *list;
    Node_171320 *previous, *next, *node;
    int ready, limit, remove;
    previous = 0;
    next = context->list.head;
    list = &context->list;
    ready = command_queue_ring_get_count((int *)context->status) == 0;
    limit = command_queue_ring_get_space() >= 7;
    remove = 0;
    if (next != 0) {
        do {
            node = next;
            next = next->next;
            switch (node->type) {
            case 0:
                remove = node->threshold <= context->value;
                break;
            case 1:
                remove = ready;
                break;
            case 2:
                remove = limit;
                break;
            }
            if (remove) {
                int handle = node->handle;
                if (previous == 0)
                    list->head = node->next;
                else
                    previous->next = node->next;
                if (node->next == 0)
                    list->tail = previous;
                node->next = 0;
                node->handle = -1;
                node->type = 0;
                node->threshold = 0;
                --list->count;
                thread_wakeup(handle);
            } else {
                previous = node;
            }
        } while (next != 0);
    }
}

/* SH3_RODATA 0x003be750 */
#pragma divbyzerocheck on
/* The first executable command supplies the result retained between callbacks. */
void command_queue_server_thread(unsigned int context)
{
    Queue *queue = (Queue *)context;
    Ring *ring = &queue->ring;
    int result;
    Word next, argument[6];
    unsigned int i;
    semaphore_lock(queue->semaphore);
    for (;;) {
        if (command_queue_ring_pop(ring, (Vec *)&next)) {
            for (i = 0; i < next.header.count; ++i)
                command_queue_ring_pop(ring, (Vec *)(&argument[i]));
            queue->active = next.header.handle;
            queue->running = &next.header;
            queue->arguments = &argument[0].argument;
        } else {
            ring->wake = 1;
            semaphore_unlock(queue->semaphore);
            thread_sleep();
            semaphore_lock(queue->semaphore);
            continue;
        }

        semaphore_unlock(queue->semaphore);
        if (next.header.callback) {
            Callback fn = next.header.callback;
            switch (next.header.count) {
            case 0: result = fn(); break;
            case 1: result = fn(argument[0].argument); break;
            case 2: result = fn(argument[0].argument, argument[1].argument); break;
            case 3: result = fn(argument[0].argument, argument[1].argument, argument[2].argument); break;
            case 4: result = fn(argument[0].argument, argument[1].argument, argument[2].argument,
                                argument[3].argument); break;
            case 5: result = fn(argument[0].argument, argument[1].argument, argument[2].argument,
                                argument[3].argument, argument[4].argument); break;
            case 6: result = fn(argument[0].argument, argument[1].argument, argument[2].argument,
                                argument[3].argument, argument[4].argument, argument[5].argument); break;
            }
            if (next.header.return_slot)
                *next.header.return_slot = result;
        }
        semaphore_lock(queue->semaphore);
        queue->completed = queue->active;
        queue->result = result;
        queue->callback = next.header.callback;
        queue->active = 0;
        queue->running = 0;
        queue->arguments = 0;
        command_queue_wake_waiters((Context *)queue);
    }
}
#pragma divbyzerocheck reset

int command_queue_start(Obj_171660 *arg0, int arg1, int arg2, int arg3, int arg4, int arg5, unsigned int arg6) {
    int ret = 0;
    arg0->unk0 = semaphore_create();
    arg0->unk8 = arg6;
    arg0->unkC = 1;
    arg0->unk10 = 0;
    arg0->unk14 = 0;
    arg0->unk18 = 0;
    arg0->unk1C = 0;
    arg0->unk20 = 0;
    arg0->unk24 = 0;
    arg0->unk28 = 0;
    command_queue_ring_init(&arg0->unk30, arg1, arg2);
    command_queue_wait_list_init(&arg0->unk50);
    arg0->unk4 = thread_create_and_start(command_queue_server_thread, arg0, arg3, arg4, arg5, arg6 & 0x0FFFFFFF);
    if (arg0->unk4 != -1) {
        ret = 1;
    }
    return ret;
}

#pragma divbyzerocheck on
int command_queue_begin(Queue_171760 *q, Callback callback, int *return_slot)
{
    S *ring;
    void *wait;
    Quad *slot;
    ring = &q->ring;
    wait = &q->wait;
    semaphore_lock(q->semaphore);
    while (command_queue_ring_get_space((unsigned int *)ring) <= 6) {
        command_queue_add_waiting_thread(wait, 2, 0);
        semaphore_unlock(q->semaphore);
        thread_sleep();
        semaphore_lock(q->semaphore);
    }
    slot = (Quad *)command_queue_ring_get_write_slot(ring);
    command_queue_ring_push((Ring170 *)ring, (quad *)&command_queue_blank_entry);
    q->current = (Entry *)slot;
    q->current->callback = callback;
    q->current->argument_count = 0;
    q->current->return_slot = return_slot;
    q->current->serial = q->serial++;
    if (q->serial == 0)
        q->serial++;
    return 1;
}
#pragma divbyzerocheck reset

void command_queue_add_argument(unsigned char *p,Q x) {
     int *q=*(int **)(p+0x28); q[1]++; command_queue_ring_push((Ring170 *)(p+0x30),&x); }

int command_queue_end(S171 *s0, int *a1) {
    int *p = &s0->f30;
    *a1 = s0->f28->fc;
    s0->f28 = 0;
    if (*p != 0) {
        *p = 0;
        thread_wakeup(s0->f4);
    }
    semaphore_unlock(s0->f0);
    return 1;
}

int command_queue_wait(char *a, int b, int c) { return command_queue_wait_functions[c]((int)a,b,c); }

/* Signature provisional. */ unsigned command_queue_compare_numbers(unsigned a, unsigned b) { return a - b; }

unsigned int command_queue_get_last_number(unsigned int *p) { return p[3]-1u; }

/* Signature provisional. */ int command_queue_get_running_number(int *p) { return p[4]; }

/* Signature provisional. */ int command_queue_get_completed_number(int *p) { return p[5]; }
