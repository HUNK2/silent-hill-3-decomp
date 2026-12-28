#ifndef SH3_GAME_EFFECT_LIGHT_SPRITE_TRAILS_H
#define SH3_GAME_EFFECT_LIGHT_SPRITE_TRAILS_H

/* Functions of game/effect/light_sprite_trails.c. */
void light_sprite_trails_skip_frame(void);
void light_sprite_set_show_byte(unsigned char x, int i);
int light_sprite_trails_begin(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   light_sprite_trails_init,
   light_sprite_trails_load,
   light_sprite_trails_step,
   light_sprite_add_vertex,
   light_sprite_draw_vertices,
   light_sprite_draw_batch,
   light_sprite_draw_texture_group,
   light_sprite_draw_object,
   light_sprite_trails_draw. */

#endif
