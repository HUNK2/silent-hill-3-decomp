/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern unsigned char D_003c2530[];
extern unsigned char D_003c2550[];
extern int svm_lock(void);
extern int debug_printf(int, ...);
extern int svm_unlock(void);

void SRD_Break(int arg0)
{
    svm_lock();
    if (arg0 == 0) {
        debug_printf((int)D_003c2530);
        svm_unlock();
        return;
    }
    if (*(int *)(arg0 + 4) == 1) {
        debug_printf((int)D_003c2550);
    }
    else {
        *(int *)(arg0 + 4) = 1;
    }
    svm_unlock();
}
