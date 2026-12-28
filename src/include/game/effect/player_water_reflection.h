#ifndef SH3_GAME_EFFECT_PLAYER_WATER_REFLECTION_H
#define SH3_GAME_EFFECT_PLAYER_WATER_REFLECTION_H

/* Functions of game/effect/player_water_reflection.c. */
void player_water_reflection_draw(const float *point, float radius, float amount);
int player_water_reflection_is_near(const float *a, const float *b, float limit);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   player_water_reflection_add_body,
   player_water_reflection_add_sprite. */

#endif
