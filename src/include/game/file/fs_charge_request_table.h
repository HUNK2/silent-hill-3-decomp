#ifndef SH3_GAME_FILE_FS_CHARGE_REQUEST_TABLE_H
#define SH3_GAME_FILE_FS_CHARGE_REQUEST_TABLE_H

/* Functions of game/file/fs_charge_request_table.c. */
int fs_charge_table_get_size(int x);
int fs_charge_table_clear(int *p);
int fs_charge_table_sort(int *p);
int fs_charge_table_copy_results(int *dst, const int *src);
int fs_charge_table_match_results(void *table, void *list, int mask);
int fs_charge_table_find_number(int a, int b, int c, int d, int e, int f, int g);
int fs_charge_table_read_at(char *arg0, int arg1, int *arg2, int *arg3, int *arg4, int *arg5, int *arg6, int *arg7);
int fs_charge_table_get_params(int arg0, int arg1, int *arg2, int *arg3, int *arg4, int *arg5, int *arg6, int *arg7);
int fs_charge_table_get_results(void *table, int key, int *a, int *b, int *c, int *d, int *e);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   fs_charge_table_get_at,
   fs_charge_table_find_index,
   fs_charge_table_find,
   fs_charge_table_init,
   fs_charge_table_add,
   fs_charge_table_compare_key,
   fs_charge_table_copy,
   fs_charge_table_get_count. */

#endif
