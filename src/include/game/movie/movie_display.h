#ifndef SH3_GAME_MOVIE_MOVIE_DISPLAY_H
#define SH3_GAME_MOVIE_MOVIE_DISPLAY_H

/* Functions of game/movie/movie_display.c. */
void movie_display_init(void);
void movie_display_clear_buffers(void);
void movie_display_clear_gs_finish(void);
int movie_update_subtitles(void);
void movie_display_start(int arg0);
void movie_display_stop(void);
void movie_build_picture_packet(void *buffer, unsigned short tex);
unsigned *movie_build_frame_packet(void *buffer, unsigned short value);
unsigned *movie_build_offset_packet(void *buffer);
unsigned *movie_build_clear_packet(void *buffer);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   movie_display_on_vblank,
   movie_display_on_gs_interrupt. */

#endif
