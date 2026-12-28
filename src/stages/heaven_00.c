/* Stage file heaven_00. */

#include "stages/heaven_00.h"
#include "game/event/event_common.h"
#include "game/save/game_data.h"

extern int event_flags_480;

void heaven_00_enter_room(void)
{
    int result0;
    int value2;

    result0 = game_data_is_extra_available(6);
    if (result0 != 0) {
        value2 = event_flags_480;
        event_flags_480 = (value2 | 0x8000000);
    }
}

void heaven_00_update_room(void)
{
    int value0;

    value0 = event_flags_480;
    if ((((unsigned)value0 >> 27) & 1) != 0) {
        event_set_map_part_flag(13);
    }
}
