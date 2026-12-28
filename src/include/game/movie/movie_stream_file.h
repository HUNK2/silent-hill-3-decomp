#ifndef SH3_GAME_MOVIE_MOVIE_STREAM_FILE_H
#define SH3_GAME_MOVIE_MOVIE_STREAM_FILE_H

/* Functions of game/movie/movie_stream_file.c. */
int movie_file_open(unsigned char *object0);
int movie_file_get_size(void);
int movie_file_read(void *buffer, int size);
int movie_file_close(void);

#endif
