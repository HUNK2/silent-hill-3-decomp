#ifndef SH3_GAME_LIGHTING_SHADOW_STAGE_RULES_H
#define SH3_GAME_LIGHTING_SHADOW_STAGE_RULES_H

#include "basic.h"

/* Functions of game/lighting/shadow_stage_rules.c. */
int shadow_rules_uses_costume_data(int arg0);
int shadow_rules_has_fixed_light(void);
void shadow_character_add_flags(s16 *a0, s16 a1);
void shadow_background_add_flags(short *p, int x);
int shadow_character_uses_direct_build(unsigned short code);
void shadow_character_disable_near_cap(short *p);
void shadow_background_disable_near_cap(short *p);
int shadow_rules_value_in_range(float scale0, float scale1, float scale2);
int shadow_rules_frame_in_range(unsigned start, unsigned end);
void shadow_hide_player_parts_a(void);
void shadow_hide_player_parts_b(void);
void shadow_hide_player_parts_c(void);
int shadow_is_costume_1_or_2(int x);
int shadow_rules_is_special_area(int type, int id);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   shadow_rules_set_cutscene_light,
   shadow_rules_apply_character,
   shadow_rules_apply_background,
   shadow_rules_apply_room_character,
   shadow_rules_apply_room_background,
   shadow_rules_set_room_light,
   shadow_rules_death_scene_stub,
   shadow_rules_apply_cutscene_character,
   shadow_rules_apply_cutscene_background,
   shadow_rules_offset_cutscene_joints,
   shadow_rules_get_area_params,
   shadow_offset_from_camera_by_mode,
   shadow_offset_from_camera,
   shadow_offset_from_camera_3d,
   shadow_rules_set_overhead_light,
   shadow_point_ahead_of_player,
   shadow_rules_fade_by_distance,
   shadow_rules_move_point_toward. */

#endif
