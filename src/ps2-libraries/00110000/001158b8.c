/* Resets the ten DMA channels, then the controller status. */
extern unsigned D_003bba40[]; /* Nonzero for each channel to clear. */
extern volatile unsigned *D_0034cdf8[]; /* Channel register blocks. */
extern int dma_clear_bytes(void *, int);
extern int sceDmaPutEnv(void *);

typedef struct {
    unsigned word[5]; /* Controller setup, field roles unknown. */
} Setup;

unsigned sceDmaReset(int restart)
{
    Setup setup;
    unsigned previous = *(volatile unsigned *)0x1000e000 & 1;
    int i;

    for (i = 0; i < 10; i++) {
        if (D_003bba40[i]) {
            D_0034cdf8[i][0x80 / 4] = 0;
            D_0034cdf8[i][0x00 / 4] = 0;
            D_0034cdf8[i][0x30 / 4] = 0;
            D_0034cdf8[i][0x10 / 4] = 0;
            D_0034cdf8[i][0x50 / 4] = 0;
            D_0034cdf8[i][0x40 / 4] = 0;
        }
    }

    *(volatile unsigned *)0x1000e010 = 0xff1f;
    *(volatile unsigned *)0x1000e010 &= 0xff1f0000;
    dma_clear_bytes(&setup, sizeof(setup));
    sceDmaPutEnv(&setup);
    if (restart == 1)
        *(volatile unsigned *)0x1000e000 |= 1;
    return previous;
}
