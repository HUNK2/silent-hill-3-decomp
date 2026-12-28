#ifndef SH3_GAME_LIGHTING_LIGHT_EXPOSURE_H
#define SH3_GAME_LIGHTING_LIGHT_EXPOSURE_H

#include "vector.h"

/* Functions of game/lighting/light_exposure.c. */
int light_exposure_in_point_light(float *p, int extra);
int light_exposure_in_spot_light(const Vector *position, int include_extra);
int light_exposure_has_directional(void);
int light_exposure_is_lit(int a0, int a1);

#endif
