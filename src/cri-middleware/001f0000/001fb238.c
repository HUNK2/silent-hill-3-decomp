/* Shared shutdown flags and thread ID inferred from the three system calls. */
extern volatile long D_0036fc58, D_0036fc50;
extern volatile int D_0036fc2c;
extern int ChangeThreadPriority(int, int);
extern int WakeupThread(int);
extern int ResumeThread(int);

void adxm_destroy_usr_vsync_thread(void)
{
    while (!D_0036fc58) {
        D_0036fc50 = 1;
        ChangeThreadPriority(D_0036fc2c, 1);
        WakeupThread(D_0036fc2c);
        ResumeThread(D_0036fc2c);
    }
    D_0036fc58 = 0;
    D_0036fc50 = 0;
    D_0036fc2c = 0;
}

