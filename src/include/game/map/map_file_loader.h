#ifndef SH3_GAME_MAP_MAP_FILE_LOADER_H
#define SH3_GAME_MAP_MAP_FILE_LOADER_H

/* Functions of game/map/map_file_loader.c. */
void map_file_hook_empty(void);
void map_file_reset_entry(int index, int mode);
void map_resource_clear_addresses(void);
void map_resource_set(volatile int index, volatile int first, volatile int second);
void map_resource_clear_pending(void);
void map_resource_set_pending(int i, int x);
void map_resource_init_entries(void);
void map_file_cache_init(void);
int map_file_get_size(int id, int *out);
int map_file_set_room(int mode);
int map_file_get_placement(int stage, int room, int *split, int *bank, int *invert);
int map_file_get_part_index(int a, int b);
int *map_file_cache_find(int id);
int map_file_get_group_size(int a, int b);
char *map_file_get_group_address(int *info, int kind, int *reverse);
int map_file_read_group(int id, char *buffer, int offset, int size, int group);
int map_file_read_callback(int unused1, int packed, int offset, int size, void *buffer);
int map_file_init(char *a, int b, char *c, int d);
int map_resource_get_size(int index);
int map_resource_forget_previous(int index);
int map_file_debug_print_header(void);
int map_file_add_request(unsigned key, unsigned group, unsigned flag, int a, int b, int c, int d, int e);
int map_file_track_request(volatile int value);
int map_file_request_group(int id, int group, int offset, int count, int track, int mark);
void map_file_begin_requests(void);
void map_file_commit_requests(void);
int map_file_set_group_loaded(int a, int b);
int map_file_update_requests(int repeat, int *out);
int map_file_request_common(int id);
int map_file_request_room(int id, float x, float unused, float y);
int map_file_request_nearby_cells(int stage, float x, float y, float z, int scale);
int map_file_check_moved(int id, float x, float y, float z);
int map_file_update_at_position(int area, float x, float y, float z, int repeat, int force);
int map_file_update(int repeat, int force);
int map_file_set_stage(int value);
void map_file_set_position(const float *vector);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   map_file_cache_unlink,
   map_file_cache_move_to_front,
   map_file_read,
   map_file_make_name,
   map_file_build_list,
   map_file_get_list,
   map_file_list_get_group_size,
   map_file_list_set_group_addresses,
   map_file_list_set_group_pending,
   map_resource_get_state,
   map_cell_set,
   map_file_get_distance_rate,
   map_file_multiply_rate,
   map_resource_update_callback,
   map_resource_update_table. */

#endif
