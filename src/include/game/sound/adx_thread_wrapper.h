#ifndef SH3_GAME_SOUND_ADX_THREAD_WRAPPER_H
#define SH3_GAME_SOUND_ADX_THREAD_WRAPPER_H

/* Functions of game/sound/adx_thread_wrapper.c. */
void adx_mt_job_setup_dvd_fs(int *unused1, unsigned char *args);
void adx_mt_setup_dvd_fs(int a0);
void adx_mt_job_setup_host_fs(int *unused1, unsigned char *args);
void adx_mt_setup_host_fs(int a0);
void adx_mt_job_setup_mfs(int *unused1, unsigned char *args);
void adx_mt_setup_mfs(int a0);
void adx_mt_job_load_dir_info(int *out, unsigned char *args);
void adx_mt_job_load_partition(int *out, unsigned char *args);
int adx_mt_load_partition(int arg0, int arg1, int arg2, int arg3);
void adx_mt_job_get_partition_status(int *dst, unsigned char *p);
int adx_mt_get_partition_status(int arg0);
void adx_mt_job_file_open(int *dst, unsigned char *p);
void *adx_mt_file_open(char *arg0, int arg1);
void adx_mt_job_file_open_afs(int *dst, unsigned char *p);
int adx_mt_file_open_afs(int arg0, int arg1);
void adx_mt_job_file_close(int *unused1, unsigned char *args);
void adx_mt_file_close(int a0);
void adx_mt_job_file_read(int *out, unsigned char *args);
void adx_mt_job_file_stop(int *dst, unsigned char *p);
int adx_mt_file_stop(int arg0);
void adx_mt_job_file_seek(int *out, unsigned char *args);
int adx_mt_file_seek(int arg0, int arg1, int arg2);
void adx_mt_job_file_get_size(int *dst, unsigned char *p);
int adx_mt_file_get_size(char *arg0);
void adx_mt_job_file_get_sectors_read(int *dst, unsigned char *p);
int adx_mt_file_get_sectors_read(int arg0);
void adx_mt_job_file_get_status(int *dst, unsigned char *p);
int adx_mt_file_get_status(int arg0);
void adx_mt_job_init(int *out, unsigned char *unused2);
void adx_mt_init(void);
void adx_mt_job_stream_create(int *out, unsigned char *args);
void adx_mt_job_stream_start_afs(int *unused1, unsigned char *args);
void adx_mt_stream_start_afs(int a0, int a1, int a2);
void adx_mt_job_stream_stop(int *unused1, unsigned char *args);
void adx_mt_stream_stop(int a0);
void adx_mt_job_stream_get_status(int *out, unsigned char *args);
int adx_mt_stream_get_status(int a0);
void adx_mt_job_stream_get_time(int *unused1, unsigned char *args);
void adx_mt_stream_get_time(int a0, int a1, int a2);
void adx_mt_job_stream_set_volume(int *unused1, unsigned char *args);
void adx_mt_stream_set_volume(int a0, int a1);
void adx_mt_job_stream_set_reload_sectors(int *unused1, unsigned char *args);
void adx_mt_stream_set_reload_sectors(int a0, int a1);
void adx_mt_job_stream_is_buffer_safe(int *out, unsigned char *args);
int adx_mt_stream_is_buffer_safe(int a0);
void adx_mt_job_stream_pause(int *unused1, unsigned char *args);
void adx_mt_stream_pause(int a0, int a1);
void adx_mt_job_set_mono(int *unused1, unsigned char *args);
void adx_mt_set_mono(int a0);
void adx_mt_job_setup_threads(int *unused1, unsigned char *args);
void adx_mt_job_set_error_callback(int *unused1, unsigned char *args);
void adx_mt_set_error_callback(void(*a0)(void), int a1);
void adx_mt_job_run_vsync_server(int *out, unsigned char *args);
int adx_mt_run_vsync_server(int a0);
void adx_mt_job_run_main_server(int *out, unsigned char *unused2);
int adx_mt_run_main_server(void);
int adx_mt_create_semaphore(int a, int b, int c);
int adx_mt_get_thread_priority(int x);
void adx_mt_job_startup(int unused1, int unused2);
int adx_mt_start(int a, int b);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   adx_mt_load_dir_info,
   adx_mt_file_read,
   adx_mt_stream_create,
   adx_mt_setup_threads,
   adx_mt_create_thread,
   adx_mt_worker_wait_job,
   adx_mt_worker_main,
   adx_thread_call. */

#endif
