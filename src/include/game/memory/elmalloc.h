#ifndef SH3_GAME_MEMORY_ELMALLOC_H
#define SH3_GAME_MEMORY_ELMALLOC_H

/* Functions of game/memory/elmalloc.c. */
unsigned elmalloc_align_up(unsigned a, unsigned shift);
void elmalloc_init(char *address, unsigned size, unsigned shift);
void *elmalloc_alloc_block(int arg0, int arg1);
void *elmalloc_alloc_aligned(int arg0, int arg1);
void *elmalloc_alloc(int arg0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   elmalloc_find_free_segment,
   elmalloc_insert_segment,
   elmalloc_free,
   elmalloc_get_largest_free. */

#endif
