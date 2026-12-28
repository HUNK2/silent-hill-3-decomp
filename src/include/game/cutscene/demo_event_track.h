#ifndef SH3_GAME_CUTSCENE_DEMO_EVENT_TRACK_H
#define SH3_GAME_CUTSCENE_DEMO_EVENT_TRACK_H

/* Functions of game/cutscene/demo_event_track.c. */
void cutscene_event_collect(void);
void cutscene_event_reset(void);
int cutscene_event_get_count(void);
int cutscene_event_get_number(int slot);
void cutscene_event_get_value(int *arg0, int arg1);
void cutscene_event_set_value1(int x);
void cutscene_event_set_value2(int x);

#endif
