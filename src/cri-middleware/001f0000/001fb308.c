/* Shared shutdown flags and thread ID inferred from the three system calls. */
extern volatile long D_0036fc48, D_0036fc40;
extern volatile int D_0036fc28;
extern int ChangeThreadPriority(int, int);
extern int WakeupThread(int);
extern int ResumeThread(int);

void adxm_destroy_lock_thread(void)
{
    while (!D_0036fc48) {
        D_0036fc40 = 1;
        ChangeThreadPriority(D_0036fc28, 1);
        WakeupThread(D_0036fc28);
        ResumeThread(D_0036fc28);
    }
    D_0036fc48 = 0;
    D_0036fc40 = 0;
    D_0036fc28 = 0;
}

