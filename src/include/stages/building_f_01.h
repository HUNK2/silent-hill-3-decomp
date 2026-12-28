#ifndef SH3_STAGES_BUILDING_F_01_H
#define SH3_STAGES_BUILDING_F_01_H

/* Functions of stages/building_f_01.c. */
void building_f_01_update_room(void);
int building_f_01_pry_elevator_doors(void);
int building_f_01_examine_elevator_shaft(void);
void building_f_01_reset_rope_state(unsigned char *object0);
int building_f_01_use_rope_in_shaft(void);
int building_f_01_take_building_map(void);
int building_f_01_examine_stuck_drawer(void);
void building_f_01_draw_drawer_scene(unsigned char *object0);
int building_f_01_take_rope(void);
int building_f_01_start_mannequin_scare(void);
void building_f_01_check_mannequin_scare(void);
void building_f_01_enter_room(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   building_f_01_pry_open_drawer,
   building_f_01_draw_rope_picture,
   building_f_01_draw_rope_overlay,
   building_f_01_draw_drawer_picture. */

#endif
