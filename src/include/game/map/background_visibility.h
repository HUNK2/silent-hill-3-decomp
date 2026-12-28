#ifndef SH3_GAME_MAP_BACKGROUND_VISIBILITY_H
#define SH3_GAME_MAP_BACKGROUND_VISIBILITY_H

#include "vector.h"

/* Functions of game/map/background_visibility.c. */
void background_clear_visible_cells(Vector *map);
int background_get_camera_cell(const float *origin);
void background_set_view_matrix(void);
void background_mark_visible_cells(float *start, void *input, int *bounds, unsigned char *map);
void background_load_vu0_program(void);
void background_update_visibility(unsigned char *object);
void background_update_view_triangle(void);
void background_init_scratchpad_work(void *object);
void background_copy_visibility_to_scratchpad(unsigned char *p);
unsigned int background_is_culling_enabled(void);
int background_send_group(int arg0, int arg1, int arg2, int arg3, int arg4);
int background_draw_streamed_local_parts(void *input, int initialResult);
int background_draw_streamed_global_parts(void *input, int start);
int background_draw_room_local_parts(void *input, int initialResult);
int background_draw_room_global_parts(void *input, int initialResult);
int background_draw(int arg0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   background_get_grid_origin,
   background_get_view_triangle,
   background_get_view_cell_bounds,
   background_prepare_visibility_work,
   background_apply_visibility. */

#endif
