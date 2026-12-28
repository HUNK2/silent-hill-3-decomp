#ifndef SH3_GAME_STAGE_SCENE_ENVIRONMENT_H
#define SH3_GAME_STAGE_SCENE_ENVIRONMENT_H

/* Functions of game/stage/scene_environment.c. */
void *scene_get_file_buffer(void);
void scene_update_zoom(void);
float scene_get_zoom(void);
unsigned scene_get_noise_data(void);
int scene_get_eye_position(void *p);
int scene_get_view_direction(void *p);
int scene_get_camera_rotation(void *p);
int scene_get_ambient_color(void *p);
int scene_get_colored_map_ambient(void *p);
int scene_get_colored_map_light_scale(void *p);
int scene_get_map_vertex_color_scale(void *p);
void scene_set_fog(float arg0, float arg1, float arg2, float arg3);
float scene_get_fog_near(void);
float scene_get_fog_far(void);
float scene_get_fog_amount_min(void);
float scene_get_fog_amount_max(void);
float scene_get_fog_offset(void);
float scene_get_fog_scale(void);
int scene_get_fog_color(void *p);
void scene_update_fog_terms(void);
int scene_get_background_color(void *p);
void scene_set_screen_distance(float x);
float scene_get_screen_distance(void);
float scene_get_far_distance(void);
void scene_set_near_distance(float x);
float scene_get_near_distance(void);
float scene_get_view_width(void);
float scene_get_view_height(void);
void scene_set_screen_scale_x(float x);
float scene_get_screen_scale_x(void);
void scene_set_screen_scale_y(float x);
float scene_get_screen_scale_y(void);
float scene_get_depth_max(void);
float scene_get_depth_min(void);
void scene_set_screen_center_x(float x);
float scene_get_screen_center_x(void);
void scene_set_screen_center_y(float x);
float scene_get_screen_center_y(void);
void scene_set_screen_width(float x);
float scene_get_screen_width(void);
void scene_set_screen_height(float x);
float scene_get_screen_height(void);
int scene_copy_eye_position(void *p);
int scene_set_view_matrix(int x);
int scene_get_view_matrix(void *p);
int scene_set_screen_matrix(int x);
int scene_get_screen_matrix(void *p);
int scene_set_world_screen_matrix(int x);
int scene_get_world_screen_matrix(void *p);
int scene_get_clip_screen_matrix(void *p);
int scene_get_view_clip_matrix(void *p);
int scene_get_world_clip_matrix(void *p);
void scene_clear_file_id(void);
void scene_init_view(void);
void scene_load_settings(int unused1, int unused2, int unused3);
void scene_update_projection(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   scene_set_eye_position,
   scene_set_view_direction,
   scene_set_camera_rotation,
   scene_set_ambient_color,
   scene_set_colored_map_ambient,
   scene_set_map_vertex_color_scale,
   scene_set_fog_color,
   scene_set_background_color,
   scene_get_char_spot_count,
   scene_get_world_spot_count,
   scene_get_simple_spot_count,
   scene_get_shadow_spot_count,
   scene_get_char_spot_light,
   scene_get_world_spot_light,
   scene_get_simple_spot_light,
   scene_get_shadow_spot_light,
   scene_get_char_point_count,
   scene_get_world_point_count,
   scene_get_simple_point_count,
   scene_get_shadow_point_count,
   scene_get_char_point_light,
   scene_get_world_point_light,
   scene_get_simple_point_light,
   scene_get_shadow_point_light,
   scene_get_char_directional_count,
   scene_get_world_directional_count,
   scene_get_char_directional_light,
   scene_get_world_directional_light,
   scene_set_light_tables. */

#endif
