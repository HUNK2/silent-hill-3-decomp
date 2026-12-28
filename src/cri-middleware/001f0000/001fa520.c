/* Process work until shutdown is requested, then acknowledge and delete the thread. */
extern volatile long long D_0036fc50;
extern volatile long long D_0036fc00;
extern volatile long long D_0036fc58;
extern volatile int D_0036fbe8;
extern void svm_exec_type1_servers(void);
extern void adxm_sleep_thread(void);
extern void ExitDeleteThread(void);

void adxm_usr_vsync_thread_main(void)
{
    while (!D_0036fc50) {
        ++D_0036fc00;
        D_0036fbe8 = 1;
        svm_exec_type1_servers();
        D_0036fbe8 = 0;
        adxm_sleep_thread();
    }
    D_0036fc58 = 1;
    ExitDeleteThread();
}
