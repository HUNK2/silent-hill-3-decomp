#ifndef SH3_STAGES_AMUSEMENT_00_H
#define SH3_STAGES_AMUSEMENT_00_H

/* Functions of stages/amusement_00.c. */
int amusement_00_play_coaster_hit(void);
int amusement_00_play_after_hit_scene(void);
int amusement_00_play_coaster_stopped_scene(void);
void amusement_00_draw_scene_stills(float scale);
int amusement_00_turn_off_coaster(void);
int amusement_00_take_coaster_key(void);
void amusement_00_draw_key_overlay(float alpha);
int amusement_00_use_coaster_key(void);
int amusement_00_exclude_event_line(int selector);
void amusement_00_enter_room(void);
void amusement_00_start_coaster_sound(void);
void amusement_00_update_room(void);
int amusement_00_drop_sweets_behind(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   amusement_00_play_opening_cutscene. */

#endif
