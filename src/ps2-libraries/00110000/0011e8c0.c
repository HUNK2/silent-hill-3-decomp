typedef struct {
    unsigned char reserved0[0x1b0];
    unsigned counter;
    unsigned char reserved1[0x818 - 0x1b4];
    unsigned resetting;
} Device;
extern int DIntr(void);
extern void EIntr(void);
extern void sceIpuSync(int, int);

void mpeg_reset_ipu_and_dma(Device *device)
{
    int interrupts;
    volatile unsigned *enable_read;
    volatile unsigned *enable_write;
    device->resetting = 1;
    device->counter = 0;

    interrupts = DIntr();
    enable_read = (volatile unsigned *)0x1000f520;
    enable_write = (volatile unsigned *)0x1000f590;
    *enable_write = *enable_read | 0x10000u;
    *(volatile unsigned *)0x1000b000 = 0;
    *(volatile unsigned *)0x1000b400 = 0;
    *(volatile unsigned *)0x1000d400 = 0;
    *enable_write = *enable_read & ~0x10000u;
    if (interrupts)
        EIntr();
    *(volatile unsigned *)0x1000b020 = 0;
    *(volatile unsigned *)0x1000b420 = 0;
    *(volatile unsigned *)0x1000d420 = 0;
    *(volatile unsigned *)0x10002010 = 0x40000000u;
    sceIpuSync(0, 0);
}

