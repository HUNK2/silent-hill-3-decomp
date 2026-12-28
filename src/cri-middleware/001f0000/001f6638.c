/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_0036c580[];
extern int svm_unlock(void);

void cri_lock_leave(void)
{
    (*(int *)(D_0036c580)) = (*(int *)(D_0036c580)) + -1;
    if ((*(int *)(D_0036c580)) == 0) {
        svm_unlock();
        return;
    }
}
