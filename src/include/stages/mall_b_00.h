#ifndef SH3_STAGES_MALL_B_00_H
#define SH3_STAGES_MALL_B_00_H

#include "vector.h"

/* Functions of stages/mall_b_00.c. */
int mall_b_00_play_spi_scene(void);
float mall_b_00_angle_to_zoom(float angle);
float mall_b_00_zoom_to_angle(float scale0);
void mall_b_00_set_radio_camera(Vector *first, int *firstValid, Vector *second, int *secondValid, float *extra);
void mall_b_00_start_radio_shot(void);
int mall_b_00_run_elevator_arrival(void);
void mall_b_00_reset_elevator(void);
void mall_b_00_update_elevator(void);
int mall_b_00_ask_and_play_scene(void);
int mall_b_00_play_hanger_scene(void);
int mall_b_00_toggle_light_switch(void);
int mall_b_00_take_light(void);
int mall_b_00_update_swing_angle(void);
int mall_b_00_climb_ladder(void);
void mall_b_00_remove_extra_aid(void);
void mall_b_00_enter_room(void);
void mall_b_00_start_room(void);
void mall_b_00_update_room(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   mall_b_00_take_radio,
   mall_b_00_update_elevator_doors. */

#endif
