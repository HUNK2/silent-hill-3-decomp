#ifndef SH3_GAME_LIGHTING_FLASHLIGHT_POSITION_H
#define SH3_GAME_LIGHTING_FLASHLIGHT_POSITION_H

#include "vector.h"

/* Functions of game/lighting/flashlight_position.c. */
void flashlight_update_lamp(void);
void flashlight_update_light(int keepDirection);
void flashlight_set_position(const Quad *first, const Quad *second);
void flashlight_get_light(Vector *first, Vector *second);
void flashlight_get_lamp(Vector *first, Vector *second);
void flashlight_update(void);
void flashlight_update_cutscene(void);

#endif
