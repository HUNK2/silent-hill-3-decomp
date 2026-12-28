#ifndef SH3_GAME_CAMERA_CAMERA_VIEW_SETUP_H
#define SH3_GAME_CAMERA_CAMERA_VIEW_SETUP_H

/* Functions of game/camera/camera_view_setup.c. */
void camera_reset_axis_vectors(void);
int camera_save_view_direction(int x);
int camera_save_down_direction(int x);
int camera_save_position(int x);
void camera_update_with_scene(void);

#endif
