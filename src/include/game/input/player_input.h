#ifndef SH3_GAME_INPUT_PLAYER_INPUT_H
#define SH3_GAME_INPUT_PLAYER_INPUT_H

/* Functions of game/input/player_input.c. */
int player_input_get_quick_turn(void);
int player_input_is_attack_long_held(void);
int player_input_is_attack_held(void);
int player_input_is_attack_tapped(void);
int player_input_is_attack_pressed(void);
int player_input_take_forward_attack(void);
signed char player_input_is_attack_started(void);
int player_input_is_dpad_idle(void);
unsigned char player_input_is_run_on(void);
int player_input_is_run_pressed(void);
unsigned char player_input_is_view_held(void);
float player_input_scale_axis(float axis);
int player_input_get_right_sidestep(void);
int player_input_get_turn(void);
float player_input_get_right_stick_angle(void);
float player_input_get_right_stick_tilt(void);
float player_input_get_move_angle(void);
float player_input_get_move_strength(void);
void player_input_update(void);
int player_input_clear(void);
void *player_input_get_current(void);
int player_input_take_button_press(int slot);
int player_input_is_stick_flicked(int direction);
void player_input_update_flick_stick(void);

/* Not here, because the type is only described in the source file or
   another file describes the function differently:
   player_input_is_aim_held. */

#endif
