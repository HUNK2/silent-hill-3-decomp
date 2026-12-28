/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_0036c580[];
extern int svm_lock(void);

void cri_lock_enter(void)
{
    if ((*(int *)(D_0036c580)) == 0) {
        svm_lock();
    }
    (*(int *)(D_0036c580)) = (*(int *)(D_0036c580)) + 1;
}
