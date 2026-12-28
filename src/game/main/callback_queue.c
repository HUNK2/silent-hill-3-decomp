/* main/callback_queue: 0x0013b130 to 0x0013b480. The grouping is likely. */

#include "game/main/callback_queue.h"
#include "game/main/semaphore_thread_wrappers.h"

typedef struct Node Node;
typedef struct Queue Queue;
typedef struct Node2 Node2;

/* The local unlink helper leaves the traversal's saved next pointer live. */
struct Node {
    Node *previous;
    Node *next;
    void (*fn)(int);
    int arg;
    void *owner;
};
struct Queue {
    int unknown;
    int semaphore;
    int locking;
    int count;
    Node *head;
    Node *tail;
    Node *released;
};
struct Node2 {
    Node2 *prev;
    Node2 *next;
    int (*f8)(void *);
    void *fc;
    int f10;
    unsigned char pad14[12];
};
typedef struct {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
    Node2 *head;
    int f1c;
    Node2 nodes[0x20];
} Pool;
typedef struct {
    unsigned char pad0[0x4];
    int f4;
    int f8;
    int fc;
    Node2 *tail;
    Node2 *head;
    Node2 *free;
    unsigned char pad1c[0x4];
    Node2 pool[1];
} Queue_13b320;

static int callback_queue_remove_node(Queue *queue, Node *node);
extern void callback_queue_clear(Pool *arg0);

static int callback_queue_remove_node(Queue *queue, Node *node)
{
    Node *previous, *next;
    int result = 0;
    if (queue->head && queue->tail) {
        previous = node->previous;
        next = node->next;
        if (!previous)
            queue->head = next;
        else
            previous->next = next;
        if (!next)
            queue->tail = previous;
        else
            next->previous = previous;
        if (queue->released)
            queue->released->previous = node;
        node->previous = 0;
        node->next = queue->released;
        node->owner = 0;
        queue->released = node;
        --queue->count;
        result = 1;
    }
    return result;
}

void callback_queue_init(unsigned char * object0, int arg1)
{
    int result0;

    *(int *)(object0) = 1;
    if (arg1 != 0) {
        result0 = semaphore_create();
        *(int *)(object0 + 4) = result0;
        *(int *)(object0 + 8) = 1;
    }
    callback_queue_clear((Pool *)object0);
}

void callback_queue_clear(Pool *arg0) {
    unsigned int i;
    Node2 *n;
    Node2 *prev;
    if (arg0->f8 != 0) {
        semaphore_lock(arg0->f4);
    }
    arg0->fc = 0;
    arg0->f10 = 0;
    arg0->f14 = 0;
    n = &arg0->nodes[0];
    prev = 0;
    arg0->head = n;
    for (i = 0; i < 0x20U; i += 8) {
        n[0].prev = prev;
        n[0].next = &n[1];
        n[0].f8 = 0;
        n[0].f10 = 0;
        n[1].prev = &n[0];
        n[1].next = &n[2];
        n[1].f8 = 0;
        n[1].f10 = 0;
        n[2].prev = &n[1];
        n[2].next = &n[3];
        n[2].f8 = 0;
        n[2].f10 = 0;
        n[3].prev = &n[2];
        n[3].next = &n[4];
        n[3].f8 = 0;
        n[3].f10 = 0;
        n[4].prev = &n[3];
        n[4].next = &n[5];
        n[4].f8 = 0;
        n[4].f10 = 0;
        n[5].prev = &n[4];
        n[5].next = &n[6];
        n[5].f8 = 0;
        n[5].f10 = 0;
        n[6].prev = &n[5];
        n[6].next = &n[7];
        n[6].f8 = 0;
        n[6].f10 = 0;
        prev = &n[7];
        n[7].prev = &n[6];
        n[7].next = &n[8];
        n[7].f8 = 0;
        n[7].f10 = 0;
        n += 8;
    }
    n[-1].next = 0;
    if (arg0->f8 != 0) {
        semaphore_unlock(arg0->f4);
    }
}

int callback_queue_add(Queue_13b320 *q, int (*a1)(void *), void *a2, int a3) {
    int ret = -1;
    Node2 *n;
    if (q->f8) {
        semaphore_lock(q->f4);
    }
    n = q->free;
    if (n != 0) {
        q->free = n->next;
        if (q->free != 0) {
            q->free->prev = 0;
        }
        n->f8 = a1;
        n->fc = a2;
        n->f10 = 0;
        if (a3 == 0) {
            if (q->tail == 0) {
                q->head = n;
            } else {
                q->tail->prev = n;
            }
            n->prev = 0;
            n->next = q->tail;
            q->tail = n;
        } else {
            if (q->head == 0) {
                q->tail = n;
            } else {
                q->head->next = n;
            }
            n->prev = q->head;
            n->next = 0;
            q->head = n;
        }
        q->fc++;
        ret = ((int)n - (int)q->pool) / 0x20;
    }
    if (q->f8) {
        semaphore_unlock(q->f4);
    }
    return ret;
}

int callback_queue_mark_removal(unsigned char *p, unsigned i) { int result=0; if (*(int *)(p+12)) { unsigned offset=i*32; offset+=(unsigned)p; result=1; *(int *)(offset+48)=result; } return result; }

void callback_queue_run(Queue *queue)
{
    Node *node, *current;
    for (node = queue->head; node != 0; node = node->next)
        node->fn(node->arg);

    if (queue->locking)
        semaphore_lock(queue->semaphore);

    node = queue->head;
    while (node) {
        current = node;
        node = node->next;
        if (current->owner)
            callback_queue_remove_node(queue, current);
    }

    if (queue->locking)
        semaphore_unlock(queue->semaphore);
}
