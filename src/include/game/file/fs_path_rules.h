#ifndef SH3_GAME_FILE_FS_PATH_RULES_H
#define SH3_GAME_FILE_FS_PATH_RULES_H

#include "basic.h"

/* Functions of game/file/fs_path_rules.c. */
int fs_path_rules_end_marker(char *unused1, const char *unused2, int unused3, void *unused4);
int fs_path_rules_pre_init_true(void);
int fs_path_rules_clear(s32 *a0);
unsigned fs_path_rules_sum_addresses(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   fs_path_rules_init,
   fs_path_rules_add,
   fs_path_rules_apply. */

#endif
