#ifndef SH3_GAME_FILE_FILE_SERVER_REQUESTS_H
#define SH3_GAME_FILE_FILE_SERVER_REQUESTS_H

/* Functions of game/file/file_server_requests.c. */
void file_server_wait_request(int arg0, int arg1);
int file_server_is_request_done(unsigned int minimum, int requireComplete);
int file_server_get_pending_count(void);
int file_server_read_file_range(unsigned int a0, int a1, int a2, char *a3, int t0);
int file_server_read_file(const char *path, int arg1, void *dest);
int file_server_load_module(const char *path, int arg1, const char *arg2);
int file_server_read_file_to_iop(const char *path, int arg1, void *dest);
int file_server_load_archive(const char *path);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   file_server_init. */

#endif
