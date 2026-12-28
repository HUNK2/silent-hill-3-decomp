/* Check the recorded thread IDs before forwarding the wake requests. */
extern volatile int D_0036fc38, D_0036fc3c;
extern int adxm_resume_thread(int);
extern void adxm_wakeup_thread(int);
extern int adxm_has_all_threads(void);

void adxm_resume_server_threads(void)
{
    if (adxm_resume_thread(D_0036fc38) == D_0036fc38)
        adxm_wakeup_thread(D_0036fc38);
    if (adxm_has_all_threads() == 1 && adxm_resume_thread(D_0036fc3c) == D_0036fc3c)
        adxm_wakeup_thread(D_0036fc3c);
}
