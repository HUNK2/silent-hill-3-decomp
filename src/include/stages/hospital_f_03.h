#ifndef SH3_STAGES_HOSPITAL_F_03_H
#define SH3_STAGES_HOSPITAL_F_03_H

/* Functions of stages/hospital_f_03.c. */
int hospital_f_03_show_keypad_code(void);
int hospital_f_03_play_camera_scene(void);
void hospital_f_03_photo_draw(int arg0);
void hospital_f_03_photo_queue_draw(int x);
void hospital_f_03_photo_init(unsigned char *object0);
int hospital_f_03_use_camera(void);
int hospital_f_03_view_picture_dlg(void);
void hospital_f_03_update_spinning_part(void);
void hospital_f_03_elevator_upload_button(char *p);
void hospital_f_03_elevator_draw_button(char *context, int region);
void hospital_f_03_elevator_draw(char *p);
void hospital_f_03_elevator_queue_draw(int x);
int hospital_f_03_elevator_update_input(int *state);
int hospital_f_03_run_elevator(void);
void hospital_f_03_reset_flicker_light(void);
void hospital_f_03_update_flicker_light(void);
void hospital_f_03_enter_room(void);
void hospital_f_03_start_room(void);
void hospital_f_03_update_room(void);
void hospital_f_03_make_keypad_code(void);
void hospital_f_03_init_stage(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   hospital_f_03_take_submachine_gun,
   hospital_f_03_photo_draw_background,
   hospital_f_03_photo_draw_digits,
   hospital_f_03_elevator_draw_background,
   hospital_f_03_elevator_init. */

#endif
