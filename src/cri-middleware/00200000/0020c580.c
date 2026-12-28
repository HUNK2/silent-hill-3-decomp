/* The two ring positions and their byte counters are provisional. */
typedef struct {
    int reserved[3];
    int readAvailable, writeAvailable;
    int writePosition, readPosition;
    unsigned char *base;
    int span, extraSpace;
    int bytesWritten, unused1, bytesRead, unused2;
    void (*callback)(void *, int);
    void *context;
} Descriptor;
typedef struct { unsigned char *data; int size; } Chunk;

extern void sj_lock(void), sj_unlock(void);

void sj_ring_get_chunk(Descriptor *descriptor, int mode, int requested, Chunk *chunk)
{
    sj_lock();
    if (mode == 0) {
        int size;

        size = descriptor->span - descriptor->writePosition + descriptor->extraSpace;
        if (descriptor->writeAvailable < size)
            size = descriptor->writeAvailable;
        if (size >= requested)
            size = requested;
        chunk->size = size;
        chunk->data = descriptor->base + descriptor->writePosition;
        descriptor->writePosition = (descriptor->writePosition + chunk->size) % descriptor->span;
        descriptor->writeAvailable -= chunk->size;
        descriptor->bytesWritten += chunk->size;
    } else if (mode == 1) {
        int size;

        size = descriptor->span - descriptor->readPosition + descriptor->extraSpace;
        if (descriptor->readAvailable < size)
            size = descriptor->readAvailable;
        if (size >= requested)
            size = requested;
        chunk->size = size;
        chunk->data = descriptor->base + descriptor->readPosition;
        descriptor->readPosition = (descriptor->readPosition + chunk->size) % descriptor->span;
        descriptor->readAvailable -= chunk->size;
        descriptor->bytesRead += chunk->size;
    } else {
        chunk->size = 0;
        chunk->data = 0;
        if (descriptor->callback != 0)
            descriptor->callback(descriptor->context, -3);
    }
    sj_unlock();
}
