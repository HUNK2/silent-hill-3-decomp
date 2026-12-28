/* Release the nested thread hold and restore the configured priority at depth zero. */
extern int D_0036fbdc;
extern volatile int D_0036fc28;
extern int D_00376ca0;
extern int adxm_suspend_thread(int);
extern int GetThreadId(void);
extern int ChangeThreadPriority(int, int);

void adxm_unlock(void)
{
    int depth = *(volatile int *)&D_0036fbdc - 1;
    D_0036fbdc = depth;
    if (depth == 0) {
        int thread;
        adxm_suspend_thread(D_0036fc28);
        (void)D_0036fc28;
        thread = GetThreadId();
        ChangeThreadPriority(thread, D_00376ca0);
    }
    if (*(volatile int *)&D_0036fbdc < 0)
        D_0036fbdc = 0;
}


