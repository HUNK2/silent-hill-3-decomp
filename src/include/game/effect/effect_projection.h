#ifndef SH3_GAME_EFFECT_EFFECT_PROJECTION_H
#define SH3_GAME_EFFECT_EFFECT_PROJECTION_H

/* Functions of game/effect/effect_projection.c. */
void effect_update_projection_matrices(void);
void effect_update_wide_clip_matrix(void);
void effect_update_billboard_matrix(void);
void effect_update_camera_matrices(void);
int effect_get_projection_matrix(void *p);
int effect_get_clip_matrix(void *p);
int effect_get_billboard_matrix(void *p);
int effect_get_view_matrix(int x);
int effect_get_screen_matrix(int x);
float effect_get_near_distance(void);
float effect_get_far_distance(void);
float effect_get_fog_offset(void);
float effect_get_fog_scale(void);
float effect_clamp_float(float value, float lower, float upper);
__int128 effect_make_zbuf_register(unsigned flag);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   effect_project_point,
   effect_get_world_screen_matrix,
   effect_get_ambient_color,
   effect_get_flashlight_vectors,
   effect_get_spotlight_strength,
   effect_get_test_register,
   effect_make_frame_register. */

#endif
