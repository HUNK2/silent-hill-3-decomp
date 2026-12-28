#ifndef SH3_GAME_MOVIE_MOVIE_PLAYER_H
#define SH3_GAME_MOVIE_MOVIE_PLAYER_H

/* Functions of game/movie/movie_player.c. */
void movie_player_load(int a0, int a1);
void movie_player_init(void);
int movie_player_play(void);
int movie_player_is_idle(void);
void movie_player_setup(int a0, int a1);
void movie_player_set_subtitles(int x, void *samples, int size);
void movie_player_prepare(void *buffer);
void movie_player_set_from_title(char x);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   movie_player_get_movie_number,
   movie_player_select,
   movie_player_get_from_title. */

#endif
