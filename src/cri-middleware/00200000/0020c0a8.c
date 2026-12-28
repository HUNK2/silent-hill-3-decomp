/* Process a pending entry and optionally notify the registered callback. */
typedef struct {
    unsigned char reserved[0x1c];
    void (*notify)(void *, int);
    void *callbackContext;
} Context;
typedef struct {
    int pending;
    int count;
} Entry;

extern void sj_lock(void);
extern void sj_unlock(void);

void sj_mem_put_chunk(Context *context, int mode, Entry *entry)
{
    void (*notify)(void *, int);
    if (entry->count <= 0 || !entry->pending)
        return;
    sj_lock();
    if (mode == 0)
        goto unlock;
    if (mode == 1)
        goto unlock;
    notify = context->notify;
    entry->count = 0;
    entry->pending = 0;
    if (notify)
        notify(context->callbackContext, -3);
unlock:
    sj_unlock();
}


