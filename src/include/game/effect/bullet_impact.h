#ifndef SH3_GAME_EFFECT_BULLET_IMPACT_H
#define SH3_GAME_EFFECT_BULLET_IMPACT_H

#include "vector.h"

/* Functions of game/effect/bullet_impact.c. */
void effect_request_bullet_impact(const Vector *origin, const Vector *direction, int index);
int effect_bullet_impact_begin(void);
int effect_bullet_impact_step(void *object, void *update);
void effect_bullet_impact_update(void *self, void *context);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   effect_bullet_impact_init_gray,
   effect_bullet_impact_init_blue,
   effect_bullet_impact_draw_fragment,
   effect_bullet_impact_draw_puff. */

#endif
