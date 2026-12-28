#ifndef SH3_GAME_CHARACTER_ACTOR_JOINT_POINTS_H
#define SH3_GAME_CHARACTER_ACTOR_JOINT_POINTS_H

#include "vector.h"

/* Functions of game/character/actor_joint_points.c. */
void character_get_joint_ray(int id, Vector *point, Vector *direction, const Vector *offset, const Vector *step);
void event_handgun_get_muzzle_ray(void *actor, Vector *out);
void event_match_get_tip_position(void *actor);

#endif
