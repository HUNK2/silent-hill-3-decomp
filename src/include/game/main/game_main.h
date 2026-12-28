#ifndef SH3_GAME_MAIN_GAME_MAIN_H
#define SH3_GAME_MAIN_GAME_MAIN_H

/* Functions of game/main/game_main.c. */
int game_main_load_start(void);
int game_main_reload_step(void);
void game_main_init_global(void);
void game_main_init_map(void);
int game_main_reload_map(int a0);
void game_main_update(void);
void game_pause_clear(void);
void game_pause_check(void);
void game_pause_run(void);
void game_loading_update_noise(int active);
void game_loading_skip_noise(void);

#endif
