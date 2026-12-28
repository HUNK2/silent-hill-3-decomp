#ifndef SH3_GAME_EFFECT_WATER_RIPPLE_H
#define SH3_GAME_EFFECT_WATER_RIPPLE_H

/* Functions of game/effect/water_ripple.c. */
void water_ripple_create(const float *origin, const float *direction, float a, float b, float c, float d, float e, float f);
int water_ripple_step(unsigned int object, char *a1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   water_ripple_init,
   water_ripple_move,
   water_ripple_draw,
   water_ripple_get_flashlight_gain. */

#endif
