#ifndef SH3_GAME_MAIN_THREAD_CONTROL_IMPORT_H
#define SH3_GAME_MAIN_THREAD_CONTROL_IMPORT_H

/* Functions of game/main/thread_control_import.c. */
int thread_import_importer(void);
void thread_import_call_importer(unsigned mode, void *entry, void *target);
int thread_import_create_thread(void *entry, void *stack, int size, int priority);
int thread_import_delete_thread(int first);
int thread_import_start_thread(int thread, void *argument);
int thread_import_get_thread_id(void);
int thread_import_refer_thread_status(int arg0, int arg1, int *arg2);
int thread_import_change_thread_priority(int thread, int priority);
int thread_import_create_sema(int first, int second, int third);
void thread_import_delete_sema(int semaphore);
int thread_import_signal_sema(int semaphore);
int thread_import_wait_sema(int semaphore);
int thread_import_poll_sema(int semaphore);
int thread_import_isignal_sema(int argument);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   thread_import_get,
   thread_import_set,
   thread_import_set_alarm. */

#endif
