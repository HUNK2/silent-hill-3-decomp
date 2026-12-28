#ifndef SH3_GAME_CHARACTER_CHARACTER_PACKET_BUFFERS_H
#define SH3_GAME_CHARACTER_CHARACTER_PACKET_BUFFERS_H

/* Functions of game/character/character_packet_buffers.c. */
void character_packet_setup_mode_0(int id);
void character_packet_setup_mode_1(int id);
void character_packet_setup_mode_2(int arg0);
void character_packet_setup_mode_3(int mode);
void character_packet_setup_extra_pool(int arg0, int arg1, int arg2, int arg3);
void character_packet_init(int a0);
void character_packet_begin_frame(void);
void character_packet_select_pool(unsigned id);
void character_packet_use_main_pool(void);
void character_packet_use_extra_pool(void);
void character_packet_request_mode(char x);
int character_packet_is_mode_2(void);
void character_packet_next_packet(void);
void *character_packet_next_vif0_packet(void);
void *character_packet_next_ot(void);
int character_packet_next_work(void);
void *character_packet_next_vertices(void);
void *character_packet_next_normals(void);
void character_packet_wait_packet(void);
void character_packet_wait_ot(void);
int FUN_001d1ee0(int *p);
int character_packet_get_vif0_packet(void);
void *character_packet_get_work_at(int i);
void character_packet_set_packet_transfer(int arg0);
void character_packet_set_ot_transfer(int arg0);
unsigned character_packet_wait_all(void);
void character_packet_reset_transfers(void);
int character_packet_count_work(void);
int character_packet_count_extra_work(void);
int FUN_001d1fc0(int *p);
int character_packet_get_ot_size(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   character_packet_ring_init,
   character_packet_get_packet. */

#endif
