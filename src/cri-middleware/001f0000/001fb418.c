/* The routine at 0020e8a8 is declared with an int result, which this caller ignores. */
extern volatile int D_0036f0e0;
extern int D_0036fbb4;
extern volatile int D_0036fc94, D_0036fbe4, D_0036fbe8;
extern volatile int D_0036fc30, D_0036fc2c;
extern volatile long long D_0036fc20;
extern int (*D_0036fc98)(int);

extern void adxm_iwakeup_thread(int);
extern int adxm_has_all_threads(void);
extern int svm_exec_vsync_servers(void);

int adxm_vsync_handler(int value)
{
    ++D_0036f0e0;
    if (D_0036fc94 == 0) {
        D_0036fc94 = 1;
        if (D_0036fbb4 > 0) {
            if (D_0036fbe4 != 1)
                adxm_iwakeup_thread(D_0036fc30);
            if (adxm_has_all_threads() == 1 && D_0036fbe8 != 1)
                adxm_iwakeup_thread(D_0036fc2c);
            ++D_0036fc20;
        }
        svm_exec_vsync_servers();
        {
            register volatile int *busy = &D_0036fc94;
            *busy = 0;
        }
    }
    {
        int (*callback)(int) = D_0036fc98;
        if (callback)
            return callback(value);
    }
    return 0;
}



