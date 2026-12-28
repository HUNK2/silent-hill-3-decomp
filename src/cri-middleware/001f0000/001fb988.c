/* Release the subsystem after its last user leaves. */
extern int D_0036fbb4, D_00376ca8, D_0036fbb8;
extern volatile int D_0036fc34;

extern void adxm_destroy_server6_thread(void);
extern void adxm_destroy_server5_thread(void);
extern void adxm_destroy_vsync_thread(void);
extern void adxm_destroy_usr_vsync_thread(void);
extern void adxm_destroy_lock_thread(void);
extern int ChangeThreadPriority(int, int);
extern void svm_set_lock_callback(int, int);
extern void svm_set_unlock_callback(int, int);
extern void svm_finish(void);

void adxm_shutdown_all_threads(void)
{
    if (--D_0036fbb4 == 0) {
        adxm_destroy_server6_thread();
        adxm_destroy_server5_thread();
        adxm_destroy_vsync_thread();
        adxm_destroy_usr_vsync_thread();
        adxm_destroy_lock_thread();
        ChangeThreadPriority(D_0036fc34, D_00376ca8);
        svm_set_lock_callback(0, 0);
        svm_set_unlock_callback(0, 0);
        D_0036fbb8 = 0;
        svm_finish();
    }
}
