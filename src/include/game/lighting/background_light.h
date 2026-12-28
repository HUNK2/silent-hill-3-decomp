#ifndef SH3_GAME_LIGHTING_BACKGROUND_LIGHT_H
#define SH3_GAME_LIGHTING_BACKGROUND_LIGHT_H

/* Functions of game/lighting/background_light.c. */
void environment_set_default(void);
void environment_set_town(void);
void background_light_build_directions(int arg0, int arg1, int arg2, int arg3, int arg4);
void environment_set_town_alternate(void);
void background_light_set_ambient(int arg0);
void background_light_set_color_limit(int unused1);
void background_light_set_base(void *arg0, void *arg1, void *output);
void background_light_set_all(void *a0, void *a1, void *input);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   background_light_set_directional,
   background_light_set_spot,
   background_light_set_points,
   background_light_set_local_fog. */

#endif
