#ifndef SH3_STAGES_BUILDING_B_03_H
#define SH3_STAGES_BUILDING_B_03_H

/* Functions of stages/building_b_03.c. */
void building_b_03_update_room(void);
int building_b_03_examine_picture(void);
void building_b_03_upload_floor_lamps(char *p);
void building_b_03_draw_floor_lamp(char *context, int region);
void building_b_03_draw_elevator_panel(char *p);
void building_b_03_elevator_queue_draw(void *x);
int building_b_03_run_elevator_panel(void);
void building_b_03_enter_room(void);
void building_b_03_setup_room_parts(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   building_b_03_burn_picture,
   building_b_03_draw_elevator_background,
   building_b_03_update_floor_cursor,
   building_b_03_setup_elevator_panel,
   building_b_03_use_elevator. */

#endif
