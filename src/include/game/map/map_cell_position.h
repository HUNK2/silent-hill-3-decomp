#ifndef SH3_GAME_MAP_MAP_CELL_POSITION_H
#define SH3_GAME_MAP_MAP_CELL_POSITION_H

/* Functions of game/map/map_cell_position.c. */
int map_floor_to_int(float value);
int map_is_split_stage(int area);
int map_position_to_grid(float x, float y);
int map_grid_to_position(int count, float fraction);
int map_cell_pack(int x, int y);
int map_cell_unpack(int *x, int *y, int packed);
int map_cell_get_center(float *x, float *y, int id, float scale);
float map_get_cell_size(int area);
int map_cell_get_split_number(int id);
void *map_cell_get_file_number(int type, void *p);
int map_id_pack(int high, int low);
int map_find_room(int area, int value);
int map_id_from_position(int area, float x, float y);
int map_find_room_at_position(int area, float x, float y);
float map_distance_to_units(float x);
float map_units_to_distance(float x);
float map_get_length_xz(float x, float y);
float map_get_distance(const float *a, const float *b);
int map_get_distance_rate(float upper, float lower, float x);
int map_get_current_stage(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   map_cell_from_position,
   map_id_unpack,
   map_id_get_center. */

#endif
