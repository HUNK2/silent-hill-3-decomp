#ifndef SH3_GAME_MENU_MESSAGE_TEXT_H
#define SH3_GAME_MENU_MESSAGE_TEXT_H

#include "basic.h"

/* Functions of game/menu/message_text.c. */
unsigned short message_ascii_to_glyph(unsigned char raw);
unsigned short message_sjis_symbol_to_glyph(unsigned char a0);
unsigned short message_sjis_latin_hiragana_to_glyph(unsigned char a0);
unsigned short message_sjis_katakana_to_glyph(unsigned char a0);
unsigned short message_sjis_cyrillic_to_glyph(unsigned char a0);
unsigned short message_sjis_nec_to_glyph(unsigned char a0);
void message_reset_style(void);
void message_set_buffers(unsigned short a0, unsigned short a1, short a2);
void message_add_box(int arg0, int arg1, int arg2);
void message_add_dash(int a0, int a1, int a2);
void message_draw_string(u16 *text, int x, int y);
void message_draw(u16 *messages, u16 index, int x, int y);
void message_draw_yes_no(int arg0);
int message_draw_aligned_string(u16 *p, int left, int top, int align, int mode);
void message_set_color_preset(int index);
void message_set_alpha(unsigned char x);
void message_set_shadow_color(unsigned low, unsigned middle, unsigned high);
void message_step_cursor_blink(void);
unsigned message_build_packet(void);
void *message_build_movie_packet(void);
void message_write_choice_cursor(void);
void message_write_yes_no_cursor(void);
void *message_build_upload_packet(int first, int second);
void *message_get_restore_packet(void);
void message_update(void);
void message_cache_page_glyphs(void);
void message_set_slot_text(int index, const unsigned short *source);
void FUN_0015cf10(unsigned short *destination, const unsigned short *source);
void message_confirm(void);
void message_skip_wait(void);
void message_select_previous_choice(void);
void message_select_next_choice(void);
u16 *message_get_entry(u16 *a0, u16 a1);
void message_show(u16 *messages, u16 index);
void message_show_text(int input);
void message_next_page(void);
int message_get_choice(void);
void message_set_centered(void);
void message_clear_centered(void);
void message_use_small_font(void);
void message_use_normal_font(void);
void message_clear_sprites(void);
int message_has_glyphs(void);
int message_has_sprites(void);
int message_load_font_files(void);
int message_get_font_bank(void);
int message_set_font_bank(int index);
void message_render(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   message_convert_text,
   message_sjis_to_glyph,
   message_init,
   message_add_glyph,
   message_draw_page,
   message_get_line_widths,
   message_set_color,
   message_set_bottom_color,
   message_set_font_size,
   message_clear_font_size,
   message_enable_shadow,
   message_disable_shadow. */

#endif
