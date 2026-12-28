/* Reset the IPU, load its tables through the input FIFO, then reset it again.
   0x10002000 is the command, 0x10002010 the control, 0x10007010 the FIFO.
   The last entry of the first table is read again for each of its four
   writes, so that table is declared volatile. */

extern volatile sh3_fifo_word D_0034ce70[];
extern const sh3_fifo_word D_0034cec0[];
extern void ipu_init_set_to_dma_chcr(int);

void sceIpuInit(void)
{
    ipu_init_set_to_dma_chcr(1);
    *(volatile unsigned *)0x10002010 = 0x40000000;
    while (*(volatile int *)0x10002010 < 0)
        ;
    *(volatile unsigned *)0x10002000 = 0;
    while (*(volatile int *)0x10002010 < 0)
        ;
    *(volatile sh3_fifo_word *)0x10007010 = D_0034ce70[0];
    *(volatile sh3_fifo_word *)0x10007010 = D_0034ce70[1];
    *(volatile sh3_fifo_word *)0x10007010 = D_0034ce70[2];
    *(volatile sh3_fifo_word *)0x10007010 = D_0034ce70[3];
    *(volatile sh3_fifo_word *)0x10007010 = D_0034ce70[4];
    *(volatile sh3_fifo_word *)0x10007010 = D_0034ce70[4];
    *(volatile sh3_fifo_word *)0x10007010 = D_0034ce70[4];
    *(volatile sh3_fifo_word *)0x10007010 = D_0034ce70[4];
    *(volatile unsigned *)0x10002000 = 0x50000000;
    while (*(volatile int *)0x10002010 < 0)
        ;
    *(volatile unsigned *)0x10002000 = 0x58000000;
    while (*(volatile int *)0x10002010 < 0)
        ;
    sh3_fifo_write((volatile void *)0x10007010, &D_0034cec0[0]);
    sh3_fifo_write((volatile void *)0x10007010, &D_0034cec0[1]);
    *(volatile unsigned *)0x10002000 = 0x60000000;
    while (*(volatile int *)0x10002010 < 0)
        ;
    *(volatile unsigned *)0x10002000 = 0x90000000;
    while (*(volatile int *)0x10002010 < 0)
        ;
    *(volatile unsigned *)0x10002010 = 0x40000000;
    while (*(volatile int *)0x10002010 < 0)
        ;
    *(volatile unsigned *)0x10002000 = 0;
    while (*(volatile int *)0x10002010 < 0)
        ;
}
