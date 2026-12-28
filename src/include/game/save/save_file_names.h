#ifndef SH3_GAME_SAVE_SAVE_FILE_NAMES_H
#define SH3_GAME_SAVE_SAVE_FILE_NAMES_H

/* Functions of game/save/save_file_names.c. */
int save_file_get_name(char *out);
int save_file_get_sh2_name(char *out);
int save_file_get_sh2_alt_name(char *out);
int save_file_get_slot_name(void *p, int i);
int save_file_get_system_name(char *x);
int save_file_get_search_name(int x);
int save_file_get_sh2_search_path(char *s);
int save_file_get_sh2_alt_search_path(char *s);
int save_file_get_icon_pattern(void *p);
int save_file_get_title_region(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   save_file_get_search_path,
   save_file_is_save_name,
   save_file_is_icon_name,
   save_file_find_icon_index. */

#endif
