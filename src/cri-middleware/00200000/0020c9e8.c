/* Descriptor fields and callback parameters are provisional. */
typedef struct {
    int reserved[3];
    int limitWrite, limitRead;
    int readOffset, writeOffset;
    int unused;
    int capacity, adjustment;
    int other[4];
    void (*callback)(void *, int);
    void *context;
} Descriptor;

extern void sj_lock(void), sj_unlock(void);

int sj_ring_is_get_chunk(Descriptor *descriptor, int mode, int requested, int *actual)
{
    int count;

    sj_lock();
    if (mode == 0) {
        count = descriptor->limitRead < descriptor->capacity - descriptor->readOffset + descriptor->adjustment
            ? descriptor->limitRead
            : descriptor->capacity - descriptor->readOffset + descriptor->adjustment;
        count = count < requested ? count : requested;
    } else if (mode == 1) {
        count = descriptor->limitWrite < descriptor->capacity - descriptor->writeOffset + descriptor->adjustment
            ? descriptor->limitWrite
            : descriptor->capacity - descriptor->writeOffset + descriptor->adjustment;
        count = count < requested ? count : requested;
    } else {
        count = 0;
        if (descriptor->callback != 0)
            descriptor->callback(descriptor->context, -3);
    }
    *actual = count;
    sj_unlock();
    return count == requested;
}
