/* Reserve the shared descriptor when available. */
typedef struct {
    signed char busy;
    unsigned char reserved, pending;
    signed char channel;
    int result;
} Descriptor;

extern Descriptor D_003785f8;
extern volatile int D_00378658;
extern void svm_lock(void);
extern void srd_clear_object(void);
extern void svm_unlock(void);

Descriptor *srd_create(void)
{
    Descriptor *reserved = 0;
    svm_lock();
    if (!D_003785f8.busy) {
        srd_clear_object();
        D_003785f8.busy = 1;
        D_003785f8.channel = -1;
        ++D_00378658;
        D_003785f8.pending = 0;
        D_003785f8.result = 0;
        reserved = &D_003785f8;
    }
    svm_unlock();
    return reserved;
}
