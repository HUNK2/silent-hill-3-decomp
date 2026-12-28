/* The kernel service publishes the completion flag and 64-bit result. */
typedef struct {
    volatile int complete;
    int reserved;
    volatile unsigned long long result;
} Completion;

extern void SetVSyncFlag(volatile int *, volatile unsigned long long *);
extern int DIntr(void);
extern void EIntr(void);

unsigned long long gs_wait_vsync_get_status(void)
{
    Completion completion;
    int was_enabled;

    completion.complete = 0;
    SetVSyncFlag(&completion.complete, &completion.result);
    was_enabled = DIntr();
    *(volatile unsigned *)0x1000f000 = 4;
    sh3_ee_sync_loads();
    if (was_enabled)
        EIntr();

    while (!(*(volatile unsigned *)0x1000f000 & 4) && !completion.complete) {
    }

    was_enabled = DIntr();
    *(volatile unsigned *)0x1000f000 = 4;
    sh3_ee_sync_loads();
    if (was_enabled)
        EIntr();
    return completion.result;
}
