typedef struct {
    signed char fields[2], status;
    unsigned char padding[45];
    void *handle;
} State;
extern State D_003785f8;
extern void svm_lock(void), svm_unlock(void);
extern void srd_set_trace_code(int);
extern int sceIoctl(void *, int, void *);

int srd_is_host_busy(void)
{
    int values[4];
    if (D_003785f8.status == 2) {
        svm_lock();
        srd_set_trace_code(0x92e);
        if (sceIoctl(D_003785f8.handle, 1, values) < 0) {
            srd_set_trace_code(0x92f);
        } else {
            srd_set_trace_code(0x930);
            if (values[0] != 0) {
                svm_unlock();
                return 1;
            }
        }
        svm_unlock();
    }
    return 0;
}
