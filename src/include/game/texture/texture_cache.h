#ifndef SH3_GAME_TEXTURE_TEXTURE_CACHE_H
#define SH3_GAME_TEXTURE_TEXTURE_CACHE_H

/* Functions of game/texture/texture_cache.c. */
void texture_cache_init_buffers(void *unused1);
void texture_cache_init(int arg0, int arg1, int arg2);
void texture_cache_close_all(void);
int texture_cache_get_loaded_table(void);
int texture_cache_get_file_count(void);
void texture_cache_load_set(int *requests, unsigned count);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   texture_cache_clear_entries,
   texture_cache_open_slot,
   texture_cache_close_slot,
   texture_cache_open_extra,
   texture_cache_close_extra. */

#endif
