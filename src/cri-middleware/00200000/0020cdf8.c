/* The free list, channel queues, and callback interface are provisional. */
typedef struct { unsigned int start; int length; } Range;
typedef struct Node {
    struct Node *next;
    int reserved;
    Range range;
} Node;
typedef struct {
    unsigned char reserved[5];
    signed char mode;
    unsigned char other[14];
    Node *free;
    Node *channel[4];
    void (*callback)(void *, int);
    void *context;
} Descriptor;

extern void sj_lock(void), sj_unlock(void);
extern void sj_split_chunk(const Range *, int, Range *, Range *);

void sj_uni_get_chunk(Descriptor *descriptor, unsigned int channel, int requested, Range *output)
{
    Node **queue;
    Node *node;
    unsigned int queueBase;
    if (channel >= 4) {
        if (descriptor->callback != 0)
            descriptor->callback(descriptor->context, -3);
        output->start = 0;
        output->length = 0;
        return;
    }

    sj_lock();
    queueBase = channel * sizeof(Node *);
    queueBase += (unsigned int)descriptor;
    queue = ((Descriptor *)queueBase)->channel;
    node = *queue;
    if (node != 0) {
        Range *range = &node->range;
        Range value = *range;
        if (requested >= value.length) {
            Node *next = node->next;
            *output = value;
            *queue = next;
            node->next = descriptor->free;
            descriptor->free = node;
        } else if (descriptor->mode == 1) {
            Range tail;
            sj_split_chunk(&value, requested, &value, &tail);
            *output = value;
            *range = tail;
        } else {
            output->start = 0;
            output->length = 0;
        }
    } else {
        output->start = 0;
        output->length = 0;
    }
    sj_unlock();
}



