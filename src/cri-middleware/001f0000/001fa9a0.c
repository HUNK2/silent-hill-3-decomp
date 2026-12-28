/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int ReferThreadStatus(int, void *);
extern int SuspendThread(int);

int adxm_suspend_thread(int arg0)
{
    int uVar1;
    int aiStack_50 [12];

    uVar1 = 0;
    if ((arg0 != 0) && (ReferThreadStatus(arg0,aiStack_50), aiStack_50[0] != 8)) {
        if (aiStack_50[0] == 0xc) {
            uVar1 = 0;
        }
        else {
            uVar1 = SuspendThread(arg0);
        }
    }
    return uVar1;
}
