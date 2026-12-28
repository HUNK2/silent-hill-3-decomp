#ifndef SH3_GAME_SAVE_MEMORY_CARD_SERVER_H
#define SH3_GAME_SAVE_MEMORY_CARD_SERVER_H

/* Functions of game/save/memory_card_server.c. */
int mc_server_start_thread(unsigned char *arg0);
int mc_server_update_slot_count(char *p);
int mc_server_update_card(char *p);
int mc_server_change_dir(char *p, int id);
int mc_server_set_file_info(char *p, char *id, char *arg2, int arg3);
int mc_server_make_dir(char *p, int id);
int mc_server_delete(char *p, int id);
int mc_server_list_files(char *p, const char *id, int arg2, int arg3, void *arg4);
int mc_server_count_files(int arg0, int arg1);
int mc_server_update_entry_space(char *p, char *id);
int mc_server_format(char *p);
int mc_server_open(char *p, int id, int arg2);
int mc_server_close(char *p, int id);
int mc_server_read(char *p, int id, int arg2, int arg3);
int mc_server_write(char *p, int id, int arg2, int arg3);
int mc_server_seek(char *p, int id, int arg2);
int mc_server_check_cards(char *p);
int mc_server_select_card(char *p, int row, int col);
int mc_server_deselect_card(unsigned char *p);
int mc_server_refresh_dir(char *p);
int mc_server_open_dir(char *p, const char *path);
int mc_server_create_dir(char *p, const char *path);
int mc_server_delete_and_refresh(int arg0, int arg1);
int mc_server_read_file(char *p, int key, int a, int id, int c);
void mc_server_copy_card_state(int *p, int *q);
void mc_server_reset_selection(int arg0);
int mc_server_is_selection_valid(void);
int mc_server_start_poll(void);
int mc_server_stop_poll(void);
int mc_server_request_check(void);
int mc_server_request_select(int left, int right);
int mc_server_request_deselect(int left, int right);
int mc_server_request_open_dir(const char *path);
int mc_server_request_list_files(const char *path, unsigned int first, int count, void *entries);
int mc_server_request_create_dir(const char *path);
int mc_server_request_read_file(const char *path, void *buffer, int arg2, int arg3);
int mc_server_request_create_file(const char *path, void *buffer, int arg2, int arg3);
int mc_server_request_write_file(const char *path, void *buffer, int arg2, int arg3, unsigned int arg4);
int mc_server_request_format(void);
int mc_server_is_request_done(unsigned int minimum, int requireComplete);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   mc_server_init,
   mc_server_update_poll,
   mc_server_delete_dir,
   mc_server_write_file,
   mc_server_sum_file_clusters,
   mc_server_request_delete_dir,
   mc_server_get_card_state,
   mc_server_get_selection,
   mc_server_get_file_clusters. */

#endif
