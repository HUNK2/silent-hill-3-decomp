/* Callback argument type and the unused first parameter are provisional. */
typedef struct {
    void (*callback)(void *);
    void *context;
} Callback;

void fileio_on_event(int unused, const Callback *entry)
{
    void (*callback)(void *) = entry->callback;
    if (callback)
        callback(entry->context);
    sh3_ee_sync_enable();
}
