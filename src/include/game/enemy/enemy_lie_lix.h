#ifndef SH3_GAME_ENEMY_ENEMY_LIE_LIX_H
#define SH3_GAME_ENEMY_ENEMY_LIE_LIX_H

#include "character.h"

/* Functions of game/enemy/enemy_lie_lix.c. */
void lie_init(void *object);
int lie_is_face_down_animation(int arg0);
void lie_resume_loop_sound(unsigned char *object0);
void lie_update_sense_scale(char *p);
int lie_is_holding_player(int arg0);
void lie_pursue_after_hit(unsigned char *object0);
void lie_release_shared_flags(int arg0);
void lie_update_center_point(Character *state, float offset);
void lie_run_action_easy(void *object);
void lie_run_action_normal(void *object);
void lie_run_action_hard(void *object);
void lie_choose_attack(int arg0);
int lie_can_attack_downed_player(Character *object);
void lie_submit_downed_attack(int arg0);
void lie_action_charge_easy(unsigned char *p);
int lie_can_grab(Character *object);
int lie_can_strike(Character *object);
int lie_can_grab_from_floor(Character *object);
void lie_play_animation(char *p, int id, int loop);
int lie_start_turn(int arg0, float arg1);
int lie_play_sound(int id, float scale, const void *position);
void lie_start_loop_sound_normal(unsigned short *p);
void lie_start_loop_sound_down(unsigned short *p);
void lie_start_loop_sound_quiet(unsigned short *p);
void lie_start_loop_sound_loud(unsigned short *p);
void lix_init(void *object);
void lix_resume_loop_sound(unsigned char *object0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   lie_update_damage,
   lie_update_walk_to_target,
   lix_update_damage,
   lie_restore_state,
   lie_suspend_loop_sound,
   lie_get_attack_origin,
   lie_start_animation_callback,
   lie_start_corpse_animation_callback,
   lie_update_easy,
   lie_update_normal,
   lie_update_hard,
   lie_update_corpse,
   lie_tick_timers,
   lie_apply_damage,
   lie_check_death,
   lie_apply_knockback,
   lie_update_collision,
   lie_snap_to_floor,
   lie_can_hear_sound,
   lie_action_start,
   lie_can_see_player_near,
   lie_action_dormant,
   lie_update_wander,
   lie_action_wander_easy,
   lie_action_wander_normal,
   lie_action_wander_hard,
   lie_action_pursue_easy,
   lie_action_pursue_normal,
   lie_action_pursue_hard,
   lie_find_bait,
   lie_find_bait_dormant,
   lie_action_go_to_bait,
   lie_try_attack,
   lie_action_attack_downed,
   lie_can_charge,
   lie_submit_charge_attack,
   lie_run_charge,
   lie_action_charge_normal,
   lie_action_charge_hard,
   lie_submit_grab_attack,
   lie_submit_hold_attack,
   lie_action_grab,
   lie_submit_strike_attack,
   lie_action_strike,
   lie_submit_floor_attack,
   lie_action_attack_from_floor,
   lie_submit_floor_grab_attack,
   lie_action_grab_from_floor,
   lie_action_rise_and_charge,
   lie_action_flinch_front,
   lie_action_flinch_back,
   lie_action_flinch_front_again,
   lie_action_flinch_back_again,
   lie_action_stagger_shotgun,
   lie_action_stagger_right,
   lie_action_stagger_left,
   lie_action_stagger_heavy,
   lie_action_fall_forward,
   lie_action_fall_forward_fast,
   lie_action_fall_forward_shotgun,
   lie_action_fall_backward,
   lie_action_fall_from_grab,
   lie_action_fall_forward_heavy,
   lie_action_down_face_up,
   lie_action_down_face_down,
   lie_action_lurk_face_up,
   lie_action_lurk_face_down,
   lie_action_get_up_face_up,
   lie_action_get_up_face_down,
   lie_action_down_hit_face_up,
   lie_action_down_hit_face_up_again,
   lie_action_down_hit_face_down,
   lie_action_down_hit_face_down_again,
   lie_action_die,
   lie_action_dying_hit_face_up,
   lie_action_dying_hit_face_up_again,
   lie_action_dying_hit_face_down,
   lie_action_dying_hit_face_down_again,
   lie_action_dead,
   lie_apply_velocity,
   lie_update_turn,
   lie_update_loop_sound,
   lie_stop_loop_sound,
   lix_restore_state,
   lix_suspend_loop_sound,
   lix_get_attack_origin,
   lix_update_easy,
   lix_update_normal,
   lix_update_hard,
   lix_check_death. */

#endif
