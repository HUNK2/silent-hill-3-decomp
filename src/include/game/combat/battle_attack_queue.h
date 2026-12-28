#ifndef SH3_GAME_COMBAT_BATTLE_ATTACK_QUEUE_H
#define SH3_GAME_COMBAT_BATTLE_ATTACK_QUEUE_H

#include "character.h"

/* Functions of game/combat/battle_attack_queue.c. */
void battle_play_attack_effects(int unused, void *a, void *b, unsigned short type);
void battle_attack_step_none(void);
int battle_attack_step_directed_alt(int x);
int battle_attack_queue_push(const void *object, unsigned char kind, unsigned short flags, int data);
int battle_queue_attack(void *object, unsigned char kind, unsigned short flags, int data);
void battle_collect_player_hits(Character *result);
int battle_init_attack_queue(void);
void battle_swap_attack_queue(void);
void battle_run_attack_queue(void);
float battle_take_dealt_damage(void);
void battle_reset_shot_count(void);
int battle_attack_allows_movement(unsigned short i);
void battle_get_attack_ray(Character *obj, unsigned short id, void *a, void *b);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   battle_get_last_attack_segment,
   battle_attack_step_reload,
   battle_attack_step_segment,
   battle_attack_step_sweep,
   battle_attack_step_single_hit,
   battle_attack_step_shot,
   battle_attack_step_single_hit_alt,
   battle_attack_step_sweep_alt,
   battle_attack_step_shot_alt,
   battle_attack_step_directed,
   battle_attack_step_hazard,
   battle_attack_queue_push_directed,
   battle_clear_hit,
   battle_attack_clear,
   battle_queue_attack_directed,
   battle_request_stage_attack,
   battle_collect_hits,
   battle_collect_effect_hits,
   battle_get_muzzle_ray. */

#endif
