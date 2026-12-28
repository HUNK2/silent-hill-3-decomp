#ifndef SH3_GAME_INPUT_SCREEN_CURSOR_H
#define SH3_GAME_INPUT_SCREEN_CURSOR_H

/* Functions of game/input/screen_cursor.c. */
void cursor_get_position(float *a, float *b);
void screen_cursor_set_position(float x, float y);
void screen_cursor_set_speed(float x, float y);
void screen_cursor_set_unread_flag(int x);
void screen_cursor_set_icon(int x);
void screen_cursor_set_movable(int x);
void screen_cursor_set_limits(float x, float y, float endX, float endY);
int screen_cursor_draw(void);
void screen_cursor_read_movement(float *move);
void screen_cursor_update_position(void);
void screen_cursor_init(void);
void screen_cursor_update(void);

#endif
