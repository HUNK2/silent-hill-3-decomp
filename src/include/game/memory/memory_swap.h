#ifndef SH3_GAME_MEMORY_MEMORY_SWAP_H
#define SH3_GAME_MEMORY_MEMORY_SWAP_H

/* Functions of game/memory/memory_swap.c. */
int memory_swap_block(char *arg0, char *arg1, unsigned arg2);
int memory_swap_bytes(signed char *left, signed char *right, int count);
int memory_swap_words(int *left, int *right, int count);
int memory_swap_doublewords_alt(long long *left, long long *right, int count);
int memory_swap_quadwords(__int128 *left, __int128 *right, int count);
int memory_swap_halfwords(short *left, short *right, int count);
int memory_swap_doublewords(long long *left, long long *right, int count);

#endif
