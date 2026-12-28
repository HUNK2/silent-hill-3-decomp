/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern unsigned char D_003c35f0[];
extern int mfci_call_error_callback(int, int);
extern int mfci_lock(void);
extern int mfci_unlock(void);

void mfci_stop_transfer(int arg0)
{
    if (arg0 == 0) {
        mfci_call_error_callback(0,(int)D_003c35f0);
        return;
    }
    mfci_lock();
    *(unsigned char *)((int)arg0 + 1) = 0;
    mfci_unlock();
}
