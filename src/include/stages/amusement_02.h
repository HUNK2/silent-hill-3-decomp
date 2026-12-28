#ifndef SH3_STAGES_AMUSEMENT_02_H
#define SH3_STAGES_AMUSEMENT_02_H

/* Functions of stages/amusement_02.c. */
void amusement_02_add_nearby_lights(void);
int amusement_02_play_second_ending(void);
int amusement_02_read_old_notes(void);
int amusement_02_read_death_memo(void);
int amusement_02_play_carousel_end_scene(void);
int amusement_02_play_boss_intro(void);
void amusement_02_enter_room(void);
void amusement_02_start_room_sound(void);
void amusement_02_update_room(void);
void amusement_02_set_ride_scrolling(unsigned int x);
unsigned int amusement_02_is_ride_scrolling(void);
void amusement_02_set_living_enemy_bits(unsigned int x);
unsigned int amusement_02_get_living_enemy_bits(void);
float amusement_02_get_carousel_angle(void);
unsigned int amusement_02_is_curse_triggered(void);
int amusement_02_examine_horse(int index);
void amusement_02_examine_horse_0(void);
void amusement_02_examine_horse_1(void);
void amusement_02_examine_horse_2(void);
void amusement_02_examine_horse_3(void);
void amusement_02_examine_horse_4(void);
void amusement_02_examine_horse_5(void);
void amusement_02_examine_horse_6(void);
void amusement_02_examine_horse_7(void);
void amusement_02_examine_horse_8(void);
void amusement_02_examine_horse_9(void);
void amusement_02_examine_horse_10(void);
void amusement_02_examine_horse_11(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   amusement_02_play_first_ending. */

#endif
