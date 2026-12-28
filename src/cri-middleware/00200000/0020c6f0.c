/* The buffer bounds, counters and callback types are provisional. */
typedef struct {
    int reserved[3];
    int received, processed;
    int other[2];
    unsigned char *base;
    int span, prefix;
    int unused, advanced;
    int extra;
    int copied;
    void (*callback)(void *, int);
    void *context;
} Descriptor;

typedef struct {
    unsigned char *data;
    int size;
} Chunk;

extern void sj_lock(void), sj_unlock(void);
extern void *memcpy(void *, const void *, unsigned int);

void sj_ring_put_chunk(Descriptor *descriptor, int mode, Chunk *chunk)
{
    if (chunk->size <= 0)
        return;
    if (chunk->data == 0)
        return;
    sj_lock();

    if (mode == 1) {
        int offset;

        offset = chunk->data - descriptor->base;
        descriptor->received += chunk->size;
        if (offset < descriptor->prefix) {
            int count = descriptor->prefix - offset;
            if (chunk->size < count)
                count = chunk->size;
            memcpy(descriptor->base + (descriptor->span + offset), chunk->data, count);
        }
        offset = chunk->data - descriptor->base + chunk->size;
        if (offset > descriptor->span) {
            int count = offset - descriptor->span;
            if (chunk->size < count)
                count = chunk->size;
            memcpy(descriptor->base, descriptor->base + (offset - count), count);
        }
        descriptor->copied += chunk->size;
    } else if (mode == 0) {
        descriptor->processed += chunk->size;
        descriptor->advanced += chunk->size;
    } else {
        chunk->size = 0;
        chunk->data = 0;
        if (descriptor->callback != 0)
            descriptor->callback(descriptor->context, -3);
    }

    sj_unlock();
}
