/* DMA completion callback. The fixed addresses are the EE hardware registers
 * D_STAT (1000e010), D3/D4 channel MADR, QWC and CHCR (1000b0x0) and IPU_CMD. */
typedef struct {
    volatile int completed;
    int error;
    volatile int remaining;
    unsigned address;
    int expected;
} TransferState;

int mpeg_on_csc_output_dma_end(int interrupt, TransferState *state)
{
    int penultimate;

    *(volatile unsigned *)0x1000e010 = 8;
    ++state->completed;
    if (*(volatile unsigned *)0x1000b020 || (*(volatile unsigned *)0x1000b000 & 0x100u)) {
        state->error = 1;
        return 0;
    }
    penultimate = state->expected - 1;
    if (state->completed < penultimate) {
        *(volatile unsigned *)0x1000b010 = state->address;
        *(volatile unsigned *)0x1000b020 = 0xffc0;
        *(volatile unsigned *)0x1000b000 = 0x100;
        *(volatile unsigned *)0x10002000 = 0x700003ffu;
        state->address = (state->address + 0xffc00u) & 0x0fffffffu;
    } else if (state->completed == penultimate) {
        state->remaining -= state->completed * 1023;
        *(volatile unsigned *)0x1000b010 = state->address;
        *(volatile unsigned *)0x1000b020 = (unsigned)state->remaining << 6;
        *(volatile unsigned *)0x1000b000 = 0x100;
        *(volatile unsigned *)0x10002000 = (unsigned)state->remaining | 0x70000000u;
    }
    sh3_ee_sync_enable();
    return 0;
}
