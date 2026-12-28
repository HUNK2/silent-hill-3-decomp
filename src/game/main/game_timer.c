/* main/game_timer: 0x0019a940 to 0x0019a9e0. The grouping is likely. */

#include "game/main/game_timer.h"
#include "game/main/frame_time.h"

extern int game_timer_is_running;

void game_timer_start(void)
{
    game_timer_control(2);
    game_timer_control(1);
}

void game_timer_control(int x) {
    extern int game_timer_elapsed_seconds; switch(x) { case 0: case 1: game_timer_is_running=x; break; case 2: game_timer_elapsed_seconds=0; break; } }

int game_timer_has_passed(float scale0)
{
    extern float game_timer_elapsed_seconds;
    float value0;

    value0 = game_timer_elapsed_seconds;
    if (!(scale0 < value0)) {
        return 0;
    }
    return 1;
}

void game_timer_update(void)
{
    extern float game_timer_elapsed_seconds;
    int value0;
    float result2;
    float value3;

    value0 = game_timer_is_running;
    if (value0 == 1) {
        result2 = frame_get_seconds();
        value3 = game_timer_elapsed_seconds;
        game_timer_elapsed_seconds = (value3 + result2);
    }
}
