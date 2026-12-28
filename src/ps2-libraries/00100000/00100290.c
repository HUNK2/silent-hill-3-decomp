/* DMA channel control register. Field names are provisional. */
typedef struct {
    unsigned int direction : 1;
    unsigned int reserved0 : 1;
    unsigned int mode : 2;
    unsigned int reserved1 : 4;
    unsigned int start : 1;
    unsigned int reserved2 : 23;
} Control;

typedef struct {
    Control control;
    unsigned unknown0[7];
    unsigned words;
    unsigned unknown1[3];
    unsigned tag;
} Channel;

extern int dma_find_channel_index(Channel *);
extern int dma_server_is_running(int);
extern void dma_wait_channel_idle(Channel *);

void dma_send_chain(Channel *channel, unsigned address)
{
    int index = dma_find_channel_index(channel);
    Control control;

    if (index != -1 && !dma_server_is_running(index)) {
        /* Convert scratchpad and main memory addresses to DMA addresses. */
        if ((address & 0xf0000000) == 0x70000000) {
            address = (address & 0x0fffffff) | 0x80000000;
        } else if ((address & 0xf0000000) != 0x10000000) {
            address &= 0x0fffffff;
        }

        dma_wait_channel_idle(channel);
        if (channel->tag != -1) {
            channel->tag = address;
        }
        channel->words = 0;
        control = channel->control;
        control.mode = 1;
        control.start = 1;
        control.direction = 1;
        channel->control = control;
    }
}
