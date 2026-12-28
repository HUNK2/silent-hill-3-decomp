#ifndef SH3_GAME_MAIN_SEMAPHORE_THREAD_WRAPPERS_H
#define SH3_GAME_MAIN_SEMAPHORE_THREAD_WRAPPERS_H

/* Functions of game/main/semaphore_thread_wrappers.c. */
int semaphore_kernel_create(const void *parameters);
int semaphore_kernel_delete(int x);
int semaphore_kernel_poll(int x);
int semaphore_kernel_wait(int x);
int semaphore_kernel_isignal(int x);
int semaphore_signal_if_not_full(int id);
int semaphore_isignal_if_not_full(int id);
int semaphore_drain(int arg0);
int semaphore_reset_and_wait(int arg0);
int semaphore_release_waiters(const void *desc);
int semaphore_get_status(int x, void *unused2);
int semaphore_get_status_from_interrupt(char *x, void *unused2);
int semaphore_create(void);
int semaphore_destroy_mutex(int x);
int semaphore_lock(int x);
int semaphore_unlock(int x);
int semaphore_create_counted(int arg0, int arg1);
int semaphore_delete(int x);
int semaphore_poll(int x);
int semaphore_wait_event(int x);
int semaphore_isignal(int x);
int semaphore_signal(int x);
int semaphore_isignal_bounded(int x);
int semaphore_wait_new_signal(int x);
int semaphore_release_all_waiters(int x);
int thread_terminate(int x);
int thread_delete(int x);
int thread_terminate_and_delete(int arg0);
int thread_get_status(int x, void *unused2);
int thread_sleep(void);
int thread_wakeup(int x);
int thread_get_id(void);
int thread_change_priority(int thread, int priority);
int thread_rotate_ready_queue(int x);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   semaphore_create_from_params,
   thread_create,
   thread_create_and_start,
   thread_start. */

#endif
