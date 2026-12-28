/* input/screen_cursor: 0x0029f330 to 0x0029fa30. The grouping is well supported. */

#include "vector.h"
#include "game/input/screen_cursor.h"
#include "game/graphics/marker_sprites.h"
#include "game/input/pad_manager.h"
#include "game/main/frame_time.h"
#include "game/stage/scene_environment.h"

extern float math_atan2_xy(float,float);
extern float math_sin(float);
extern float math_cos(float);
extern void memory_clear(char *, int);
extern int screen_cursor_can_move;
extern int screen_cursor_can_move;
extern int screen_cursor_icon;
extern float screen_cursor_speed_x;
extern float screen_cursor_speed_x;
extern float screen_cursor_speed_y;
extern float screen_cursor_speed_y;
extern float screen_cursor_min_x;
extern float screen_cursor_min_x;
extern float screen_cursor_min_y;
extern float screen_cursor_min_y;
extern float screen_cursor_max_x;
extern float screen_cursor_max_x;
extern float screen_cursor_max_y;
extern float screen_cursor_max_y;
extern float screen_cursor_position_x;
extern float screen_cursor_position_x;
extern float screen_cursor_position_y;
extern float screen_cursor_position_y;
extern float screen_cursor_step_x;
extern float screen_cursor_step_y;

 void cursor_get_position(float *a,float *b) { if (a) *a=screen_cursor_position_x; if (b) *b=screen_cursor_position_y; }

void screen_cursor_set_position(float x, float y) { screen_cursor_position_x=x; screen_cursor_position_y=y; }

void screen_cursor_set_speed(float x, float y) { screen_cursor_speed_x=x; screen_cursor_speed_y=y; }

 void screen_cursor_set_unread_flag(int x) {
    extern int screen_cursor_state; if (x) screen_cursor_state=1; else screen_cursor_state=0; }

/* Signature and global addresses provisional. */  void screen_cursor_set_icon(int x) { *(int *)0x1f5fa2c = x; }

 void screen_cursor_set_movable(int x) { if (x) screen_cursor_can_move=1; else screen_cursor_can_move=0; }

void screen_cursor_set_limits(float x, float y, float endX, float endY)
{
    screen_cursor_min_x = x;
    screen_cursor_min_y = y;
    if (x <= endX)
        screen_cursor_max_x = endX;
    else
        screen_cursor_max_x = x;
    if (y <= endY)
        screen_cursor_max_y = endY;
    else
        screen_cursor_max_y = y;
}

int screen_cursor_draw(void)
{
    float x;
    float y;
    x = 11.0f * scene_get_screen_scale_x();
    x = screen_cursor_position_x + x;
    y = 18.0f * scene_get_screen_scale_y();
    y = screen_cursor_position_y + y;
    return marker_add(1, screen_cursor_icon, 0x80, x, y, 0.0f);
}

void screen_cursor_read_movement(float *move)
{
    float x, horizontal, vertical, y;
    float sx, sy, angle, rawX, rawY;
    int keys;
    if (!move) return;
    keys = 0;
    horizontal = vertical = x = y = 0.0f;
    rawX = pad_get_stick_axis(0,18);
    rawY = pad_get_stick_axis(0,19);
    sx = rawX - 0.5f;
    sy = rawY - 0.5f;
    if (sx * sx + sy * sy > 0.0800000057f) {
        angle = math_atan2_xy(sx, -1.0f * sy);
        x = 150.0f * math_cos(angle);
        y = -150.0f * math_sin(angle);
    }
    if (pad_is_action_on(0,0,0x400000)) {
        keys |= 0x400000;
        horizontal = -135.0f;
    }
    if (pad_is_action_on(0,0,0x200000)) {
        keys |= 0x200000;
        horizontal = 135.0f;
    }
    if (pad_is_action_on(0,0,0x100000)) {
        keys |= 0x100000;
        vertical = -135.0f;
    }
    if (pad_is_action_on(0,0,0x800000)) {
        keys |= 0x800000;
        vertical = 135.0f;
    }
    if ((keys & 0x600000) == 0x600000) {
        horizontal = 0.0f;
        keys &= ~0x600000;
    }
    if ((keys & 0x900000) == 0x900000) {
        vertical = 0.0f;
        keys &= ~0x900000;
    }
    if (x) {
        if (!(keys & 0x600000)) horizontal = x;
        else if ((keys & 0x400000) && x > 0.0f) {
            if (horizontal + x > -30.0f) horizontal = 0.0f;
            else horizontal += x;
        } else if ((keys & 0x200000) && x < 0.0f) {
            if (horizontal + x < 30.0f) horizontal = 0.0f;
            else horizontal += x;
        }
    }
    if (y) {
        if (!(keys & 0x900000)) vertical = y;
        else if ((keys & 0x100000) && y > 0.0f) {
            if (vertical + y > -30.0f) vertical = 0.0f;
            else vertical += y;
        } else if ((keys & 0x800000) && y < 0.0f) {
            if (vertical + y < 30.0f) vertical = 0.0f;
            else vertical += y;
        }
    }
    move[0] = horizontal * frame_get_seconds();
    move[1] = vertical * frame_get_seconds();
    move[2] = move[0] / 150.0f;
    move[3] = move[1] / 150.0f;
}

void screen_cursor_update_position(void) {
    Vec4 v;
    if (screen_cursor_can_move != 0) {
        screen_cursor_read_movement((float *)&v);
        screen_cursor_step_x = v.z * screen_cursor_speed_x;
        screen_cursor_step_y = v.w * screen_cursor_speed_y;
        screen_cursor_position_x += screen_cursor_step_x;
        screen_cursor_position_y += screen_cursor_step_y;
        if (screen_cursor_position_x < screen_cursor_min_x) screen_cursor_position_x = screen_cursor_min_x;
        if (screen_cursor_position_x > screen_cursor_max_x) screen_cursor_position_x = screen_cursor_max_x;
        if (screen_cursor_position_y < screen_cursor_min_y) screen_cursor_position_y = screen_cursor_min_y;
        if (screen_cursor_position_y > screen_cursor_max_y) screen_cursor_position_y = screen_cursor_max_y;
    }
}

static inline void set_viewport(float top, float bottom, float right, float left)
{
    screen_cursor_set_limits(left, top, right, bottom);
}
void screen_cursor_init(void) {
    extern char screen_cursor_state[];
    float left, top, right, bottom;
    memory_clear(screen_cursor_state, 100);
    set_viewport(top = 64.0f, bottom = 448.0f, right = 512.0f, left = 0.0f);
    screen_cursor_set_speed(210.0f, 210.0f);
    screen_cursor_set_position(256.0f, 256.0f);
    screen_cursor_set_unread_flag(1);
    screen_cursor_set_icon(7);
    screen_cursor_set_movable(1);
}

void screen_cursor_update(void)
{
    screen_cursor_update_position();
    screen_cursor_draw();
}
