/* Descriptor fields and guard semantics are provisional. */
typedef struct {
    signed char active;
    unsigned char reserved[47];
} Descriptor;

extern volatile unsigned char D_0037a4e4;
extern Descriptor D_0037a550[13];
extern void svm_lock(void), svm_unlock(void);
extern void htci_update_handle(Descriptor *);

void htci_exec_server(void)
{
    Descriptor *descriptor;
    int active, remaining;
    svm_lock();
    if ((signed char)D_0037a4e4 == 1) {
        svm_unlock();
        return;
    }
    D_0037a4e4 = 1;
    active = 1;
    svm_unlock();

    descriptor = D_0037a550;
    remaining = 12;
    do {
        if (descriptor->active == active)
            htci_update_handle(descriptor);
        ++descriptor;
        --remaining;
    } while (remaining >= 0);
    D_0037a4e4 = 0;
}
