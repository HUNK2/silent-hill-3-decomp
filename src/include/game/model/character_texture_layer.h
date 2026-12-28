#ifndef SH3_GAME_MODEL_CHARACTER_TEXTURE_LAYER_H
#define SH3_GAME_MODEL_CHARACTER_TEXTURE_LAYER_H

/* Functions of game/model/character_texture_layer.c. */
int texture_layer_set_alpha_by_id(int a, int b, int c);
void texture_layer_init_zbb(unsigned char *object0);
void texture_layer_init_bhr(unsigned char *arg0, int arg1);
void texture_layer_init_mirror_player(char *arg0, int unused2);
void texture_layer_init_pool(void);
int texture_layer_remove(int identifier, int type);
void texture_layer_add(unsigned int a0, unsigned int a1);
void texture_layer_init_all(void);
void texture_layer_update_all(void);
void texture_layer_remove_for_character(unsigned arg0, int arg1);
void texture_layer_add_for_character(unsigned int a0, unsigned int a1);
void texture_layer_refresh_texture(void);
void texture_layer_set_draw_mode(short x);
void texture_layer_set_noise_layer(short x);
unsigned char texture_layer_is_enabled(void);
void texture_layer_set_enabled(char x);
void texture_layer_set_texture_source(short x);
void texture_layer_set_type(char x);
void texture_layer_restore(void);
float texture_layer_get_fade_start(void);
void texture_layer_set_fade_start(float x);
float texture_layer_get_fade_end(void);
void texture_layer_set_fade_end(float x);
void texture_layer_start_fade(int id, int value, float arg0, float arg1, float arg2, float arg3);
void texture_layer_start_event_preset(int id, int param, int limit);
void texture_layer_start_random_preset(int unused, int a1, int a2, int mode);
int texture_layer_is_enabled_by_id(unsigned a, unsigned b);
void texture_layer_disable_all(void);
void texture_layer_set_color_by_id(unsigned id, unsigned sub, const float *position);
void texture_layer_set_enabled_by_kind(int id, char value);
void texture_layer_set_part_table(char *p);
unsigned char texture_layer_claudia_part_has_layer(unsigned char *object0, int unused2, int unused3);
void texture_layer_claudia_add_part(void *p, void *view);
void texture_layer_claudia_select_draw(void);
unsigned char texture_layer_player_part_has_layer(unsigned char *object0, int unused2, int unused3);
void texture_layer_player_add_part(void *p, void *view);
void texture_layer_player_select_draw(void);
int texture_layer_get_opaque_builder(void);
int texture_layer_get_transparent_emitter(void);
int texture_layer_get_transparent_builder(void);
int texture_layer_has_layered_transparent(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   texture_layer_bhr_add_part,
   texture_layer_load_texture,
   texture_layer_init_defaults,
   texture_layer_init_nse,
   texture_layer_init_bg_spi,
   texture_layer_init_aid,
   texture_layer_init_lix,
   texture_layer_update,
   texture_layer_get_texture,
   texture_layer_set_texture,
   texture_layer_get_blend,
   texture_layer_get_draw_blend,
   texture_layer_set_blend,
   texture_layer_get_draw_mode,
   texture_layer_get_color,
   texture_layer_set_color,
   texture_layer_get_texcoord_transform,
   texture_layer_set_texcoord_transform,
   texture_layer_get_scaled_transform,
   texture_layer_get_fade_params,
   texture_layer_select,
   texture_layer_set_enabled_by_id,
   texture_layer_get_player_type,
   texture_layer_select_draw_funcs. */

#endif
