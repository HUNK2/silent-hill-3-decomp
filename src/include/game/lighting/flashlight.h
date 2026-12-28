#ifndef SH3_GAME_LIGHTING_FLASHLIGHT_H
#define SH3_GAME_LIGHTING_FLASHLIGHT_H

/* Functions of game/lighting/flashlight.c. */
void flashlight_init(void);
int flashlight_is_on(void);
float flashlight_get_color_luminance(void);
float flashlight_get_brightness(void);
void flashlight_set_level(float level);
void flashlight_set_wide_cone(void);
void flashlight_set_cone(float scale0, float scale1);
void flashlight_refresh(void);
void flashlight_swap_buffers(void);
void flashlight_get_shown_lamp(char *arg0, char *arg1);
void flashlight_set_by_room(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   flashlight_get_scaled_light. */

#endif
