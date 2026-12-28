#ifndef SH3_GAME_ANIMATION_SKELETON_ANIMATION_H
#define SH3_GAME_ANIMATION_SKELETON_ANIMATION_H

/* Functions of game/animation/skeleton_animation.c. */
int player_get_animation_blend_speed(int mode);
void skeleton_apply_joint_override(int s1, int s0, int a2);
void skeleton_set_joint_list(unsigned char *object0, int arg1);
void skeleton_select_lower_joints(int *state);
void skeleton_select_upper_joints(int *state);
void skeleton_select_rotated_joints(int *state);
void skeleton_select_all_joints(int *state);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   skeleton_advance_anim_time,
   skeleton_decode_old_key,
   skeleton_decode_new_key,
   skeleton_blend_pose,
   skeleton_blend_player_pose,
   skeleton_align_key_rotations,
   skeleton_set_joint_pose,
   skeleton_rotate_joint,
   skeleton_apply_cutscene_pose,
   skeleton_rotate_selected_joints. */

#endif
