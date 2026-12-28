#ifndef SH3_GAME_GRAPHICS_VIF_DMA_CHANNELS_H
#define SH3_GAME_GRAPHICS_VIF_DMA_CHANNELS_H

/* Functions of game/graphics/vif_dma_channels.c. */
void vif0_dma_init(void);
void vif0_dma_wait(void);
void vif0_wait_idle(void);
void vif0_dma_send(void *data, unsigned flag);
void vif1_dma_init(void);

#endif
