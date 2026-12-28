#ifndef SH3_GAME_GRAPHICS_PACKET_BUFFER_RING_H
#define SH3_GAME_GRAPHICS_PACKET_BUFFER_RING_H

/* Functions of game/graphics/packet_buffer_ring.c. */
int packet_ring_wait_transfer(int *arg0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   packet_ring_init,
   packet_ring_advance,
   packet_ring_set_transfer,
   packet_queue_clear,
   packet_ring_get_count. */

#endif
