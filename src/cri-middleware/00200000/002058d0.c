/* Descriptor fields and guard semantics are provisional. */
typedef struct {
    signed char active;
    unsigned char reserved[71];
} Descriptor;

extern volatile unsigned char D_00379650;
extern Descriptor D_003796c0[40];
extern void svm_lock(void), svm_unlock(void);
extern void dvci_update_handle(Descriptor *);

void dvci_exec_server(void)
{
    Descriptor *descriptor;
    int active, remaining;
    svm_lock();
    if ((signed char)D_00379650 == 1) {
        svm_unlock();
        return;
    }
    D_00379650 = 1;
    active = 1;
    svm_unlock();

    descriptor = D_003796c0;
    remaining = 39;
    do {
        if (descriptor->active == active)
            dvci_update_handle(descriptor);
        ++descriptor;
        --remaining;
    } while (remaining >= 0);
    D_00379650 = 0;
}
