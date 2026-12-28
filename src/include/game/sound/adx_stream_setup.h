#ifndef SH3_GAME_SOUND_ADX_STREAM_SETUP_H
#define SH3_GAME_SOUND_ADX_STREAM_SETUP_H

/* Functions of game/sound/adx_stream_setup.c. */
void *adx_get_stream_handles(void);
void adx_init_hook_empty(void);
void adx_load_partition_wait(int arg0, char *arg1, char *arg2);
void adx_load_partition(int a0, char *a1, char *a2);
int adx_is_partition_loaded(int arg0);
void adx_error_callback_empty(void);
void adx_init(void);
void adx_run_server(void);
void adx_stream_set_volume(int arg0, int arg1);
void adx_stream_start_afs(int arg0, int arg1, int arg2);
int adx_stream_get_status(int arg0);
int adx_stream_get_time(int arg0);
void adx_stream_pause(int arg0, int arg1);
void adx_stream_stop(int arg0);
void adx_set_mono(int x);

#endif
