#ifndef SH3_GAME_MENU_TITLE_MENU_H
#define SH3_GAME_MENU_TITLE_MENU_H

/* Functions of game/menu/title_menu.c. */
void title_init(void);
int title_update(void);
void title_go_to_next_screen(int alternate);
int title_step_2_check_always_true(void);
int title_show_picture(int picture, int message);
int title_menu_update(void);
int title_menu_select_item(int active);
int title_menu_select_action_level(int interactive);
int title_menu_select_riddle_level(int active);
int title_start_new_game(void);
void title_draw_background(void);
float title_menu_timer(int mode);
void title_menu_set_cursor(int a0);
int title_menu_check_input(int action);
int title_password_update(void);
void title_password_draw_background(float f12);
int title_password_find(void);
void title_password_scramble(unsigned char *p, int n);
void title_clear_button_history(void);
void title_record_button(void);
int title_is_secret_sequence_entered(void);

#endif
