#ifndef SH3_GAME_PLAYER_PLAYER_ANIMATION_H
#define SH3_GAME_PLAYER_PLAYER_ANIMATION_H

#include "vector.h"

/* Functions of game/player/player_animation.c. */
int player_get_upper_change_type(void);
int player_get_lower_change_type(void);
int player_get_reload_animation(void);
int player_get_ladder_bottom_animation(void);
int player_get_ladder_top_animation(void);
int player_get_ledge_balance_animation(void);
int player_get_aim_animation(void);
int player_get_ready_weapon_animation(int mode);
int player_get_put_down_animation(void);
unsigned short player_get_damage_animation(void);
int player_get_attack_animation(int mode);
int player_get_downed_attack_animation(void);
void player_store_eye_positions(void);
void player_get_eye_matrices(Matrix *out, Matrix *other, Vector *direction, Vector *angles);
void player_get_upper_body_angles(Vector *out);
void player_get_drip_point(Vector *dst);
void player_attach_extra_joints(void);
void player_detach_extra_joints(void);
void player_start_whole_animation(char *arg0, int arg1);
void player_start_part_animation(int arg0, int arg1, int arg2);
void player_update_upper_animation(void);
void player_update_lower_animation(void);
void player_update_animation(void);
void player_update_visible_parts(void);
void player_flag_upper_blend(void);
void player_flag_lower_blend(void);
void player_flag_animation_end(void);
void player_flag_animation_loop(void);
void player_set_animation_table(int unused1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   player_get_joint_matrix,
   player_get_joint_local_matrix,
   player_find_animation_entry,
   player_update_head_turn,
   player_update_aim_pitch,
   player_update_upper_body_turn. */

#endif
