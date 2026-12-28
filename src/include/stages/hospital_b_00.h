#ifndef SH3_STAGES_HOSPITAL_B_00_H
#define SH3_STAGES_HOSPITAL_B_00_H

/* Functions of stages/hospital_b_00.c. */
void hospital_b_00_set_supply_quota(void);
int hospital_b_00_accept_supply(const unsigned short *id);
void hospital_b_00_place_supplies(void);
void hospital_b_00_check_supplies_taken(void);
int hospital_b_00_read_knight_note(void);
int hospital_b_00_read_lost_memories(void);
int hospital_b_00_play_altar_scene(void);
int hospital_b_00_climb_ladder(void);
int hospital_b_00_update_map_marks(void);
void hospital_b_00_spawn_nurses(void);
void hospital_b_00_remove_extra_enemy(void);
void hospital_b_00_remove_extra_nurses(void);
int hospital_b_00_call_elevator(void);
void hospital_b_00_enter_room(void);
void hospital_b_00_start_room(void);
void hospital_b_00_update_room(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   hospital_b_00_read_birthday_card. */

#endif
