/* DMA channel fields are named for their observed role in the setup. */
typedef union {
    unsigned word;
    struct {
        unsigned direction : 1;
        unsigned reserved1 : 1;
        unsigned mode : 2;
        unsigned reserved2 : 4;
        unsigned start : 1;
        unsigned reserved3 : 23;
    } bits;
} Control;
typedef struct {
    Control control;
    unsigned reserved1[3];
    unsigned address;
    unsigned reserved2[3];
    unsigned count;
} Channel;

extern unsigned dma_convert_spr_address(unsigned);
extern void dma_wait_idle(Channel *);

void sceDmaRecvI(Channel *channel, unsigned address, unsigned count)
{
    unsigned mapped = dma_convert_spr_address(address);
    Control control;
    dma_wait_idle(channel);
    if (channel->address != 0xffffffffu)
        channel->address = mapped;
    channel->count = count;
    control = channel->control;
    control.bits.mode = 2;
    control.bits.direction = 0;
    control.bits.start = 1;
    channel->control = control;
}

