#ifndef SH3_GAME_MOVIE_MOVIE_FRAME_QUEUE_H
#define SH3_GAME_MOVIE_MOVIE_FRAME_QUEUE_H

#include "basic.h"

/* Functions of game/movie/movie_frame_queue.c. */
void movie_queue_delete(void *unused1);
void movie_queue_reset(unsigned char *object0);
void movie_queue_commit_frame(char *p);
int movie_queue_is_empty(s32 *a0);
void movie_queue_release_frame(volatile s32 *a0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   movie_queue_init,
   movie_queue_is_full,
   movie_queue_get_write_slot,
   movie_queue_get_read_slot. */

#endif
