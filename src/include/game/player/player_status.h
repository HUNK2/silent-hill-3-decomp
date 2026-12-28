#ifndef SH3_GAME_PLAYER_PLAYER_STATUS_H
#define SH3_GAME_PLAYER_PLAYER_STATUS_H

/* Functions of game/player/player_status.c. */
void player_update_kill_streak(void);
void player_update_combat_action(void);
void player_update_invulnerability(void);
void player_update_auto_ready_delay(void);
void player_end_invulnerability(void);
void player_add_movement_tiredness(void);
void player_update_time_since_load(void);
void player_recover_tiredness(void);
void player_update_no_tiredness_timer(void);
void player_update_running_time(void);
void player_set_invulnerable(void);
void player_update_weapon_charge(void);
int player_is_damage_pending(void);
int player_is_death_pending(void);
int player_is_ledge_dropping(void);
int player_is_ledge_fall_fatal(void);
int player_is_attack_requested(void);
int player_can_attack_downed_enemy(void);
int player_is_guard_hit(void);
int player_can_hit_wall_running(void);
int player_is_ledge_recovering(void);
int player_is_ledge_balancing(void);
int player_should_run_slowly(void);
int player_is_at_fast_run_speed(void);
int player_is_idle_long(void);
void player_reset_idle_time(void);
int player_is_below_half_tiredness(void);
int player_is_tired(void);
int player_can_place_bait(void);
int player_can_sweep_attack(void);
int player_is_holding_fire(void);
void player_set_held(int x);
int player_is_attack_stopped_by_hit(void);
int player_pick_damage_reaction(void);
float player_get_kill_streak_bonus(void);
void player_add_kill_streak(unsigned short kind, int sound);
void player_init_rank_bonus(void);
void player_add_attack_tiredness(void);
float player_add_special_weapon_tiredness(unsigned char type);
int player_is_not_exhausted(void);
void player_update_status(void);

#endif
