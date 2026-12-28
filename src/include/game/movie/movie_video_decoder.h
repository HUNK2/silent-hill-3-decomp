#ifndef SH3_GAME_MOVIE_MOVIE_VIDEO_DECODER_H
#define SH3_GAME_MOVIE_MOVIE_VIDEO_DECODER_H

/* Functions of game/movie/movie_video_decoder.c. */
void movie_video_get_input_space(void *a, int *b, int *c, int *d, int *e);
void movie_video_commit_input(char *a, int b);
int movie_video_delete(char *x);
int movie_video_get_state(int *p);
int movie_video_put_time_stamp(int *from, long long start, long long end, char *base, int tag);
void movie_video_decode_thread(volatile int state);
int movie_video_decode_pictures(int handle);
int movie_video_accept_callback(void *mpeg, void *event, void *arg);
int movie_video_on_no_data(void *mpeg, void *event, void *argument);
int movie_video_on_stop_dma(void *mpeg, void *event, void *arg);
int movie_video_on_restart_dma(void *mpeg, void *event, void *arg);
int movie_video_copy_split(unsigned char *a, int sizeA, unsigned char *b, int sizeB, const unsigned char *src, int len, const unsigned char *tail, int extra);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   movie_video_create,
   movie_video_add_stream_callback,
   movie_video_abort,
   movie_video_set_state,
   movie_video_flush,
   movie_video_on_time_stamp. */

#endif
