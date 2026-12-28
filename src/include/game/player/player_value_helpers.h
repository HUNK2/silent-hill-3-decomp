#ifndef SH3_GAME_PLAYER_PLAYER_VALUE_HELPERS_H
#define SH3_GAME_PLAYER_PLAYER_VALUE_HELPERS_H

/* Functions of game/player/player_value_helpers.c. */
unsigned char player_get_frame_size_variant(void);
signed char player_get_mirror_axis(void);
float player_get_mirror_coordinate(void);
void player_turn_angle_in_range(float *current, float target, float lower, float upper, float speed);
void player_step_angle(float *arg0, float arg1, float arg2);
void player_step_value(float *value, float target, float step);

#endif
