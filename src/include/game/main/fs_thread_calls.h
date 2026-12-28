#ifndef SH3_GAME_MAIN_FS_THREAD_CALLS_H
#define SH3_GAME_MAIN_FS_THREAD_CALLS_H

/* Functions of game/main/fs_thread_calls.c. */
int fs_thread_create(int a, int b, int c, int d);
int fs_semaphore_create(int a, int b, int c);
int fs_thread_get_status_field(int a0, int a1, int *a2);

#endif
