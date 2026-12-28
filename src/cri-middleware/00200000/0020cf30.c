/* Queue and range fields follow the related prepend operation at 0020d088. */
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

void sj_uni_put_chunk(Descriptor *descriptor, unsigned int channel, const Range *input)
{
    Node **link;
    Node *last;
    Node *node;
    if (channel >= 4) {
        if (descriptor->callback)
            descriptor->callback(descriptor->context, -3);
        return;
    }
    if (input->length <= 0 || !input->start)
        return;
    sj_lock();
    link = &descriptor->channel[channel];
    last = 0;
    node = *link;
    if (node != 0) {
        do {
            last = node;
            node = node->next;
            link = &last->next;
        } while (node != 0);
    }
    if (descriptor->mode == 1 && last != 0) {
        unsigned int start = last->range.start;
        int length = last->range.length;
        if (start + length == input->start) {
            last->range.length = length + input->length;
            goto unlock;
        }
    }
    last = descriptor->free;
    if (last == 0) {
        if (descriptor->callback)
            descriptor->callback(descriptor->context, -3);
    } else {
        Node *next = last->next;
        last->range = *input;
        descriptor->free = next;
        last->next = 0;
        *link = last;
    }
unlock:
    sj_unlock();
}
