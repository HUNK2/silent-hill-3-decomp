extern volatile long long D_0036fc60, D_0036fc68, D_0036fc08;
extern volatile int D_0036fc38, D_0036fc3c, D_0036fbe4;

extern int adxm_suspend_thread(int);
extern int adxm_has_all_threads(void);
extern void adxm_wake_vsync_waiter(void);
extern void svm_exec_type2_servers(void);
extern void adxm_sleep_thread(void);
extern void ExitDeleteThread(void);

void adxm_vsync_thread_main(void)
{
    while (!D_0036fc60) {
        ++D_0036fc08;
        adxm_suspend_thread(D_0036fc38);
        if (adxm_has_all_threads() == 1)
            adxm_suspend_thread(D_0036fc3c);
        adxm_wake_vsync_waiter();
        D_0036fbe4 = 1;
        svm_exec_type2_servers();
        D_0036fbe4 = 0;
        adxm_sleep_thread();
    }
    D_0036fc68 = 1;
    ExitDeleteThread();
}
