#ifndef SH3_GAME_EFFECT_WATER_CONTACT_H
#define SH3_GAME_EFFECT_WATER_CONTACT_H

#include "vector.h"

/* Functions of game/effect/water_contact.c. */
void water_contact_test_point(unsigned char *p, int flag);
void water_contact_splash_crossing(int kind, int source, int entry, const Vector *position, const Vector *previous, int options);
void water_contact_get_player_splash(unsigned *mask, float *value, int id, int mode);
int water_contact_get_crossing(float *out, const float *a, float height, const float *b);
void water_contact_project_point(int arg0, signed char arg1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   water_contact_spawn_ripple,
   water_contact_get_boss_splash,
   water_contact_test_segment. */

#endif
