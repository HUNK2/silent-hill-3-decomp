#ifndef SH3_GAME_FILE_ADXF_FILE_DEVICE_H
#define SH3_GAME_FILE_ADXF_FILE_DEVICE_H

/* Functions of game/file/adxf_file_device.c. */
int fsAdxfInit(unsigned char *buffer, int size, int count, int *used, int *remaining);
int adxf_file_set_use_mt(int x);
int adxf_file_get_use_mt(void);
void adxf_file_unlock(int *p, int unused);
void adxf_file_free(int *p);
int adxf_file_mt_close(int *p);
int adxf_file_close(int id);
int adxf_file_sif_stat(int *p, int a);
int adxf_file_sif_seek(int *p, int a, int b);
int adxf_file_seek(int id, int a, int b);
void adxf_file_wait(void);
int adxf_file_mt_read_head(int a, int b, int c);
int adxf_file_mt_read_tail(int a, int b, int c);
int adxf_file_sif_read(int *p, int a, int b);
int adxf_file_read(int id, void *a, int b);
int adxf_file_sif_write(int *p, int a, int b);
int adxf_file_mt_write(int a, int b, int c);
int adxf_file_write(int id, int a, int b);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   adxf_file_lock,
   adxf_file_find,
   adxf_file_open,
   adxf_file_sif_close,
   adxf_file_mt_stat,
   adxf_file_mt_seek,
   adxf_file_mt_read_in_sector,
   adxf_file_mt_read_unbuffered,
   adxf_file_mt_read_sectors,
   adxf_file_mt_read. */

#endif
