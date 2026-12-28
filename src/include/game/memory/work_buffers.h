#ifndef SH3_GAME_MEMORY_WORK_BUFFERS_H
#define SH3_GAME_MEMORY_WORK_BUFFERS_H

/* Functions of game/memory/work_buffers.c. */
char *work_buffer_get(unsigned int i);
void *work_buffer_get_texture_trail(void);
void work_buffer_init_map_addresses(void);
void map_kg2_lv_clear_loaded(void);
int map_kg2_is_loaded(int i);
int map_lv_is_loaded(int i);
void map_lv_clear_loaded(int i);
void map_kg2_clear_loaded(int i);
void map_lv_set_loaded(int i);
void map_kg2_set_loaded(int i);
void *map_kg2_get_data(int i);
int map_lv_get_data(int i);
void map_lv_set_data(int i, int x);
void map_kg2_set_data(int i, int x);
char *work_buffer_get_background_chain(int i);
int work_buffer_get_background_sync_size(void);
char *work_buffer_get_background_strips(unsigned int i);
void *work_buffer_get_background_packet(void);
int work_buffer_is_transparent_list_empty(int bank);
int work_buffer_get_empty_transparent_list(int arg0);
void work_buffer_clear_transparent_list(unsigned index);
void work_buffer_clear_transparent_lists(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   work_buffer_get_character_packet. */

#endif
