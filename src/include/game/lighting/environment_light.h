#ifndef SH3_GAME_LIGHTING_ENVIRONMENT_LIGHT_H
#define SH3_GAME_LIGHTING_ENVIRONMENT_LIGHT_H

/* Functions of game/lighting/environment_light.c. */
float environment_get_fog_offset(void);
float environment_get_fog_scale(void);
int environment_get_spot_matrix(void *p);
void environment_clear_colors(void);
int environment_get_map_ambient(void *p);
int environment_get_character_ambient(void *p);
int environment_get_colored_map_ambient(void *p);
int environment_get_colored_map_light_scale(void *p);
int environment_get_map_vertex_color_scale(void *p);
int environment_get_map_color_limit(void *p);
void environment_apply_colors(void);
void environment_update_lights(int a0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   environment_build_spot_matrix. */

#endif
