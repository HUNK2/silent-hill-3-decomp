#ifndef SH3_GAME_INPUT_PAD_CONFIG_H
#define SH3_GAME_INPUT_PAD_CONFIG_H

/* Functions of game/input/pad_config.c. */
int pad_config_is_action_pressed(int action);
int pad_config_is_action_repeated(int action);
void pad_config_apply(void);
void pad_config_debug_cycle_mode(void);
void pad_config_set_layout(int a0);
int pad_config_get_action_buttons(int i);

#endif
