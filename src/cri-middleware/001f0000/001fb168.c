/* Shared shutdown flags and thread ID inferred from the three system calls. */
extern volatile long D_0036fc68, D_0036fc60;
extern volatile int D_0036fc30;
extern int ChangeThreadPriority(int, int);
extern int WakeupThread(int);
extern int ResumeThread(int);

void adxm_destroy_vsync_thread(void)
{
    while (!D_0036fc68) {
        D_0036fc60 = 1;
        ChangeThreadPriority(D_0036fc30, 1);
        WakeupThread(D_0036fc30);
        ResumeThread(D_0036fc30);
    }
    D_0036fc68 = 0;
    D_0036fc60 = 0;
    D_0036fc30 = 0;
}

