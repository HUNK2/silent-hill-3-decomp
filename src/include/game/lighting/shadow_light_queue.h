#ifndef SH3_GAME_LIGHTING_SHADOW_LIGHT_QUEUE_H
#define SH3_GAME_LIGHTING_SHADOW_LIGHT_QUEUE_H

#include "vector.h"

/* Functions of game/lighting/shadow_light_queue.c. */
void shadow_light_queue_clear_override(void);
void shadow_light_queue_set_override(void *light);
void shadow_light_queue_reset(void);
void shadow_light_queue_push(char *sourceAddress, int param, int unused3);
int shadow_light_queue_take(Vec4 *v0, Vec4 *v1, Vec4 *v2, int id);
int shadow_light_queue_add_current_character(void);
void shadow_light_queue_add_caster(void *a0, void *a1);

#endif
