#ifndef SH3_GAME_TEXTURE_TEXTURE_PARTICLE_DRAW_H
#define SH3_GAME_TEXTURE_TEXTURE_PARTICLE_DRAW_H

/* Functions of game/texture/texture_particle_draw.c. */
void texture_image_draw_clipped_line(float *p, float *q, int color, int style, float w, float h);
void cutscene_draw_object_trails(void *packet);
char *texture_particle_get(int i);
void texture_particle_group_set_defaults(int arg0);
void texture_particle_init_all(void);
void texture_image_fill_triangle(float *a, float *b, float *c, int value, unsigned char *dst, int width, int height);
void texture_image_draw_wrapped_line(float *p, float *q, int a2, int a3, unsigned char flags, float dx, float dy);
void texture_particle_draw_group(void *a0, int a1);
void texture_particle_set_respawn_chance(float x);
void texture_particle_respawn_all(int mode);
void texture_particle_set_wind(float scale0, float scale1, float scale2);
void texture_particle_set_intensity(unsigned arg0);
void texture_particle_set_drag(float x);
void texture_particle_set_force(float x);
void texture_particle_set_spawn_point(int x, int y);
void texture_particle_set_count(int value);
void texture_particle_set_count_respawn(int value);
void texture_particle_update_all(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   texture_particle_init,
   texture_particle_place,
   texture_particle_move_random,
   texture_particle_move_wind,
   texture_particle_move_to_point,
   texture_image_blend_borders,
   texture_particle_respawn_crossed,
   texture_particle_draw_gradient_lines,
   texture_particle_draw_flat_lines,
   texture_particle_draw_trails,
   texture_particle_draw_dots,
   texture_particle_draw_scatter,
   texture_particle_draw_axis_scatter,
   texture_image_draw_ribbon,
   texture_particle_select,
   texture_particle_set_force_point,
   texture_particle_get_draw_kind,
   texture_particle_set_draw_kind,
   texture_particle_get_intensity,
   texture_particle_set_line_style,
   texture_particle_get_motion_kind,
   texture_particle_set_motion_kind,
   texture_particle_set_copy_count,
   texture_particle_get_count,
   texture_particle_set_scatter_count,
   texture_particle_set_scatter_dots,
   texture_particle_set_scatter_mode,
   texture_particle_add,
   texture_particle_remove. */

#endif
