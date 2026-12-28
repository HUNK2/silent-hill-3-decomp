#ifndef SH3_GAME_MAIN_GAME_TIMER_H
#define SH3_GAME_MAIN_GAME_TIMER_H

/* Functions of game/main/game_timer.c. */
void game_timer_start(void);
void game_timer_control(int x);
int game_timer_has_passed(float scale0);
void game_timer_update(void);

#endif
