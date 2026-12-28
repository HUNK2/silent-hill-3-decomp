#ifndef SH3_GAME_EFFECT_FOG_PARTICLES_H
#define SH3_GAME_EFFECT_FOG_PARTICLES_H

#include "vector.h"

/* Functions of game/effect/fog_particles.c. */
void fog_particles_init(void);
void fog_particles_build_packets(void);
void fog_particles_reset(void);
void fog_particles_reset_motion(void);
void fog_particles_respawn_all(void);
void fog_particles_clear_walls(void);
void fog_particles_add_wall(const Vector *points);
void fog_particles_clear_bodies(void);
void fog_particles_set_sphere(unsigned long long key, const Vector *position, float scale);
void fog_particles_set_cylinder(unsigned long long key, const Vector *position, float scale);
void fog_particles_apply_draft(void);
void fog_particles_set_color(int arg0, int arg1, int arg2, int arg3);
void fog_particles_set_count(int count);
void fog_particles_set_zoom(float scale0);
void fog_particles_set_screen_scale(float a, float b);
void fog_particles_set_height_limit(float x);
void fog_particles_follow_position(const Vector *value);
void fog_particles_fix_position(const void *position);
void fog_particles_set_draft_target(const Quad *source);
void fog_particles_clear_draft_target(void);
void fog_particles_update_center(void);
void fog_particles_set_light_position(const Vector *source);
void fog_particles_enable_light(void);
void fog_particles_disable_light(void);
void fog_particles_set_wind_mode(int x);
void fog_particles_set_time_step(float x);
void fog_particles_set_texture_window(void);
void fog_particles_set_brightness(int x, int y, float f);
void fog_particles_set_screen_center(int arg0, int arg1);
long long *fog_particles_get_texture_slot(void);
void fog_particles_set_point_light(Vec4 *arg0, float arg1);
void fog_particles_add_wall_from_bounds(const short *source);
void fog_particles_setup_stages_d2_ee(int id);
void fog_particles_setup_stages_b4_b7(int a0);
void fog_particles_update_stage(void);
void fog_particles_update_setting(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   fog_particles_change_wind,
   fog_particles_apply_setting,
   fog_particles_find_body,
   fog_particles_set_screen_matrix,
   fog_particles_set_camera_position,
   fog_particles_set_spot_light. */

#endif
