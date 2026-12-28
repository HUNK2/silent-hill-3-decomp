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
void sj_uni_unget_chunk(Descriptor *descriptor, unsigned int channel, const Range *input)
{
    Node *node;
    Node **queue;
    unsigned int offset;
    unsigned int base;

    if (channel >= 4) {
        if (descriptor->callback != 0)
            descriptor->callback(descriptor->context, -3);
        return;
    }
    if (input->length <= 0 || input->start == 0)
        return;

    sj_lock();
    offset = channel * sizeof(Node *);
    base = (unsigned int)descriptor + 8;
    queue = (Node **)(offset + base + 16);
    node = *queue;
    if (descriptor->mode == 1 && node != 0) {
        unsigned int start = input->start;
        int length = input->length;
        if (start + length == node->range.start) {
            int combined = node->range.length + length;
            node->range.start = start;
            node->range.length = combined;
            goto unlock;
        }
    }
    node = descriptor->free;
    if (node == 0) {
        if (descriptor->callback != 0)
            descriptor->callback(descriptor->context, -3);
    } else {
        Node *next = node->next;
        unsigned int slotOffset = offset;
        slotOffset += 16;
        queue = (Node **)(base + slotOffset);
        node->range = *input;
        descriptor->free = next;
        ((Node *volatile *)node)[0] = 0;
        node->next = *queue;
        *queue = node;
    }
unlock:
    sj_unlock();
}
