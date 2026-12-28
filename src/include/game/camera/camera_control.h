#ifndef SH3_GAME_CAMERA_CAMERA_CONTROL_H
#define SH3_GAME_CAMERA_CAMERA_CONTROL_H

#include "vector.h"

/* Functions of game/camera/camera_control.c. */
float camera_get_wall_margin(void);
void camera_reset_with_data(void *source);
void camera_activate(void);
void camera_get_aim_point(Vec3 *arg0);
void camera_get_eye_position(Vector *output);
int camera_update_follow(void);
int camera_is_motion_continuous(const float *oldPosition, const float *newPosition, const float *oldAngles, const float *newAngles);
void camera_update_framing_flags(int kind, int flag, float value);
void camera_request_entry_view(void *arg0);
void camera_offset_look_at(Vec3 *arg0, Vec3 *arg1, Vec3 *arg2, float f12, float f13, float f14);
void camera_set_look_at_height(float *p, float *q, int n, float x);
void camera_limit_look_up(Vec4 *point, const Vec4 *center);
float camera_get_distance_shortfall(float *heading, float *range, const Vec4 *subject, const Vec4 *observer, int kind, float previousAngle);
void camera_set_shake_level(int x);
float camera_shake_wave(float scale, float first, float second);
float camera_get_distance_to_rect(float *offsetX, float *offsetZ, int signedDistance, float x, float z, float minX, float maxX, float minZ, float maxZ);
void camera_start_zoom(int frames, float target);
void camera_hold_on_player(void);
void camera_get_held_view(Quad *first, int *first_present, Quad *second, int *second_present, int *status);
void camera_clear_frame_requests(void);
void camera_reset_view_flip(int unused, volatile int *p);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   camera_get_region_progress,
   camera_get_region_center_ratio,
   camera_transform_to_region,
   camera_transform_from_region,
   camera_fill_data_defaults,
   camera_force_look_at,
   camera_force_goal_position,
   camera_set_pose_from_angles,
   camera_select_action,
   camera_is_entry_view_over,
   camera_get_look_blend,
   camera_get_close_speed_blend,
   camera_prepare_frame,
   camera_control_entry_view,
   camera_find_focus_enemy,
   camera_scan_nearby_enemies,
   camera_find_focus_object,
   camera_collect_regions,
   camera_select_region,
   camera_switch_region,
   camera_cut_on_opposite_side,
   camera_find_best_region,
   camera_find_nearest_region,
   camera_get_region_hysteresis,
   camera_update_look_at,
   camera_get_player_look_at,
   camera_get_turned_look_at,
   camera_get_angled_look_at,
   camera_get_rolled_look_at,
   camera_get_entry_view_look_at,
   camera_get_view_button_look_at,
   camera_update_goal_position,
   camera_get_max_step,
   camera_get_close_position,
   camera_get_fixed_yaw_position,
   camera_get_entry_view_position,
   camera_get_corner_position,
   camera_get_chase_position,
   camera_get_pivot_position,
   camera_get_angled_position,
   camera_get_rail_position,
   camera_adjust_region_height,
   camera_clamp_to_region_rect,
   camera_get_step_to_goal,
   camera_limit_height_step,
   camera_keep_min_distance,
   camera_select_speeds,
   camera_follow_goal_position,
   camera_update_rotation,
   camera_rebase_angle_offset,
   camera_get_look_at_angles,
   camera_get_framing_angles,
   camera_clamp_to_framing_angles,
   camera_compose_pose,
   camera_apply_pose_with_sway,
   camera_update_zoom,
   camera_set_look_at,
   camera_is_shot_continuous,
   camera_clamp_yaw_to_region,
   camera_flip_view_side,
   camera_update_height_zoom. */

#endif
