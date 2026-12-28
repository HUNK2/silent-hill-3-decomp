#ifndef SH3_GAME_MENU_MESSAGE_FILE_H
#define SH3_GAME_MENU_MESSAGE_FILE_H

/* Functions of game/menu/message_file.c. */
void message_reset_file_state(void);
int message_load_file_for_language(int a0, int a1);
int message_load_file(int arg0);
int message_load_area_file(void);
void *message_get_item_file(void);
void *message_get_common_file(void);
void message_request_style_reset(void);
void message_update_style_reset(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   message_format_to_slot,
   message_get_width. */

#endif
