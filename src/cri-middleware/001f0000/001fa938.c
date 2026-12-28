/* Ghidra draft. Types, field offsets and prototypes are provisional. */
extern int ReferThreadStatus(int, void *);
extern int ResumeThread(int);

int adxm_resume_thread(int arg0)
{
    int uVar1;
    int aiStack_50 [12];

    uVar1 = 0;
    if ((arg0 != 0) &&
          ((ReferThreadStatus(arg0,aiStack_50), aiStack_50[0] == 8 ||
            (uVar1 = 0, aiStack_50[0] == 0xc)))) {
        uVar1 = ResumeThread(arg0);
    }
    return uVar1;
}
