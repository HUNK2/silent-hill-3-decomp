#ifndef SH3_STAGES_MALL_B_01_H
#define SH3_STAGES_MALL_B_01_H

#include "sprite.h"

/* Functions of stages/mall_b_01.c. */
void mall_b_01_update_room(void);
void mall_b_01_start_room(void);
void mall_b_01_stop_room_sound(void);
int mall_b_01_play_movie(void);
int mall_b_01_toggle_fan(void);
int mall_b_01_play_bleach_scene(void);
int mall_b_01_push_player_back(void);
int mall_b_01_hit_player(void);
int mall_b_01_view_picture_vis(void);
void mall_b_01_walnut_draw_background(Sprite *a);
void mall_b_01_walnut_draw(unsigned char *object0);
int mall_b_01_use_walnut(void);
int mall_b_01_set_event_flag(void);
void mall_b_01_remove_ckn(void);
void mall_b_01_update_fan(void);
int mall_b_01_climb_ladder_long(void);
int mall_b_01_climb_ladder_short(void);
void mall_b_01_enter_room(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   mall_b_01_start_room_sound,
   mall_b_01_walnut_draw_overlay. */

#endif
