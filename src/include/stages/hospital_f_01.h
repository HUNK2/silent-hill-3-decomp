#ifndef SH3_STAGES_HOSPITAL_F_01_H
#define SH3_STAGES_HOSPITAL_F_01_H

/* Functions of stages/hospital_f_01.c. */
int hospital_f_01_call_elevator(void);
int hospital_f_01_view_picture_dld(void);
int hospital_f_01_view_picture_arm(void);
int hospital_f_01_show_puzzle_message(void);
void hospital_f_01_keypad_queue_draw(void *x);
void hospital_f_01_keypad_init(int *event);
int hospital_f_01_run_keypad(void);
int hospital_f_01_start_clock_sound(void);
int hospital_f_01_update_clock(void);
void hospital_f_01_clock_upload_hands(char *p);
void hospital_f_01_clock_draw(void *p);
void hospital_f_01_clock_queue_draw(void *x);
int hospital_f_01_clock_ask_stop_alarm(void *unused1);
void hospital_f_01_clock_init(char *p);
int hospital_f_01_run_clock(void);
void hospital_f_01_dial_init(int *p);
int hospital_f_01_run_dial_lock(void);
void hospital_f_01_enter_room(void);
void hospital_f_01_update_room(void);
void hospital_f_01_set_random_clock_time(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   hospital_f_01_view_picture_dlc,
   hospital_f_01_keypad_draw_background,
   hospital_f_01_keypad_draw,
   hospital_f_01_keypad_get_cursor_area,
   hospital_f_01_keypad_update_input,
   hospital_f_01_clock_draw_background,
   hospital_f_01_clock_draw_digits,
   hospital_f_01_clock_draw_hand,
   hospital_f_01_dial_draw_background,
   hospital_f_01_dial_draw_digits,
   hospital_f_01_dial_draw,
   hospital_f_01_dial_queue_draw,
   hospital_f_01_dial_get_cursor_area,
   hospital_f_01_dial_update_input. */

#endif
