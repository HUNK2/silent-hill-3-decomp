#ifndef SH3_GAME_INPUT_PAD_MANAGER_H
#define SH3_GAME_INPUT_PAD_MANAGER_H

/* Functions of game/input/pad_manager.c. */
void pad_init(void);
int pad_is_ready(int arg0);
int pad_update_all(void);
int pad_is_action_on(int arg0, int arg1, int arg2);
int pad_is_button_on(int arg0, int arg1, int arg2);
int pad_is_action_on_in_mode(int arg0, int arg1, int arg2, int arg3);
int pad_set_repeat_timing(int channel, int first, int second);
int pad_is_button_repeated(int arg0, int arg1);
int pad_is_action_repeated(int arg0, int arg1, int arg2);
float pad_get_stick_axis(int arg0, int arg1);
void pad_set_mode(int arg0, int arg1);
void pad_vibration_play(int i, float k, char *a);
void pad_vibration_stop(int i);
void pad_set_vibration_scale(int i, int index, float value);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   pad_set_action_rules,
   pad_get_mode. */

#endif
