#ifndef SH3_GAME_MOVIE_MOVIE_AUDIO_DECODER_H
#define SH3_GAME_MOVIE_MOVIE_AUDIO_DECODER_H

/* Functions of game/movie/movie_audio_decoder.c. */
int movie_audio_delete(void *unused1);
void movie_audio_reset(unsigned char *object0);
int movie_audio_copy_to_iop(char *a0, int a1, char *a2, int a3, char *t0, int t1, char *t2, int t3);
int movie_audio_send_to_iop(int a0, int a1, int a2);
void movie_audio_set_volume(int arg0, int arg1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   movie_audio_alloc_iop,
   movie_audio_create,
   movie_audio_pause,
   movie_audio_resume,
   movie_audio_start,
   movie_audio_get_free_space,
   movie_audio_commit_data,
   movie_audio_is_preloaded,
   movie_audio_update_transfer,
   movie_audio_get_iop_space. */

#endif
