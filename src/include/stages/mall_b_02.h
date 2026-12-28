#ifndef SH3_STAGES_MALL_B_02_H
#define SH3_STAGES_MALL_B_02_H

/* Functions of stages/mall_b_02.c. */
int mall_b_02_take_cooked_key(void);
int mall_b_02_show_two_messages(void);
int mall_b_02_use_moonstone(void);
int mall_b_02_run_boss_end_effect(void);
unsigned int mall_b_02_get_boss_state(void);
void mall_b_02_set_boss_state(unsigned int x);
void mall_b_02_reset_boss_event(void);
void mall_b_02_update_boss_event(void);
void mall_b_02_enter_room(void);
void mall_b_02_update_room(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   mall_b_02_play_boss_intro. */

#endif
