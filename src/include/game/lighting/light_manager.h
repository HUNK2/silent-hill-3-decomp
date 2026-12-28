#ifndef SH3_GAME_LIGHTING_LIGHT_MANAGER_H
#define SH3_GAME_LIGHTING_LIGHT_MANAGER_H

#include "vector.h"

/* Functions of game/lighting/light_manager.c. */
void light_init(void);
void light_begin_frame(int unused1);
int light_alloc_directional(int arg0, const void *color, const void *direction, int index);
void light_add_directional_character(const void *color, const void *direction, int index);
void light_add_directional_world(const void *color, const void *direction, int index);
void light_scale_by_height(int address, int count, float first, float low, float last, float high, float middle, float value);
void light_scale_by_position(float start, float first_scale, float unused14, float unused15, const float *position, float second, float second_scale, float last, int input, float last_scale, int count);
void light_clear_directional_character(void);
void light_clear_directional_world(void);
int light_alloc_point(int arg0, int arg1, int arg2, int arg3, int arg4);
void light_add_point_simple(char *a, char *b, char *c, int d);
void light_add_point_shadow(char *a, char *b, char *c, int d);
int light_get_points_character(void *lights, int *ids);
int light_get_point_pointers_character(char *arg0);
int light_has_fog_point(void);
void light_clear_points_character(void);
void light_clear_points_world(void);
void light_clear_points_simple(void);
void light_clear_points_shadow(void);
int light_alloc_spot(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5);
void light_add_spot_character(char *a0, char *a1, char *a2, char *a3, int a4);
void light_add_spot_simple(char *arg0, char *arg1, char *arg2, char *arg3, int arg4);
void light_add_spot_shadow(char *arg0, char *arg1, char *arg2, char *arg3, int arg4);
void light_add_cutscene_spot(Vector *color, const Vector *shape, const Vector *position, const Vector *direction, int kind);
int light_get_spot_shadow_at(char *arg0, int arg1);
void light_clear_spots_character(void);
void light_clear_spots_world(void);
void light_clear_spots_simple(void);
void light_clear_spots_shadow(void);
void light_add_local_fog(char *a, char *b, char *c, int d);
void light_clear_local_fog(void);
int light_count_spots_world(void);
int light_count_points_world(void);
int light_count_shadow_sources(void);
int light_count_spots_character(void);
int light_count_points_character(void);
int light_count_directional_world(void);
int light_count_directional_character(void);
int light_count_spots_simple(void);
int light_count_points_simple(void);
int light_count_spots_shadow(void);
int light_count_points_shadow(void);
int light_count_local_fog(void);
int light_is_limited_fog_room(void);
int light_fog_affects_unlit_map(int x);
int light_fog_affects_lit_map(void);
int light_fog_affects_character(void);
void light_load_points_character(void);
void light_load_points_world(void);
void light_load_points_shadow(void);
void light_load_points_simple(void);
void light_load_point_as_simple(int target, float scale);
void light_load_flickering_point(int flags, float unused, float time);
void light_load_point_as_shadow(int arg0);
void light_load_directional_character(void);
void light_load_spots_character(void);
void light_load_spots_world(void);
void light_load_spots_simple(void);
void light_load_spots_shadow(void);
int light_is_player_above(float arg0);
void light_load_scene(void);
void light_load_directional_world(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   light_add_cutscene_directional,
   light_copy_directional,
   light_get_directional_character,
   light_get_directional_world,
   light_add_point_character,
   light_add_point_world,
   light_add_cutscene_point,
   light_copy_points,
   light_get_points_world,
   light_get_points_simple,
   light_get_points_shadow,
   light_list_point_pointers,
   light_get_points_room_57,
   light_get_points_room_59,
   light_get_points_char_by_room,
   light_list_has_flag,
   light_find_point_by_id,
   light_get_fog_point,
   light_add_spot_world,
   light_copy_spots,
   light_get_spots_character,
   light_get_spots_world,
   light_get_spots_simple,
   light_get_spots_shadow,
   light_copy_spot_at,
   light_get_spot_world_at,
   light_alloc_local_fog,
   light_copy_local_fog,
   light_get_local_fog. */

#endif
