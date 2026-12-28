/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int iReferThreadStatus(int, void *);
extern int iWakeupThread(int);

void adxm_iwakeup_thread(int arg0)
{
    int aiStack_40 [12];

    if ((arg0 != 0) &&
          ((iReferThreadStatus(arg0,aiStack_40), aiStack_40[0] == 4 || (aiStack_40[0] == 0xc)))) {
        iWakeupThread(arg0);
    }
}
