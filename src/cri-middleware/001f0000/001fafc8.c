/* Shared shutdown flags and thread ID inferred from the three system calls. */
extern volatile long D_0036fc88, D_0036fc80;
extern volatile int D_0036fc3c;
extern int ChangeThreadPriority(int, int);
extern int WakeupThread(int);
extern int ResumeThread(int);

void adxm_destroy_server6_thread(void)
{
    while (!D_0036fc88) {
        D_0036fc80 = 1;
        ChangeThreadPriority(D_0036fc3c, 1);
        WakeupThread(D_0036fc3c);
        ResumeThread(D_0036fc3c);
    }
    D_0036fc88 = 0;
    D_0036fc80 = 0;
    D_0036fc3c = 0;
}

