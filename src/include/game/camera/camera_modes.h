#ifndef SH3_GAME_CAMERA_CAMERA_MODES_H
#define SH3_GAME_CAMERA_CAMERA_MODES_H

#include "vector.h"

/* Functions of game/camera/camera_modes.c. */
void camera_reset(int arg0);
void camera_init(void);
void camera_init_debug_state(void);
int camera_is_last_motion_continuous(void);
void camera_update(int unused1, int unused2, int unused3, int unused4, int unused5, int unused6, int unused7, int unused8);
void camera_run_mode(void);
void camera_read_player_state(void);
void camera_get_player_focus_point(Vector *destination);
void camera_set_data(char *p);
float camera_angle_to_screen_distance(float arg0);
void camera_update_debug_orbit(void);
void camera_update_debug_free(int mode);
void camera_update_orbit_viewer(void);
void camera_set_mode(unsigned int a0, Vec4 *a1);
int camera_get_mode(void);
void camera_end_callback(int arg0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   camera_apply_cutscene_view,
   camera_set_callback. */

#endif
