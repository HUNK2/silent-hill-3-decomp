/* Stage file building_f_02. */

#include "stages/building_f_02.h"
#include "game/event/event_common.h"
#include "game/map/room_lookup.h"

extern int game_data_get_riddle_level(void);
extern unsigned event_flags_320;
extern unsigned event_flags_352;
extern unsigned event_flags_1664;

void building_f_02_update_room(void)
{
    switch (map_get_room()) {
    case 0x7a:
        if (!((event_flags_352 >> 1) & 1)) {
            event_set_map_part_flag(7);
            event_flags_1664 |= 1u << 9;
        } else event_flags_1664 &= ~(1u << 9);
        break;
    case 0x7c:
        if ((unsigned char)game_data_get_riddle_level() && !((event_flags_320 >> 30) & 1)) {
            event_set_map_part_flag(4);
            event_flags_1664 |= 1u << 12;
        } else event_flags_1664 &= ~(1u << 12);
        break;
    case 0x7d:
        if (!(event_flags_352 & 1)) {
            event_set_map_part_flag(3);
            event_flags_1664 |= 1u << 13;
        } else event_flags_1664 &= ~(1u << 13);
        break;
    }
}
