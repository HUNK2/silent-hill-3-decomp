#ifndef SH3_GAME_MOVIE_MOVIE_VIDEO_INPUT_BUFFER_H
#define SH3_GAME_MOVIE_MOVIE_VIDEO_INPUT_BUFFER_H

/* Functions of game/movie/movie_video_input_buffer.c. */
int movie_input_address_to_block(unsigned *p, unsigned x);
void movie_input_set_from_ipu_chcr(int arg0);
void movie_input_set_to_ipu_chcr(int arg0);
void movie_input_set_dma_tag(unsigned long long *p, unsigned a, unsigned b, unsigned c);
int movie_input_delete(int arg0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   movie_input_create,
   movie_input_reset,
   movie_input_get_space,
   movie_input_commit,
   movie_input_add_dma,
   movie_input_stop_dma,
   movie_input_restart_dma,
   movie_input_pad_to_block,
   movie_input_trim_time_stamps,
   movie_input_put_time_stamp,
   movie_input_get_time_stamp. */

#endif
