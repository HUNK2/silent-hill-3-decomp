extern int DIntr(void);
extern void EIntr(void);

/* Stop one DMA channel with the controller suspended. */
unsigned sceDmaPause(volatile unsigned *channel)
{
    int interrupts = DIntr();
    unsigned enable = *(volatile unsigned *)0x1000f520;
    unsigned previous;

    if (!(enable & 0x10000u))
        *(volatile unsigned *)0x1000f590 = enable | 0x10000u;
    (void)*(volatile unsigned *)0x1000e000;
    previous = *channel;
    *channel = previous & ~0x100u;
    *(volatile unsigned *)0x1000f590 = enable;
    if (interrupts)
        EIntr();
    return previous;
}
