#ifndef SH3_GAME_COMBAT_DIFFICULTY_SCALE_H
#define SH3_GAME_COMBAT_DIFFICULTY_SCALE_H

/* Functions of game/combat/difficulty_scale.c. */
int difficulty_is_easy(void);
int difficulty_is_above_easy(void);
int difficulty_is_hard_or_above(void);
void difficulty_init_player_health(void);
void difficulty_set_damage_rates(void);
float difficulty_get_struggle_gauge(unsigned short id);
int difficulty_can_reload_on_ready(void);
int difficulty_can_attack_without_ready(void);
int difficulty_has_wall_crash(void);
float difficulty_get_front_target_range(int flags);
float difficulty_get_around_target_offset(int unused1);
float difficulty_get_around_target_range(int unused1);
int difficulty_has_wall_recoil(void);
int difficulty_has_hit_recoil(void);
int difficulty_can_die_to_hazard(void);
int difficulty_has_instant_death(void);
int difficulty_can_fall(void);
int difficulty_can_be_hit_on_ledge(void);
void difficulty_set_beginner_damage_rates(void);
void difficulty_set_standard_damage_rates(void);

#endif
