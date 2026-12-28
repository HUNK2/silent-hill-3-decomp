#ifndef SH3_GAME_EFFECT_CUTSCENE_GLARE_EFFECT_H
#define SH3_GAME_EFFECT_CUTSCENE_GLARE_EFFECT_H

#include "vector.h"

/* Functions of game/effect/cutscene_glare_effect.c. */
int glare_step(void *arg);
void glare_save_fog(unsigned char *object0);
void glare_set_fog(float nearZ, float farZ, float transparent, float opacity);
void glare_restore_fog(unsigned char *object0);
void glare_draw_four_points(void *a0);
void glare_draw_screen_overlay(void);
void glare_draw_tinted_overlay(void);
void glare_draw_cutscene_points(void *context, int mode);
void glare_draw_beside_character(int arg0);
void glare_draw_fixed_pair(void *x);
void glare_draw_pair(Vec4 *a0, void *a1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   glare_mesh_init,
   glare_draw_mesh,
   glare_mesh_turn_basis,
   glare_mesh_calc_uv,
   glare_draw_sprite,
   glare_draw_on_character. */

#endif
