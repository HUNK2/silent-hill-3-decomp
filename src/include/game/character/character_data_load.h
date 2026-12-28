#ifndef SH3_GAME_CHARACTER_CHARACTER_DATA_LOAD_H
#define SH3_GAME_CHARACTER_CHARACTER_DATA_LOAD_H

#include "basic.h"

/* Functions of game/character/character_data_load.c. */
int character_data_load_update(void);
void character_data_init_memory(void);
void character_data_discard_unloaded(void);
void character_data_prepare_requests(void);
int character_data_load_player(void);
int character_data_evict_oldest(void);
s32 character_data_bytes_to_blocks(s32 a0);
void character_data_register_models(void);
int character_data_get_animation_file(int id, int skip);
void *character_data_find_loaded(int id, int kind);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   character_data_request_placed,
   character_data_request_mirror,
   character_data_reserve_requests,
   character_data_read_next_file,
   character_data_free_slot,
   character_data_compact_memory,
   character_data_get_block_count. */

#endif
