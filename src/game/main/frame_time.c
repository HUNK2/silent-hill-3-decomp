/* main/frame_time: 0x0019a7d0 to 0x0019a930. The grouping is well supported. */

#include "ps2-helpers/ee-integer-v1.h"
#include "game/main/frame_time.h"
#include "game/input/pad_manager.h"
#include "game/main/global_flags.h"

extern int frame_time_is_debug_paused;
extern float frame_time_steps_per_second;
extern float frame_time_step_seconds;
extern float frame_time_step_frames_float;
extern float frame_time_step_frames_float_copy;
extern int frame_time_step_frames_copy;
extern int frame_time_step_frames;

void frame_time_update(int rate) {
    rate = sh3_int_max(1, rate);
    rate = sh3_int_min(3, rate);
    if (frame_time_is_debug_paused == 0) {
        if (pad_is_action_on_in_mode(1, 0, 1, 0x02000000)) {
            frame_time_is_debug_paused = 1;
        }
    } else if (pad_is_action_on_in_mode(1, 0, 1, 0x02000000)) {
        frame_time_is_debug_paused = 0;
    } else if (!pad_is_action_on_in_mode(1, 0, 1, 0x01000000)) {
        rate = 0;
    }
    frame_time_step_frames = rate;
    frame_time_step_frames_copy = rate;
    frame_time_step_frames_float_copy = (float)rate;
    frame_time_step_frames_float = (float)rate;
    if (global_flag_is_set(0x10)) {
        frame_time_step_seconds = (float)rate / 50.0f;
        frame_time_steps_per_second = 50.0f / (float)rate;
    } else {
        frame_time_step_seconds = (float)rate / 60.0f;
        frame_time_steps_per_second = 60.0f / (float)rate;
    }
}

/* Signature and global addresses provisional. */ int frame_get_step(void) { return *(int *)0x1d88110; }

/* Signature and global addresses provisional. */ float frame_get_seconds(void) { return *(float *)0x1d880f0; }

/* Signature and global addresses provisional. */ float frame_time_get_rate(void) { return *(float *)0x1d880e8; }
