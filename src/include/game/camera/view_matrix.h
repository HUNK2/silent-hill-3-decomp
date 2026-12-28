#ifndef SH3_GAME_CAMERA_VIEW_MATRIX_H
#define SH3_GAME_CAMERA_VIEW_MATRIX_H

/* Functions of game/camera/view_matrix.c. */
void camera_set_screen_distance(float scale0);
void camera_set_screen_size(float scale0, float scale1);
void camera_set_screen_center(float scale0, float scale1);
void camera_set_depth_range(float scale0, float scale1);
void camera_set_clip_range(float scale0, float scale1);
void *camera_get_view_matrix(void);
void *camera_get_screen_matrix(void);
void *camera_get_world_screen_matrix(void);
float camera_get_screen_distance(void);
float camera_get_screen_width(void);
float camera_get_screen_height(void);
float camera_get_depth_max(void);
void camera_update_screen_matrix(void);
void camera_update_world_screen_matrix(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   camera_set_view_matrix,
   camera_node_init,
   camera_node_update_chain,
   camera_build_view_matrix. */

#endif
