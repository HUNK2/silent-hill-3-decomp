#ifndef SH3_STAGES_SUBWAY_00_H
#define SH3_STAGES_SUBWAY_00_H

/* Functions of stages/subway_00.c. */
int subway_00_view_newspaper(void);
int subway_00_take_subway_map(void);
int subway_00_view_chained_door(void);
int subway_00_use_nutcracker(void);
int subway_00_show_picture_pages(int *list, int message);
int subway_00_take_shotgun(void);
void subway_00_remove_extra_one(void);
void subway_00_spawn_one_wave(void);
void subway_00_enter_room(void);
void subway_00_start_room(void);
void subway_00_update_room(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   subway_00_refuse_exit. */

#endif
