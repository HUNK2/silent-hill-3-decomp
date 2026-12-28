typedef struct {
    unsigned output_address;
    unsigned output_stride;
    unsigned output_count;
    unsigned output_control;
    unsigned input_address;
    unsigned input_count;
    unsigned input_control;
    unsigned bits;
    unsigned status;
} Registers;

extern void ipu_set_to_dma_chcr(unsigned);
extern void ipu_set_from_dma_chcr(unsigned);

void sceIpuStopDMA(Registers *snapshot)
{
    ipu_set_to_dma_chcr(1);
    snapshot->output_address = *(volatile unsigned *)0x1000b410;
    snapshot->output_stride = *(volatile unsigned *)0x1000b430;
    snapshot->output_count = *(volatile unsigned *)0x1000b420;
    snapshot->output_control = *(volatile unsigned *)0x1000b400;
    while (*(volatile unsigned *)0x10002010 & 0xf0) {
    }
    ipu_set_from_dma_chcr(0);
    snapshot->input_address = *(volatile unsigned *)0x1000b010;
    snapshot->input_count = *(volatile unsigned *)0x1000b020;
    snapshot->input_control = *(volatile unsigned *)0x1000b000;
    snapshot->bits = *(volatile unsigned *)0x10002020;
    snapshot->status = *(volatile unsigned *)0x10002010;
}
