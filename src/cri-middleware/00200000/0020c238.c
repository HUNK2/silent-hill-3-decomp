/* Descriptor fields and callback types are provisional. */
typedef struct {
    int reserved[3];
    int limit;
    int other[3];
    void (*callback)(void *, int);
    void *context;
} Descriptor;

extern void sj_lock(void), sj_unlock(void);

int sj_mem_is_get_chunk(Descriptor *descriptor, int mode, int requested, int *actual)
{
    int count;

    sj_lock();
    if (mode == 0) {
            count = 0;
        } else if (mode == 1) {
            count = descriptor->limit < requested ? descriptor->limit : requested;
        } else {
            count = 0;
            if (descriptor->callback != 0)
                descriptor->callback(descriptor->context, -3);
        }
    *actual = count;
    sj_unlock();
    return count == requested;
}
