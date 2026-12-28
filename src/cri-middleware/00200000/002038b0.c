/* The diagnostics identify the SRD handle. State codes are provisional. */
typedef struct {
    signed char active;
    signed char mode;
    signed char state;
} SrdHandle;

extern SrdHandle D_003785f8;
extern int D_0037865c;
extern const char D_003c2480[], D_003c24c0[];
extern int debug_printf(const char *, ...);
extern void svm_lock(void), svm_unlock(void);
extern volatile int D_00378630;
extern void *memset(void *, int, unsigned);

/* SH3_CONTEXT 0x002037f8 */
void *srd_clear_object(void)
{
    (void)D_00378630;
    return memset(&D_003785f8, 0, 56);
}

void SRD_Destroy(SrdHandle *handle)
{
    int state;
    svm_lock();
    if (handle != &D_003785f8) {
        debug_printf(D_003c2480, handle, &D_003785f8);
        svm_unlock();
        return;
    }
    state = handle->state;
    if (state != 0 && state != 3 && state != 9)
        debug_printf(D_003c24c0);
    srd_clear_object();
    D_003785f8.active = 0;
    ++D_0037865c;
    svm_unlock();
}
