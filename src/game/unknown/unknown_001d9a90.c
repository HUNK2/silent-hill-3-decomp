/* unknown/unknown_001d9a90: 0x001d9a90 to 0x001d9a90. The grouping is a guess. */

#include "game/unknown/unknown_001d9a90.h"

extern short graphics_recorded_map_area;
extern short graphics_recorded_room_cell;
extern int graphics_recorded_area_and_room_cell;

void graphics_record_current_room(int arg0, int arg1)
{
    graphics_recorded_room_cell = arg1;
    graphics_recorded_map_area = arg0;
    graphics_recorded_area_and_room_cell = (((unsigned)arg0 << 16) | arg1);
}
