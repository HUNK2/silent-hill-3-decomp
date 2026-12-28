#ifndef SH3_GAME_PLAYER_PLAYER_ACTION_REQUESTS_H
#define SH3_GAME_PLAYER_PLAYER_ACTION_REQUESTS_H

#include "basic.h"

/* Functions of game/player/player_action_requests.c. */
int player_try_event_action(void);
int player_try_ledge_fall(void);
int player_try_death(void);
int player_try_ledge_recover(void);
int player_try_ledge_balance(void);
int player_try_guard_hit(void);
int player_try_place_bait(void);
int player_try_damage(void);
int player_try_wall_hit(void);
int player_try_move_forward(void);
int player_try_armed_forward(void);
int player_try_move_backward(void);
int player_try_armed_backward(void);
int player_try_move_left(void);
int player_try_armed_left(void);
int player_try_move_right(void);
int player_try_armed_right(void);
int player_try_look_at_focus(void);
int player_try_look_end(void);
int player_try_tired_idle(void);
int player_try_long_idle(void);
int player_try_idle(void);
int player_try_ready_weapon(void);
int player_try_put_down_weapon(void);
int player_try_guard(void);
int player_try_guard_end(int unused1);
int player_try_attack(int unused1);
int player_try_downed_attack(void);
long long player_get_upper_late_actions(int unused1);
long long player_get_lower_late_actions(int unused1);
void flags_set_bits_64(u64 *dst, const u64 bitm);
void flags_set_bits(volatile void *ioaddr, int mask);
int player_upper_can_start_action(unsigned long long x);
int player_lower_can_start_action(unsigned long long x);
int player_upper_can_start_late_action(unsigned long long mask);
int player_upper_has_action_flags(unsigned x);
int player_lower_has_action_flags(unsigned x);
void player_lower_set_action(int arg0);
void player_upper_set_action(int arg0);
void player_lower_load_action_masks(int arg0);
void player_upper_load_action_masks(int arg0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   flags_clear_bits,
   player_lower_can_start_late_action. */

#endif
