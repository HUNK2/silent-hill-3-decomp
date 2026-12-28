/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int ReferThreadStatus(int, void *);
extern int WakeupThread(int);

void adxm_wakeup_thread(int arg0)
{
    int aiStack_40 [12];

    if ((arg0 != 0) &&
          ((ReferThreadStatus(arg0,aiStack_40), aiStack_40[0] == 4 || (aiStack_40[0] == 0xc)))) {
        WakeupThread(arg0);
    }
}
