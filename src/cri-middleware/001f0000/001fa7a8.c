extern volatile long long D_0036fc80, D_0036fc88;
extern volatile long long D_0036fc18;
extern volatile int D_0036fbf0;
extern volatile int D_0036fbe0;

extern int svm_exec_type6_servers(void);
extern void adxm_sleep_thread(void);
extern void ExitDeleteThread(void);

void adxm_server6_thread_main(void)
{
    while (D_0036fc80 == 0) {
        int status;
        ++D_0036fc18;
        D_0036fbf0 = 1;
        status = svm_exec_type6_servers();
        D_0036fbf0 = 0;
        if (D_0036fbe0 == 1) {
            D_0036fbe0 = 0;
            adxm_sleep_thread();
        }
        if (!status)
            adxm_sleep_thread();
    }
    D_0036fc88 = 1;
    ExitDeleteThread();
}
