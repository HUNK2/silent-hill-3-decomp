#ifndef SH3_GAME_MENU_PLAYER_GAUGES_H
#define SH3_GAME_MENU_PLAYER_GAUGES_H

/* Functions of game/menu/player_gauges.c. */
void gauge_approach_value(float *value, float target, float step);
void gauge_draw_player(void *unused1);
void gauge_show_player(void);
void gauge_hide_player(void);
int gauge_effect_start(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   gauge_effect_step. */

#endif
