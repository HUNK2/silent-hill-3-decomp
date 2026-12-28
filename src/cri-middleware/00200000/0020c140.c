/* Buffer fields and the meaning of notification -3 are provisional. */
typedef struct {
    unsigned char reserved[12];
    int available;
    int remaining;
    unsigned char *base;
    int capacity;
    void (*notify)(void *, int);
    void *callbackContext;
} Context;

typedef struct {
    unsigned char *data;
    int count;
} Entry;

extern void sj_lock(void);
extern void sj_unlock(void);

void sj_mem_unget_chunk(Context *context, int mode, Entry *entry)
{
    void (*notify)(void *, int);
    if (entry->count <= 0 || !entry->data)
        return;
    sj_lock();

    if (mode == 0)
        goto notify_error;
    if (mode == 1) {
        int remaining = context->remaining - entry->count;
        int available = context->available;
        int capacity = context->capacity;
        int offset;
        if (remaining < 0)
            remaining = 0;
        offset = entry->data - context->base;
        context->remaining = remaining;
        available += entry->count;
        if (available > capacity)
            available = capacity;
        context->available = available;
        if (remaining == offset)
            goto unlock;
notify_error:
        notify = context->notify;
        if (notify)
            notify(context->callbackContext, -3);
        goto unlock;
    }

    notify = context->notify;
    entry->count = 0;
    entry->data = 0;
    if (notify)
        notify(context->callbackContext, -3);
unlock:
    sj_unlock();
}
