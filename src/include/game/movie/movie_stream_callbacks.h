#ifndef SH3_GAME_MOVIE_MOVIE_STREAM_CALLBACKS_H
#define SH3_GAME_MOVIE_MOVIE_STREAM_CALLBACKS_H

/* Functions of game/movie/movie_stream_callbacks.c. */
void movie_stream_update_audio(void);
int movie_stream_copy_split(char *dst, int dstLength, char *dstTail, int dstTailLength, const char *src, int srcLength, const char *srcTail, int srcTailLength);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   movie_stream_on_video,
   movie_stream_on_audio. */

#endif
