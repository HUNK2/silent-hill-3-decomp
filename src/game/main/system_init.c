/* main/system_init: 0x00172f70 to 0x00172fa0. The grouping is a guess. */

#include "game/main/system_init.h"
#include "game/graphics/transfer_channels.h"
#include "game/graphics/vblank_sync.h"
#include "game/input/pad_manager.h"
#include "game/memory/thread_stacks.h"

extern void *draw_packet_init(void);
extern int callback_queue_add(void *, void (*)(void), void *, int);

void system_init_hardware(void)
{
    thread_stacks_allocate();
    draw_packet_init();
    transfer_channel_init();
}

int system_init_pad_vsync(void) { void *p; pad_init(); p=vblank_get_callback_queue(0); return callback_queue_add(p,vblank_count_start_tick,0,1); }
