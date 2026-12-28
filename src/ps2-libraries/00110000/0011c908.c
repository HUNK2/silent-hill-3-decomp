typedef struct {
    unsigned int remaining;
    unsigned int address;
} Transfer;

/* Start the next IPU input DMA block; returns 1 when nothing remains. */
int mpeg_on_csc_input_dma_end(void *context, Transfer *transfer)
{
    *(volatile unsigned int *)0x1000e010 = 0x10;
    if (transfer->remaining == 0)
        return 1;
    if (transfer->remaining > 0xffff) {
        *(volatile unsigned int *)0x1000b410 = transfer->address;
        *(volatile unsigned int *)0x1000b420 = 0xffff;
        *(volatile unsigned int *)0x1000b400 = 0x101;
        transfer->address = (transfer->address + 0xffff0) & 0xfffffff;
        transfer->remaining -= 0xffff;
    } else {
        *(volatile unsigned int *)0x1000b410 = transfer->address;
        *(volatile unsigned int *)0x1000b420 = transfer->remaining;
        *(volatile unsigned int *)0x1000b400 = 0x101;
        transfer->remaining = 0;
    }
    sh3_ee_sync_enable();
    return 0;
}
