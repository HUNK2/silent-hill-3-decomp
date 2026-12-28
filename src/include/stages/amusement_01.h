#ifndef SH3_STAGES_AMUSEMENT_01_H
#define SH3_STAGES_AMUSEMENT_01_H

#include "vector.h"

/* Functions of stages/amusement_01.c. */
void amusement_01_update_room(void);
void amusement_01_run_falling_ceiling(void);
int amusement_01_take_chain(void);
void amusement_01_play_claudia_talk(void);
int amusement_01_play_mansion_welcome(void);
int amusement_01_play_murder_story(void);
void amusement_01_start_flash_camera(void);
void amusement_01_start_story_camera(void);
void amusement_01_story_camera_callback(Vector *first, int *firstValid, Vector *second, int *secondValid, int *extra);
void amusement_01_next_story_shot(void);
int amusement_01_play_room_flash(void);
int amusement_01_play_hanged_man_scene(void);
int amusement_01_play_old_floor_warning(void);
int amusement_01_play_ceiling_apology(void);
int amusement_01_play_tour_farewell(void);
int amusement_01_play_false_exit(void);
int amusement_01_swing_part_shut(void);
int amusement_01_update_chasing_fog(void);
void amusement_01_start_fog_camera(void);
void amusement_01_fog_camera_callback(Vector *eye, int *eyeSet, Vector *target, int *targetSet, int *mode);
int amusement_01_play_douglas_injured(void);
int amusement_01_play_douglas_revisit(void);
int amusement_01_play_followup_scene(void);
int amusement_01_turn_on_ride_switch(void);
int amusement_01_attach_chain_to_door(void);
int amusement_01_attach_chain_to_column(void);
int amusement_01_take_red_shoe(void);
int amusement_01_read_douglas_notebook(void);
int amusement_01_examine_doll_photos(void);
int amusement_01_place_doll_head(void);
int amusement_01_place_red_shoe(void);
void amusement_01_spin_ride_default(void);
void amusement_01_spin_ride(float spin, float pitch);
int amusement_01_cut_off_narration(void);
void amusement_01_cull_enemies(void);
void amusement_01_enter_room(void);
void amusement_01_setup_room_actors(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   amusement_01_play_ride_intro,
   amusement_01_flash_camera_callback. */

#endif
