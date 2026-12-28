/* graphics/vif_dma_channels: 0x001d8b30 to 0x001d8c50. The grouping is likely. */

#include "game/graphics/vif_dma_channels.h"

/* Bit 6 of the channel control byte is set from the second argument. */
typedef struct { unsigned char low:6, enabled:1, high:1; } Control;

extern void dma_send_chain(Control *, void *);
extern int dma_sync_channel(int, int, int);
extern void memset(void *, int, int);
extern int sceDmaGetChan(int);
extern int vif1_dma_channel;

void vif0_dma_init(void)
{
    extern int vif0_dma_channel;
    int result2;

    memset(&vif0_dma_channel, 0, 4);
    result2 = sceDmaGetChan(0);
    vif0_dma_channel = result2;
}

void vif0_dma_wait(void)
{
    extern int vif0_dma_channel;
    int lVar1;

    do {
        lVar1 = dma_sync_channel(vif0_dma_channel,0,0);
    } while (lVar1 != 0);
}

/* Volatile device register widths are inferred from the observed accesses. */

void vif0_wait_idle(void)
{
    unsigned uVar1;

    vif0_dma_wait();
    do {
        uVar1 = (*(volatile unsigned int *)0x10003800);
    } while ((uVar1 & 0xf000003) != 0);
}

void vif0_dma_send(void *data, unsigned flag)
{
    extern Control *vif0_dma_channel;
    vif0_dma_wait();
    vif0_dma_channel->enabled = flag;
    dma_send_chain(vif0_dma_channel, data);
}

void vif1_dma_init(void)
{
    int result2;

    memset(&vif1_dma_channel, 0, 4);
    result2 = sceDmaGetChan(1);
    vif1_dma_channel = result2;
}
