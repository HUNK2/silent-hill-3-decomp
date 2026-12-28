#ifndef SH3_STAGES_CHURCH_02_H
#define SH3_STAGES_CHURCH_02_H

/* Functions of stages/church_02.c. */
int church_02_ride_lift(void);
void church_02_update_prop_sounds(void);
void church_02_enter_room(void);
void church_02_start_room(void);
void church_02_update_room(void);
int church_02_take_moon_card(void);
int church_02_read_gods_book(void);
int church_02_read_tarot_book(void);
int church_02_read_fathers_diary(void);
int church_02_read_memo_book(void);
int church_02_read_aglaophotis_book(void);
void church_02_draw_card_overlay(float alpha);
int church_02_read_sketchbook(void);
int church_02_play_claudia_vincent_scene(void);
int church_02_play_death_scene(void);
int church_02_play_pendant_scene(void);
int church_02_event_do_nothing(void);
int church_02_play_post_pendant_scene(void);
int church_02_use_eye_of_night_card(void);
int church_02_use_moon_card(void);
int church_02_use_hanged_man_card(void);
int church_02_use_high_priestess_card(void);
int church_02_use_fool_card(void);
void church_02_open_tarot_puzzle(void);
int church_02_run_tarot_puzzle(void);
int church_02_tarot_get_slot_at_cursor(void);
int church_02_tarot_find_state(int arg0);
int church_02_tarot_find_free_slot(void);
int church_02_tarot_draw_background(void);
void church_02_tarot_queue_outline(void);
int church_02_tarot_draw_cards(void);
void church_02_tarot_save_slots(void);
int church_02_tarot_init(void);
int church_02_tarot_is_solved(void);
int church_02_tarot_update_input(void);
void church_02_tarot_draw_messages(void);
void church_02_tarot_draw_card_name(int index);
void church_02_tarot_draw_outline(void);
void church_02_add_lift_lights(void);
void church_02_add_lift_character_lights(void);
void church_02_set_lift_camera(void);
void church_02_lift_camera(float *eye, int *eyeSet, float *target, int *targetSet, int *mode);
void church_02_stop_sound_cues(void);
void church_02_start_prop_sounds(int first, int second, int third, float *duration);
void church_02_remove_extra_enemies(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   church_02_play_intro_scene,
   church_02_update_footprints. */

#endif
