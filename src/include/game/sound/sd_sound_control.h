#ifndef SH3_GAME_SOUND_SD_SOUND_CONTROL_H
#define SH3_GAME_SOUND_SD_SOUND_CONTROL_H

#include "vector.h"

/* Functions of game/sound/sd_sound_control.c. */
int sound_se_play(int channel, float scale, float angle);
int sound_se_set_volume_pan(int channel, int mode, float scale, float angle);
void sound_se_stop(int arg0, int arg1);
void sound_noise_set_channel(int index, float start, short parameter, int id, float end);
void sound_noise_fade_out(int parameter);
void sound_noise_apply_channel(int channel, int mode, float gain, float angle);
void sound_noise_stop(void);
void sound_set_reverb(int arg0, int arg1);
int sound_stream_get_state(int arg0);
void sound_queued_stream_prepare(int id, int mode);
void sound_queued_stream_start_deferred(void);
void sound_queued_stream_start(void);
void sound_queued_stream_pause(void);
void sound_queued_stream_fade_out(int arg0);
void sound_queued_stream_clear(void);
int sound_queued_stream_is_active(void);
int sound_queued_stream_is_deferred(void);
int sound_queued_stream_is_ready(void);
int sound_queued_stream_get_channel(void);
int sound_queued_stream_get_time(void);
void sound_seq_play(int a0, int a1, float f);
void sound_seq_request(int arg0, int arg1, int arg2, float arg3);
void sound_seq_request_data(int arg0, int arg1);
void sound_seq_load_data(void);
void sound_seq_stop(int arg0);
void sound_seq_fade_out(void *resource, int reset);
void sound_stream_stop(int arg0, int arg1);
void sound_seq_set_channel_volume(int channel, float scale);
void sound_stream_set_volume(int channel, float scale);
void sound_stream_fade_out_channel(int channel, int command, int reset);
void sound_saved_state_clear(void);
int sound_stream_get_resume_id(int id);
int sound_suspend(int request);
void sound_resume(int code);
void *sound_bank_begin_load(int group, int type, int key);
void sound_bank_end_load(int group, int slot);
void sound_bank_request_load(int arg0, char *arg1);
int sound_bank_update_load(void);
const signed char *sound_seq_get_data_name(int index);
int sound_seq_no_to_trg_no(int a0);
int sound_can_interrupt(void);
void FUN_0015ed80(int id, int ch, int mode, int options, float gain);
void sound_stream_play_on_channel(int id, int ch, int mode, int options, float gain);
void sound_stream_play(int id, int mode, int arg2, float vol);
void sound_stream_fade_out(int arg0, int arg1);
int sound_stream_get_id(int arg0);
int sound_stream_is_not_fading(int mode);
int sound_stream_is_stopped(int mode);
void sound_se_stop_all(void);
void sound_set_mono(int a0);
void sound_set_bgm_volume(float value);
float sound_get_bgm_volume(void);
void sound_set_se_volume(float value);
float sound_get_se_volume(void);
void sound_set_queued_stream_volume(float value);
float sound_get_queued_stream_volume(void);
void sound_menu_open_hook_empty(int unused1);
void sound_set_duck_level(float value);
float sound_get_duck_level(void);
void sound_set_master_volume(float value);
void sound_stream_position_hook_empty(int unused1, void *unused2);
int sound_angle_to_pan(float angle);
float sound_get_position_angle(const Vector *input);
void *sound_malloc_iop(int x);
void area_sound_disable(void);
void area_sound_set_state(int value);
int sound_stream_get_file_no(int id);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   sound_se_play_at,
   sound_se_update_at,
   sound_stream_get_position_gain,
   sound_se_call_pos_distance. */

#endif
