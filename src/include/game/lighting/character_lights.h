#ifndef SH3_GAME_LIGHTING_CHARACTER_LIGHTS_H
#define SH3_GAME_LIGHTING_CHARACTER_LIGHTS_H

#include "vector.h"

/* Functions of game/lighting/character_lights.c. */
void *character_lights_get_default_set(void);
void *character_lights_get_mirror_set(void);
void *character_lights_get_npc_set(void);
void *character_lights_get_player_set(void);
void character_lights_clear_sets(void);
void character_lights_add_directional(void *user, const Vec4 *a, const Vec4 *b, int flags);
void character_lights_set_specular(void *object, const __int128 *first, const void *secondVector);
void character_lights_add_point(unsigned char *context, const void *secondVector, const void *firstVector, float high, float low, int id);
void character_lights_calc_strength(void *input, const Vector *point);
void character_lights_build_specular(void *obj);
void character_lights_set_ambient(char *arg0, char *arg1);
void character_lights_build_sets(void);
int character_lights_compare_strength(const void *arg0, const void *arg1);
void character_lights_build_mirror_set(void);
void character_lights_build_player_set(void *unused1);
void character_lights_build_npc_set(void *unused1);
void character_lights_keep_character_type(unsigned char *arg0, int arg1);
void character_lights_set_current(int arg0);
void character_lights_select_set(int id);
int character_lights_get_directions_1(void *p);
int character_lights_get_directions_2(void *p);
int character_lights_get_colors_2(void *p);
int character_lights_get_colors_1(void *p);
int character_lights_get_local_count(void);
int character_lights_has_second_group(void);
unsigned int character_lights_get_local_type(int i);
int character_lights_get_specular_matrix(void *p);
float character_lights_get_specular_level(void);
int character_lights_get_specular_color(void *p);
void character_lights_set_ambient_w_layered(void);
void character_lights_set_ambient_w_plain(void);
void character_lights_get_ambient(void *arg0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   character_lights_add_spot,
   character_lights_directional_to_view,
   character_lights_local_to_view,
   character_lights_build_matrices,
   character_lights_add_local_as_direction,
   character_lights_select_for_character,
   character_lights_get_shadow_caster,
   character_lights_get_local. */

#endif
