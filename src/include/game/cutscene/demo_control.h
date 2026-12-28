#ifndef SH3_GAME_CUTSCENE_DEMO_CONTROL_H
#define SH3_GAME_CUTSCENE_DEMO_CONTROL_H

/* Functions of game/cutscene/demo_control.c. */
int cutscene_data_start(char *arg0, int arg1, int arg2, float unused4);
int cutscene_data_is_ready(void);
void cutscene_data_release(void);
void cutscene_data_init(void);

#endif
