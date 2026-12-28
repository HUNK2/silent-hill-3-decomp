#ifndef SH3_GAME_CHARACTER_CHARACTER_CORE_H
#define SH3_GAME_CHARACTER_CHARACTER_CORE_H

#include "basic.h"
#include "vector.h"

/* Functions of game/character/character_core.c. */
void character_build_all_transforms(void);
void character_get_rotation(Quad *destination, int index, int kind);
void character_set_heading(float *p, float x);
void character_clear_cutscene_track(short a0, short a1);
void character_set_scale_by_id(int arg0, int arg1, float arg2, float arg3, float arg4);
void character_set_animation_disabled(u32 *a0, s32 a1);
void character_set_object_flag_2(u32 *a0, int a1);
void character_set_visible(u32 *a0, s32 a1);
void character_set_lit(unsigned *p, int b);
unsigned short character_get_kind(unsigned short *p);
int character_get_bone_count(short id);
int character_get_animation_frame_size(unsigned short code);
void character_update_all_animations(void);
void character_update_all_cutscene_poses(void);
void character_run_update_callbacks(void);
void character_run_cutscene_callbacks(void);
void character_run_late_callbacks(void);
void character_run_cutscene_late_callbacks(void);
void character_set_slot_animation_speed(char *p, int i, int x);
void character_set_slot_blend_speed(char *object, int selection, short value);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   character_build_transform,
   character_get_position,
   character_set_position,
   character_move_by,
   character_set_cutscene_track,
   character_set_flashlight_override,
   character_set_airborne,
   character_set_mirrored,
   character_get_animation_data,
   character_update_animation,
   character_update_mirror_pose,
   character_set_update_callback,
   character_set_cutscene_callback,
   character_set_late_callback_1,
   character_set_late_callback_2,
   character_set_late_callback_3,
   character_set_cutscene_late_callback,
   character_start_animation,
   character_get_joint_position,
   character_set_joint_pose,
   character_get_animation_mode,
   character_get_slot_animation_mode,
   character_get_slot_animation_speed,
   character_set_animation_speed,
   FUN_001dd900,
   character_pause_animation,
   FUN_001dd960,
   character_resume_animation,
   character_is_animation_finished,
   character_is_slot_animation_finished,
   FUN_001ddaa0,
   character_get_animation_length,
   character_get_animation_frame,
   character_get_slot_animation_frame,
   FUN_001ddc30,
   character_set_animation_frame,
   FUN_001ddcb0,
   character_set_animation_position,
   character_get_animation_entry,
   character_get_slot_animation_entry,
   character_get_slot_previous_animation. */

#endif
