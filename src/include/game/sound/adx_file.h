#ifndef SH3_GAME_SOUND_ADX_FILE_H
#define SH3_GAME_SOUND_ADX_FILE_H

/* Functions of game/sound/adx_file.c. */
int adx_file_open(int a0, int unused2);
int adx_file_read(int arg0, int arg1, void *destination);
int adx_file_is_read_done(int a0, int a1);
int adx_file_seek(int unused, int a, int b);
void adx_partition_change_wait(int a0);
void adx_partition_change_start(int a0);
int adx_partition_is_change_needed(int arg0);
void adx_partition_set_current(int arg0);
void adx_set_reload_sector(int a0);
int adx_streams_are_buffered(void);
void adx_file_init(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   adx_file_close. */

#endif
