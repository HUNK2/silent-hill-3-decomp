extern volatile long long D_0036fc70, D_0036fc78, D_0036fc10;
extern volatile int D_0036fbec, D_0036fbe0, D_0036fc3c;

extern int svm_exec_type5_servers(void);
extern int adxm_has_all_threads(void);
extern int adxm_resume_thread(int);
extern void adxm_wakeup_thread(int);
extern void adxm_sleep_thread(void);
extern void ExitDeleteThread(void);

void adxm_server5_thread_main(void)
{
    while (!D_0036fc70) {
        int status;
        ++D_0036fc10;
        D_0036fbec = 1;
        status = svm_exec_type5_servers();
        D_0036fbec = 0;
        if (D_0036fbe0 == 1) {
            D_0036fbe0 = 0;
            adxm_sleep_thread();
        }
        if (!status) {
            if (adxm_has_all_threads() == 1 && adxm_resume_thread(D_0036fc3c) == D_0036fc3c)
                adxm_wakeup_thread(D_0036fc3c);
            adxm_sleep_thread();
        }
    }
    D_0036fc78 = 1;
    ExitDeleteThread();
}
