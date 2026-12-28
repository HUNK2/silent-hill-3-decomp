#ifndef SH3_GAME_INPUT_PAD_STATE_H
#define SH3_GAME_INPUT_PAD_STATE_H

/* Functions of game/input/pad_state.c. */
int pad_state_is_action_on(unsigned char *p, int a, int b, int c);
int pad_state_is_button_on(unsigned char *p, int a, int b, int c);
int pad_state_inject_buttons(int *p, int mask);
int pad_state_inject_value(unsigned char *p, unsigned i, float x);
int pad_state_is_action_on_in_mode(unsigned char *object0, int arg1, int arg2, int arg3, int arg4);
int pad_state_is_ready(unsigned char *p);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   pad_state_update_buttons,
   pad_state_update_actions,
   pad_state_match_rule,
   pad_state_average_inputs,
   pad_state_test_mask,
   pad_state_is_repeat_due,
   pad_state_enable_source,
   pad_state_set_action_repeat,
   pad_state_set_button_repeat,
   pad_state_set_action_rules,
   pad_state_enable_actions,
   pad_state_set_mode,
   pad_state_get_mode,
   pad_state_get_buttons,
   pad_state_get_value,
   pad_state_is_button_repeated,
   pad_state_is_action_repeated,
   pad_state_update. */

#endif
