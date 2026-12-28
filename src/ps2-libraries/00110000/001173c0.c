typedef struct {
    unsigned base;
    unsigned stride;
    unsigned count;
    unsigned output_control;
    unsigned input_base;
    unsigned input_count;
    unsigned input_control;
    struct { unsigned mode : 7; unsigned : 1; unsigned low : 4; unsigned : 4; unsigned high : 2; } command;
} Transfer;

extern void ipu_set_from_dma_chcr(unsigned control);
extern void ipu_set_to_dma_chcr(unsigned control);

void sceIpuRestartDMA(Transfer *transfer)
{
    unsigned mode = transfer->command.mode;
    unsigned offset = transfer->command.high + transfer->command.low;
    unsigned base = transfer->base - (offset << 4);
    unsigned count = transfer->count + offset;
    unsigned input = transfer->input_base;

    if (input != 0 && transfer->input_count != 0) {
        *(volatile unsigned *)0x1000b010 = input;
        *(volatile unsigned *)0x1000b020 = transfer->input_count;
        ipu_set_from_dma_chcr(transfer->input_control | 0x100);
    }
    while (*(volatile int *)0x10002010 < 0) {
    }
    *(volatile unsigned *)0x10002000 = mode;
    while (*(volatile int *)0x10002010 < 0) {
    }
    if (base != 0 && count != 0) {
        *(volatile unsigned *)0x1000b410 = base;
        *(volatile unsigned *)0x1000b430 = transfer->stride;
        *(volatile unsigned *)0x1000b420 = count;
        ipu_set_to_dma_chcr(transfer->output_control | 0x100);
    }
}


