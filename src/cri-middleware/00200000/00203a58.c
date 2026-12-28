/* State and request fields are provisional. */
typedef struct {
    signed char active, operation, state, unknown;
    int count;
    unsigned char reserved[16];
    int options;
    unsigned char padding[4];
    long long extent;
    long long offset;
    int command;
} Descriptor;

extern void svm_lock(void), svm_unlock(void);

int srd_req_rd_host(Descriptor *descriptor, int command, long long offset, long long extent, int options)
{
    int requestOptions = options;
    int accepted = 0;
    int state;
    svm_lock();
    state = descriptor->state;
    if (state == 0 || state == 3 || state == 9) {
        volatile Descriptor *request = descriptor;
        int operation = 2;
        int active;
        descriptor->command = command;
        request->operation = operation;
        active = 1;
        request->state = active;
        accepted = 1;
        request->options = requestOptions;
        request->extent = extent;
        request->offset = offset;
        request->count = 0;
    }
    svm_unlock();
    return accepted;
}
