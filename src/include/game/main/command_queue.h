#ifndef SH3_GAME_MAIN_COMMAND_QUEUE_H
#define SH3_GAME_MAIN_COMMAND_QUEUE_H

/* Functions of game/main/command_queue.c. */
void FUN_00170fd0(int *p);
void command_queue_ring_init(int *p, int a, int b);
int command_queue_ring_get_count(int *p);
void command_queue_wait_list_init(int *arg0);
void command_queue_server_thread(unsigned int context);
unsigned int command_queue_get_last_number(unsigned int *p);
int command_queue_get_running_number(int *p);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   command_queue_ring_get_space,
   command_queue_add_waiting_thread,
   command_queue_wait_request,
   command_queue_wait_idle,
   command_queue_wake_waiters,
   command_queue_start,
   command_queue_begin,
   command_queue_add_argument,
   command_queue_end,
   command_queue_wait,
   command_queue_compare_numbers,
   command_queue_get_completed_number. */

#endif
