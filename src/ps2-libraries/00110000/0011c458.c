extern int DIntr(void);
extern void EIntr(void);
void mpeg_start_dma_from_ipu(unsigned int addr, int size) {
    int prev = DIntr();
    *(volatile unsigned int *)0x1000b010 = (addr & 0x0fffffffu) | 0x80000000u;
    *(volatile int *)0x1000b020 = size >> 4;
    *(volatile unsigned int *)0x1000b000 = 0x100;
    if (prev) {
        EIntr();
    }
}