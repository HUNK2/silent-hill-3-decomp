#ifndef SH3_GAME_MOVIE_MOVIE_CONTROL_H
#define SH3_GAME_MOVIE_MOVIE_CONTROL_H

/* Functions of game/movie/movie_control.c. */
void movie_control_init(void);
void movie_play_begin(void);
void movie_clear_screen(void);
int movie_request(int request, int arg, int extra);
int movie_update_state(void);
void movie_finish_playback(int arg0);
void movie_start_playback(void);
int movie_yield_thread(void);
int movie_is_audio_ready(void);
int movie_open(int arg);
void movie_close(void);
void movie_def_main_thread(void);
int movie_get_request(void);
int movie_get_skipped(void);
int movie_get_wide_bars(void);
void movie_set_wide_bars(int x);
void movie_set_scroll_text(int x);
void movie_check_skip(void);
void movie_set_subtitles(int arg0, int arg1, int arg2);
void movie_report_error(char *unused1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   movie_set_work_memory,
   movie_feed_stream. */

#endif
