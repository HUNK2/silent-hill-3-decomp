#ifndef SH3_GAME_FILE_FS_DEVICE_PATH_H
#define SH3_GAME_FILE_FS_DEVICE_PATH_H

/* Functions of game/file/fs_device_path.c. */
int fs_path_is_not_digit(const char *s);
int fs_path_find_device_colon(const char *s);
int fs_path_get_device_type(const char *s);
int fs_path_convert_for_device(char *out, const char *in, int capacity, int unused4);
int fs_path_is_end_char(const char *s);
int fs_path_is_field_start(const char *a0);
int fs_path_apply_alias(char *out, const char *name, int capacity, const char *pathArg);
int fs_path_has_device(int x);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   fs_path_add_alias. */

#endif
