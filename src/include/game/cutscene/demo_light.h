#ifndef SH3_GAME_CUTSCENE_DEMO_LIGHT_H
#define SH3_GAME_CUTSCENE_DEMO_LIGHT_H

/* Functions of game/cutscene/demo_light.c. */
int cutscene_light_is_light_type(int x);
int cutscene_light_get_kind(int arg0, int arg1);
void cutscene_light_collect(void);
void cutscene_light_get_point(int idx, float *a0, float *a1, float *a2, float *a3);
void cutscene_light_get_spot(int id, float *a, float *b, float *c, float *x, float *y, float *z, float *w);
int cutscene_light_get_count(void);
int cutscene_light_get_track_type(int index);
int cutscene_light_get_stored_kind(int i);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   cutscene_light_get_directional. */

#endif
