#ifndef SH3_STAGES_MALL_F_01_H
#define SH3_STAGES_MALL_F_01_H

#include "sprite.h"

/* Functions of stages/mall_f_01.c. */
int mall_f_01_play_cutscene_07_claudia(void);
int mall_f_01_play_cutscene_13(void);
int mall_f_01_take_beam_saber(void);
int mall_f_01_view_key_under_table(void);
int mall_f_01_view_bookshelf_hint(void);
void mall_f_01_bookshelf_draw_frame(void);
void mall_f_01_bookshelf_draw_background(Sprite *a);
void mall_f_01_bookshelf_upload_sprites(char *p);
void mall_f_01_bookshelf_draw(char *p);
void mall_f_01_bookshelf_queue_draw(void *board);
int mall_f_01_run_bookshelf(int id);
void mall_f_01_examine_bookshelf(void);
void mall_f_01_shelve_anthology_1(void);
void mall_f_01_shelve_anthology_2(void);
void mall_f_01_shelve_anthology_3(void);
void mall_f_01_shelve_anthology_4(void);
void mall_f_01_shelve_anthology_5(void);
void mall_f_01_keypad_draw_background(Sprite *a);
void mall_f_01_keypad_upload_sprites(char *p);
void mall_f_01_keypad_draw(int arg0);
void mall_f_01_keypad_init(int *p);
int mall_f_01_run_keypad(void);
int mall_f_01_use_elevator(void);
int mall_f_01_place_bait(void);
int mall_f_01_view_bakery_flyer(void);
int mall_f_01_use_tong_key(void);
int mall_f_01_use_tong_key_during_fade(void);
void mall_f_01_enter_room(void);
void mall_f_01_update_room(void);
void mall_f_01_init_stage(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   mall_f_01_bookshelf_init,
   mall_f_01_play_cutscene_06_tongs,
   mall_f_01_bookshelf_draw_shelf_book,
   mall_f_01_bookshelf_draw_held_book,
   mall_f_01_bookshelf_get_cursor_area,
   mall_f_01_bookshelf_update_input,
   mall_f_01_keypad_draw_button,
   mall_f_01_keypad_get_cursor_area,
   mall_f_01_keypad_update_input. */

#endif
