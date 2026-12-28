#ifndef SH3_GAME_CUTSCENE_DEMO_CAMERA_H
#define SH3_GAME_CUTSCENE_DEMO_CAMERA_H

/* Functions of game/cutscene/demo_camera.c. */
int cutscene_camera_is_cut(void);
int cutscene_camera_is_near_cut(void);
float cutscene_camera_angle_to_focal_double(float angle);
float cutscene_camera_focal_to_angle_double(float scale0);
void cutscene_camera_check_cut(void);
void cutscene_camera_find_track(void);
void cutscene_camera_get(float *a0, float *a1, float *a2, float *a3);

#endif
