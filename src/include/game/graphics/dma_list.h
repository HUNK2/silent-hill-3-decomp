#ifndef SH3_GAME_GRAPHICS_DMA_LIST_H
#define SH3_GAME_GRAPHICS_DMA_LIST_H

/* Functions of game/graphics/dma_list.c. */
void dma_list_reset(void);
void *dma_list_get_buffer_end(void);
void dma_list_add_packet(const short *packet);
void dma_list_add_texflush(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   dma_list_add_ref,
   dma_list_finish. */

#endif
