#ifndef SH3_GAME_MAP_MAP_FILE_PATH_H
#define SH3_GAME_MAP_MAP_FILE_PATH_H

/* Functions of game/map/map_file_path.c. */
int map_path_append_hex(signed char *dst, int number, int capacity);
int map_path_append(signed char *dst, const signed char *src, int limit);
int map_path_append_stage(int a, int b, int c);
int map_path_build(signed char *dst, int area, int number, const signed char *suffix, int capacity);

#endif
