#ifndef SH3_GAME_SAVE_SAVE_MENU_H
#define SH3_GAME_SAVE_SAVE_MENU_H

#include "basic.h"
#include "sprite.h"

/* Functions of game/save/save_menu.c. */
float save_menu_get_pulse(float scale);
int save_menu_run(void *buffer, int parameter, int mode);
int save_menu_move_cursor_page(int n);
int save_card_can_fit_new_file(int x);
void save_info_update_current(void);
int save_menu_draw_card_panel(char *packet, int menu, int active);
int save_menu_get_auto_action(int active);
int save_card_find_usable(void);
int save_card_check_all(int select);
void save_menu_draw_strip_packet(volatile int *r);
char *save_menu_init_card_shapes(char *buffer);
int save_menu_compare_message_key(unsigned char *object0, unsigned char *object1);
int save_menu_lookup_message(short id, short *out2, int *out4, int *sorted, void *arr, int count);
float save_menu_lerp(float a, float b, float t);
int save_menu_lerp_int(float arg0, int arg1, int arg2);
int save_menu_is_button_pressed(int code);
int save_menu_is_button_held(int code);
int save_menu_is_button_repeated(int code);
void save_menu_enable_auto_mode(int enabled);
int save_menu_is_auto_system_check(void);
int save_menu_is_system_only(void);
void save_menu_mark_system_data_ready(int x);
int save_menu_show_alt_card(int value);
int save_menu_get_info_column(void);
int save_slot_is_valid(int x);
int save_slot_number_to_index(int x);
int save_menu_is_japanese(void);
char *save_menu_get_text_width_prefix(void);
int save_date_int_to_bcd(unsigned arg0);
void save_date_clear(int arg0);
int save_date_format_date(char *buf, unsigned int year, int month, int day, int flag);
int save_date_format_time(char *a0, int a1, int a2, int a3, int t0);
int save_date_format_date_and_time(char *a0, char *a1, int a2);
void save_menu_format_play_time(char *text, int time);
int save_menu_get_action_level_text(short *a, char *unused, short c, int unused4);
int save_menu_get_riddle_level_text(short *a, char *unused, short c, int unused4);
int save_menu_can_fit_new_file(void);
int save_data_unpack(int arg0, void *arg1);
int save_data_pack(int arg0, int arg1);
int save_data_load_block(int arg0, int arg1);
int save_data_build_block(int arg0, int arg1, int arg2);
int save_data_get_block_size(int arg0);
int save_menu_build_card_options(void);
int save_menu_move_option(int step);
void save_menu_select_default_slot(void);
void save_menu_restart_change_timer(void);
int save_flag_set(unsigned int *flags, int number);
int save_flag_clear(unsigned int *flags, int number);
void save_info_reset(int *arg0, int arg1);
int save_info_init_system(int handle);
void save_menu_init(char *buffer, int unused, int type);
void save_menu_update_timers(void);
void save_card_invalidate(int index);
void save_menu_invalidate_card(void);
int save_menu_is_request_pending(void);
int save_menu_check_card(void);
void save_menu_set_question_text(int arg0, int arg1, int arg2);
void save_menu_set_question(short a0, short a1, short a2, int a3);
void save_menu_set_message_text(int mode);
void save_menu_set_message_delay(float x);
int save_menu_is_any_button_pressed(void);
int save_menu_get_text_width(int arg0);
int save_menu_draw_text(int arg0, int arg1, int arg2);
void save_menu_draw_message(unsigned short message, int x, int y);
int save_menu_draw_raw_text(char *arg0, int arg1, int arg2);
void save_menu_draw_number(int arg0, int arg1, int arg2);
void save_menu_draw_number_wide(int arg0, int arg1, int arg2);
int save_menu_get_message_width_or_zero(short message);
int save_menu_get_message_width(char *text);
int save_menu_get_number_width(int x);
int save_menu_get_number_width_wide(int x);
void save_menu_set_text_color_rgba(int arg0, int arg1, int arg2, unsigned int arg3);
void save_menu_set_text_color(int arg0);
int save_file_get_icon_title(int arg0, int mode);
int save_file_make_icon_sys(char *address, int mode, int unused3);
int save_menu_draw_backdrop(Sprite *cursor);
int save_menu_draw_background(unsigned char *arg0);
int save_menu_draw_rect(char *out, int x0, int y0, int x1, int y1, int a, int b, int c);
void save_menu_get_box_bounds(int index, unsigned short *left, unsigned short *top, unsigned short *right, unsigned short *bottom);
void save_menu_get_box_text_area(int mode, int *left, int *width, int *right, int *remaining);
void save_menu_draw(int draw, int unused, int list, int highlight, int force, int details, int question, int popup, int action, int pending);
int save_card_is_selection_ready(u32 *a0);
int save_card_open_root(void);
int save_card_read_all_slot_info(void *arg);
int save_card_read_system_info(void);
int save_card_read_slot_list(void);
int save_menu_update_yes_no(void);
int save_menu_get_question_answer(void);
int save_menu_update_slot_list(void);
int save_menu_get_slot_action(int a0);
int save_menu_update_options(int mode);
int save_menu_load_files(int load);
int save_card_load_data(int index);
int save_file_load_icon(int mode);
int save_card_write_data(int index, int existing, int erase);
int save_card_delete_file(int command);
int save_card_run_format_request(int type, int(*handler)(void));
int save_card_format(void);
int save_card_update_read(void);
int save_card_start_check(void);
int save_card_find_newest(void);
int save_card_find_last_used(void);
void save_info_set_location(int arg0, int arg1);
int save_menu_run_mode(int arg0);
int save_menu_run_load(int x);
int save_menu_run_save(int x);
int save_menu_run_clear_save(int x);
int save_menu_run_system_save(int mode);
void save_info_update_location(int a0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   save_info_set_current,
   save_data_make_block,
   save_menu_draw_slot_details,
   save_menu_queue_strip,
   save_date_copy,
   save_date_compare,
   save_date_to_local,
   save_date_format_date_only,
   save_date_format_time_only,
   save_data_unseal,
   save_info_set_location_if_empty,
   save_date_get_current,
   save_menu_get_slot_color,
   save_menu_draw_slot_row,
   save_card_find_sh2_file,
   save_card_find_save_file,
   save_card_read_slot_info,
   save_file_list_new_files. */

#endif
