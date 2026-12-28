#ifndef SH3_STAGES_HOSPITAL_F_00_H
#define SH3_STAGES_HOSPITAL_F_00_H

/* Functions of stages/hospital_f_00.c. */
int hospital_f_00_call_elevator(void);
int hospital_f_00_view_picture_dla(void);
int hospital_f_00_view_picture_dlb(void);
int hospital_f_00_show_progress_message(void);
int hospital_f_00_take_item(void);
int hospital_f_00_play_scene(void);
int hospital_f_00_view_picture_adh(void);
void hospital_f_00_remover_draw(unsigned char *object0);
void hospital_f_00_remover_queue_draw(void *x);
int hospital_f_00_use_remover(void);
void hospital_f_00_remove_extra_nse(void);
void hospital_f_00_enter_room(void);
void hospital_f_00_start_room(void);
void hospital_f_00_add_room_light(void);
void hospital_f_00_update_room(void);
void hospital_f_00_first_entry_empty(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   hospital_f_00_view_hospital_map,
   hospital_f_00_remover_draw_overlay,
   hospital_f_00_remover_draw_background. */

#endif
