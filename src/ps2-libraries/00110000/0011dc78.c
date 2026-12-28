extern int DIntr(void);
extern void EIntr(void);
extern void sceIpuInit(void);

/* Stop the two DMA channels before clearing their transfer counts. */
void sceMpegInit(void)
{
    int previous = DIntr();
    volatile unsigned *enable_read = (volatile unsigned *)0x1000f520;
    volatile unsigned *enable_write = (volatile unsigned *)0x1000f590;
    volatile unsigned *first_control = (volatile unsigned *)0x1000b000;
    volatile unsigned *second_control = (volatile unsigned *)0x1000b400;
    *enable_write = *enable_read | 0x00010000u;
    *first_control &= ~0x100u;
    *second_control &= ~0x100u;
    *enable_write = *enable_read & ~0x00010000u;
    if (previous)
        EIntr();
    *(volatile unsigned *)0x1000b020 = 0;
    *(volatile unsigned *)0x1000b420 = 0;
    sceIpuInit();
}
