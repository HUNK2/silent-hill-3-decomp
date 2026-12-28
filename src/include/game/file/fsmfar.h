#ifndef SH3_GAME_FILE_FSMFAR_H
#define SH3_GAME_FILE_FSMFAR_H

/* Functions of game/file/fsmfar.c. */
int fsmfar_read(int key, void *out, int bytes);
int fsmfar_write(int key, int mode, int flags);
int fsmfar_lseek(int key, int offset, int origin);
int fsmfar_close(int key);
void fsmfar_lock(void);
void fsmfar_unlock(void);
int fsmfar_init(void *mem, unsigned length, unsigned slots);
int fsmfar_archive_add_entries(int arg0);
int fsmfar_archive_close(unsigned char *object0);
int fsmfar_sort_entries(void);
int fsmfar_load_archive(const char *a0, void *a1, int a2);
int fsMfArReport(void);
int fsmfar_file_free(int *arg0);
int fsmfar_open(char *a0, int a1, int a2);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   fsmfar_fstat,
   fsmfar_archive_open,
   fsmfar_archive_read,
   fsmfar_file_alloc,
   fsmfar_stat. */

#endif
