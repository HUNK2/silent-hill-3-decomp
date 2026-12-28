/* Request record layout and field meanings are provisional. */
typedef struct {
    signed char active, state, pending, reserved;
    int first, second;
    unsigned char padding[36];
    int references, status, blockSize, unknown;
} Request;

extern Request D_00378670[32];
extern const char D_003c2860[];
extern void sj_lock(void), sj_unlock(void);
extern void debug_printf(const char *, ...);
extern void *memset(void *, int, unsigned int);

Request *dtr_create(int first, int second)
{
    Request *request;
    int index;
    sj_lock();
    for (index = 0; index < 32; ++index) {
        request = &D_00378670[index];
        if (request->active == 0)
            break;
    }
    if (index == 32) {
        debug_printf(D_003c2860, index, 32);
        request = 0;
    } else {
        int blockSize = sizeof(*request);
        int active;
        volatile Request *slot = request;
        memset(request, 0, blockSize);
        slot->state = 0;
        active = 1;
        slot->blockSize = blockSize;
        slot->first = first;
        slot->second = second;
        slot->active = active;
        slot->pending = 0;
        slot->references = active;
        slot->status = 0;
    }
    sj_unlock();
    return request;
}
