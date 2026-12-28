#ifndef SH3_STAGES_HOSPITAL_B_01_H
#define SH3_STAGES_HOSPITAL_B_01_H

/* Functions of stages/hospital_b_01.c. */
int hospital_b_01_call_elevator(void);
void hospital_b_01_update_loop_sound(void);
int hospital_b_01_play_scene(void);
void hospital_b_01_start_prop_animation(void);
void hospital_b_01_enter_room(void);
void hospital_b_01_update_room(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   hospital_b_01_start_loop_sound,
   hospital_b_01_start_room. */

#endif
