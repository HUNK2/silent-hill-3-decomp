#ifndef SH3_GAME_DEBUG_DEBUG_MODE_HOOKS_H
#define SH3_GAME_DEBUG_DEBUG_MODE_HOOKS_H

/* Functions of game/debug/debug_mode_hooks.c. */
void debug_hook_frame_update(void);
void debug_hook_after_game_frame_empty(void);
void debug_hook_end_frame(void);
void debug_env_menu_update(void);
void debug_print_file_requests(void);
void debug_menu_update(void);
void debug_print_player_position(void);
void debug_effect_menu_update(void);
void debug_effect_set_flame_0(int enable);
void debug_effect_set_flame_1(int enable);
void debug_effect_set_flame_1_chain(int x);
void debug_effect_update_flame_1_chain(int unused1);
void debug_effect_set_flame_2_pheno(int arg0);
void debug_effect_set_flame_thrower(int arg0);
void debug_effect_set_blood(int arg0);
void debug_effect_set_bloodsplash(int a0);
void debug_effect_set_water_0(int arg0);
void debug_effect_set_candle(int a);
void debug_hook_world_update_empty(void);
void debug_hook_poll_pad_mode(void);
void main_init_game_systems(void);
void main_reset_enemy_work(void);
int debug_run_mode_hook(int x);

#endif
