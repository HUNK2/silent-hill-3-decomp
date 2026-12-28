typedef struct QueueEntry {
    unsigned value;
    unsigned reserved[4];
    struct QueueEntry *next;
} QueueEntry;

typedef struct {
    char reserved[0x28];
    QueueEntry *head;
} Queue;

extern Queue D_003cb380;
extern int DIntr(void);
extern void EIntr(void);

void sceSifSetRpcQueue(QueueEntry *entry, unsigned value)
{
    QueueEntry *head;
    Queue *queue;
    DIntr();
    *(volatile unsigned *)&entry->value = value;
    *(volatile unsigned *)&entry->reserved[0] = 0;
    entry->reserved[1] = 0;
    entry->reserved[2] = 0;
    entry->reserved[3] = 0;
    entry->next = 0;

    if (!(head = (queue = &D_003cb380)->head))
        queue->head = entry;
    else {
        QueueEntry *tail = head;
        while (tail->next)
            tail = tail->next;
        tail->next = entry;
    }
    EIntr();
}








