#ifndef SH3_GAME_CUTSCENE_CUTSCENE_SCENE_APPLY_H
#define SH3_GAME_CUTSCENE_CUTSCENE_SCENE_APPLY_H

#include "vector.h"

/* Functions of game/cutscene/cutscene_scene_apply.c. */
void cutscene_apply_init(void);
void cutscene_apply_characters(void);
void cutscene_apply_map_part_step(int placement, int object, const Vector *position_step, const Vector *rotation_step);
void cutscene_move_map_part_by_step(int requested, char *a, char *b);
void cutscene_apply_map_parts(void);
void cutscene_apply_spot_light(int id);
void cutscene_apply_point_light(unsigned int id);
void cutscene_apply_directional_light(int arg0);
void cutscene_apply_lights(void);
void cutscene_apply_events(void);
float cutscene_camera_angle_to_focal(float x);
float cutscene_camera_focal_to_angle(float scale0);
void cutscene_apply_camera(void);
void cutscene_apply_map_flags(void);
void cutscene_apply_frame(void);

#endif
