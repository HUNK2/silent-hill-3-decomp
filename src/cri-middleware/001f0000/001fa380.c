extern volatile int D_0036fbe0;
extern int D_0036fbc0;
extern int ChangeThreadPriority(int, int);
extern void adxm_wakeup_thread(int);
extern int adxm_resume_thread(int);
extern int adxm_suspend_thread(int);
extern void svm_report_error(const char *, ...);
extern const char D_003c0560[];

int adxm_goto_svr_border(int thread, int priority)
{
    int attempt;
    if (thread) {
        D_0036fbe0 = 1;
        ChangeThreadPriority(thread, D_0036fbc0);
        for (attempt = 0; attempt < 200000000; ++attempt) {
            adxm_wakeup_thread(thread);
            adxm_resume_thread(thread);
            if (D_0036fbe0 == 0)
                break;
        }
        if (attempt == 200000000)
            svm_report_error(D_003c0560);
        ChangeThreadPriority(thread, priority);
        adxm_suspend_thread(thread);
    }
}
