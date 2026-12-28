#ifndef SH3_GAME_CUTSCENE_CUTSCENE_PLAY_H
#define SH3_GAME_CUTSCENE_CUTSCENE_PLAY_H

/* Functions of game/cutscene/cutscene_play.c. */
void cutscene_set_flashlight(int x);
void cutscene_init(void);
int cutscene_update(void);
void cutscene_end(void);
void cutscene_draw_letterbox(int x);
float cutscene_get_frame(void);
int cutscene_get_id(void);
void cutscene_subtitle_start(int arg0, int arg1);
void cutscene_subtitle_update(void);
void cutscene_subtitle_advance_clock(void);
void cutscene_subtitle_stop(void);
void cutscene_subtitle_stop_delayed(void);
int cutscene_subtitle_get_state(void);
void cutscene_subtitle_set_delay(float x);
int cutscene_was_skipped(void);
int cutscene_is_loaded(void);
int cutscene_get_state(void);
void cutscene_voice_start(int arg0, int arg1);
int cutscene_voice_update(int a0);
void cutscene_voice_stop(void);
int cutscene_is_loading(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   cutscene_start. */

#endif
