/* Interrupt-state result and the MMIO register role are provisional. */
extern int DIntr(void);
extern void EIntr(void);

void gs_wait_vblank_start(void)
{
    int was_enabled = DIntr();
    *(volatile unsigned *)0x1000f000 = 4;
    sh3_ee_sync_loads();
    if (was_enabled)
        EIntr();

    while (!(*(volatile unsigned *)0x1000f000 & 4)) {
    }

    was_enabled = DIntr();
    *(volatile unsigned *)0x1000f000 = 4;
    sh3_ee_sync_loads();
    if (was_enabled)
        EIntr();
}
