#ifndef SH3_GAME_MAIN_GAME_INIT_H
#define SH3_GAME_MAIN_GAME_INIT_H

/* Functions of game/main/game_init.c. */
int game_init_startup(void);
void game_init_session(void);
void game_area_change_hook_empty(void);
void game_stage_table_change_hook_empty(void);
void game_init_map(void);
void game_init_after_load(void);

#endif
