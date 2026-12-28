/* The status and retry threshold are inferred from the ioctl loop. */
extern const char D_003c2d50[], D_003c2d28[];
extern void debug_printf(const char *, ...);
extern void htci_delay(void), srd_wait_and_lock(void), srd_unlock(void);
extern void srd_set_trace_code(int);
extern int sceIoctl(int, int, int *);

int htci_wait_by_fd(int fd)
{
    int status, result;
    unsigned int attempt = 0;
    int expired;
    for (;;) {
        srd_wait_and_lock();
        srd_set_trace_code(0x9c4);
        result = sceIoctl(fd, 1, &status);
        srd_set_trace_code(0x9c5);
        srd_unlock();
        expired = attempt > 0x19f0a0;
        ++attempt;
        if (result < 0) {
            debug_printf(D_003c2d28, fd, result);
            return 0;
        }
        if (status == 0)
            break;
        if (expired) {
            debug_printf(D_003c2d50);
            return 0;
        }
        htci_delay();
    }
    return 1;
}
