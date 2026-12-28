#ifndef SH3_GAME_MAIN_GLOBAL_FLAGS_H
#define SH3_GAME_MAIN_GLOBAL_FLAGS_H

/* Functions of game/main/global_flags.c. */
void global_flags_reset(void);
void global_flags_clear_frame(void);
void game_main_loop_end_hook_empty(void);
void global_flag_set(int a0);
void global_flag_clear(int n);
unsigned global_flag_is_set(unsigned arg0);

#endif
