#ifndef SH3_GAME_CAMERA_SPECIAL_AREA_CAMERAS_H
#define SH3_GAME_CAMERA_SPECIAL_AREA_CAMERAS_H

/* Functions of game/camera/special_area_cameras.c. */
void camera_get_fixed_entry_position(float *a0);
int camera_get_region_flag_number(int id);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   camera_get_smb_fight_position,
   camera_get_smb_fight_look_at,
   camera_get_area35_position,
   camera_get_area39_position,
   camera_get_area39_look_at,
   camera_get_fixed_entry_look_at. */

#endif
