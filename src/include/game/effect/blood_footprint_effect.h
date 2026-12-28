#ifndef SH3_GAME_EFFECT_BLOOD_FOOTPRINT_EFFECT_H
#define SH3_GAME_EFFECT_BLOOD_FOOTPRINT_EFFECT_H

#include "basic.h"
#include "effect_request.h"

/* Functions of game/effect/blood_footprint_effect.c. */
int blood_footprint_mark_begin(void);
int blood_footprint_mark_end(void);
s32 blood_footprint_trail_init(u8 *a0, s8 *a1);
int blood_footprint_check_init(unsigned char *object0);
int blood_footprint_trail_send_change(const EffectRequest *entry, unsigned int count, float intensity);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   blood_footprint_mark_init,
   blood_footprint_draw,
   blood_footprint_mark_step,
   blood_footprint_trail_add_mark,
   blood_footprint_trail_step,
   blood_footprint_check_step. */

#endif
