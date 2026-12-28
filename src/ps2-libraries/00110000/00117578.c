extern int DIntr(void);
extern void EIntr(void);

void ipu_init_set_to_dma_chcr(unsigned int value)
{
    DIntr();
    {
    volatile unsigned int *status = (volatile unsigned int *)0x1000f520;
    volatile unsigned int *control = (volatile unsigned int *)0x1000f590;
    volatile unsigned int *channel = (volatile unsigned int *)0x1000b400;
    unsigned int set = 0x10000u;
    unsigned int clear = ~set;
    *control = *status | set;
    *channel = value;
    *control = *status & clear;
    }
    EIntr();
}

