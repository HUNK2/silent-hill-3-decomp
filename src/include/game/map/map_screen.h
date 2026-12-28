#ifndef SH3_GAME_MAP_MAP_SCREEN_H
#define SH3_GAME_MAP_MAP_SCREEN_H

#include "vector.h"

/* Functions of game/map/map_screen.c. */
void map_screen_init(void);
int map_screen_run(void);
void map_screen_start(void);
void map_screen_load_pictures(void);
int map_screen_get_free_slot(int unused1);
int map_screen_wait_load(void);
int map_screen_update(void);
int map_screen_close(void);
void map_screen_set_from_menu(char x);
int map_screen_get_current_map(void);
void map_screen_update_hook_empty(void);
int map_screen_handle_input(void);
void map_screen_draw_map(void);
void map_screen_queue_marks(void);
void map_screen_draw_marks(void);
void map_screen_draw_player(void);
void map_screen_draw_page_marks(void);
int map_screen_has_current_map(void);
void map_screen_forget_pictures(void);
void map_screen_start_fade(int index);
int map_screen_get_player_point(Vector *out, int mode);
int map_screen_get_br_floor(void);
int map_screen_get_bu_floor_by_height(void);
int map_screen_get_bu_floor_by_flags(void);
int map_screen_get_hp_floor(void);
int map_screen_get_hp_floor_by_flags(void);
int map_screen_get_hu_floor_by_flags(void);
int map_screen_is_cu_upper_floor(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   map_screen_get_from_menu. */

#endif
