/* Shared shutdown flags and thread ID inferred from the three system calls. */
extern volatile long D_0036fc78, D_0036fc70;
extern volatile int D_0036fc38;
extern int ChangeThreadPriority(int, int);
extern int WakeupThread(int);
extern int ResumeThread(int);

void adxm_destroy_server5_thread(void)
{
    while (!D_0036fc78) {
        D_0036fc70 = 1;
        ChangeThreadPriority(D_0036fc38, 1);
        WakeupThread(D_0036fc38);
        ResumeThread(D_0036fc38);
    }
    D_0036fc78 = 0;
    D_0036fc70 = 0;
    D_0036fc38 = 0;
}

