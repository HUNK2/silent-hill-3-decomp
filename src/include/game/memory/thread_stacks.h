#ifndef SH3_GAME_MEMORY_THREAD_STACKS_H
#define SH3_GAME_MEMORY_THREAD_STACKS_H

/* Functions of game/memory/thread_stacks.c. */
int command_queue_get_server_object(int i);
int command_queue_get_server_buffer(int i);
int command_queue_get_server_length(int i);
int thread_stacks_allocate(void);
int thread_stacks_check_all(void);
int thread_stack_get_address(unsigned i);
int thread_stack_get_size(int i);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   thread_stack_check_guard. */

#endif
