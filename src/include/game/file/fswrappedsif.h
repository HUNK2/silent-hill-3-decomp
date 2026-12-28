#ifndef SH3_GAME_FILE_FSWRAPPEDSIF_H
#define SH3_GAME_FILE_FSWRAPPEDSIF_H

/* Functions of game/file/fswrappedsif.c. */
void fswrappedsif_raise_priority(int *lock);
int fswrappedsif_restore_priority(char *x);
void fswrappedsif_count_open(void);
void fswrappedsif_count_close(void);
void fswrappedsif_set_status_text(int arg0);
int fswrappedsif_open(int arg0, int arg1, int arg2);
int fswrappedsif_read(int file, void *buffer, int size);
int fswrappedsif_write(int file, const void *buffer, int size);
int fswrappedsif_lseek(int a, int b, int c);
int fswrappedsif_close(int a0);
int fswrappedsif_devctl(const char *device, int command, const void *input, int input_size, void *output, int output_size);
int fswrappedsif_read_file(unsigned stream_address, unsigned output_address, int requested);
int fswrappedsif_write_file(int file, int buffer, int size);
int fswrappedsif_seek_file(int a, int b, int c);
int fswrappedsif_close_file(int x);
int fswrappedsif_reboot_iop(const char *name);
int fswrappedsif_load_module_buffer(char *arg0, int arg1, char *arg2);
int fswrappedsif_get_dma_status(int x);
int fswrappedsif_init_iop_heap(void);
void *fswrappedsif_alloc_iop_heap(int arg0);
int fswrappedsif_free_iop_heap(char *x);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   fswrappedsif_open_file,
   fswrappedsif_fstat,
   fswrappedsif_set_dma. */

#endif
