/* Enter the nested thread hold, saving priority on the first entry. */
extern int D_0036fbdc;
extern volatile int D_0036fc28;
extern int D_0036fbc0, D_00376ca0, D_00376ca4;
extern int GetThreadId(void);
extern int ChangeThreadPriority(int, int);
extern int adxm_resume_thread(int);

void adxm_lock(void)
{
    int depth = *(volatile int *)&D_0036fbdc;
    if (depth == 0) {
        int thread = GetThreadId();
        D_00376ca0 = ChangeThreadPriority(thread, D_0036fbc0);
        D_00376ca4 = thread;
        adxm_resume_thread(D_0036fc28);
        (void)D_0036fc28;
        depth = *(volatile int *)&D_0036fbdc;
    }
    D_0036fbdc = depth + 1;
}

