#ifndef SH3_GAME_MEMORY_ASC_HEAP_H
#define SH3_GAME_MEMORY_ASC_HEAP_H

/* Functions of game/memory/asc_heap.c. */
int asc_heap_create(void *storage, unsigned capacity);
unsigned int asc_heap_alloc(unsigned int s0);
void asc_heap_free(void *data);
void asc_heap_init(void);

#endif
