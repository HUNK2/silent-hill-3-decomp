/* Clear the pending wake flag after waking the same recorded thread. */
typedef struct {
    int status;
    unsigned int opaque[11];
} ThreadInfo;

extern volatile int D_0036fbf4, D_0036fc34;
extern int ReferThreadStatus(int, ThreadInfo *);
extern int WakeupThread(int);

void adxm_wake_vsync_waiter(void)
{
    ThreadInfo info;
    if (D_0036fbf4 == 1) {
        ReferThreadStatus(D_0036fc34, &info);
        if ((info.status == 4 || info.status == 12) &&
            WakeupThread(D_0036fc34) == D_0036fc34)
            D_0036fbf4 = 0;
    }
}
