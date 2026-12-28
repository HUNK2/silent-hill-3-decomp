#ifndef SH3_GAME_MENU_RESULT_SCREEN_H
#define SH3_GAME_MENU_RESULT_SCREEN_H

/* Functions of game/menu/result_screen.c. */
void result_draw_next_arrow(void);
void result_draw_scroll_bar(void);
void result_setup_list(void);
void result_draw_text(int a0, int a1, int a2, int a3, signed char t0);
void result_draw_ending(int arg0, int arg1, signed char arg2);
void result_draw_action_level(int arg0, int arg1, signed char arg2);
void result_draw_riddle_level(int arg0, int arg1, signed char arg2);
void result_draw_play_time(int a, int b, signed char c);
void result_draw_boss_time(int *a0, int *a1, int *a2, int a3, int t0, signed char t1);
void result_draw_time_smb(int a, int b, signed char c);
void result_draw_time_apb(int a, int b, signed char c);
void result_draw_time_hpb(int a, int b, signed char c);
void result_draw_time_bhr(int a, int b, signed char c);
void result_draw_time_shb(int a, int b, signed char c);
void result_draw_clear_number(int arg0, int arg1, signed char arg2);
void result_draw_save_count(int a, int b, signed char c);
void result_draw_item_count(int arg0, int arg1, signed char arg2);
void result_draw_extra_weapon_count(int arg0, int arg1, signed char arg2);
void result_draw_shooting_kills(int arg0, int arg1, signed char arg2);
void result_draw_fighting_kills(int arg0, int arg1, signed char arg2);
void result_draw_damage(int a0, int a1, signed char a2);
void result_draw_weapon_penalty(int arg0, int arg1, signed char arg2);
void result_draw_beginner_penalty(int arg0, int arg1, signed char arg2);
void result_update_list(int active);
void result_update_unlocks(int a0);
int result_screen_update(int a0);
int result_screen_run(void);
void result_set_next_mode(int x);
int result_get_next_mode(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   result_get_row_fade. */

#endif
