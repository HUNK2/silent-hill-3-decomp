#ifndef SH3_GAME_MENU_MEMO_SCREEN_H
#define SH3_GAME_MENU_MEMO_SCREEN_H

/* Functions of game/menu/memo_screen.c. */
int memo_screen_run(void);
int memo_get_collected_count(void);
int memo_screen_load_messages(void);
void memo_screen_open_list(void);
void memo_screen_open_selected_memo(void);
void memo_screen_prepare_picture(void);
int memo_screen_is_fade_done(void);
int memo_screen_fade_in(void);
int memo_screen_update_list(void);
int memo_screen_fade_to_text(void);
void memo_screen_show_text(void);
int memo_screen_update_text(void);
void memo_screen_close(void);
int memo_screen_load_pictures(int arg0);
void memo_screen_draw_picture(float arg0);
void memo_screen_draw_overlay(void);
void memo_screen_draw_cursor(int a0, int a1);
void memo_screen_draw_riddle_cards(void);
void memo_screen_draw_code_digits(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   memo_screen_draw_riddle_card. */

#endif
