#ifndef SH3_GAME_SAVE_SAVE_DATA_H
#define SH3_GAME_SAVE_SAVE_DATA_H

/* Functions of game/save/save_data.c. */
void save_data_clear_continue(void);
void save_data_store_game(void *dst);
int save_data_restore_game(unsigned char *a0, int a1);
void save_data_pack_system(unsigned char *object0);
void save_data_set_request_type(char x);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   save_data_can_continue,
   save_data_unpack_system,
   save_data_get_request_type. */

#endif
