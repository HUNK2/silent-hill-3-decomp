#ifndef SH3_GAME_TEXTURE_NOISE_TEXTURE_LAYERS_H
#define SH3_GAME_TEXTURE_NOISE_TEXTURE_LAYERS_H

/* Functions of game/texture/noise_texture_layers.c. */
void noise_layer_request_update(void);
unsigned noise_layer_has_active(void);
void noise_layer_init_all(void);
void noise_layers_update(void);
void noise_grain_set_enabled(char x);
void noise_grain_set_upload(char x);
void *noise_grain_get_texture(void);
void *noise_grain_get_blend(void);
void *noise_grain_get_color(void);
void noise_layer_reset_first_blend(void);
void noise_layer_disable_all(void);
void noise_layer_disable(int arg0);
unsigned char noise_layer_get_draw_mode(void);
void noise_layer_fill_pixels(int intensity);
void noise_grain_show(void);
void noise_grain_start(void);
void noise_grain_stop(void);
void loading_noise_init(void);
void loading_noise_start(void);
void loading_noise_stop(void);
void loading_noise_lock(void);
void loading_noise_unlock(void);
unsigned char loading_noise_get_state(void);
int loading_noise_get_dot_count(int mode, int amount);
unsigned char loading_noise_update(void);
void event_noise_begin(int id);
void event_noise_end(void);
int loading_noise_draw(int arg0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   noise_layer_upload_texture,
   noise_layer_get_texture,
   noise_layer_get_blend,
   noise_layer_get_color,
   noise_layer_init_texture,
   noise_layer_init_target,
   noise_layer_build_color_ramp,
   noise_layer_clear_target,
   noise_grain_generate,
   noise_layer_draw_to_target,
   noise_layer_get_target_texture,
   noise_layer_update,
   noise_layer_set_blend,
   noise_layer_set_color,
   noise_layer_get_dot_count,
   noise_layer_set_dot_count,
   noise_layer_set_dot_mask,
   noise_layer_set_dot_base,
   noise_layer_set_pattern_interval,
   noise_layer_set_filter_interval,
   noise_layer_set_double_interval,
   noise_layer_set_blend_weight,
   noise_layer_set_color_ramp,
   noise_layer_select,
   noise_layer_restore,
   noise_layer_set_first_alpha,
   noise_layer_get_contrast_gain,
   noise_layer_set_contrast_gain,
   noise_layer_set_contrast_center,
   noise_layer_get_fill_level,
   noise_layer_set_fill_level,
   noise_layer_set_row_mask,
   noise_layer_set_row_base,
   noise_color_ramp_set_mode,
   noise_layer_set_filter_mode,
   noise_layer_get_filter_mode,
   noise_layer_set_draw_mode,
   noise_layer_set_flags,
   noise_grain_is_enabled. */

#endif
