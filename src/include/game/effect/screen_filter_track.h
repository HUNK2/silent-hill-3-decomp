#ifndef SH3_GAME_EFFECT_SCREEN_FILTER_TRACK_H
#define SH3_GAME_EFFECT_SCREEN_FILTER_TRACK_H

/* Functions of game/effect/screen_filter_track.c. */
void screen_filter_track_end(void);
void screen_filter_track_set_blur(int arg0, int arg1, int arg2);
void screen_filter_track_draw_vignette(float fill, float edge, float scale, unsigned red, unsigned green, unsigned blue);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   screen_filter_track_apply. */

#endif
