/* Transfer one DMA descriptor and optionally wait for completion. */
typedef struct { const void *source; void *destination; int length, flags; } Dma;
extern Dma D_003ce280;
extern int sceSifSetDma(Dma *, int), sceSifDmaStat(int);

int sdr_transfer_to_iop(const void *source, void *destination, int length, int mode)
{
    int transfer;
    if (mode == 0)
        goto failed;
    D_003ce280.source = source;
    D_003ce280.destination = destination;
    D_003ce280.length = length;
    D_003ce280.flags = 0;
    transfer = sceSifSetDma(&D_003ce280, 1);
    if (transfer != 0)
        goto wait;
failed:
    return -1;
wait:
    if (mode == 1)
        while (sceSifDmaStat(transfer) >= 0) {
        }
    return 0;
}
