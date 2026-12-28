#ifndef SH3_GAME_EFFECT_EFFECT_REQUESTS_H
#define SH3_GAME_EFFECT_EFFECT_REQUESTS_H

#include "vector.h"

/* Functions of game/effect/effect_requests.c. */
void effect_request_blood_hit(void *first, void *second, void *third, int unused4);
void effect_request_footprint_check(const Vector *from, const Vector *to, int group, int index);
void effect_request_enemy_214_spray(int flag, float x, float y, float z);
void effect_stop_enemy_214_spray_sounds(void);
void effect_request_player_weapon_spray(void);
void effect_stop_mirrored_weapon_spray(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   effect_request_blood_pool_group,
   effect_request_blood_emitter,
   effect_request_footprint. */

#endif
