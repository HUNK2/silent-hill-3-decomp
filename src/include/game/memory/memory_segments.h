#ifndef SH3_GAME_MEMORY_MEMORY_SEGMENTS_H
#define SH3_GAME_MEMORY_MEMORY_SEGMENTS_H

/* Functions of game/memory/memory_segments.c. */
int memory_segments_select_layout(int index);
int memory_segments_assign_addresses(void);
int memory_segments_init(int x);
int memory_segments_allocate(void);
int memory_segments_check_all(void);
void *memory_segment_get_address(unsigned i);
int memory_segment_get_size(int i);
int memory_print_segment_sizes(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   memory_segment_check_guard. */

#endif
