#ifndef SH3_STAGES_HOSPITAL_B_02_H
#define SH3_STAGES_HOSPITAL_B_02_H

/* Functions of stages/hospital_b_02.c. */
int hospital_b_02_open_oven(void);
int hospital_b_02_run_cylinder_lock(void);
int hospital_b_02_run_elevator(void);
int hospital_b_02_call_elevator(void);
int hospital_b_02_call_elevator_other(void);
void hospital_b_02_update_prop_sounds(void);
int hospital_b_02_fill_bag_with_blood(void);
void hospital_b_02_show_code_objects(void);
void hospital_b_02_oven_draw(unsigned char *object0);
void hospital_b_02_oven_queue_draw(void *x);
int hospital_b_02_oven_is_close_pressed(void *unused1);
void hospital_b_02_oven_init(int *p);
int hospital_b_02_oven_show_hard_hint(void);
int hospital_b_02_view_oven(void);
void hospital_b_02_lock_draw(int arg0);
void hospital_b_02_cylinder_queue_draw(void *x);
int hospital_b_02_lock_get_wheel_at_cursor(void);
void hospital_b_02_elevator_upload_button(char *p);
void hospital_b_02_elevator_draw_button(char *context, int region);
void hospital_b_02_elevator_draw(char *p);
void hospital_b_02_elevator_queue_draw(void *x);
void hospital_b_02_check_mirror_room_facing(void);
void hospital_b_02_enter_room(void);
void hospital_b_02_add_character_light(void);
void hospital_b_02_start_room(void);
void hospital_b_02_update_room(void);
void hospital_b_02_make_lock_code(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   hospital_b_02_lock_update_input,
   hospital_b_02_climb_ladder,
   hospital_b_02_oven_draw_background,
   hospital_b_02_oven_draw_marks,
   hospital_b_02_lock_draw_background,
   hospital_b_02_lock_draw_digits,
   hospital_b_02_lock_init,
   hospital_b_02_elevator_draw_background,
   hospital_b_02_elevator_update_input,
   hospital_b_02_elevator_init. */

#endif
