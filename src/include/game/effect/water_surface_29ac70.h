#ifndef SH3_GAME_EFFECT_WATER_SURFACE_29AC70_H
#define SH3_GAME_EFFECT_WATER_SURFACE_29AC70_H

/* Functions of game/effect/water_surface_29ac70.c. */
void player_action_effects_hook_empty(int unused1, int unused2, int unused3);
void water_set_flow_scale(float x);
int water_get_current_ambient(void);
int water_get_flow_at(float *outX, float *outY, float x, float y);
void water_surface_clear_area(int *p);
void water_surface_fade_characters(float start, float length);
void water_surface_add_frame_packet(void);
void water_surface_draw_reflection(int arg0);
void water_surface_disable_depth_write(void);
void water_surface_draw_mask(int a, int b, float amount);
int water_surface_clip_wall(float *out, float *line, float *view);
float water_get_wave_phase(float x, float y);
float water_get_wave_sine(float a0);
float water_get_wave_cosine(float scale0);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   water_surface_step,
   water_find_flow_cell,
   water_interpolate_flow,
   water_get_surface_height,
   water_find_area,
   water_surface_clear_mask,
   water_surface_draw_mask_plane,
   water_surface_get_mask_vertices,
   water_surface_reset_mask_depth,
   water_surface_draw_light_spot,
   water_surface_draw_walls,
   water_surface_draw_wall_reflection,
   water_surface_draw_wall_ripple,
   water_surface_draw_features,
   water_surface_is_in_view_range,
   water_surface_draw_edge_shade,
   water_surface_draw_edge_reflection,
   water_surface_draw_reflection_row,
   water_debris_init,
   water_debris_is_on_water,
   water_debris_update,
   water_debris_is_in_sink,
   water_debris_respawn,
   water_debris_draw,
   water_debris_draw_piece. */

#endif
