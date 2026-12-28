/* player/player_value_helpers: 0x00150c50 to 0x00150e40. The grouping is a guess. */

#include "game/player/player_value_helpers.h"

extern float math_wrap_angle(float);
extern float player_frame_seconds;

/* Signature and global addresses provisional. */ unsigned char player_get_frame_size_variant(void) { return *(unsigned char *)0x1d87d82; }

/* Signature and global addresses provisional. */ signed char player_get_mirror_axis(void) { return *(signed char *)0x1d87d22; }

/* Signature and global addresses provisional. */ float player_get_mirror_coordinate(void) { return *(float *)0x1d87d24; }

void player_turn_angle_in_range(float *current, float target, float lower, float upper, float speed)
{
    float value = target;
    float difference, step;
    if (!(target <= upper))
        value = upper;
    if (value < lower)
        value = lower;
    difference = math_wrap_angle(*current - value);
    step = (difference / 3.0915928f) * (speed * player_frame_seconds);
    if (!(difference < 0.0f)) {
        if (difference - step <= 0.0f)
            *current = value;
        else
            *current -= step;
    } else {
        if (!(difference - step < 0.0f))
            *current = value;
        else
            *current -= step;
    }
    *current = math_wrap_angle(*current);
}

void player_step_angle(float *arg0,float arg1,float arg2)
{
    float fVar1;

    fVar1 = math_wrap_angle(arg1 - *arg0);
    if (!(fVar1 < 0.0f)) {
        if (fVar1 - arg2 <= 0.0f) {
            *arg0 = arg1;
        }
        else {
            *arg0 = *arg0 + arg2;
        }
    }
    else if (!(fVar1 - arg2 < 0.0f)) {
        *arg0 = arg1;
    }
    else {
        *arg0 = *arg0 - arg2;
    }
    fVar1 = math_wrap_angle(*arg0);
    *arg0 = fVar1;
}

void player_step_value(float *value, float target, float step)
{
    if (*value != target) {
        if (!(*value <= target)) {
            *value -= step;
            if (*value < target)
                *value = target;
        } else {
            *value += step;
            if (!(*value <= target))
                *value = target;
        }
    }
}
