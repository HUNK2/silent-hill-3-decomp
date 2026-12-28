#ifndef SH3_GAME_SAVE_MEMORY_CARD_H
#define SH3_GAME_SAVE_MEMORY_CARD_H

#include "basic.h"

/* Functions of game/save/memory_card.c. */
void mc_wait_before_retry(int arg0, unsigned short arg1);
void mc_store_port_slot(unsigned char *object0, int arg1, int arg2);
void mc_reset_port_slot(s32 *sp);
int mc_request_set_file_info(int arg0, int arg1, int arg2, int arg3);
int mc_request_get_entry_space(unsigned char *object0, int arg1);
int mc_request_delete(unsigned char *object0, int arg1);
int mc_request_get_dir(int arg0, int arg1, int arg2, int arg3, int arg4);
int mc_request_change_dir(int arg0, int arg1, int arg2);
int mc_request_make_dir(unsigned char *object0, int arg1);
int mc_request_open(int arg0, int arg1, int arg2);
int mc_request_close(unsigned char *object0, int arg1);
int mc_request_read(volatile int *p, int a, int b, int c);
int mc_request_write(volatile int *p, int a, int b, int c);
int mc_request_seek(volatile int *p, int a, int b, int c);
int mc_request_format(unsigned char *object0);
int mc_poll_request(int arg0);
void mc_set_port_slot(char *x, int arg1, int arg2);
char *mc_get_target_slot(char *p);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   mc_request_get_slot_max,
   mc_request_get_info,
   mc_should_retry,
   mc_is_request_pending,
   mc_init,
   mc_set_unread_words,
   mc_clear_port_slot,
   mc_get_slot_max,
   mc_get_info,
   mc_set_file_info,
   mc_get_entry_space,
   mc_delete,
   mc_get_dir,
   mc_change_dir,
   mc_make_dir,
   mc_open,
   mc_close,
   mc_read,
   mc_write,
   mc_seek,
   mc_format,
   mc_wait_request,
   mc_get_port_info,
   mc_get_slot_info. */

#endif
