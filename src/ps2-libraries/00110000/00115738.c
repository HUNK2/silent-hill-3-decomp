/* Wait for the device busy flag, reporting and resetting after timeout. */
extern const char D_003bba28[];
extern void kernel_tty_printf(const char *, ...);
extern void sceDmaPause(volatile unsigned int *);

void dma_wait_idle(volatile unsigned int *status)
{
    int timeout = 0x1000000;
    while (*status & 0x100u) {
        if (--timeout < 0) {
            kernel_tty_printf(D_003bba28);
            sceDmaPause(status);
        }
    }
}
