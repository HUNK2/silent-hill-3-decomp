#ifndef SH3_GAME_GRAPHICS_VBLANK_SYNC_H
#define SH3_GAME_GRAPHICS_VBLANK_SYNC_H

/* Functions of game/graphics/vblank_sync.c. */
int vblank_count_tick(int i);
int vblank_wait_interrupt(int a0, int a1);
int vblank_wait_frame(int arg0, int arg1);
void vblank_wait_start(int arg0);
void vblank_wait_end(int arg0);
int vblank_wait(int arg0, int arg1);
void vblank_count_start_tick(void);
void vblank_wait_frame_start(int arg0);
int vblank_get_frame_ticks(void);
void vblank_worker_thread(int index);
int vblank_start_threads(int first, int second);
unsigned char *vblank_get_callback_queue(int arg0);

#endif
