#ifndef SH3_GAME_EFFECT_SEWER_SCENE_WATER_H
#define SH3_GAME_EFFECT_SEWER_SCENE_WATER_H

/* Functions of game/effect/sewer_scene_water.c. */
void sewer_scene_water_init(void);
void FUN_00326410(void);
void sewer_scene_water_update(void);
void sewer_scene_water_start_burst(void);
void sewer_scene_water_start_bubble_column(void);
void sewer_scene_water_create_effect(int a0, void *a1);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   sewer_scene_water_spawn_splash,
   sewer_scene_water_update_effect,
   sewer_scene_water_kind0_first_empty,
   sewer_scene_water_kind0_second_empty,
   sewer_scene_water_init_bubbles,
   sewer_scene_water_move_bubbles,
   sewer_scene_water_move_bubble,
   sewer_scene_water_draw_bubbles,
   sewer_scene_water_draw_bubble,
   sewer_scene_water_init_rings,
   sewer_scene_water_move_rings,
   sewer_scene_water_get_ring_normal,
   sewer_scene_water_draw_rings,
   sewer_scene_water_init_red_sheets,
   sewer_scene_water_move_red_sheets,
   sewer_scene_water_draw_red_sheets. */

#endif
