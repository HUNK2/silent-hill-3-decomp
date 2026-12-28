#ifndef SH3_GAME_LIGHTING_SHADOW_SETTINGS_H
#define SH3_GAME_LIGHTING_SHADOW_SETTINGS_H

/* Functions of game/lighting/shadow_settings.c. */
void graphics_init_hook_empty(void);
void shadow_set_half_resolution(int a0);
void *shadow_get_alpha_state(void);
void *shadow_get_test_state(void);
void shadow_set_map_blur_count(char x);
void *shadow_get_map_alpha_state(void);
void *shadow_get_map_test_state(void);
float shadow_get_near_distance(void);
float shadow_get_view_width(void);
float shadow_get_view_height(void);
void shadow_get_screen_matrix(float *arg0);
void shadow_get_world_screen_matrix(float *arg0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   shadow_load_settings,
   shadow_get_scaled_color,
   shadow_get_scaled_map_color,
   shadow_is_half_resolution,
   shadow_get_blend_mode,
   shadow_get_color,
   shadow_set_color,
   shadow_get_map_blur_count,
   shadow_get_blur_count,
   shadow_set_map_color,
   shadow_get_view_matrix,
   shadow_get_view_clip_matrix,
   shadow_get_world_clip_matrix,
   shadow_get_clip_screen_matrix. */

#endif
