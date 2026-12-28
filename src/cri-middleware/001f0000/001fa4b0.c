extern volatile long long D_0036fc40, D_0036fc48, D_0036fbf8;
extern void adxm_lock_thread_idle(void);
extern void ExitDeleteThread(void);

void adxm_lock_thread_main(void)
{
    while (!D_0036fc40) {
        ++D_0036fbf8;
        adxm_lock_thread_idle();
    }
    D_0036fc48 = 1;
    ExitDeleteThread();
}
