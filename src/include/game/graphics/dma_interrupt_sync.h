#ifndef SH3_GAME_GRAPHICS_DMA_INTERRUPT_SYNC_H
#define SH3_GAME_GRAPHICS_DMA_INTERRUPT_SYNC_H

/* Functions of game/graphics/dma_interrupt_sync.c. */
int dma_sync_lock(int *p);
int dma_sync_unlock(int *p);
int dma_sync_clear_done(int *p);
int dma_sync_wait_done(int *p);
int dma_sync_init(void);
int dma_channel_sync_open(int arg0);
void dma_channel_lock(int arg0);
void dma_channel_unlock(int arg0);
void dma_channel_clear_done(int arg0);
void dma_channel_wait_done(int arg0);
int interrupt_enable(int i, int arg);
int interrupt_sync_wait(int *p);
int interrupt_sync_init(void);
void intc_sync_open(int arg0);
int intc_sync_wait(int arg0);
int intc_enable(int arg0);
void dmac_enable(int arg0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   dma_sync_open,
   interrupt_sync_open. */

#endif
