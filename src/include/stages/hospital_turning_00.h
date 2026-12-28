#ifndef SH3_STAGES_HOSPITAL_TURNING_00_H
#define SH3_STAGES_HOSPITAL_TURNING_00_H

#include "vector.h"

/* Functions of stages/hospital_turning_00.c. */
int hospital_turning_00_play_boss_end(void);
int hospital_turning_00_play_movie(void);
void hospital_turning_00_init_gates(void);
void hospital_turning_00_update_gates(void);
float hospital_turning_00_get_rotor_speed(int i);
void hospital_turning_00_init_rotors(void);
void hospital_turning_00_update_rotors(void);
int hospital_turning_00_hit_player(void);
void hospital_turning_00_update_hit_delay(void);
void hospital_turning_00_enter_room(void);
void hospital_turning_00_start_room(void);
void hospital_turning_00_update_room(void);
void hospital_turning_00_init_flow(void);
void hospital_turning_00_get_flow_direction(Vector *output);
void hospital_turning_00_set_flow_speed(float x);
float hospital_turning_00_get_flow_speed(void);
void hospital_turning_00_set_flow_change(float x);
void hospital_turning_00_update_flow_speed(void);
void hospital_turning_00_update_flow(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   hospital_turning_00_play_boss_intro. */

#endif
