#ifndef SH3_GAME_MEMORY_BLOCK_COPY_H
#define SH3_GAME_MEMORY_BLOCK_COPY_H

/* Functions of game/memory/block_copy.c. */
int memory_copy_block(char *arg0, char *arg1, unsigned arg2);
int memory_copy_bytes(char *destination, const char *source, int count);
int memory_copy_words(int *destination, const int *source, int count);
int memory_copy_doublewords_alt(long long *destination, const long long *source, int count);
int memory_copy_quadwords(__int128 *dest, const __int128 *src, int count);
int memory_copy_halfwords(short *destination, const short *source, int count);
int memory_copy_doublewords(long long *destination, const long long *source, int count);

#endif
