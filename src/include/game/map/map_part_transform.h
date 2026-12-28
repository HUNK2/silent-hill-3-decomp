#ifndef SH3_GAME_MAP_MAP_PART_TRANSFORM_H
#define SH3_GAME_MAP_MAP_PART_TRANSFORM_H

/* Functions of game/map/map_part_transform.c. */
void background_node_init_matrix(void *arg);
void background_part_rotate(int a0, int a1, float f12);
void background_part_rotate_y(int a, float angle);
void background_part_rotate_z(int a, float angle);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   background_part_set_matrix,
   background_part_copy_base_matrix,
   background_part_get_matrix,
   background_part_get_original_matrix. */

#endif
