#ifndef SH3_STAGES_HOSPITAL_F_02_H
#define SH3_STAGES_HOSPITAL_F_02_H

/* Functions of stages/hospital_f_02.c. */
void hospital_f_02_update_phone_ring(void);
int hospital_f_02_play_phone_scene(void);
int hospital_f_02_view_picture_dle(void);
int hospital_f_02_view_picture_dlf(void);
int hospital_f_02_view_picture_dlh(void);
void hospital_f_02_keypad_queue_draw(void *x);
void hospital_f_02_keypad_init(int *p);
int hospital_f_02_run_keypad(void);
void hospital_f_02_spawn_nse(void);
int hospital_f_02_call_elevator(void);
int hospital_f_02_show_repeat_message(void);
void hospital_f_02_enter_room(void);
void hospital_f_02_start_room(void);
void hospital_f_02_add_room_light(void);
void hospital_f_02_update_room(void);
void hospital_f_02_make_keypad_code(void);
void hospital_f_02_init_stage(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   hospital_f_02_keypad_draw,
   hospital_f_02_start_phone_ring,
   hospital_f_02_keypad_draw_background,
   hospital_f_02_keypad_get_cursor_area,
   hospital_f_02_keypad_update_input. */

#endif
