/* DMA channel control register. Field names are provisional. */
typedef struct {
    unsigned char direction : 1;
    unsigned char reserved0 : 1;
    unsigned char mode : 2;
    unsigned char reserved1 : 4;
    unsigned char start : 1;
    unsigned char reserved2 : 7;
    unsigned char reserved3[2];
} ControlFields;

typedef union {
    ControlFields fields;
    float raw;
} Control;

typedef struct {
    Control control;
    unsigned unknown0[3];
    unsigned address;
    unsigned unknown1[3];
    unsigned words;
} Channel;

extern int dma_find_channel_index(Channel *);
extern int dma_server_is_running(int);
extern void dma_wait_channel_idle(Channel *);

void dma_send_normal(Channel *channel, unsigned address, unsigned words)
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
        if (channel->address != -1) {
            channel->address = address;
        }
        channel->words = words;
        control = channel->control;
        control.fields.mode = 0;
        control.fields.start = 1;
        control.fields.direction = 1;
        channel->control = control;
    }
}
