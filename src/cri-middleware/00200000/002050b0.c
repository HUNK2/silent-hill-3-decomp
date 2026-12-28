/* Transfer slot fields and callback types are provisional. */
typedef struct {
    signed char active, state, pending, reserved;
    int handle, cursor;
    unsigned char *buffer;
    int payloadSize;
    void *uncachedTail, *remote;
    unsigned int bufferSize;
    const void *begin;
    int count;
    const void *complete;
    int flags;
    unsigned char other[20];
} Transfer;

extern Transfer D_00378e90[8];
extern const char D_003c28c0[], D_003c28e0[], D_003c2900[], D_003c2918[], D_003c2930[];
extern const unsigned char D_00204fe0[], D_00204ff8[];
extern int dtx_rpc_create(unsigned int, unsigned char *, void *, unsigned int);
extern void debug_printf(const char *, ...);
extern void *memset(void *, int, unsigned int);
extern void SyncDCache(void *, void *), InvalidDCache(void *, void *);

Transfer *DTX_Create(unsigned int index, unsigned char *buffer, void *remote, unsigned int size)
{
    Transfer *transfer;
    int payload, handle;
    if ((unsigned int)buffer & 63) {
        debug_printf(D_003c28c0);
        return 0;
    }
    if ((unsigned int)remote & 31) {
        debug_printf(D_003c28e0);
        return 0;
    }
    if (size & 63) {
        debug_printf(D_003c2900, size);
        return 0;
    }
    if (index >= 8) {
        debug_printf(D_003c2918, index);
        return 0;
    }
    transfer = &D_00378e90[index];
    if (transfer->active)
        return 0;
    handle = dtx_rpc_create(index, buffer, remote, size);
    transfer->handle = handle;
    if (!handle) {
        debug_printf(D_003c2930);
        return 0;
    }

    payload = size - 64;
    transfer->payloadSize = payload;
    transfer->bufferSize = size;
    transfer->remote = remote;
    transfer->uncachedTail = (void *)((unsigned int)(buffer + payload) | 0x20000000);
    transfer->cursor = 0;
    transfer->buffer = buffer;
    transfer->state = 0;
    memset(buffer, 0, payload);
    SyncDCache(transfer->buffer, transfer->buffer + transfer->payloadSize + 63);
    InvalidDCache(transfer->buffer, transfer->buffer + transfer->payloadSize + 63);
    transfer->begin = D_00204fe0;
    transfer->complete = D_00204ff8;
    transfer->count = 0;
    transfer->flags = 0;
    transfer->pending = 1;
    transfer->active = 1;
    return transfer;
}







