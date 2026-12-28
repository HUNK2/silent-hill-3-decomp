#ifndef SH3_GAME_LIGHTING_SHADOW_VOLUME_H
#define SH3_GAME_LIGHTING_SHADOW_VOLUME_H

#include "basic.h"
#include "vector.h"

/* Functions of game/lighting/shadow_volume.c. */
void shadow_set_weapon_spray_flag(void);
void shadow_init(void);
void shadow_begin_frame(void);
int shadow_build_background_packets(void);
int shadow_build_character_packets(void);
int shadow_get_written_packets(void);
void shadow_update_draw_values(const void *draw, int actorMode, int lightMode);
void shadow_drop_over_budget_casters(void);
void shadow_build_one_character_caster(int a0);
void shadow_build_mode_0_characters(void);
void shadow_build_mode_0_backgrounds(float arg0);
void shadow_build_mode_4_characters(void);
void shadow_build_mode_1_2_characters(void);
void shadow_build_mode_3_characters(void);
void shadow_build_mode_3_backgrounds(void);
void shadow_add_background_near_cap(float unused1);
void shadow_add_character_near_cap(void);
float shadow_get_level_angle_cosine(const Vector *first, const Vector *origin, const Vector *second);
void shadow_update_special_area_casters(const void *context, int mode, int unused3);
void shadow_clear_part_lists(void);
int shadow_background_hide_begin(short id);
int shadow_background_hide_part(short id, short value);
int shadow_hide_parts_begin(unsigned short id, short key);
int shadow_background_move_begin(short id);
int shadow_background_move_part(short id, short key, short value);
void shadow_clear_background_moves(void);
int shadow_offset_joint(unsigned short id, short key, short value);
void shadow_hide_player_parts_mode_2(void);
int shadow_find_player_caster(int a0);
void shadow_stats_reset_setup(s32 *a0);
void shadow_stats_add_setup(unsigned int x);
int shadow_find_earlier_caster(short id, int count);
int shadow_find_built_caster(short id);
int shadow_has_earlier_built_caster(short id, int count);
int shadow_data_get_size(char *a0);
void shadow_data_get_direct_sizes(char *a0, int *a1, int *a2);
void shadow_data_get_first_copy_sizes(char *a0, int *a1, int *a2);
void shadow_stats_reset_tag_bytes(void *channel);
void shadow_stats_add_character_packet_tags(unsigned int x);
void shadow_stats_add_character_chain_tags(unsigned int x);
void shadow_stats_add_background_packet_tags(unsigned int x, void *unused2);
void shadow_stats_add_background_chain_tags(unsigned int x, void *unused2);
void shadow_stats_reset_total_bytes(s32 *fb);
void shadow_stats_add_character_packets(unsigned int x);
void shadow_stats_add_character_chain(unsigned int x);
void shadow_stats_add_background_packets(unsigned int x);
void shadow_stats_add_background_chain(unsigned int x);
int shadow_character_model_check_true(const void *unused1);
int shadow_is_mode_0(int x);
int shadow_is_mode_4(int x);
void shadow_get_stage_and_room(int *arg0, int *arg1);
void shadow_rules_get_stage_and_room(int *arg0, int *arg1);
int shadow_prepare_draw_packets(int arg0, int arg1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   shadow_add_caster,
   shadow_add_background_caster,
   shadow_get_level_facing,
   shadow_is_caster_between_light_camera,
   shadow_build_special_area_frame,
   shadow_make_draw_plane,
   shadow_make_caster_plane,
   shadow_hide_part,
   shadow_offset_joints_begin,
   shadow_buffer_init,
   shadow_buffer_rewind,
   shadow_share_part_packets,
   shadow_data_store_packet_sizes,
   shadow_data_get_reuse_sizes,
   shadow_data_store_background_sizes,
   shadow_get_spot_light,
   shadow_build_if_special_area. */

#endif
