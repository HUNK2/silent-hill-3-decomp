#ifndef SH3_STAGES_CHURCH_01_H
#define SH3_STAGES_CHURCH_01_H

#include "vector.h"

/* Functions of stages/church_01.c. */
int church_01_update_footprints(void);
int church_01_confessional(void);
int church_01_view_st_alessa(void);
int church_01_view_st_nicholas(void);
int church_01_view_st_jennifer(void);
int church_01_examine_angel_picture(void);
int church_01_read_claudia_diary(void);
int church_01_view_birthday_card(void);
void church_01_tape_camera(Vector *eye, int *eyeSet, Vector *target, int *targetSet, int *mode);
int church_01_play_cassette_tape(void);
int church_01_view_alessa_desk(void);
int church_01_read_podium_notebook(void);
int church_01_view_manuscript(void);
void church_01_start_prop_sounds(int first, int second, int third, float *duration);
void church_01_update_prop_sounds(void);
void church_01_spawn_flagged_enemy(void);
void church_01_enter_room(void);
void church_01_place_spi_prop(void);
void church_01_update_room(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   church_01_take_church_map. */

#endif
