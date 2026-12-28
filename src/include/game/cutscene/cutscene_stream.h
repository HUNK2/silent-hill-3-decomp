#ifndef SH3_GAME_CUTSCENE_CUTSCENE_STREAM_H
#define SH3_GAME_CUTSCENE_CUTSCENE_STREAM_H

/* Functions of game/cutscene/cutscene_stream.c. */
void cutscene_stream_init(void);
void cutscene_stream_release(void);
void cutscene_stream_begin_load(int arg0, int *arg1);
int cutscene_stream_poll_load(void);
int cutscene_stream_update(float f12);
void cutscene_stream_set_time(float value);
int cutscene_stream_get_frame_count(void);
void *cutscene_stream_get_entries(void);
int cutscene_stream_stop_reading(void);
void cutscene_stream_collect_tracks(void);
void cutscene_stream_release_tracks(void);
int cutscene_stream_seek(float position);
float cutscene_stream_get_frame(void);
float cutscene_stream_get_fraction(void);
int cutscene_stream_get_track_count(void);
int cutscene_stream_find_track(void *unused, int id, int occurrence);
int cutscene_stream_is_at_cut(void);
int cutscene_stream_is_near_cut(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   cutscene_stream_get_frame_pair,
   cutscene_stream_get_four_keys. */

#endif
