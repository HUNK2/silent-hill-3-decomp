#ifndef SH3_STAGES_BUILDING_B_02_H
#define SH3_STAGES_BUILDING_B_02_H

/* Functions of stages/building_b_02.c. */
int building_b_02_read_tale_middle(void);
int building_b_02_use_vending_machine(void);
void building_b_02_cull_enemies(void);
void building_b_02_spawn_enemies(void);
int building_b_02_use_elevator(void);
void building_b_02_enter_room(void);
void building_b_02_setup_room_actors(void);
void building_b_02_update_room(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   building_b_02_pick_tale_middle_text. */

#endif
