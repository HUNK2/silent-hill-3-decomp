/* Ring positions, counters and callback types are provisional. */
typedef struct {
    int reserved[3];
    int readAvailable, writeAvailable, writePosition, readPosition;
    unsigned char *base;
    int span, extraSpace;
    int bytesWritten, unused1, bytesRead, unused2;
    void (*callback)(void *, int);
    void *context;
} Descriptor;
typedef struct { unsigned char *data; int size; } Chunk;

extern void sj_lock(void), sj_unlock(void);

void sj_ring_unget_chunk(Descriptor *descriptor, int mode, Chunk *chunk)
{
    int position;

    if (chunk->size <= 0)
        return;
    if (chunk->data == 0)
        return;
    sj_lock();
    if (mode == 0) {
        position = (descriptor->writePosition + descriptor->span - chunk->size)
            % descriptor->span;
        if (position == (chunk->data - descriptor->base) % descriptor->span) {
            descriptor->writePosition = position;
            descriptor->writeAvailable += chunk->size;
        } else if (descriptor->callback != 0) {
            descriptor->callback(descriptor->context, -3);
        }
        descriptor->bytesWritten -= chunk->size;
    } else if (mode == 1) {
        position = (descriptor->readPosition + descriptor->span - chunk->size)
            % descriptor->span;
        if (position == (chunk->data - descriptor->base) % descriptor->span) {
            descriptor->readPosition = position;
            descriptor->readAvailable += chunk->size;
        } else if (descriptor->callback != 0) {
            descriptor->callback(descriptor->context, -3);
        }
        descriptor->bytesRead -= chunk->size;
    } else {
        chunk->size = 0;
        chunk->data = 0;
        if (descriptor->callback != 0)
            descriptor->callback(descriptor->context, -3);
    }
    sj_unlock();
}
