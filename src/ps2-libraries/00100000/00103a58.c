/* Append a request and wake its worker when the queue accepts notifications. */
typedef struct Item Item;
typedef struct {
    int thread;
    int blocked;
    unsigned reserved;
    Item *first;
    Item *last;
} Queue;
struct Item {
    unsigned reserved0[3], command, reserved1[3], argument1, argument0;
    unsigned argument2, argument3, argument4, argument5, tag, reserved2;
    Item *next;
    Queue *queue;
};
typedef struct {
    unsigned reserved0[4], tag, argument0, reserved1, argument1;
    unsigned argument2, command, argument3, argument4, argument5;
    Item *item;
} Request;

extern int iWakeupThread(int);

void sif_rpc_on_call(const volatile Request *request)
{
    Item *item = request->item;
    Queue *queue = item->queue;
    unsigned argument0, argument1;
    if (!queue->first)
        queue->first = item;
    else
        queue->last->next = item;
    *(Item *volatile *)&queue->last = item;

    argument0 = request->argument0;
    argument1 = request->argument1;
    item->argument0 = argument0;
    item->argument1 = argument1;
    item->argument2 = request->argument2;
    item->command = request->command;
    item->argument3 = request->argument3;
    item->argument4 = request->argument4;
    item->argument5 = request->argument5;
    item->tag = request->tag;
    if (queue->thread >= 0 && !queue->blocked)
        iWakeupThread(queue->thread);
}



