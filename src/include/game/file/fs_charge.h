#ifndef SH3_GAME_FILE_FS_CHARGE_H
#define SH3_GAME_FILE_FS_CHARGE_H

/* Functions of game/file/fs_charge.c. */
void fs_charge_function_entry_hook(void);
int fs_charge_wait_wake(int *p, int flag);
void fs_charge_hook_empty(void);
int fs_charge_list_check(int *state);
int fs_charge_list_check_empty(int *state);
int fs_charge_entry_update_lock(int **work, int *record, int lock);
int fs_charge_update_locks(int *p, int flag);
int fs_charge_restore_unit_callback(int unused, int a, int b, int *output, int *c, int *d, unsigned char *args);
int fs_charge_save_unit_callback(int unused, int a, int b, int *output, int *c, int *d, unsigned char *args);
int fs_charge_swap_unit_callback(int unused, int a, int b, int *output, int *c, int *d, unsigned char *args);
int fs_charge_discard_unit_callback(int arg0, int arg1, volatile int arg2, int *volatile arg3, int *arg4, int *arg5, unsigned char *args);
int fs_charge_restore_unit(int *p, int value, int extra);
int fs_charge_save_unit(int *p, int value, int extra);
int fs_charge_swap_unit(int *p, int value, int extra);
int fs_charge_discard_unit(int *p, int value);
int fs_charge_read_unit_callback(int base, int end, int size, int *kind, int *number, int *position, unsigned char *args);
int fs_charge_block_compare(const void *left, const void *right, unsigned char *args);
int fs_charge_list_insert_sorted(void *p, int value);
int fs_charge_list_insert_from_tail(void *p, int value);
int fs_charge_list_take(void *p, int flag, int value);
int fs_charge_list_take_from_tail(void *p, int flag, int value);
int fs_charge_list_insert_either_end(char *p, char *a, int flag);
void *fs_charge_list_take_either_end(char *p, char *a, char *b, int flag);
int fs_charge_add_counts(int *p, int delta, int balance);
int fs_charge_entry_compare(const void *a, const void *b);
int fs_charge_scale_unit_count(int a, int b);
int fs_charge_return_blocks(void **work, void *pending, int *out);
int fs_charge_sort_entries(int *p);
int fs_charge_find_request(void **work, int key, int *p1, int *p2, int *p3, int *p4, int *p5);
int fs_charge_refresh_entries(void *p);
int fs_charge_process_loads(volatile int a);
int fs_charge_is_idle(int *p);
void fs_charge_thread_main(int *arg);
int fs_charge_get_work_size(int stride, int bytes, int reserved, int count);
int fs_charge_add_request(int *p, int a, int b, int c, int d, int e, int f);
int fs_charge_commit_requests(int *p);
int fs_charge_update_request_status(int *p, int repeat);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   fs_charge_debug_printf,
   fs_charge_lock,
   fs_charge_unlock,
   fs_charge_wake_worker,
   fs_charge_copy_block_to_unit,
   fs_charge_copy_unit_to_block,
   fs_charge_swap_unit_and_block,
   fs_charge_read_unit,
   fs_charge_read_block_callback,
   fs_charge_read_block,
   fs_charge_entry_count_loaded,
   fs_charge_entry_take_unit_block,
   fs_charge_entry_release_units,
   fs_charge_find_entry,
   fs_charge_update_entries,
   fs_charge_add_new_entries,
   fs_charge_restore_blocks,
   fs_charge_find_block_donor,
   fs_charge_pick_next_unit,
   fs_charge_start_next_read,
   fs_charge_publish_status,
   fs_charge_create_thread,
   fs_charge_start_thread,
   fs_charge_is_request_valid,
   fsChargeInitCtrl,
   fs_charge_clear_requests,
   fs_charge_get_request,
   fs_charge_get_request_status. */

#endif
