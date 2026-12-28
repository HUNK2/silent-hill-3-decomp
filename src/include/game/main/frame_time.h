#ifndef SH3_GAME_MAIN_FRAME_TIME_H
#define SH3_GAME_MAIN_FRAME_TIME_H

/* Functions of game/main/frame_time.c. */
void frame_time_update(int rate);
int frame_get_step(void);
float frame_get_seconds(void);
float frame_time_get_rate(void);

#endif
