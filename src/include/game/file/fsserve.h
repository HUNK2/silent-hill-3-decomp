#ifndef SH3_GAME_FILE_FSSERVE_H
#define SH3_GAME_FILE_FSSERVE_H

/* Functions of game/file/fsserve.c. */
int fsserve_create_path_lock(void);
void fsserve_lock_paths(void);
void fsserve_unlock_paths(void);
int fsserve_create_request_lock(void);
void fsserve_lock_requests(void);
void fsserve_unlock_requests(void);
void fsserve_raise_thread_priority(int *p);
int fsserve_restore_thread_priority(int *p);
int fsserve_init(int a, ...);
int fsserve_init_iop_heap(void);
int fsserve_add_path_rule(const char *path);
int fsserve_is_line_end(const signed char *s);
int fsserve_clear_path_rules(void);
int fsserve_get_path_candidate(int a, int b, int c, int d);
int fsserve_history_init(void);
int fsserve_history_add_open(const signed char *name, int id);
int fsserve_history_set_read(int id, unsigned char *address, int length);
int fsserve_history_set_result(int id, int value);
int fsserve_mark_read_buffer(signed char *buffer, int length);
int fsserve_open(const char *name, int flags, int mode);
int fsserve_open_unlocked(const char *name, int flags, int mode);
int fsserve_read(int file, void *dst, int length);
int fsserve_copy_to_iop(void *dst, const void *src, int size);
int fsserve_set_read_buffer_unlocked(unsigned char *buffer, unsigned length);
int fsserve_set_read_buffer(volatile int a, volatile int b);
int fsserve_read_unlocked(int file, unsigned char *dst, int length);
int fsserve_write(volatile int arg1, volatile int arg2, volatile int arg3);
int fsserve_write_unlocked(int a, int b, int c);
int fsserve_lseek(volatile int arg1, volatile int arg2, volatile int arg3);
int fsserve_lseek_unlocked(int a, int b, int c);
int fsserve_close(volatile int a);
int fsserve_close_unlocked(int a);
int fsserve_fstat(int file, void *stat);
int fsserve_fstat_unlocked(int a, void *b);
int fsserve_stat(const char *name, void *stat);
int fsserve_transfer_file(const char *path, int flags, int mode, int offset, void *buffer, int size);
void fsserve_on_error(void);
int fsserve_transfer_file_unlocked(const char *path, int flags, int mode, int offset, void *buffer, int size);
int fsserve_load_file_range(const char *path, int flags, int offset, void *buffer, int size);
int fsserve_load_file_range_unlocked(const char *path, int flags, int offset, void *buffer, int size);
int fsserve_load_range_to_iop_unlocked(const char *path, int flags, int offset, unsigned address, int size);
int fsserve_load_file(const char *path, int flags, void *buffer);
int fsserve_load_file_unlocked(const char *path, int flags, void *buffer);
int fsserve_load_file_to_iop_unlocked(const char *path, int flags, void *buffer);
int fsserve_load_file_to_iop(const char *path, int flags, void *buffer);
int fsserve_file_exists(const char *name);
int fsserve_file_exists_unlocked(const char *name);
int fsserve_get_file_size(const char *name);
int fsserve_get_file_size_unlocked(const char *name);
int fsserve_resolve_path(const char *path, char *realpath, int limit);
int fsserve_resolve_path_unlocked(const char *path, char *realpath, int limit);
int fsserve_reboot_iop(const char *name);
int fsserve_reboot_iop_unlocked(const char *name);
int fsserve_load_module(const char *path, int argc, char *argv);
int fsserve_load_module_unlocked(const char *path, int argc, char *argv);
void fsserve_sleep_alarm_handler(int unused0, int unused1, int handle);
int fsserve_sleep(unsigned short delay);
int fsserve_load_module_via_iop_heap(char *path, int argc, char *argv);
int fsserve_load_archive(const char *name);
int fsserve_load_archive_unlocked(const char *name);
int fsserve_sort_archive_entries(void);
int fsserve_sort_archive_entries_unlocked(void);
unsigned fsserve_sum_function_addresses(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   fsserve_add_path_rules_from_text,
   fsserve_stat_unlocked. */

#endif
