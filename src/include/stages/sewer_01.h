#ifndef SH3_STAGES_SEWER_01_H
#define SH3_STAGES_SEWER_01_H

/* Functions of stages/sewer_01.c. */
int sewer_01_answer_pipe_question(void);
int sewer_01_play_cutscene_23_dryer(void);
void sewer_01_read_notebook(void);
int sewer_01_ask_drop_pipe(void);
int sewer_01_refuse_crossing(void);
int sewer_01_climb_ladder_a(void);
int sewer_01_climb_ladder_b(void);
void sewer_01_spawn_fly_wave_a(void);
void sewer_01_spawn_fly_wave_b(void);
void sewer_01_enter_room(void);
void sewer_01_update_room(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   sewer_01_play_water_monster_death. */

#endif
