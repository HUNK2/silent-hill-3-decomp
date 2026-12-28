/* Ghidra draft. Types, field offsets and prototypes are provisional. */
/* Register-based calling conventions are inferred and need review. */
extern unsigned char D_003494d0[];
extern int kernel_tty_printf(int, ...);

void dma_wait_channel_idle(volatile unsigned *status)
{
    unsigned iVar1;

    iVar1 = 0x1000000;
    while ((*status & 0x100) != 0) {
        iVar1 = iVar1 + -1;
        if ((int)iVar1 < 0) {
            kernel_tty_printf((int)D_003494d0);
        }
    }
}
