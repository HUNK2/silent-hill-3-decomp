#ifndef SH3_GAME_EFFECT_EFFECT_PACKET_QUEUE_H
#define SH3_GAME_EFFECT_EFFECT_PACKET_QUEUE_H

/* Functions of game/effect/effect_packet_queue.c. */
void effect_packet_group_reset(int arg0);
void effect_texture_clear_use_all(void);
void effect_texture_queue_reset(unsigned char *object0);
void effect_packet_open_direct(int arg0);
void effect_packet_close_direct(int arg0);
void effect_packet_reset_groups(void);
void effect_packet_finish(int arg0);
int effect_packet_queue_texture(int bank, int index);
int effect_packet_is_texture_queue_full(int arg0);
void effect_packet_allocate_buffers(void);
void effect_packet_init(int a, int b);
void effect_packet_reset(void);
int effect_packet_get_free_bytes(int index);
void effect_packet_reopen_direct(char *x);
void effect_packet_suspend_direct(char *x);
void effect_packet_send_group(int index);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   effect_packet_add_default_test,
   effect_packet_get_current,
   effect_packet_open. */

#endif
