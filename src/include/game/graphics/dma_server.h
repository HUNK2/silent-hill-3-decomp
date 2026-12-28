#ifndef SH3_GAME_GRAPHICS_DMA_SERVER_H
#define SH3_GAME_GRAPHICS_DMA_SERVER_H

/* Functions of game/graphics/dma_server.c. */
int dma_server_start_thread(int *arg0);
void dma_channel_stop(int arg0);
void dma_channel_start_chain(int channel, unsigned int address);
void dma_channel_run_chain(int arg0, int arg1);
void dma_server_mark_cache_flushed(void);
int dma_server_flush_cache(int a0);
void dma_server_run_command(int arg0, int arg1);
int dma_server_is_running(int index);
void dma_server_wait(int arg0, int arg1, int arg2);
int dma_server_queue_marker(int arg0);
int dma_server_queue_packet(int a0, char *a1);
int dma_server_queue_wait_channel(int a0, int a1, unsigned int a2, unsigned int a3);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   dma_server_needs_cache_flush,
   dma_server_open,
   dma_server_begin_command,
   dma_server_add_argument,
   dma_server_end_command. */

#endif
