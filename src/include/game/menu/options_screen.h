#ifndef SH3_GAME_MENU_OPTIONS_SCREEN_H
#define SH3_GAME_MENU_OPTIONS_SCREEN_H

/* Functions of game/menu/options_screen.c. */
void options_update_exit(void);
void options_update_blood_color(void);
void options_update_blood_volume(void);
void options_draw_label(int label, int row, int type, int style);
int options_screen_run(void);
void options_set_return_target(char x);
int options_update(void);
void options_load_values(void);
void options_draw_header(void);
void options_update_button_config(void);
void options_draw_button_config(int page);
void options_input_button_config(void);
void options_update_language(void);
void options_update_subtitles(void);
void options_update_brightness(void);
void options_update_vibration(void);
void options_update_sound_mode(void);
void options_update_bgm_volume(void);
void options_update_se_volume(void);
void options_update_control_type(void);
void options_update_walk_run_control(void);
void options_update_map_zoom(void);
void options_update_noise_effect(void);
void options_update_display_mode(void);
void options_update_bullet_adjust(void);
void options_update_life_display(void);
void options_update_beginner_mode(void);
void options_apply_values(int apply);
void options_read_input(void);
void options_move_cursor_down(void);
void options_switch_page(void);
int options_get_row_style(int row);
void options_draw_bar_segment(int a0, int a1, int a2, int a3, int t0);
void options_draw_position_grid(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   options_get_return_target,
   options_draw_volume_bar,
   options_draw_brightness_pattern,
   options_draw_arrows. */

#endif
