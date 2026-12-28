/* effect/blood_color: 0x002f4490 to 0x002f4490. The grouping is likely. */

#include "game/effect/blood_color.h"
#include "game/save/game_data.h"

extern unsigned char blood_red_subtract_color[];
extern unsigned char blood_green_subtract_color[];
extern unsigned char blood_purple_subtract_color[];
extern unsigned char blood_black_subtract_color[];

void * blood_get_color(void)
{
    int result0;

    result0 = option_get_blood_color();
    switch ((result0 & 0xff)) {
    case 0:
        return blood_red_subtract_color;
    case 1:
        return blood_green_subtract_color;
    case 2:
        return blood_purple_subtract_color;
    case 3:
        return blood_black_subtract_color;
    default:
        return blood_red_subtract_color;
    }
}
