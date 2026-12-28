#ifndef SH3_GAME_MAP_ROOM_LOOKUP_H
#define SH3_GAME_MAP_ROOM_LOOKUP_H

#include "vector.h"

/* Functions of game/map/room_lookup.c. */
int map_section_get_area(int i);
int map_find_room_at(int arg0, float arg1, float arg2);
int map_room_cell_from_position(float x, float z);
int map_room_get_section(int value);
unsigned int map_room_get_cell(int i);
void map_room_cell_get_center(float *position, int index);
int map_find_room_by_cell(int a0, int a1);
void map_update_room_from_player(void);
int map_get_area(void);
int map_get_room(void);
int map_get_room_cell(void);
void *map_get_area_name(int i);
int map_is_area_12(int arg0);
int map_is_mirror_room(int arg0);
void map_mirror_position(Vector *out, const Vector *source);
int map_find_split_number(float x, float z);
int map_room_is_dark(int id);
int map_is_player_lit(void);
int map_update_player_lit(void);
int map_room_get_area_class(int a0);
int map_room_is_in_lit_check_list(int id);
int map_room_is_town(int room);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   map_room_get_area,
   map_room_get_center. */

#endif
