#ifndef SH3_GAME_MOVIE_MOVIE_READ_BUFFER_H
#define SH3_GAME_MOVIE_MOVIE_READ_BUFFER_H

#include "basic.h"

/* Functions of game/movie/movie_read_buffer.c. */
void movie_read_buffer_init(u8 *ram);
void movie_read_buffer_delete(u8 *unused1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   movie_read_buffer_get_space,
   movie_read_buffer_commit,
   movie_read_buffer_get_data,
   movie_read_buffer_consume. */

#endif
