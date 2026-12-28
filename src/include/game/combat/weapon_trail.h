#ifndef SH3_GAME_COMBAT_WEAPON_TRAIL_H
#define SH3_GAME_COMBAT_WEAPON_TRAIL_H

#include "character.h"
#include "vector.h"

/* Functions of game/combat/weapon_trail.c. */
void player_get_extra_contact_point(Vector *out, int jointIndex);
void player_record_contact_points(void);
void player_update_water_contact(void);
void player_update_action_effects(Character *actor);

#endif
