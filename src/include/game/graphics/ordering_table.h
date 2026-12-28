#ifndef SH3_GAME_GRAPHICS_ORDERING_TABLE_H
#define SH3_GAME_GRAPHICS_ORDERING_TABLE_H

/* Functions of game/graphics/ordering_table.c. */
void ordering_table_clear(unsigned char *object0);
void ordering_table_insert_high(int arg0, int arg1);
void ordering_table_set_next(int *p, int x);
int ordering_table_get_next(int *p);
int ordering_table_get_high_key(unsigned char *p);
int ordering_table_get_link(int *p);
void ordering_table_finish(int arg0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   ordering_table_init,
   ordering_table_insert,
   ordering_table_insert_packet,
   ordering_table_link_buckets,
   ordering_table_sort_high. */

#endif
