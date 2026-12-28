#ifndef SH3_GAME_MENU_ITEM_MENU_SELECT_H
#define SH3_GAME_MENU_ITEM_MENU_SELECT_H

#include "sprite.h"

/* Functions of game/menu/item_menu_select.c. */
int item_menu_draw_item_list(int action, int interpolate, float columnPhase, float groupPhase);
float item_menu_get_pulse(float divisor);
int item_menu_build_commands(void *list, int item);
void item_menu_draw_item_info(int item, int selection, float unused3);
int item_menu_get_picture_layout(int *left, int *top, int *right, int *bottom, int *before, int *after);
void item_menu_convert_text(unsigned short *destination, int id);
void item_menu_show_notice(int a, int b);
void item_menu_show_system_notice(int x, int y);
void item_menu_start_transition(float a, float b);
void item_menu_set_arrow_phase(float x);
void item_menu_set_text_fade(float x);
float item_menu_get_text_fade(void);
void item_menu_set_volume(int x);
int item_menu_get_volume(void);
void item_menu_set_volume_range(int arg0, int arg1, int arg2);
float item_menu_is_cursor_settled(int index);
void item_menu_clear_state(void);
void item_menu_update_timers(void);
int item_menu_has_map(void);
int item_menu_has_memos(void);
int item_menu_has_unread_memos(void);
void item_menu_mark_memos_seen(void);
int item_menu_has_options(void);
void item_menu_build_top_row(void);
unsigned item_menu_has_item(int arg0);
int item_menu_is_item_shown(int x);
void item_menu_build_item_list(int index, int(*filter)(int, unsigned int));
int item_menu_filter_supply(int arg0, unsigned arg1);
int item_menu_filter_weapon(int arg0, unsigned arg1);
int item_menu_filter_equipment(int arg0, unsigned arg1);
void item_menu_build_supply_list(void);
void item_menu_build_weapon_list(void);
void item_menu_build_equipment_list(void);
void item_menu_alloc_commands(void);
void item_menu_build_lists(void);
void item_menu_save_cursor(void);
int item_menu_get_list_entry(int i, int j);
int item_menu_add_combine_item(int key);
int item_menu_remove_combine_item(unsigned int item);
int item_menu_get_combine_result(int arg0);
void item_menu_update_commands(void);
void item_menu_reset_command_cursor(void);
int item_menu_load_messages(void);
void item_menu_draw_message(int arg0, int arg1, int arg2, unsigned long long arg3, unsigned long long arg4, int arg5, int arg6, int arg7, int arg8);
void item_menu_draw_label(int x, int y, int z, unsigned int color, int width, int height, int arg6, int arg7, int arg8, int arg9);
void item_menu_draw_label_blend(float first, float second, int x, int y, int z, unsigned int color, int p4, int p5, int p6, int p7);
void item_menu_draw_string(char *x, int y, int z, unsigned int color, int width, int height, int arg6, int arg7, int arg8, int arg9);
int item_menu_draw_panels(void);
int item_menu_draw_sprite(int x, int y, int ax, int ay, int depth, int rgb, int image, float sx, float sy, float light);
int item_menu_draw_arrow(int x, int y, int width, int height, int flags, float scale, float phase);
int item_menu_draw_arrows(int vertical, int tabs, int horizontal, int list, int inspect);
int item_menu_draw_health_effect(int a, int b, float width, float height);
int item_menu_draw_headings(float progress);
int item_menu_get_item_icon(int i);
void item_menu_draw_item_icon(int character, Sprite *glyph, float x, int opacity, float y, unsigned int color, float scale, int unused8);
int item_menu_is_item_switched_on(int x);
void item_menu_toggle_item(int arg0);
int item_menu_is_item_equipped(int arg0);
void item_menu_get_carousel_position(float *a, float *b, int *c, float *d, float *e, float x, float y);
int item_menu_draw_commands(int active, int changed);
void item_menu_clear_input_polled(void);
int item_menu_was_input_polled(void);
int item_menu_button_repeated(int code);
int item_menu_button_pressed(int code);
int item_menu_button_held(int code);
int item_menu_is_cancel_pressed(void);
int item_menu_cancel_combine_pick(void);
int item_menu_is_exit_pressed(void);
int item_menu_step_index(int *position, int lower, int upper, int advance, int retreat, int wrapUpper, int wrapLower);
int item_menu_step_index_by_buttons(int *position, int count, int arg2, int arg3);
int item_menu_cycle_index_by_buttons(int *position, int count, int arg2, int arg3);
int item_menu_move_cursor(int arg0, int arg1, int arg2);
int item_menu_move_item_cursor(int enabled);
int item_menu_handle_list_input(int enabled, int cancelMode);
int item_menu_get_use_state(int area);
int item_menu_try_use_item(int request);
int item_menu_use_healing_item(int x);
int item_menu_handle_command_input(int a, int b);
void item_menu_reset(void);
void item_menu_dismiss_notice(void);
int item_menu_get_left_digit_uv(int digit, int *left, int *top, int *right, int *bottom);
int item_menu_get_right_digit_uv(int index, int *first, int *firstSize, int *second, int *secondSize);
int item_menu_draw_item_picture(int draw);
void item_menu_move_cursor_to_selection(int channel, int mode);
int item_menu_draw_cursor_frame(int index, int color, int mode);
int item_menu_run_item_picture(void);
int item_menu_run_examine_screen(void);
int item_menu_select(int arg0, int arg1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   item_menu_trim_combine_count,
   item_menu_draw_item_icons,
   item_menu_adjust_volume. */

#endif
