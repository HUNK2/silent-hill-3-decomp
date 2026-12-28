#ifndef SH3_GAME_MEMORY_CACHE_UNIT_TABLE_H
#define SH3_GAME_MEMORY_CACHE_UNIT_TABLE_H

/* Functions of game/memory/cache_unit_table.c. */
int cache_unit_table_get_size(int x);
int cache_unit_get_address(char *id, int index);
int cache_unit_get_index(void *table, const unsigned char *address);
int cache_unit_get_range(void *pool, int *from, int *to, const unsigned char *begin, const unsigned char *end);
int cache_unit_get_state(char *a, int b, int *x, int *y);
int memory_fill_bytes(signed char *dst, signed char value, int count);
int cache_unit_load_file(void *table, signed char *dst, int count, int *used, int *skipped, int *runs, const char *name, int id, int offset);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   cache_unit_table_init,
   cache_unit_table_get_info,
   cache_unit_get_record,
   cache_unit_find_record,
   cache_unit_find_index,
   cache_unit_count_run,
   cache_unit_transfer_run,
   cache_unit_transfer_units_va,
   cache_unit_transfer_units,
   cache_unit_transfer_memory_va,
   cache_unit_transfer_memory,
   cache_unit_set_locked,
   cache_unit_read_file_callback. */

#endif
