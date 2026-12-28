#ifndef SH3_STAGES_BUILDING_B_00_H
#define SH3_STAGES_BUILDING_B_00_H

/* Functions of stages/building_b_00.c. */
int building_b_00_use_elevator(void);
int building_b_00_read_tale_start(void);
int building_b_00_take_liver(void);
int building_b_00_play_writing_cutscene(void);
void building_b_00_pick_tale_end_text(int *event);
int building_b_00_read_tale_end(void);
void building_b_00_enter_room(void);
void building_b_00_update_room(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   building_b_00_pick_tale_start_text. */

#endif
