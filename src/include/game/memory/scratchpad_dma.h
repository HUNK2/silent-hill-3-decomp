#ifndef SH3_GAME_MEMORY_SCRATCHPAD_DMA_H
#define SH3_GAME_MEMORY_SCRATCHPAD_DMA_H

/* Functions of game/memory/scratchpad_dma.c. */
void scratchpad_dma_wait_to(int limit);
void scratchpad_dma_wait_from(int limit);
void scratchpad_dma_start_to(unsigned a, unsigned b, unsigned c);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   scratchpad_dma_start_from. */

#endif
