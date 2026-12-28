#ifndef SH3_STAGES_SUBWAY_01_H
#define SH3_STAGES_SUBWAY_01_H

#include "vector.h"

/* Functions of stages/subway_01.c. */
int subway_01_read_occult_magazine(void);
int subway_01_play_train_death_scene(void);
int subway_01_play_cutscene_16(void);
int subway_01_play_cutscene_17(void);
int subway_01_play_cutscene_18(void);
void subway_01_spawn_one_wave_a(void);
void subway_01_spawn_one_wave_b(void);
void subway_01_remove_one_wave(void);
void subway_01_remove_all_one(void);
void subway_01_enter_room(void);
void subway_01_update_room(void);
void subway_01_reset_fixed_camera(void);
void subway_01_update_fixed_camera(void);
void subway_01_fixed_camera_callback(Vector *eye, int *eyeSet, Vector *target, int *targetSet, int *mode);
void subway_01_update_train_timers(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   subway_01_event_unused. */

#endif
