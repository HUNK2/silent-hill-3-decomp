#ifndef SH3_GAME_MAIN_CALLBACK_QUEUE_H
#define SH3_GAME_MAIN_CALLBACK_QUEUE_H

/* Functions of game/main/callback_queue.c. */
void callback_queue_init(unsigned char *object0, int arg1);
int callback_queue_mark_removal(unsigned char *p, unsigned i);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   callback_queue_clear,
   callback_queue_add,
   callback_queue_run. */

#endif
